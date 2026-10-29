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
non-identity declaration order and each set of its call sites (one at a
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
a = ap.parse_args()

report = json.load(open(os.path.join(ROOT, 'build/GKREB2/report.json'), encoding='utf-8'))
unit_name = next(u['name'] for u in report['units'] if any(f['name'] == a.func for f in u.get('functions', [])))
def DEF(name):
    return r'^(?:static\s+)?(?:inline|PSVEC_INLINE)\b[^;{]*?\b' + re.escape(name) + r'\s*\([^;{]*\)\s*\{'
DECL = re.compile(r'^\s+(?:register\s+)?(?:const\s+)?(?:unsigned\s+|signed\s+|struct\s+)?[A-Za-z_]\w*[\s*]+[A-Za-z_]\w*(\s*\[[^\]]*\])?(\s*=[^;]*)?;\s*$')


def body_span(text, start):
    i = text.index('{', start)
    depth = 0
    for j in range(i, len(text)):
        depth += {'{': 1, '}': -1}.get(text[j], 0)
        if depth == 0:
            return start, j + 1
    sys.exit('unbalanced')


def find_def(name, texts):
    for path, text in texts:
        m = re.search(DEF(name), text, re.M)
        if m:
            s, e = body_span(text, m.start())
            return text[s:e]
    return None


def calls_in(code):
    return set(re.findall(r'\b([A-Z][A-Za-z0-9_]*)\s*\(', code))


def split_decls(defn):
    """`register f32 a, b, c;` as one declaration per line (the same order)."""
    def one(m):
        ind, ty, names = m.group(1), m.group(2), [n.strip() for n in m.group(3).split(',')]
        return ''.join(f'{ind}{ty} {n};\n' for n in names)
    return re.sub(r'^(\s+)((?:register\s+)?(?:const\s+)?[A-Za-z_]\w*)\s+([A-Za-z_]\w*(?:\s*,\s*[A-Za-z_]\w*)+);\n', one, defn, flags=re.M)


def decl_lines(defn):
    """The helper's top-level declarations (inside an `#ifdef __MWERKS__` too), as line indexes."""
    lines = defn.splitlines(True)
    out, depth = [], 0
    for i, l in enumerate(lines):
        if depth == 1 and DECL.match(l) and not l.strip().startswith('return'):
            out.append(i)
        depth += l.count('{') - l.count('}')
    # one contiguous run
    runs, cur = [], []
    for i in out:
        if cur and i != cur[-1] + 1:
            runs.append(cur)
            cur = []
        cur.append(i)
    if cur:
        runs.append(cur)
    return lines, max(runs, key=len) if runs else []


with Engine(project=ROOT) as engine:
    unit = Unit(engine, unit_name)
    src, text = unit_source(unit)
    headers = [(p, open(p, encoding='utf-8', errors='replace').read()) for p in glob.glob(os.path.join(ROOT, 'include/**/*.h'), recursive=True)]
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
        for perm in itertools.permutations(range(len(run))):
            if perm == tuple(range(len(run))):
                continue
            new_lines = lines[:]
            for slot, j in zip(run, perm):
                new_lines[slot] = lines[run[j]]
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
                key = f'{helper}{"<" + "<".join(o[0] for o in reversed(outer)) if outer else ""}:{"".join(map(str, perm))}@{",".join(str(sites.index(s)) for s in ss)}'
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
