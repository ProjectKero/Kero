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

The beam search scores each edit set with the exact replay against retail's
registers and prints the best, with what each edit means in the source. A
result is a specification; confirm it by writing the source and compiling.
"""
import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from value_partition import Graph, labels, load, realizable, wrong  # noqa: E402

BANDS = ('named', 'split', 'temp', 'inline', 'codegen')


def band_of(kind):
    return {'local': 'named', 'param': 'named', 'temporary': 'split', 'cse': 'temp',
            'inline': 'inline', 'codegen': 'codegen'}.get(kind, 'codegen')


def colour_in_order(g, order):
    """Replay with the nodes numbered in `order` (a list of g's node numbers, lowest first)."""
    # renumbered nodes sit above every original number; a neighbour that is no node of its own (a
    # coalesced register) keeps its number and still counts toward degree, as in the compiler
    remap = {n: 100000 + i for i, n in enumerate(order)}
    h = Graph.__new__(Graph)
    h.cls, h.k, h.mask, h.coalesced = g.cls, g.k, g.mask, g.coalesced
    h.cost = {remap[n]: g.cost.get(n, 0) for n in order}
    h.phys = {}
    h.nodes = {remap[n]: {remap.get(b, b) if b >= 32 else b for b in g.nodes[n]} for n in order}
    back = {v: k for k, v in remap.items()}
    return {back[n]: c for n, c in h.colour().items()}


class State:
    def __init__(self, g, order, bands, merged, edits):
        self.g, self.order, self.bands, self.merged, self.edits = g, order, bands, merged, edits

    def key(self):
        return (tuple(self.order), tuple(sorted((k, tuple(v)) for k, v in self.merged.items())))


def moves(st, lab, wrongset):
    """Every one-edit successor of st."""
    order, bands = st.order, st.bands
    named = [i for i, n in enumerate(order) if bands[n] == 'named']
    last_named = max(named) if named else -1
    split = [i for i, n in enumerate(order) if bands[n] == 'split']
    inline = [i for i, n in enumerate(order) if bands[n] == 'inline']
    focus = set(wrongset)
    for n in list(order):
        k = bands[n]
        here = order.index(n)
        rest = order[:here] + order[here + 1:]

        def put(pos, newband, what):
            o = rest[:pos] + [n] + rest[pos:]
            b = dict(bands)
            b[n] = newband
            return State(st.g, o, b, st.merged, st.edits + [what])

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
        elif k == 'inline' and n in focus:
            base = last_named + 1
            for pos in range(base, base + 1 + len(split)):
                p = pos - (1 if pos > here else 0)
                yield put(p, 'split', f'reuse: {show(n, lab)} as a split web')
        elif k == 'codegen' and n in focus:
            for pos in range(0, last_named + 2):
                yield put(pos, 'named', f'name: {show(n, lab)} assigned to a named local')
    # merges
    for a in order:
        for b in order:
            if a >= b or b in st.g.nodes[a] or not realizable(a, b, lab):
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
                yield State(g2, o, st.bands, m2, st.edits + [f'merge: {show(drop, lab)} kept in {show(keep, lab)}'])


def show(n, lab):
    k, name, where, ins = lab.get(n, ('?', '', '', ''))
    return f'%{n} ({k}{" " + name if name else ""}, {where})'


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('func')
    ap.add_argument('--class', dest='cls', default='GPR')
    ap.add_argument('--depth', type=int, default=3)
    ap.add_argument('--beam', type=int, default=30)
    ap.add_argument('--source')
    a = ap.parse_args()
    g, targets, split, info = load(a.func, a.cls, a.source)
    lab = labels(a.func, a.cls, a.source)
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
    beam = [State(g, order, bands, {}, [])]
    seen = {beam[0].key()}
    best = []
    for d in range(a.depth):
        scored = []
        for st in beam:
            for nx in moves(st, lab, set(wrong(colour_in_order(st.g, st.order), targets, st.merged)) | set(bw)):
                kk = nx.key()
                if kk in seen:
                    continue
                seen.add(kk)
                w = wrong(colour_in_order(nx.g, nx.order), targets, nx.merged)
                scored.append((len(w), len(nx.edits), nx, w))
        if not scored:
            break
        scored.sort(key=lambda r: (r[0], r[1]))
        best += [r for r in scored if r[0] < len(bw)]
        beam = [r[2] for r in scored[:a.beam]]
        print(f'   depth {d + 1}: {len(scored)} edit sets, best {scored[0][0]} wrong', flush=True)
        if scored[0][0] == 0:
            break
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
