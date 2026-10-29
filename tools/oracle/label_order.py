#!/usr/bin/env python3
"""Mine matched functions for how the `@` temporaries are numbered.

    MWCC_ORACLE_ROOT=... python tools/oracle/label_order.py UNIT [UNIT ...] [--all]

For each function of each unit (only 100% ones unless --all), lists its
`@` temporaries in numbering order with their kind (cse / inline local) and
label, and flags the functions where a lower label is numbered before a
higher one ("out of label order"): those are the counterexamples to the
rule that temporaries number in reverse creation order, and show which
source shapes move one.
"""
import argparse
import json
import os
import re

from _env import Engine, Trace, Unit, unit_source, ROOT

ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument('units', nargs='+')
ap.add_argument('--all', action='store_true')
a = ap.parse_args()

report = json.load(open(os.path.join(ROOT, 'build/GKREB2/report.json'), encoding='utf-8'))
by_name = {u['name']: u for u in report['units']}
REG = re.compile(r'^   %(\d+) +-> ([rf]\d+)')

with Engine(project=ROOT) as engine:
    for un in a.units:
        name = un if un.startswith('main/') else 'main/game/' + un
        unit = Unit(engine, name)
        src, text = unit_source(unit)
        funcs = [f['name'] for f in by_name[name].get('functions', [])
                 if a.all or f.get('fuzzy_match_percent', 0) == 100]
        for fn in funcs:
            try:
                lines = engine.call_one('oracle.trace', handle=unit.handle, files={src: text}, function=fn,
                                        views={'pcode': True, 'text': True}).get('text', [])
                trace = Trace(engine, unit, files={src: text}, function=fn)
            except Exception as ex:  # noqa: BLE001
                print(f'{name} {fn}: {ex}')
                continue
            section, nodes = None, {}
            for l in lines:
                m = re.match(r'^-- (GPR|FPR):', l)
                if m:
                    section = m.group(1)
                    continue
                m = REG.match(l)
                if m and section:
                    nodes.setdefault(section, []).append(int(m.group(1)))
            for cls, ns in nodes.items():
                try:
                    rz = trace.realize(fn, [['drop', n] for n in sorted(ns)], cls, limit=1)
                except Exception:  # noqa: BLE001
                    continue
                temps = [(v['vreg'], v['name'], v['kind']) for v in sorted(rz.get('vregs', []), key=lambda v: v['vreg'])
                         if (v.get('name') or '').startswith('@')]
                labels = [int(t[1][1:]) for t in temps]
                bad = [(temps[i], temps[i + 1]) for i in range(len(temps) - 1) if labels[i] < labels[i + 1]]
                seq = ' '.join(f'%{v}({n},{"c" if k == "cse" else "i" if k == "local" else k[0]})' for v, n, k in temps)
                print(f'{"OUT " if bad else "ok  "}{name.split("/")[-1]} {fn} {cls}: {seq}', flush=True)
