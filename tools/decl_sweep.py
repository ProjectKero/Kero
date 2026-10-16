#!/usr/bin/env python3
"""Try reordered declarations in NonMatching functions.

MWCC numbers registers partly by declaration order. For every function
below 100% in report.json, each run of two or more uninitialized local
declarations (`f32 a;` lines, or one `s32 a, b, c;` list) is tried in
every order when it has at most four entries, and otherwise reversed and
with each adjacent pair swapped; in runs of up to twelve lines each line
is also moved to every other position. A change is kept when that
function's raw diff against retail improves and no other function in the
unit gets worse. Kept changes build on each other.

    python tools/decl_sweep.py [unit ...] [--dry-run]

Units are like `game/SweepCollision`; default is every unit with a
NonMatching function. Run `ninja` and the usual checks afterwards.
"""
import argparse
import json
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import elfutil  # noqa: E402

DECL = re.compile(r'^(\s+)((?:const |unsigned |signed |struct )*[A-Za-z_][A-Za-z0-9_]*(?: ?\*+ ?| ))([A-Za-z_][A-Za-z0-9_]*(?:\[[^\]]*\])?(?:, ?\**[A-Za-z_][A-Za-z0-9_]*(?:\[[^\]]*\])?)*);$')
KEYWORDS = {'return', 'goto', 'break', 'continue', 'else', 'case', 'default'}


def scores(unit):
    obj = f'build/GKREB2/src/{unit}.o'
    r = subprocess.run(['ninja', obj], cwd=ROOT, capture_output=True, text=True)
    if r.returncode:
        return None
    target = os.path.join(ROOT, f'build/GKREB2/obj/{unit}.o')
    out = {}
    for s in elfutil.list_symbols(os.path.join(ROOT, obj)):
        name = s[0]
        if not name or name.startswith('@'):
            continue
        try:
            ok, diffs = elfutil.raw_bytes_match(target, os.path.join(ROOT, obj), name)
        except Exception:
            continue
        out[name] = 0 if ok else len(diffs)
    return out


def body_range(text, func):
    m = re.search(r'^[A-Za-z_][^\n;]*\b' + re.escape(func) + r'\([^;{]*\)\s*\{', text, re.M)
    if not m:
        return None
    depth = 0
    for i in range(m.end() - 1, len(text)):
        if text[i] == '{':
            depth += 1
        elif text[i] == '}':
            depth -= 1
            if depth == 0:
                return m.end(), i
    return None


def candidates(text, lo, hi):
    """(start, end, replacement) for each reversible declaration run in text[lo:hi]."""
    lines = text[lo:hi].split('\n')
    offs = []
    pos = lo
    for l in lines:
        offs.append(pos)
        pos += len(l) + 1
    out = []
    i = 0
    while i < len(lines):
        m = DECL.match(lines[i])
        if m and m.group(2).strip() not in KEYWORDS:
            j = i
            group = []
            while j < len(lines):
                mj = DECL.match(lines[j])
                if not mj or mj.group(1) != m.group(1) or mj.group(2).strip() in KEYWORDS:
                    break
                group.append(lines[j])
                j += 1
            if len(group) >= 2:
                start = offs[i]
                end = offs[j - 1] + len(lines[j - 1])
                out.append((start, end, '\n'.join(reversed(group))))
                # each adjacent pair swapped
                for k in range(len(group) - 1):
                    start = offs[i + k]
                    end = offs[i + k + 1] + len(group[k + 1])
                    out.append((start, end, group[k + 1] + '\n' + group[k]))
                # every order of a short run
                if len(group) <= 4:
                    import itertools
                    for perm in itertools.permutations(group):
                        if list(perm) != group:
                            out.append((offs[i], offs[j - 1] + len(lines[j - 1]), '\n'.join(perm)))
                # each line moved to every other position in the run
                if len(group) <= 12:
                    for k in range(len(group)):
                        for t in range(len(group)):
                            if t == k or t == k + 1:
                                continue
                            moved = group[:k] + group[k + 1:]
                            moved.insert(t if t < k else t - 1, group[k])
                            out.append((offs[i], offs[j - 1] + len(lines[j - 1]), '\n'.join(moved)))
                # each run of same-type lines reversed
                k = 0
                while k < len(group):
                    t = DECL.match(group[k]).group(2)
                    e = k
                    while e < len(group) and DECL.match(group[e]).group(2) == t:
                        e += 1
                    if e - k >= 3:
                        start = offs[i + k]
                        end = offs[i + e - 1] + len(group[e - 1])
                        out.append((start, end, '\n'.join(reversed(group[k:e]))))
                    k = e
            for k, l in enumerate(group):
                mk = DECL.match(l)
                names = [n.strip() for n in mk.group(3).split(',')]
                if 2 <= len(names) <= 4 and not any('*' in n for n in names[1:]):
                    import itertools
                    start = offs[i + k]
                    for perm in itertools.permutations(names):
                        if list(perm) != names:
                            out.append((start, start + len(l), mk.group(1) + mk.group(2) + ', '.join(perm) + ';'))
            i = j
        else:
            i += 1
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('units', nargs='*')
    ap.add_argument('--dry-run', action='store_true')
    a = ap.parse_args()
    report = json.load(open(os.path.join(ROOT, 'build/GKREB2/report.json')))
    todo = {}
    for u in report['units']:
        unit = u['name'][len('main/'):]
        for f in u.get('functions', []):
            if f.get('fuzzy_match_percent', 0) < 100:
                todo.setdefault(unit, []).append(f['name'])
    units = a.units or sorted(todo)
    for unit in units:
        src = os.path.join(ROOT, 'src', unit + '.c')
        if not os.path.exists(src) or unit not in todo:
            continue
        orig = text = open(src).read()
        base = scores(unit)
        if base is None:
            continue
        try:
            for func in todo[unit]:
                if base.get(func, 0) == 0:
                    continue
                tried = set()
                while True:
                    br = body_range(text, func)
                    if not br:
                        break
                    improved = False
                    for start, end, rep in candidates(text, *br):
                        key = (func, text[start:end], rep)
                        if key in tried:
                            continue
                        tried.add(key)
                        cand = text[:start] + rep + text[end:]
                        open(src, 'w').write(cand)
                        sc = scores(unit)
                        if sc and sc.get(func, 1 << 30) < base[func] and all(sc.get(k, 1 << 30) <= v for k, v in base.items()):
                            print(f'{unit} {func}: {base[func]} -> {sc[func]}  [{text[start:end].strip()} => {rep.strip()}]', flush=True)
                            text, base = cand, sc
                            tried.add((func, rep, text[start:end]))
                            improved = True
                            break
                    if not improved:
                        break
        finally:
            open(src, 'w').write(orig if a.dry_run else text)
            scores(unit)


if __name__ == '__main__':
    main()
