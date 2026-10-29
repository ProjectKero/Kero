#!/usr/bin/env python3
"""Try other declaration orders of an inline helper's locals at one call site.

    MWCC_ORACLE_ROOT=... python tools/oracle/inline_decls.py FUNC [--helper NAME ...] [--max 3000]

Every `@` temporary is numbered in reverse label order (label_order.py
finds no exception in matched code), and an inline expansion labels the
helper's locals in reverse declaration order. So when only an inline's
locals are numbered out of order (band_search.py --strict: no
rule-respecting order is exact), retail used a helper whose locals were
declared in another order: often a second copy of a header helper.

This finds the inline helpers FUNC calls, directly or through one other
inline (`static inline` / `PSVEC_INLINE` definitions in the unit's source
or the headers under include/), and for each helper with 2-6 locals, each
non-identity declaration order (and with initializers turned into
assignments after the declarations: see hold_init_variants) and each set of its call sites (one at a
time, then all), adds a renamed copy before FUNC and calls it there. When a
call is inside another inline, that one is copied too. Reports the best
variants and writes them to build/oracle/inline_decls/FUNC/. A variant
that wins on one call site of a shared helper may be the helper's real
order everywhere: try it on the helper itself and rebuild every caller
(CrossVec's az/bxy swap matched four functions at once).
"""
import argparse
import glob
import itertools
import json
import os
import re
import sys

from _env import Engine, Unit, unit_source, differing, ROOT

ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument('func')
ap.add_argument('--helper', action='append')
ap.add_argument('--max', type=int, default=3000)
ap.add_argument('--hold-only', action='store_true', help='only the held-initializer variants (hold_init_variants)')
a = ap.parse_args()

report = json.load(open(os.path.join(ROOT, 'build/GKREB2/report.json'), encoding='utf-8'))
unit_name = next(u['name'] for u in report['units'] if any(f['name'] == a.func for f in u.get('functions', [])))
from inline_decls_lib import DEF, DECL, body_span, find_def, calls_in, split_decls, decl_lines  # noqa: E402,F401


INIT = re.compile(r'^(\s+)([^=;]*?)([A-Za-z_]\w*)\s*=\s*([^;]*);\n$')


def hold_init_variants(lines, run):
    """Declaration orders of the initialized locals (each other local keeps its
    slot) with some of them turned into assignments after the declarations, in
    their original order: the `@` labels follow declaration order, while a
    moved initializer runs later (PointInsideFace: `f32 pointA; f32 pointB =
    ...;` then `pointA = ...;` matched four functions, dbf5b38). Yields
    (tag, lines)."""
    inits = [i for i in run if INIT.match(lines[i])]
    if not 2 <= len(inits) <= 4:
        return
    for perm in itertools.permutations(inits):
        for k in range(1, len(inits) + 1):
            for moved in itertools.combinations(inits, k):
                out = lines[:]
                for slot, i in zip(inits, perm):
                    m = INIT.match(lines[i])
                    out[slot] = f'{m.group(1)}{m.group(2)}{m.group(3)};\n' if i in moved else lines[i]
                assigns = []
                for i in moved:
                    m = INIT.match(lines[i])
                    assigns.append(f'{m.group(1)}{m.group(3)} = {m.group(4)};\n')
                at = run[-1] + 1
                if at < len(out) and not out[at].strip():
                    at += 1
                tag = ''.join(str(run.index(i)) for i in perm) + 'h' + ''.join(str(run.index(i)) for i in moved)
                yield tag, out[:at] + assigns + out[at:]


