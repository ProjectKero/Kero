#!/usr/bin/env python3
"""Search the colouring for exact edits, realize them as source variants and
score every variant: the oracle's trace.search -> trace.realize -> score loop
in one command.

    MWCC_ORACLE_ROOT=... python tools/oracle/realize.py FUNC [--class GPR|FPR] [--solutions 6] [--kinds drop,degree,unlink,link]

The unit comes from build/GKREB2/report.json. Prints each candidate's
differing count (lower is better, 0 is byte-identical) and its name; the
best variants are written to build/oracle/realize/FUNC/. Review every
candidate's semantics before landing it.
"""
import argparse
import json
import os
import sys

from _env import Engine, Trace, Unit, unit_source, differing, ROOT

ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument('func')
ap.add_argument('--class', dest='cls', action='append')
ap.add_argument('--solutions', type=int, default=6)
ap.add_argument('--kinds', default='drop,degree,unlink,link')
ap.add_argument('--iterations', type=int, default=20000)
ap.add_argument('--limit', type=int, default=48)
a = ap.parse_args()

report = json.load(open(os.path.join(ROOT, 'build/GKREB2/report.json'), encoding='utf-8'))
unit_name = next(u['name'] for u in report['units'] if any(f['name'] == a.func for f in u.get('functions', [])))
out = os.path.join(ROOT, 'build/oracle/realize', a.func)
os.makedirs(out, exist_ok=True)

with Engine(project=ROOT) as engine:
    unit = Unit(engine, unit_name)
    src, text = unit_source(unit)
    base = unit.score({src: text}, symbols=[a.func], rows=True)
    print(f'{unit_name} {a.func}: base differing {differing(base["score"]["functions"][0])}', flush=True)
    trace = Trace(engine, unit, files={src: text}, function=a.func)
    seen, results = set(), []
    for cls in a.cls or ['GPR', 'FPR']:
        found = trace.search(a.func, cls, iterations=a.iterations, kinds=[k for k in a.kinds.split(',') if k])['result']
        if not found or not found.get('wrong'):
            continue
        sols = (found.get('exact') or [])[:a.solutions]
        if not sols:
            sols = [{'edits': [e]} for _, e in (found.get('singles') or [])[:a.solutions]]
        print(f'{cls}: wrong {found["wrong"]}, {len(sols)} solutions', flush=True)
        for sol in sols:
            rz = trace.realize(a.func, sol['edits'], cls, limit=a.limit)
            for c in rz.get('candidates', []):
                body = c['files'].get(src)
                if body is None or body in seen:
                    continue
                seen.add(body)
                sc = unit.score({src: body}, symbols=[a.func], rows=True)
                d = differing(sc['score']['functions'][0]) if sc.get('score') else None
                results.append((d if d is not None else 10**6, c['name'], body))
                print(f'   {d if d is not None else "compile error"}  {c["name"]}', flush=True)
    results.sort(key=lambda r: r[0])
    for i, (d, name, body) in enumerate(results[:5]):
        open(os.path.join(out, f'{i}_{d}.c'), 'w', encoding='utf-8', errors='replace').write(f'/* {name} */\n' + body)
    if results:
        print(f'best {results[0][0]}: {results[0][1]} (variants in {out})')
