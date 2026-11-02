#!/usr/bin/env python3
"""Which source constructs would give retail's registers? A search on the allocator's own graph.

    MWCC_ORACLE_ROOT=... python tools/oracle/construct_search.py FUNC [--class GPR|FPR] [--depth 3] [--beam 30]
        [--source FILE]

value_partition.py replays the compiler's colouring exactly on our graph and
searches how values group into virtual registers; trace.search renumbers
freely. Neither knows what source can do. Virtual registers are numbered in
bands (the kero-mwcc-register-numbering skill):

    named locals and parameters  <  @ split webs  <  @ CSE / loop / inlined-return
    temporaries  <  @ inline objects  <  code generation values (emission order)

and every edit here is one a person can write, placing the value in the band
that construct gives it:

  order     a named local moves among the named locals (declaration order)
  reuse     a named local or an inline object becomes a split web of a reused
            variable (lowest @ band)
  name      a code generation value is assigned to a new named local
  param     a named local is passed to an inline helper as a parameter the
            helper keeps (inline band: an argument that is not substituted)
  merge     two values in one variable (value_partition.py's realizable merges)
  iorder    an inline helper's own local moves among that expansion's objects
            (the helper's declaration order)

The beam search scores each edit set with the exact replay against retail's
registers and prints the best, with what each edit means in the source. A
result is a specification; confirm it by writing the source and compiling:
tools/oracle/realize.py does that for the declaration edits (order, iorder,
reuse), through lever_sweep.

By default the search skips edits the compiler cannot be made to produce
(--all-edits keeps them; a checkpoint from one mode never resumes the other):

  - `name` of a value used once (the IRO forwards a one-time assignment into its
    use), of a constant (`li`, a pooled float: constant propagation folds the
    local back), or of a global's address (`lis`/`addi sym`: backend copy
    propagation deletes the copy into a local);
  - `merge` of values one C variable cannot hold: an integer with a pointer, or
    pointers to different types (unless one is void, u8 or char), going by the
    locals' declared types and the instruction that makes a code generation
    value.

Before this filter, most best sets were built on such edits and none of those
could be written (handoffs/spark/review.md); only order/iorder/param sets landed.
"""
import argparse
import hashlib
import os
import pickle
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from value_partition import USES, Graph, compatible, labels, load, nameable, realizable, value_classes, wrong  # noqa: E402

REALIZABLE = True  # --all-edits: also the name/merge edits no C source can produce
FOCUS = False  # --focus: only wrong nodes; default: wrong nodes and their interference neighbours
BANDS = ('named', 'split', 'temp', 'inline', 'codegen')


def band_of(kind):
    return {'local': 'named', 'param': 'named', 'temporary': 'split', 'cse': 'temp',
            'inline': 'inline', 'codegen': 'codegen'}.get(kind, 'codegen')


def _adjacency(g):
    """Per node: its virtual neighbours that are nodes, the registers of its physical neighbours, and how
    many other neighbours it has (coalesced registers, which count toward degree but take no colour).
    Kept on the graph, so it goes with it."""
    adj = getattr(g, '_adj', None)
    if adj is None:
        adj = {}
        for n, ns in g.nodes.items():
            virt = [b for b in ns if b >= 32 and b in g.nodes]
            phys = [b for b in ns if b < 32]
            adj[n] = (virt, phys, len(ns) - len(virt) - len(phys))
        g._adj = adj
    return adj


def colour_in_order(g, order):
    """Coloring_SimplifyGraph + Coloring_SelectColors with the nodes numbered in `order` (lowest first)."""
    adj = _adjacency(g)
    pos = {n: i for i, n in enumerate(order)}
    nb = [[pos[b] for b in adj[n][0]] for n in order]
    degree = [len(nb[i]) + len(adj[n][1]) + adj[n][2] for i, n in enumerate(order)]
    k = g.k
    removed = [False] * len(order)
    stack = []
    left = len(order)

    def take(i):
        removed[i] = True
        stack.append(i)
        for j in nb[i]:
            degree[j] -= 1

    while left:
        changed = True
        while changed:
            changed = False
            for i in range(len(order)):
                if not removed[i] and degree[i] < k:
                    take(i)
                    left -= 1
                    changed = True
        if left:
            rest = [i for i in range(len(order)) if not removed[i]]
            best = min(rest, key=lambda i: (g.spill_key(order[i], degree[i]), -i))
            take(best)
            left -= 1
    colours = g.mask
    claim = [r for r in range(31, 13, -1) if not (g.mask >> r) & 1]
    col = [None] * len(order)
    for i in reversed(stack):
        avail = colours
        for r in adj[order[i]][1]:
            avail &= ~(1 << r)
        for j in nb[i]:
            if col[j] is not None:
                avail &= ~(1 << col[j])
        if avail:
            col[i] = (avail & -avail).bit_length() - 1
        else:
            while claim and (colours >> claim[0]) & 1:
                claim.pop(0)
            if claim:
                c = claim.pop(0)
                colours |= 1 << c
                col[i] = c
    return {order[i]: col[i] for i in range(len(order))}