with Engine(project=ROOT) as engine:
    unit = Unit(engine, unit_name)
    src, text = unit_source(unit)
    headers = [(p, open(p, encoding='utf-8', errors='replace').read()) for p in glob.glob(os.path.join(ROOT, 'include/**/*.h'), recursive=True) if os.path.isfile(p)]
    texts = [(src, text)] + headers
    fm = re.search(r'^[A-Za-z].*\b' + a.func + r'\s*\([^;]*\)\s*\{', text, re.M)
    fstart, fend = body_span(text, fm.start())
    fbody = text[fstart:fend]
    # (helper, path of inlines to it): direct calls, and calls one inline deep.
    chains = []

    def walk(name, defn, path, depth):
        chains.append((name, path, defn))
        if depth < 3:
            for c2 in sorted(calls_in(defn.split('{', 1)[1])):
                d2 = find_def(c2, texts)
                if d2 is not None and c2 != name and c2 not in [p[0] for p in path]:
                    walk(c2, d2, path + [(name, defn)], depth + 1)

    for c in sorted(calls_in(fbody)):
        d = find_def(c, texts)
        if d is not None:
            walk(c, d, [], 1)
    if a.helper:
        chains = [ch for ch in chains if ch[0] in a.helper]
    variants = {}
    for helper, outer, defn in chains:
        defn = split_decls(defn)
        lines, run = decl_lines(defn)
        if not 2 <= len(run) <= 6:
            continue
        site_name = outer[0][0] if outer else helper
        sites = [m.start() for m in re.finditer(r'\b' + site_name + r'\s*\(', fbody)]
        site_sets = [[s] for s in sites] + ([sites] if len(sites) > 1 else [])
        orders = []
        for perm in itertools.permutations(range(len(run))):
            if perm != tuple(range(len(run))) and not a.hold_only:
                new_lines = lines[:]
                for slot, j in zip(run, perm):
                    new_lines[slot] = lines[run[j]]
                orders.append((''.join(map(str, perm)), new_lines))
        orders += list(hold_init_variants(lines, run))
        for tag, new_lines in orders:
            copy = ''.join(new_lines)
            copy = re.sub(r'\b' + helper + r'(\s*\()', helper + r'Alt\1', copy, count=1)
            copy = re.sub(r'^(?:PSVEC_INLINE|inline)\b', 'static inline', copy)
            add, call = copy, helper + 'Alt'
            if outer:
                # copy each enclosing inline, each calling the next one's copy
                inner = helper
                for oname, odef in reversed(outer):
                    o = re.sub(r'\b' + inner + r'(\s*\()', inner + r'Alt\1', odef)
                    o = re.sub(r'\b' + oname + r'(\s*\()', oname + r'Alt\1', o, count=1)
                    o = re.sub(r'^(?:PSVEC_INLINE|inline)\b', 'static inline', o)
                    add += '\n' + o
                    inner = oname
                call = outer[0][0] + 'Alt'
            for ss in site_sets:
                nb = fbody
                for s in sorted(ss, reverse=True):
                    nb = nb[:s] + call + nb[s + len(site_name):]
                key = f'{helper}{"<" + "<".join(o[0] for o in reversed(outer)) if outer else ""}:{tag}@{",".join(str(sites.index(s)) for s in ss)}'
                variants[key] = text[:fstart] + add + '\n\n' + nb + text[fend:]
    print(f'{a.func}: {len(variants)} variants over {sorted(set(k.split(":")[0] for k in variants))}', flush=True)
    names = sorted(variants)[:a.max]
    base = differing(unit.score({src: text}, symbols=[a.func], rows=True)['score']['functions'][0])
    results = []
    for k in names:
        sc = unit.score({src: variants[k]}, symbols=[a.func], rows=True)
        if not sc.get('score'):
            continue
        d = differing(sc['score']['functions'][0])
        results.append((d, k))
        if d == 0:
            print('EXACT', k, flush=True)
    results.sort()
    out = os.path.join(ROOT, 'build/oracle/inline_decls', a.func)
    os.makedirs(out, exist_ok=True)
    print(f'base {base}; best:')
    for d, k in results[:8]:
        open(os.path.join(out, re.sub(r'[^\w.@,<-]', '_', k) + '.c'), 'w').write(variants[k])
        print(f'   {d:4d} {k}')
