#!/usr/bin/env python3
"""Score random reorders of one function's straight-line statements.

    MWCC_ORACLE_ROOT=... python tools/oracle/stmt_perm.py FUNC [N=1500] [--seed S] [--workers 3]

lever_sweep's `swap` lever only moves two adjacent statements. When the
residue is the order of CSE temporaries (their labels follow the order of
each expression's first repeat, and a lower label is numbered higher), the
fix can be several moves away. This finds every run of consecutive simple
statements at one indent (single-line, ending in `;`, no braces, no
control keyword), keeps any two that share a written identifier or both
call something in their order, and scores N random topological orders of
one or more runs at a time (a long run often only inside a random window
of 3-12 statements). A call never moves past another call, a
statement sharing an identifier with it, or one using `->` or a `g_`
global; check every winner's semantics (aliasing stores in particular)
before landing it. Found AxisAngleToMtx44 8 -> 0 (1500 orders, 27 exact)
and DrawNumberPopup 27 -> 0.
"""
import argparse
import json
import os
import random
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
IDENT = re.compile(r'[A-Za-z_]\w*')
KEYWORDS = {'return', 'break', 'continue', 'goto', 'case', 'default', 'if', 'else', 'for', 'while', 'do', 'switch'}
ASSIGN = re.compile(r'(?<![=!<>])(=|\+=|-=|\*=|/=|%=|\|=|&=|\^=|<<=|>>=)(?!=)|\+\+|--')


def function_lines(lines, func):
    start = next(i for i, l in enumerate(lines)
                 if re.match(r'^[A-Za-z].*\b' + func + r'\(', l) and not l.rstrip().endswith(';'))
    depth, opened = 0, False
    for i in range(start, len(lines)):
        depth += lines[i].count('{') - lines[i].count('}')
        opened = opened or '{' in lines[i]
        if opened and depth == 0:
            return start, i
    sys.exit(f'{func}: no closing brace')


def simple(line):
    s = line.strip()
    if not s.endswith(';') or '{' in s or '}' in s or s.startswith(('//', '/*')):
        return False
    words = IDENT.findall(s)
    return bool(words) and words[0] not in KEYWORDS


def has_call(line):
    return bool(re.search(r'[A-Za-z_]\w*\s*\(', line.replace('sizeof(', '')))


def touches_call(call, other):
    """A call keeps its place against another call, a statement sharing an
    identifier with it, and one that reads or writes through `->` or a global
    (the call may change that memory)."""
    if not has_call(call):
        return False
    return (has_call(other) or bool(set(IDENT.findall(call)) & set(IDENT.findall(other)) - KEYWORDS)
            or '->' in other or bool(re.search(r'\bg_', other)))


def written(line):
    s = line.strip()
    decl = re.match(r'(?:(?:const|volatile|register|unsigned|signed|struct)\s+)*[A-Za-z_]\w*\s+\**\s*([A-Za-z_]\w*)\s*[=;\[]', s)
    if decl:
        return {decl.group(1)}
    target = re.match(r'\**\(?\s*([A-Za-z_]\w*)', s)
    if target and ASSIGN.search(s):
        return {target.group(1)}
    return set()


def runs_of(lines, start, end):
    runs, cur = [], []
    for i in range(start + 1, end):
        line = lines[i]
        indent = len(line) - len(line.lstrip())
        if simple(line) and (not cur or indent == cur[-1][1]):
            cur.append((i, indent))
            continue
        if len(cur) >= 2:
            runs.append([c[0] for c in cur])
        cur = [(i, indent)] if simple(line) else []
    if len(cur) >= 2:
        runs.append([c[0] for c in cur])
    out = []
    for run in runs:
        deps = []
        for a in range(len(run)):
            for b in range(a + 1, len(run)):
                la, lb = lines[run[a]], lines[run[b]]
                ua, ub = set(IDENT.findall(la)), set(IDENT.findall(lb))
                if (written(la) & ub) or (written(lb) & ua) or touches_call(la, lb) or touches_call(lb, la):
                    deps.append((a, b))
        if len(deps) < len(run) * (len(run) - 1) // 2:
            out.append((run, deps))
    return out


