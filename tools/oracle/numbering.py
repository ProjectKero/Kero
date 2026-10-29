#!/usr/bin/env python3
"""Print every virtual register of one function in numbering order, with
what it is: a named local, an `@` temporary (and its CSE expression), or a
code generation temporary, where it is defined and how often.

    MWCC_ORACLE_ROOT=... python tools/oracle/numbering.py FUNC [--class GPR|FPR] [--source FILE]

--source compiles FILE's text in place of the unit's source (an experiment:
copy the unit's source, change one thing, compare the two tables).
The `colour` column is the register the allocator chose; a `<- r31`
mark is the target's register where it differs (from trace.target).
"""
import argparse
import json
import os
import re

from _env import Engine, Trace, Unit, unit_source, ROOT

ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument('func')
ap.add_argument('--class', dest='cls', action='append')
ap.add_argument('--source')
ap.add_argument('--unit')
a = ap.parse_args()

if a.unit:
    unit_name = a.unit
else:
    report = json.load(open(os.path.join(ROOT, 'build/GKREB2/report.json'), encoding='utf-8'))
    unit_name = next(u['name'] for u in report['units'] if any(f['name'] == a.func for f in u.get('functions', [])))

REG = re.compile(r'^   %(\d+) +-> ([rf]\d+)(?: \(coalesced into ([^)]+)\))? +(\d+) defs, (\d+) uses, live in (\d+) blocks?(?:; defined in block (\d+)(?: line (\d+))?: (.*))?')

with Engine(project=ROOT) as engine:
    unit = Unit(engine, unit_name)
    src, text = unit_source(unit)
    if a.source:
        text = open(a.source, encoding='utf-8').read()
    def view(v):
        v['text'] = True
        return engine.call_one('oracle.trace', handle=unit.handle, files={src: text}, function=a.func,
                               views=v).get('text', [])
    lines = view({'pcode': True})
    cse = {}
    for l in view({'cse': True}):
        m = re.match(r'\s+(@\d+) = (.*?)  \[', l)
        if m:
            cse[m.group(1)] = m.group(2)
    trace = Trace(engine, unit, files={src: text}, function=a.func)
    cls_of = {'r': 'GPR', 'f': 'FPR'}
    for cls in a.cls or ['GPR', 'FPR']:
        rows, section, mine = {}, None, True
        for l in lines:
            h = re.match(r'^== (\w+) ', l)
            if h:
                # the view can hold other functions of the unit (the one asked for is a prefix of their names)
                mine = h.group(1) == a.func
                section = None
                continue
            if not mine:
                continue
            m = re.match(r'^-- (GPR|FPR):', l)
            if m:
                section = m.group(1)
                continue
            m = REG.match(l)
            if m and section == cls:
                rows[int(m.group(1))] = m.groups()
        if not rows:
            continue
        nodes = sorted(rows)
        names = {}
        try:
            rz = trace.realize(a.func, [['drop', n] for n in nodes], cls, limit=1)
            names = {v['vreg']: v for v in rz.get('vregs', [])}
        except Exception as ex:  # noqa: BLE001
            print('   (realize failed:', ex, ')')
        want = {}
        try:
            tg = trace.target(a.func, cls)
            res = tg.get('result', tg)
            for t in res.get('targets', []) if isinstance(res, dict) else []:
                want[t.get('vreg')] = t.get('target')
        except Exception:  # noqa: BLE001
            pass
        print(f'== {a.func} {cls}: {len(nodes)} virtual registers, lowest number first')
        for n in nodes:
            _, colour, into, defs, uses, blocks, blk, line, ins = rows[n]
            v = names.get(n, {})
            name = v.get('name') or ''
            kind = {'unnamed': 'codegen', 'local': 'inline' if name.startswith('@') else 'local'}.get(v.get('kind'), v.get('kind') or '')
            what = v.get('tree') or cse.get(name, '')
            mark = f' <- {want[n]}' if n in want and want[n] and want[n] != colour else ''
            where = f'line {line}' if line else (f'block {blk}' if blk else '')
            coal = f' (into {into})' if into else ''
            print(f'   %{n:<4} {colour:>4}{mark:9s} {name:12s} {kind:10s} {defs}d/{uses}u {where:10s} {(ins or "")[:40]:40s}{coal} {what}')
