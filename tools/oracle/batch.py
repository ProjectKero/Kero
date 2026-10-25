#!/usr/bin/env python3
"""For every function between MIN_PERCENT and 100% in report.json, run
trace.target, trace.force and trace.search for each register class with
wrong registers. Writes build/oracle/batch/<Func>.txt and prints one line
per function: whether reordering alone fixes it (force EXACT), how many
exact renumberings search found, and the first one.

    MWCC_ORACLE_ROOT=... python tools/oracle/batch.py [MIN_PERCENT=98] [ITERATIONS=20000]
"""
import json
import os
import sys
import traceback
from collections import defaultdict

from _env import Engine, Trace, Unit, ROOT

min_pct = float(sys.argv[1]) if len(sys.argv) > 1 else 98.0
iterations = int(sys.argv[2]) if len(sys.argv) > 2 else 20000
out = os.path.join(ROOT, 'build/oracle/batch')
os.makedirs(out, exist_ok=True)

report = json.load(open(os.path.join(ROOT, 'build/GKREB2/report.json'), encoding='utf-8'))
todo = defaultdict(list)
for u in report['units']:
    for f in u.get('functions', []):
        p = f.get('fuzzy_match_percent', 100)
        if min_pct <= p < 100:
            todo[u['name']].append((p, f['name']))

with Engine(project=ROOT) as engine:
    for unit_name, funcs in sorted(todo.items(), key=lambda kv: -max(p for p, _ in kv[1])):
        try:
            unit = Unit(engine, unit_name)
            trace = Trace(engine, unit)
        except Exception as e:  # noqa: BLE001
            print(f'UNIT {unit_name}: load failed: {str(e)[:200]}', flush=True)
            continue
        for pct, fn in funcs:
            lines = []
            summary = []
            try:
                for cls in ('GPR', 'FPR'):
                    t = trace.target(fn, cls, text=True)
                    lines += t.get('text', [])
                    tt = '\n'.join(t.get('text', []))
                    if ' 0 wrong' in tt or '0 registers wrong' in tt or 'wrong' not in tt:
                        continue
                    f = trace.force(fn, cls, text=True)
                    lines += f.get('text', [])
                    exact_order = any('EXACT' in l for l in f.get('text', []))
                    s = trace.search(fn, cls, text=True, iterations=iterations)
                    lines += s.get('text', [])
                    res = s['result']
                    ex = res.get('exact') or []
                    summary.append(f'{cls}: force={"EXACT" if exact_order else "no"} '
                                   f'exact={len(ex)} edits={ex[0].get("edits") if ex else str(res.get("best"))[:120]}')
            except Exception as e:  # noqa: BLE001
                lines.append(traceback.format_exc())
                summary.append(f'error {str(e)[:150]}')
            open(os.path.join(out, f'{fn}.txt'), 'w', encoding='utf-8').write('\n'.join(lines))
            print(f'{pct:.2f} {unit_name} {fn}: {"; ".join(summary) or "no register difference"}', flush=True)