class State:
    """An edit set: the order, the bands, the merges (as (keep, drop) pairs on the base graph, so a kept
    state does not hold a graph copy), the edits made."""
    base = None

    def __init__(self, g, order, bands, merged, edits, moved=frozenset(), pairs=()):
        self.order, self.bands, self.merged, self.edits = order, bands, merged, edits
        self.moved, self.pairs = moved, pairs
        self._g = g if pairs else None

    @property
    def g(self):
        if not self.pairs:
            return State.base
        if self._g is None:
            g = State.base.copy()
            for keep, drop in self.pairs:
                g.merge(keep, drop)
            self._g = g
        return self._g

    def drop_graph(self):
        self._g = None

    def key(self):
        # a hash, not the tuple: the seen set holds hundreds of thousands of these
        return hash((tuple(self.order), tuple(sorted((k, tuple(v)) for k, v in self.merged.items()))))


def moves(st, lab, wrongset):
    """Every one-edit successor of st."""
    order, bands = st.order, st.bands
    named = [i for i, n in enumerate(order) if bands[n] == 'named']
    last_named = max(named) if named else -1
    split = [i for i, n in enumerate(order) if bands[n] == 'split']
    inline = [i for i, n in enumerate(order) if bands[n] == 'inline']
    focus = set(wrongset)
    if not FOCUS:
        # an edit matters only near the wrong nodes: on one of them or on an interference neighbour
        for w in list(focus):
            focus |= {b for b in st.g.nodes.get(w, ()) if b >= 32 and b in st.g.nodes}
    for n in list(order):
        k = bands[n]
        here = order.index(n)
        rest = order[:here] + order[here + 1:]

        def put(pos, newband, what):
            o = rest[:pos] + [n] + rest[pos:]
            b = dict(bands)
            b[n] = newband
            return State(None, o, b, st.merged, st.edits + [what], st.moved | {n}, st.pairs)

        if n not in focus and not (k == 'named' and not FOCUS):
            continue
        if k == 'named':
            for pos in range(0, last_named + 1):
                if pos != here:
                    yield put(pos, 'named', f'order: {show(n, lab)} declared at named slot {pos}')
            base = last_named  # after the named locals (rest index)
            for pos in range(base, base + 1 + len(split)):
                yield put(pos, 'split', f'reuse: {show(n, lab)} as a split web (reused variable)')
            for pos in sorted(set(inline)):
                p = pos - (1 if pos > here else 0)
                yield put(p, 'inline', f'param: {show(n, lab)} through an inline helper\'s kept parameter')
        elif k == 'inline':
            base = last_named + 1
            for pos in range(base, base + 1 + len(split)):
                p = pos - (1 if pos > here else 0)
                yield put(p, 'split', f'reuse: {show(n, lab)} as a split web')
            # the helper's own locals number by its declaration order: move n among the inline objects of
            # the same expansion (same source line)
            where = lab.get(n, ('', '', ''))[2]
            peers = [i for i, m in enumerate(order) if bands[m] == 'inline' and m != n
                     and lab.get(m, ('', '', ''))[2] == where]
            for i in peers:
                p = i - (1 if i > here else 0)
                for q in (p, p + 1):
                    if q != here:
                        yield put(q, 'inline', f'iorder: {show(n, lab)} declared next to %{order[i]} in its helper')
        elif k == 'codegen':
            if REALIZABLE and not nameable(n, lab):
                continue
            for pos in range(0, last_named + 2):
                note = (' (one use: the IRO forwards a one-time assignment, so the local needs a second '
                        'assignment, or the value an inline parameter)') if USES.get(n) == 1 else ''
                yield put(pos, 'named', f'name: {show(n, lab)} assigned to a named local{note}')
    # merges
    for a in order:
        for b in order:
            if a >= b or b in st.g.nodes[a] or not realizable(a, b, lab):
                continue
            if REALIZABLE and not compatible(a, b):
                continue
            if a not in focus and b not in focus:
                continue
            for keep, drop in ((a, b), (b, a)):
                if bands[drop] == 'named' and bands[keep] != 'named':
                    continue
                g2 = st.g.copy()
                g2.merge(keep, drop)
                m2 = {x: list(v) for x, v in st.merged.items()}
                m2.setdefault(keep, []).extend([drop] + m2.pop(drop, []))
                o = [x for x in order if x != drop]
                yield State(g2, o, st.bands, m2, st.edits + [f'merge: {show(drop, lab)} kept in {show(keep, lab)}'],
                            st.moved | {keep, drop}, st.pairs + ((keep, drop),))


