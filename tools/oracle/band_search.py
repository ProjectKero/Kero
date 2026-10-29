#!/usr/bin/env python3
"""Which renumberings could a source edit actually produce?

    MWCC_ORACLE_ROOT=... python tools/oracle/band_search.py FUNC [--class GPR] [--samples 200000]

trace.search renumbers freely, but the compiler numbers in three bands:
named locals (reverse declaration order, inner scopes lower), then the `@`
temporaries (CSE, inlined returns and formals, strength-reduced
inductions), then code generation temporaries in code order. A solution
that moves a node across a band ("number @382 just after %68") has no
declaration-order realization. This samples orders of the search's nodes
that keep every node in its band (shuffled within it), replays them all
(trace.replay_many, about 5000 a second) and reports the exact ones. When
none is exact, the graph itself must differ: then it tries adding edges
from each wrong node, and reports the smallest sets that fix it (a longer
live range or another value live at the same time in retail).
"""
import argparse
import itertools
import json
import os
import random
import re

from _env import Engine, Trace, Unit, unit_source, ROOT

ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument('func')
ap.add_argument('--class', dest='cls', action='append')
ap.add_argument('--samples', type=int, default=200000)
ap.add_argument('--seed', type=int, default=1)
ap.add_argument('--strict', action='store_true',
                help='only orders the numbering rule allows: `@` temporaries in reverse label order, where only '
                     'the CSE temporaries can trade labels (by their first repeats), code generation in code order')
a = ap.parse_args()

report = json.load(open(os.path.join(ROOT, 'build/GKREB2/report.json'), encoding='utf-8'))
unit_name = next(u['name'] for u in report['units'] if any(f['name'] == a.func for f in u.get('functions', [])))


def replay(trace, cls, cands):
    out = []
    for i in range(0, len(cands), 5000):
        r = trace.replay_many(a.func, cands[i:i + 5000], cls)
        r = r.get('result', r)
        r = r.get('results', r) if isinstance(r, dict) else r
        out += [len(x['wrong']) if isinstance(x, dict) and 'wrong' in x else 99 for x in r]
    return out


with Engine(project=ROOT) as engine:
    unit = Unit(engine, unit_name)
    src, text = unit_source(unit)
    trace = Trace(engine, unit, files={src: text}, function=a.func)
    rnd = random.Random(a.seed)
    for cls in a.cls or ['GPR', 'FPR']:
        searched = trace.search(a.func, cls, iterations=4000, kinds=[], text=True)
        found = searched['result']
        if not found or not found.get('wrong'):
            continue
        wrong, nodes = found['wrong'], sorted(found['nodes'])
        # Band of each node from the search's labels: `%35 (blob)` a local, `%44 (@382)` a temporary,
        # a bare `%53` a code generation temporary.
        kinds = {n: 2 for n in nodes}
        for line in searched.get('text', []):
            for m in re.finditer(r'%(\d+) \(([@$]?\w+)\)', line):
                kinds[int(m.group(1))] = 1 if m.group(2).startswith(('@', '$')) else 0
        # Unnamed nodes below every named one are the parameters' copies: numbered first.
        named = [n for n in nodes if kinds[n] < 2]
        params = [n for n in nodes if kinds[n] == 2 and named and n < min(named)]
        bands = [[n for n in nodes if kinds[n] == b and n not in params] for b in range(3)]
        print(f'== {cls}: wrong {wrong}; bands: params {params}, locals {bands[0]}, @temps {bands[1]}, codegen {bands[2]}', flush=True)
        if a.strict:
            info = {v['vreg']: v for v in trace.realize(a.func, [['drop', n] for n in bands[1]], cls, limit=1).get('vregs', [])}
            temps = sorted(bands[1], key=lambda n: -int(re.sub(r'\D', '', info.get(n, {}).get('name') or '@0') or 0))
            cse = [n for n in temps if info.get(n, {}).get('kind') == 'cse']
            print(f'   strict: @ order by label {temps}, CSE {cse}', flush=True)
            orders = []
            for x in itertools.permutations(bands[0]):
                for y in itertools.permutations(cse):
                    it = iter(y)
                    orders.append(params + list(x) + [next(it) if n in cse else n for n in temps] + sorted(bands[2]))
                    if len(orders) >= a.samples:
                        break
            scores = replay(trace, cls, [[['order', o]] for o in orders])
            exact = [o for o, s in zip(orders, scores) if s == 0]
            print(f'   {len(orders)} rule-respecting orders: best {min(scores)} wrong, {len(exact)} exact', flush=True)
            for o in exact[:5]:
                print('      EXACT order', o)
            continue
        total = 1
        for b in bands:
            for k in range(2, len(b) + 1):
                total *= k
        if total <= a.samples:
            orders = [params + list(x) + list(y) + list(z) for x in itertools.permutations(bands[0])
                      for y in itertools.permutations(bands[1]) for z in itertools.permutations(bands[2])]
        else:
            orders = set()
            while len(orders) < a.samples:
                orders.add(tuple(params + sum((rnd.sample(b, len(b)) for b in bands), [])))
            orders = [list(o) for o in orders]
        scores = replay(trace, cls, [[['order', o]] for o in orders])
        best = min(scores)
        exact = [o for o, s in zip(orders, scores) if s == 0]
        print(f'   {len(orders)} band-respecting orders: best {best} wrong, {len(exact)} exact', flush=True)
        for o in exact[:5]:
            print('      EXACT order', o)
        if exact:
            continue
        others = [n for n in nodes if n not in wrong]
        cands = []
        for k in range(1, min(4, len(others)) + 1):
            for sub in itertools.combinations(others, k):
                cands.append([['link', w, o] for w in wrong for o in sub])
        scores = replay(trace, cls, cands)
        fixes = sorted((len(c), c) for c, s in zip(cands, scores) if s == 0)
        print(f'   no band-respecting order; {len(fixes)} edge sets fix it (each wrong node linked to the same nodes)')
        for _, c in fixes[:4]:
            print('      ' + ', '.join(f'%{x[1]}-%{x[2]}' for x in c))
