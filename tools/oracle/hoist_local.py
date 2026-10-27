#!/usr/bin/env python3
"""Score hoisting a repeated expression into one reused local.

    MWCC_ORACLE_ROOT=... python tools/oracle/hoist_local.py FUNC [--expr REGEX] [--type 'Actor *'] [--max 4000]

A local that several statements assign (`slot = g_actorTable[5];
BindRenderSlotIcon(slot);`) is one named node with a long, stitched live
range: it moves the loads it carries out of the code generation band and
into the locals band, and changes what they interfere with. That is the
lever behind DrawVsArenaItemShop, DrawScorecardHeadToHead and
DrawGashaponPrizePopup, where only the order of the g_actorTable and
g_scene loads was wrong.

This finds every occurrence of EXPR (default `g_actorTable[...]`) on a
statement line of FUNC, and for each subset of occurrences (all of them
when there are few, else samples) hoists them into `NAME = EXPR;` lines
just before their statements, with NAME either a new local (declared
first or last in the top block) or an existing local of TYPE. The best
variants are written to build/oracle/hoist_local/FUNC/.
"""
import argparse
import itertools
import json
import os
import random
import re
import sys

from _env import Engine, Unit, unit_source, differing, ROOT

ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument('func')
ap.add_argument('--expr', default=r'g_actorTable\[[^\]]+\]')
ap.add_argument('--type', default='Actor *')
ap.add_argument('--max', type=int, default=4000)
ap.add_argument('--seed', type=int, default=1)
a = ap.parse_args()

report = json.load(open(os.path.join(ROOT, 'build/GKREB2/report.json'), encoding='utf-8'))
unit_name = next(u['name'] for u in report['units'] if any(f['name'] == a.func for f in u.get('functions', [])))


def function_span(lines):
    start = next(i for i, l in enumerate(lines)
                 if re.match(r'^[A-Za-z].*\b' + a.func + r'\(', l) and not l.rstrip().endswith(';'))
    depth, opened = 0, False
    for i in range(start, len(lines)):
        depth += lines[i].count('{') - lines[i].count('}')
        opened = opened or '{' in lines[i]
        if opened and depth == 0:
            return start, i
    sys.exit('no closing brace')


def top_decls(lines, start):
    """Line indexes of the top block's declarations."""
    i = next(j for j in range(start, len(lines)) if '{' in lines[j]) + 1
    out = []
    decl = re.compile(r'^\s+(?:(?:const|volatile|register|unsigned|signed|struct)\s+)*[A-Za-z_]\w*[\s*]+[A-Za-z_]\w*(\s*\[[^\]]*\])*(\s*=.*)?;\s*$')
    while i < len(lines) and (decl.match(lines[i]) or not lines[i].strip()):
        if lines[i].strip():
            out.append(i)
        i += 1
    return out


with Engine(project=ROOT) as engine:
    unit = Unit(engine, unit_name)
    src, text = unit_source(unit)
    lines = text.splitlines(True)
    start, end = function_span(lines)
    expr = re.compile(a.expr)
    sites = []
    for i in range(start + 1, end):
        s = lines[i].strip()
        if s.endswith(';') and not s.startswith(('for', 'if', 'while', 'return', '//', '/*')) and '{' not in s:
            for m in expr.finditer(lines[i]):
                if not re.match(r'\s*(=[^=]|\+\+|--|[-+*/|&^]=)', lines[i][m.end():]):
                    sites.append((i, m.start(), m.group(0)))
    decls = top_decls(lines, start)
    tname = a.type.replace(' ', '').replace('*', r'\s*\*\s*')
    existing = [m.group(1) for d in decls for m in [re.match(r'^\s+' + tname + r'([A-Za-z_]\w*);', lines[d])] if m]
    print(f'{a.func}: {len(sites)} sites, existing {a.type.strip()} locals {existing}', flush=True)
    if len(sites) < 2:
        sys.exit(0)

    def variant(subset, name, where):
        L = lines[:]
        for i, col, e in sorted(subset, key=lambda s: (s[0], -s[1])):
            line = L[i]
            ind = line[:len(line) - len(line.lstrip())]
            L[i] = line[:col] + name + line[col + len(e):]
            L[i] = f'{ind}{name} = {e};\n' + L[i]
        if where is not None:
            d = decls[0] if where == 'first' else decls[-1]
            ind = lines[d][:len(lines[d]) - len(lines[d].lstrip())]
            new = f'{ind}{a.type.strip()}{"" if a.type.endswith("*") else " "}{name};\n'
            L[d] = new + L[d] if where == 'first' else L[d] + new
        return ''.join(L)

    subsets = []
    if 2 ** len(sites) <= a.max // 4:
        for k in range(1, len(sites) + 1):
            subsets += list(itertools.combinations(sites, k))
    else:
        rnd, seen = random.Random(a.seed), set()
        while len(seen) < a.max // 4:
            seen.add(tuple(s for s in sites if rnd.random() < 0.5) or (rnd.choice(sites),))
        subsets = sorted(seen)
    plans = [(sub, 'hoisted', w) for sub in subsets for w in ('first', 'last')]
    plans += [(sub, n, None) for sub in subsets for n in existing]
    base = differing(unit.score({src: text}, symbols=[a.func], rows=True)['score']['functions'][0])
    print(f'base {base} differing; {len(plans)} variants', flush=True)
    results = []
    for n, (sub, name, where) in enumerate(plans):
        sc = unit.score({src: variant(sub, name, where)}, symbols=[a.func], rows=True)
        if not sc.get('score'):
            continue
        d = differing(sc['score']['functions'][0])
        results.append((d, sub, name, where))
        if d == 0:
            print('EXACT', name, where, [lines[s[0]].strip() for s in sub], flush=True)
            break
    results.sort(key=lambda r: r[0])
    out = os.path.join(ROOT, 'build/oracle/hoist_local', a.func)
    os.makedirs(out, exist_ok=True)
    for k, (d, sub, name, where) in enumerate(results[:5]):
        open(os.path.join(out, f'{k}_{d}.c'), 'w').write(variant(sub, name, where))
        print(f'{d:4d} {name} {where or "existing"} sites {[s[0] + 1 for s in sub]}')
