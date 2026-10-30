#!/usr/bin/env python3
"""Replay the GPR colouring of one function from its allocator report and ask
which colouring orders reach retail's registers.

The select rule is backend/Coloring.c Coloring_SelectColors: nodes are taken
in colouring order; each takes the lowest colour of the mask (r0, r3-r12 and
the callee-saved registers claimed so far) that no coloured neighbour holds,
and claims the next callee-saved register (r31 down) only when none is free.
The callee-saved interference edges come from the report's "colours its
neighbours held then" lines, which name every coloured neighbour holding a
callee-saved register; read in both directions they give every edge between
two callee-saved nodes.

    MWCC_ORACLE_ROOT=... python tools/oracle/dump.py UNIT FUNC variants.py base "{'schedule': True}" > sched.txt
    (targets: Trace.target(FUNC, 'GPR') saved as JSON) > targets.json
    python tools/oracle/colour_replay.py sched.txt targets.json [any]

Prints the replay's mismatches against the report (must be none), the nodes
whose colour differs from retail's, and with `any` the first colouring order
over the callee-saved nodes that gives retail's colours.
"""
import json
import re
import sys
import time


def load(sched):
    txt = open(sched).read().split('-- FPR')[0]
    nodes = {}
    for b in re.split(r'\n(?=   %\d+ +-> )', txt):
        m = re.match(r'\s*%(\d+)\s+-> (r\d+)( \(coalesced into %(\d+)\))?', b)
        if not m:
            continue
        o = re.search(r'coloured #(\d+)', b)
        held = re.search(r'colours its neighbours held then: (.*)', b)
        nb = set()
        if held:
            for ids in re.findall(r'r\d+\(([^)]*)\)', held.group(1)):
                nb |= {int(x.strip()[1:]) for x in ids.split(',') if x.strip().startswith('%')}
        nodes[int(m.group(1))] = dict(reg=int(m.group(2)[1:]), order=int(o.group(1)) if o else None,
                                      nb=nb, coal=m.group(4))
    for n, d in list(nodes.items()):
        for other in d['nb']:
            if other in nodes:
                nodes[other]['nb'].add(n)
    return nodes


def step(nodes, n, claimed, col):
    taken = {col[m] for m in nodes[n]['nb'] if m in col}
    free = sorted(r for r in claimed if r not in taken)
    if free:
        return free[0], None
    c = 31
    while c in claimed:
        c -= 1
    return c, c


def main():
    nodes = load(sys.argv[1])
    cs = {n for n, d in nodes.items() if d['reg'] >= 13 and d['coal'] is None}
    tg = json.load(open(sys.argv[2]))['result']['targets']
    target = {n: tg.get(str(n), nodes[n]['reg']) for n in cs}
    order = [n for _, n in sorted((d['order'], n) for n, d in nodes.items() if d['order'] is not None) if n in cs]
    col, claimed = {}, []
    for n in order:
        c, nc = step(nodes, n, claimed, col)
        col[n] = c
        if nc is not None:
            claimed.append(nc)
    print('replay mismatches:', [n for n in cs if col[n] != nodes[n]['reg']])
    print('wrong vs retail:', sorted(n for n in cs if col[n] != target[n]))
    print('colouring order:', order)
    if 'any' in sys.argv[3:]:
        first, rest = order[:2], order[2:]
        found, t0 = [], time.time()

        def rec(prefix, rem, claimed, col):
            if found or time.time() - t0 > 300:
                return
            if not rem:
                found.append(list(prefix))
                return
            for n in rem:
                c, nc = step(nodes, n, claimed, col)
                if c != target[n]:
                    continue
                col[n] = c
                if nc is not None:
                    claimed.append(nc)
                prefix.append(n)
                rec(prefix, [m for m in rem if m != n], claimed, col)
                prefix.pop()
                del col[n]
                if nc is not None:
                    claimed.pop()
        rec(list(first), rest, [nodes[n]['reg'] for n in first], {n: nodes[n]['reg'] for n in first})
        print('an order giving retail:', found[0] if found else None)


if __name__ == '__main__':
    main()
