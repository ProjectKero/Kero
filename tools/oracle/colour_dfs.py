#!/usr/bin/env python3
"""Offline 1.3.2 GPR colouring: replay, what-if numbering, and every valid select order.

Input: the graph JSON from `stages.py SRC FUNC --graph G.json` and the target
registers from trace.target (`--targets T.json`, written by this script with
`--fetch-targets UNIT FUNC` from the working-tree source; ~100 s).

    colour_dfs.py G.json T.json check
        replays simplify + select (scan up, push when degree < 29, coalesced
        nodes count in their neighbours' degrees forever; select in reverse,
        lowest free colour of r0/r3-r12 + claimed, else claim the next
        callee-saved down from r31) and checks it against the traced colours,
        then lists the registers wrong against the target.
    colour_dfs.py G.json T.json try '{"127": 34.5, "69": 40.2}'
        the same with nodes renumbered (a fractional number puts a node
        between two others), or with stale coalesced twins ('--twin 69').
    colour_dfs.py G.json T.json orders '[35,36,37,...]' [--limit N]
        depth-first search over select orders: the listed nodes may go
        anywhere, every other callee-saved node keeps its relative order
        (descending number, one simplify pass), and each node selected must
        get exactly its target. Prints, for each listed node, the fixed
        nodes it must fall between and every pairwise order all solutions
        share that the current numbering violates.

This is how DrawLevelPicwickMenu's requirements were read: the replay matched
the trace exactly, and the order search turned "the graph must change" into
"these locals must be named, these must be inline objects, these codegen".
"""
import argparse
import itertools
import json
import sys

K = 29
VOLATILE = 0x1ff9


def load(g, t):
    d = json.load(open(g))
    nodes = {int(k): v for k, v in d['nodes'].items()}
    r = json.load(open(t))
    r = r.get('result', r)
    if isinstance(r, str):
        r = eval(r)
    targets = {int(k): v for k, v in r['targets'].items()}
    return nodes, d, targets


def colour(nodes, keys=None, twins=()):
    adj = {v: set(n['n']) for v, n in nodes.items()}
    stale = {v for v, n in nodes.items() if n['flags'] & 4}
    for t in twins:
        sid = 10000 + t
        adj[sid] = set(adj[t])
        stale.add(sid)
        for x in adj[t]:
            if x in adj:
                adj[x].add(sid)
    live = [v for v in adj if v >= 32 and v not in stale]
    keys = keys or {}
    remaining = sorted(live, key=lambda v: keys.get(v, v))
    removed, stack = set(), []
    while remaining:
        nxt, pushed = [], False
        for v in remaining:
            if sum(1 for x in adj[v] if x not in removed) < K:
                stack.append(v)
                removed.add(v)
                pushed = True
            else:
                nxt.append(v)
        if not pushed:
            stack.append(nxt[0])
            removed.add(nxt[0])
            nxt = nxt[1:]
        remaining = nxt
    used = {x for v in live for x in adj[v] if x < 32}
    col, mask, nextc = {}, VOLATILE, 31
    for v in reversed(stack):
        held = {x for x in adj[v] if x < 32} | {col[x] for x in adj[v] if x in col}
        c = next((r for r in range(32) if mask >> r & 1 and r not in held), None)
        if c is None:
            while nextc in used and nextc > 13:
                nextc -= 1
            c = nextc
            mask |= 1 << c
            nextc -= 1
        col[v] = c
    return col, stack


def wrong(nodes, targets, col):
    return [(v, col.get(v), c) for v, c in sorted(targets.items())
            if v in nodes and not nodes[v]['flags'] & 4 and c >= 13 and col.get(v) != c]


def orders(nodes, d, targets, movable, limit):
    T = {v: c for v, c in targets.items() if v in nodes and not nodes[v]['flags'] & 4}
    S = [v for v, c in T.items() if c >= 13]
    adj = {v: set(n['n']) for v, n in nodes.items()}
    used = {x for v in nodes for x in adj[v] if x < 32}
    base = [v for v, c in d['sel'] if v in S]
    first = [v for v in base[:2] if v not in movable]  # the frame/param nodes claimed first
    movable = [v for v in movable if v in S]  # only callee-saved targets take part
    F = sorted([v for v in S if v not in movable and v not in first], reverse=True)
    sols = []

    def rec(order, col, claimed, nextc, fi):
        if len(sols) >= limit:
            return
        if len(order) == len(S):
            sols.append(list(order))
            return
        if len(order) < len(first):
            cands = [first[len(order)]]
        else:
            cands = ([F[fi]] if fi < len(F) else []) + [v for v in movable if v in S and v not in col]
        for v in cands:
            held = {col[x] for x in adj[v] if x in col} | {x for x in adj[v] if x < 32}
            c = next((r for r in sorted(claimed) if r not in held), None)
            nc, claim = nextc, c is None
            if claim:
                while nc in used and nc > 13:
                    nc -= 1
                c = nc
            if c != T[v]:
                continue
            col[v] = c
            order.append(v)
            rec(order, col, claimed | {c} if claim else claimed, nc - 1 if claim else nextc,
                fi + (fi < len(F) and v == F[fi]))
            order.pop()
            del col[v]

    sys.setrecursionlimit(10000)
    rec([], {}, {r for r in range(32) if VOLATILE >> r & 1}, 31, 0)
    print(len(sols), 'select orders' + (' (limit reached)' if len(sols) >= limit else ''))
    if not sols:
        return
    print('fixed nodes, in select order:', F)
    for v in movable:
        pos = [sum(s.index(f) < s.index(v) for f in F) for s in sols]
        lo, hi = min(pos), max(pos)
        print(f'  {v}: selected between {F[lo - 1] if lo else "start"} and {F[hi] if hi < len(F) else "end"}')
    for a, b in itertools.permutations(movable, 2):
        if a < b and all(s.index(a) < s.index(b) for s in sols):
            print(f'  VIOLATED: {a} must be numbered above {b}')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('graph')
    ap.add_argument('targets')
    ap.add_argument('mode', nargs='?', default='check', choices=['check', 'try', 'orders'])
    ap.add_argument('arg', nargs='?')
    ap.add_argument('--twin', type=int, action='append', default=[])
    ap.add_argument('--limit', type=int, default=200000)
    ap.add_argument('--fetch-targets', nargs=2, metavar=('UNIT', 'FUNC'))
    a = ap.parse_args()
    if a.fetch_targets:
        sys.path.insert(0, __import__('os').path.dirname(__file__))
        from _env import Engine, Trace, Unit, unit_source, ROOT
        unit_name, func = a.fetch_targets
        with Engine(project=ROOT) as engine:
            unit = Unit(engine, unit_name)
            src, text = unit_source(unit)
            r = Trace(engine, unit, files={src: text}, function=func).target(func, 'GPR')
            json.dump(r, open(a.targets, 'w'), default=str)
    nodes, d, targets = load(a.graph, a.targets)
    if a.mode == 'check':
        col, _ = colour(nodes)
        ours = dict(map(tuple, d['sel']))
        bad = [v for v in col if col[v] != ours.get(v)]
        print('replay vs trace:', 'exact' if not bad else f'{len(bad)} differ {bad[:20]}')
        w = wrong(nodes, targets, col)
        print(len(w), 'wrong:', w)
    elif a.mode == 'try':
        keys = {int(k): v for k, v in json.loads(a.arg or '{}').items()}
        col, _ = colour(nodes, keys, a.twin)
        w = wrong(nodes, targets, col)
        print(len(w), 'wrong:', w)
    else:
        orders(nodes, d, targets, json.loads(a.arg), a.limit)


if __name__ == '__main__':
    main()