def unit_text(func, source=None):
    """The source text of func's unit (or --source's), for the C types of its locals."""
    if source:
        return open(source, encoding='utf-8').read()
    import json
    root = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
    try:
        rep = json.load(open(os.path.join(root, 'build/GKREB2/report.json'), encoding='utf-8'))
        unit = next(u['name'] for u in rep['units'] if any(f['name'] == func for f in u.get('functions', [])))
        path = os.path.join(root, 'src', unit.split('/', 1)[1] + '.c')
        return open(path, encoding='utf-8').read()
    except (OSError, StopIteration, ValueError):
        return ''


def show(n, lab):
    k, name, where, ins = lab.get(n, ('?', '', '', ''))
    return f'%{n} ({k}{" " + name if name else ""}, {where})'


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('func')
    ap.add_argument('--class', dest='cls', default='GPR')
    ap.add_argument('--depth', type=int, default=3)
    ap.add_argument('--beam', type=int, default=2000)
    ap.add_argument('--per-set', type=int, default=4, help='states kept per set of moved nodes')
    ap.add_argument('--source')
    ap.add_argument('--all-edits', action='store_true',
                    help='also name/merge edits no C source can produce (one-use values, constants, addresses, '
                    'values of different C types); the default skips them, so the best set is one that can be written')
    ap.add_argument('--focus', action='store_true', help='only edits that move a wrong node (faster, may miss)')
    ap.add_argument('--checkpoint', help='save progress to this file (every 10 minutes and at each depth) and resume '
                    'from it when it exists and matches this run. It is kept when the search finishes, so a run '
                    'with a larger --depth continues from the last depth instead of starting over')
    ap.add_argument('--checkpoint-every', type=float, default=600, help='seconds between checkpoints in a depth')
    a = ap.parse_args()
    global FOCUS, REALIZABLE
    FOCUS = a.focus
    REALIZABLE = not a.all_edits
    g, targets, split, info = load(a.func, a.cls, a.source)
    lab = labels(a.func, a.cls, a.source)
    value_classes(lab, unit_text(a.func, a.source), a.cls, a.func)
    order = sorted(g.nodes)
    base = colour_in_order(g, order)
    mism = [n for n in g.nodes if g.phys.get(n) is not None and base.get(n) != g.phys[n]]
    if mism:
        sys.exit(f'the replay does not reproduce the compiler ({len(mism)} differ)')
    bw = wrong(base, targets, {})
    print(f'== {a.func} {a.cls}: {len(order)} nodes; wrong against retail: {sorted(bw)}')
    if not bw:
        return
    bands = {n: band_of(lab.get(n, ('codegen',))[0]) for n in order}
    State.base = g
    beam = [State(None, order, bands, {}, [])]
    seen = {beam[0].key()}
    best = []
    # a checkpoint is only valid for the same search on the same graph; not the depth: the beam after depth d is the
    # same whatever the limit, so a deeper run picks up where a shallower one ended
    ck_key = (a.func, a.cls, a.beam, a.per_set, a.focus, sorted(bw),
              sorted((n, sorted(ns)) for n, ns in g.nodes.items()))
    if REALIZABLE:  # a different edit space: never resume an --all-edits checkpoint
        ck_key += ('realizable',)
    ck_sig = hashlib.sha1(repr(ck_key).encode()).hexdigest()
    d0, si0, lines = 0, 0, []
    keep, nears, count, tick = {}, [], 0, 0
    if a.checkpoint and os.path.exists(a.checkpoint):
        with open(a.checkpoint, 'rb') as fh:
            ck = pickle.load(fh)
        if ck['sig'] == ck_sig:
            d0, si0, lines = ck['d'], ck['si'], ck['lines']
            beam, seen, best, keep, nears, count, tick = (ck[k] for k in
                                                          ('beam', 'seen', 'best', 'keep', 'nears', 'count', 'tick'))
            print('\n'.join(lines), flush=True) if lines else None
            sys.stderr.write(f'resumed {a.checkpoint}: depth {d0 + 1}, beam state {si0} of {len(beam)}\n')
        else:
            sys.stderr.write(f'{a.checkpoint} is for a different search or graph; starting over\n')

    def save(d, si):
        tmp = a.checkpoint + '.tmp'
        with open(tmp, 'wb') as fh:
            pickle.dump({'sig': ck_sig, 'd': d, 'si': si, 'lines': lines, 'beam': beam, 'seen': seen, 'best': best,
                         'keep': keep, 'nears': nears, 'count': count, 'tick': tick}, fh, pickle.HIGHEST_PROTOCOL)
        os.replace(tmp, a.checkpoint)

    saved = time.time()
    for d in range(d0, a.depth):
        # set of moved nodes -> its best few (wrong, edits, tiebreak, (beam index, move index)). A kept
        # candidate is only the recipe for its state, not the state: a state holds the whole order and bands
        # (~40 KB at 600 nodes), and a depth keeps millions of candidates of which the next beam takes 2000.
        if d != d0:
            keep, nears, count, tick, si0 = {}, [], 0, 0, 0
        for si in range(si0, len(beam)):
            if a.checkpoint and time.time() - saved > a.checkpoint_every:
                save(d, si)
                saved = time.time()
            st = beam[si]
            near = set(wrong(colour_in_order(st.g, st.order), targets, st.merged)) | set(bw)
            nears.append(near)
            for mi, nx in enumerate(moves(st, lab, near)):
                kk = nx.key()
                if kk in seen:
                    continue
                seen.add(kk)
                count += 1
                w = wrong(colour_in_order(nx.g, nx.order), targets, nx.merged)
                nx.drop_graph()
                tick += 1
                item = (len(w), len(nx.edits), tick, (si, mi))
                if len(w) < len(bw):
                    best.append((len(w), len(nx.edits), nx, w))
                    best.sort(key=lambda r: (r[0], r[1]))
                    del best[50:]
                lst = keep.setdefault(nx.moved, [])
                if len(lst) < a.per_set:
                    lst.append(item)
                elif item[:2] < max(lst)[:2]:
                    lst.remove(max(lst))
                    lst.append(item)
        if not count:
            break
        pool = sorted((x for lst in keep.values() for x in lst), key=lambda r: (r[0], r[1], r[2]))
        # rebuild the chosen states: moves() enumerates a state's successors in the same order every time
        want = {}
        for r in pool[:a.beam]:
            want.setdefault(r[3][0], set()).add(r[3][1])
        built = {}
        for si, mis in want.items():
            left = len(mis)
            for mi, nx in enumerate(moves(beam[si], lab, nears[si])):
                if mi in mis:
                    nx.drop_graph()
                    built[si, mi] = nx
                    left -= 1
                    if not left:
                        break
        beam = [built[r[3]] for r in pool[:a.beam]]
        top = pool[0][0] if pool else len(bw)
        lines.append(f'   depth {d + 1}: {count} edit sets, best {top} wrong')
        print(lines[-1], flush=True)
        if best and best[0][0] == 0:
            break
        if a.checkpoint:
            keep, nears, count, tick = {}, [], 0, 0
            save(d + 1, 0)
            saved = time.time()
    best.sort(key=lambda r: (r[0], r[1]))
    shown = set()
    for w, _, st, left in best:
        sig = ' + '.join(st.edits)
        if sig in shown:
            continue
        shown.add(sig)
        print(f'   {w} wrong ({len(st.edits)} edits){"  left " + str(sorted(left)) if left else ""}:')
        for e in st.edits:
            print(f'      - {e}')
        if len(shown) >= 8:
            break
    if not best:
        print('   no edit set lowers the wrong count')


if __name__ == '__main__':
    main()
