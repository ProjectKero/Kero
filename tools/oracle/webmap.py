#!/usr/bin/env python3
"""Lifetime webs of one function, as IRO_SplitLifetimes finds them.

IRO_SplitLifetimes (IROUseDef.c fn_00459420) gives each local's def-use webs
their own objects: the first web it visits and the one that ends its walk keep
the variable, every web visited between them becomes a new @ temporary
(split_variable_range, fn_0045d500), numbered below the loop and CSE
temporaries and just above the named locals. Webs are visited from the last
definition in code order; every variable also has an entry definition with no
instruction (at=-1), and its web is visited first.

Needs an oracle built with tools/oracle/patches/mwcc-webs.patch (hooks on
visit_connected_defs_and_uses and split_variable_range; the lines ride on the
locals stream):

    MWCC_ORACLE_ROOT=<patched mwcc-tools> python tools/oracle/webmap.py main/game/VsArena DrawVsArenaPlayerRows [SOURCE]

Prints each variable's webs in visit order with their definitions and uses
(source lines) and marks the split ones. With --check it also compiles with
the unpatched oracle (MWCC_ORACLE_PLAIN_ROOT) and checks that the split webs
are the temporaries that oracle reports as made by fn_0045d500, by source line.
"""
import argparse
import os
import re
import subprocess
import sys
from collections import OrderedDict

from _env import Engine, Unit, unit_source, ROOT


def trace_webs(unit_name, function, source):
    with Engine(project=ROOT) as engine:
        unit = Unit(engine, unit_name)
        src, text = unit_source(unit)
        if source:
            text = open(source).read()
        r = engine.call_one('oracle.trace', handle=unit.handle, files={src: text}, function=function,
                            views={'raw': True}, streams={'locals': True})
    webs = OrderedDict()
    for line in r.get('raw', []):
        if not line.startswith('wb.'):
            continue
        kind, rest = line.split(' ', 1)
        f = dict(kv.split('=', 1) for kv in rest.split() if '=' in kv)
        if f.get('link', function) != function:
            continue
        n = int(f['n'])
        if kind == 'wb.web':
            webs[n] = {'var': f['var'], 'index': int(f['index']), 'defs': [], 'uses': [], 'split': False}
        elif kind in ('wb.def', 'wb.use') and n in webs:
            webs[n]['defs' if kind == 'wb.def' else 'uses'].append((int(f['at']), int(f['line'])))
        elif kind == 'wb.split' and n in webs:
            webs[n]['split'] = True
    if not webs:
        sys.exit('no wb. lines: is MWCC_ORACLE_ROOT an oracle built with tools/oracle/patches/mwcc-webs.patch?')
    return webs


PLAIN = r"""
import sys, re
sys.path.insert(0, %r)
from _env import Engine, Unit, unit_source, ROOT
unit_name, function, source = sys.argv[1:4]
with Engine(project=ROOT) as engine:
    unit = Unit(engine, unit_name)
    src, text = unit_source(unit)
    if source:
        text = open(source).read()
    r = engine.call_one('oracle.trace', handle=unit.handle, files={src: text}, function=function,
                        views={'cse': True, 'text': True})
print('\n'.join(r.get('text', [])))
"""


def plain_split_temps(unit_name, function, source):
    """The temporaries the unpatched oracle attributes to split_variable_range, and the lines numbering gives them."""
    plain = os.environ.get('MWCC_ORACLE_PLAIN_ROOT')
    if not plain:
        sys.exit('--check needs MWCC_ORACLE_PLAIN_ROOT (an unpatched oracle)')
    here = os.path.dirname(os.path.abspath(__file__))
    env = dict(os.environ, MWCC_ORACLE_ROOT=plain)
    cse = subprocess.run([sys.executable, '-c', PLAIN % here, unit_name, function, source or ''],
                         env=env, capture_output=True, text=True).stdout
    temps = set(re.findall(r'(@\d+) -> %r\d+\s+made by fn_0045d500', cse))
    args = [sys.executable, os.path.join(here, 'numbering.py'), function, '--class', 'GPR']
    if source:
        args += ['--source', source]
    numbering = subprocess.run(args, env=env, capture_output=True, text=True).stdout
    lines = set()
    for row in numbering.splitlines():
        m = re.match(r'\s+%\d+\s+\S+\s+(@\d+)\s+\S+\s+\S+\s+line (\d+)', row)
        if m and m.group(1) in temps:
            lines.add(int(m.group(2)))
    return temps, lines


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('unit')
    ap.add_argument('function')
    ap.add_argument('source', nargs='?')
    ap.add_argument('--all', action='store_true', help='also list variables with a single real web')
    ap.add_argument('--check', action='store_true')
    a = ap.parse_args()
    webs = trace_webs(a.unit, a.function, a.source)
    by_var = OrderedDict()
    for n, w in webs.items():
        by_var.setdefault((w['index'], w['var']), []).append((n, w))
    for (index, var), ws in by_var.items():
        real = [(n, w) for n, w in ws if any(at >= 0 for at, _ in w['defs'])]
        if len(real) < 2 and not a.all and not any(w['split'] for _, w in ws):
            continue
        print(f'{var} (var {index}): {len(real)} real web(s)')
        for n, w in ws:
            defs = sorted({ln for at, ln in w['defs'] if at >= 0})
            uses = sorted({ln for _, ln in w['uses']})
            if not defs and not uses:
                print(f'   web {n}: entry')
                continue
            tag = 'SPLIT -> new temporary' if w['split'] else 'keeps the variable'
            print(f'   web {n}: defs at lines {defs}, uses at lines {uses}: {tag}')
    if a.check:
        temps, lines = plain_split_temps(a.unit, a.function, a.source)
        split_def_lines = {ln for w in webs.values() if w['split'] for at, ln in w['defs'] if at >= 0}
        print(f'\nunpatched oracle: split temporaries {sorted(temps)} defined at lines {sorted(lines)}')
        print(f'web map: split webs define at lines {sorted(split_def_lines)}')
        ok = lines <= split_def_lines and len(temps) == sum(1 for w in webs.values() if w['split'])
        print('CHECK', 'OK' if ok else 'MISMATCH')
        sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