def random_order(rnd, n, deps):
    preds = {i: set() for i in range(n)}
    for a, b in deps:
        preds[b].add(a)
    done, left = [], set(range(n))
    while left:
        x = rnd.choice(sorted(i for i in left if preds[i] <= set(done)))
        done.append(x)
        left.remove(x)
    return tuple(done)


def shuffle_run(rnd, n, deps):
    """The whole run, or (more often, for long runs) one window of it."""
    if n <= 4 or rnd.random() < 0.3:
        return random_order(rnd, n, deps)
    size = rnd.randint(3, min(12, n))
    lo = rnd.randint(0, n - size)
    inner = [(a - lo, b - lo) for a, b in deps if lo <= a < lo + size and lo <= b < lo + size]
    return tuple(range(lo)) + tuple(lo + i for i in random_order(rnd, size, inner)) + tuple(range(lo + size, n))


def generate(func, n, seed, out_dir):
    report = json.load(open(os.path.join(ROOT, 'build/GKREB2/report.json'), encoding='utf-8'))
    unit = next(u['name'] for u in report['units'] if any(f['name'] == func for f in u.get('functions', [])))
    src = os.path.join(ROOT, 'src', unit.replace('main/', '', 1) + '.c')
    lines = open(src, encoding='utf-8').read().splitlines(True)
    runs = runs_of(lines, *function_lines(lines, func))
    print(f'{unit} {func}: {len(runs)} runs, sizes {[len(r) for r, _ in runs]}', flush=True)
    rnd = random.Random(seed)
    variants, seen, tries = {}, set(), 0
    while runs and len(variants) < n and tries < n * 20:
        tries += 1
        chosen = set(rnd.sample(range(len(runs)), min(rnd.choice([1, 1, 2, 3, len(runs)]), len(runs))))
        key = tuple(shuffle_run(rnd, len(r), d) if k in chosen else tuple(range(len(r)))
                    for k, (r, d) in enumerate(runs))
        if key in seen or all(p == tuple(range(len(p))) for p in key):
            continue
        seen.add(key)
        new = lines[:]
        for (run, _), perm in zip(runs, key):
            for slot, j in zip(run, perm):
                new[slot] = lines[run[j]]
        variants['v' + '_'.join('.'.join(map(str, p)) for p in key)] = ''.join(new)
    path = os.path.join(out_dir, f'{func}.json')
    json.dump({'unit': unit, 'func': func, 'variants': variants}, open(path, 'w'))
    return path, len(variants)


def score(path, part, parts):
    sys.path.insert(0, HERE)
    from _env import Engine, Unit, unit_source, differing
    data = json.load(open(path))
    names = sorted(data['variants'])[part::parts]
    with Engine(project=ROOT) as engine:
        unit = Unit(engine, data['unit'])
        src, _ = unit_source(unit)
        for name in names:
            sc = unit.score({src: data['variants'][name]}, symbols=[data['func']], rows=True)
            if sc.get('score'):
                print(differing(sc['score']['functions'][0]), name, flush=True)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('func')
    ap.add_argument('n', nargs='?', type=int, default=1500)
    ap.add_argument('--seed', type=int, default=1)
    ap.add_argument('--workers', type=int, default=3)
    ap.add_argument('--score', nargs=3, help=argparse.SUPPRESS)
    a = ap.parse_args()
    if a.score:
        return score(a.score[0], int(a.score[1]), int(a.score[2]))
    out_dir = os.path.join(ROOT, 'build/oracle/stmt_perm')
    os.makedirs(out_dir, exist_ok=True)
    path, count = generate(a.func, a.n, a.seed, out_dir)
    print(f'{count} orders', flush=True)
    procs = [subprocess.Popen([sys.executable, __file__, a.func, '--score', path, str(p), str(a.workers)],
                              stdout=subprocess.PIPE, text=True) for p in range(a.workers)]
    results = []
    for p in procs:
        out, _ = p.communicate()
        results += [(int(l.split()[0]), l.split()[1]) for l in out.splitlines() if l.split()[0].isdigit()]
    results.sort()
    best = [name for d, name in results if d == results[0][0]] if results else []
    print(f'best differing {results[0][0] if results else None} ({len(best)} orders), e.g. {best[:3]}')
    if results and results[0][0] == 0:
        print(f'exact orders are in {path} (variants by name)')


if __name__ == '__main__':
    main()
