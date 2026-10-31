#!/usr/bin/env python3
"""Where must a value number for retail's registers? Exhaustive moves on the replayed allocator.

    MWCC_ORACLE_ROOT=... python tools/oracle/node_positions.py FUNC [--class GPR|FPR] [--source FILE]
        [--pair A,B] [--group A,B,C...] [--inline-groups]

construct_search.py moves values only as source constructs allow (bands); this
moves numbers freely and says exactly which positions give retail's registers,
which is often what tells you the construct (DrawVsArenaPlayerRows, PushSphere-
OutOfLeafFaces, UpdateBottleCapGallery: "X must number between Y and Z").

  default          every single node moved to every position; prints, per node
                   that can fix everything alone, the nodes it may sit before
  --pair A,B       every joint position of nodes A and B
  --group A,B,...  every order of these nodes within their own slots (up to 8)
  --inline-groups  every order of each inline expansion's objects (grouped by
                   source line) that holds a wrong node: an inline helper's
                   locals number by its declaration order (GetAttachPointPositions)

Same replay as construct_search (exact on our graph; it exits if not).
"""
import argparse
import itertools
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import construct_search as cs  # noqa: E402
from value_partition import labels, load, wrong  # noqa: E402


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('func')
    ap.add_argument('--class', dest='cls', default='GPR')
    ap.add_argument('--source')
    ap.add_argument('--pair')
    ap.add_argument('--group')
    ap.add_argument('--inline-groups', action='store_true')
    a = ap.parse_args()
    g, t, _, _ = load(a.func, a.cls, a.source)
    order = sorted(g.nodes)
    base = cs.colour_in_order(g, order)
    if any(g.phys.get(n) is not None and base.get(n) != g.phys[n] for n in g.nodes):
        sys.exit('the replay does not reproduce the compiler')
    bw = sorted(wrong(base, t, {}))
    print(f'== {a.func} {a.cls}: {len(order)} nodes; wrong against retail: {bw}', flush=True)
    if not bw:
        return

    def ok(o):
        return not wrong(cs.colour_in_order(g, o), t, {})

    def after(o, n):
        i = o.index(n)
        return o[i + 1] if i + 1 < len(o) else 'end'

    if a.pair:
        x, y = (int(v) for v in a.pair.split(','))
        rest = [n for n in order if n not in (x, y)]
        hits = []
        for i in range(len(rest) + 1):
            r1 = rest[:i] + [x] + rest[i:]
            for j in range(len(r1) + 1):
                o = r1[:j] + [y] + r1[j:]
                if ok(o):
                    hits.append((after(o, x), after(o, y)))
        print(f'   {len(hits)} joint positions')
        for h in hits[:60]:
            print(f'   %{x} before {h[0]}; %{y} before {h[1]}')
        return
    groups = []
    if a.group:
        groups = [('given', [int(v) for v in a.group.split(',')])]
    elif a.inline_groups:
        lab = labels(a.func, a.cls, a.source)
        by = {}
        for n in order:
            k = lab.get(n, ('?', '', '', ''))
            if k[0] == 'inline':
                by.setdefault(k[2], []).append(n)
        groups = [(w, ns) for w, ns in by.items() if set(ns) & set(bw)]
    if groups:
        for where, grp in groups:
            if len(grp) > 8:
                # too many orders to try: local search, moving one object to another slot of the group at a
                # time while that lowers the wrong count
                slots = sorted(order.index(n) for n in grp)
                cur = [order[s] for s in slots]

                def score(seq):
                    o = list(order)
                    for s, n in zip(slots, seq):
                        o[s] = n
                    return len(wrong(cs.colour_in_order(g, o), t, {}))

                best = score(cur)
                improved = True
                while improved and best:
                    improved = False
                    for i in range(len(cur)):
                        for j in range(len(cur)):
                            if i == j:
                                continue
                            seq = cur[:i] + cur[i + 1:]
                            seq.insert(j, cur[i])
                            sc = score(seq)
                            if sc < best:
                                best, cur, improved = sc, seq, True
                print(f'   {where} {sorted(grp)} ({len(grp)} objects, local search): best {best} wrong '
                      f'with order {tuple(cur)}')
                continue
            slots = [order.index(n) for n in grp]
            best, zeros = None, []
            for p in itertools.permutations(grp):
                o = list(order)
                for s, n in zip(slots, p):
                    o[s] = n
                w = wrong(cs.colour_in_order(g, o), t, {})
                if best is None or len(w) < best[0]:
                    best = (len(w), p)
                if not w:
                    zeros.append(p)
            print(f'   {where} {grp}: best {best[0]} wrong with order {best[1]}; {len(zeros)} orders reach 0'
                  + (f', e.g. {zeros[0]}' if zeros else ''))
        return
    for n in order:
        rest = [m for m in order if m != n]
        hits = [after(rest[:i] + [n] + rest[i:], n) for i in range(len(rest) + 1) if ok(rest[:i] + [n] + rest[i:])]
        if hits:
            shown = hits if len(hits) < 12 else hits[:5] + ['...'] + hits[-3:]
            print(f'   %{n} alone fixes everything placed before: {shown}')


if __name__ == '__main__':
    main()
