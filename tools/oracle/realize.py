#!/usr/bin/env python3
"""Turn a construct_search result into compiled source variants.

    MWCC_ORACLE_ROOT=... python tools/oracle/realize.py FUNC RESULT.txt [--sets 4] [--workers N] [--out FILE]

construct_search scores numberings in a model of the register allocator; this
tries its best edit sets on the real source. The edits that are a declaration
move (`order`, `iorder`, `reuse`) are mechanical: the variables they name go to
lever_sweep, restricted to those variables (--vars) and to the declaration
levers (declorder, commaorder, declsplit, reuse, and the same inside the
helpers the function calls), and every variant is compiled and rawdiffed. The
report (handoffs/realize/FUNC.md by default) ranks the variants below the base
word count with their diffs. The other edits (`name`, `merge`, `param`) are
listed for a person: they need a new variable, a reused one or a helper
parameter, which no mechanical lever writes.

Exit status 0 when some variant beats the base, 1 when none does, 2 on error.
"""
import argparse
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
DECL_EDITS = ('order', 'iorder', 'reuse')
DECL_LEVERS = 'declorder,commaorder,declsplit,reuse,body'


def best_sets(path, limit):
    """The first `limit` edit sets of the result's deepest best list: [(wrong, [edit lines])]."""
    sets, cur = [], None
    for line in open(path, encoding='utf-8'):
        m = re.match(r'^\s+(\d+) wrong \(\d+ edits?\)', line)
        if m:
            cur = (int(m.group(1)), [])
            sets.append(cur)
            continue
        m = re.match(r'^\s+- (\w+): (.*)$', line)
        if m and cur is not None:
            cur[1].append((m.group(1), m.group(2).strip()))
    if not sets:
        return []
    top = min(w for w, _ in sets)
    return [s for s in sets if s[0] == top][:limit]


def edit_vars(edit):
    """The variable names an edit's text mentions: `(local centerX, line 1037)`, `(inline k, ...)`."""
    return re.findall(r'\((?:local|param|inline|temporary) (\w+),', edit)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('func')
    ap.add_argument('result', help="construct_search's output (handoffs/construct_search*/FUNC.CLASS.txt)")
    ap.add_argument('--sets', type=int, default=4, help='best sets to take the variables from')
    ap.add_argument('--rounds', type=int, default=2, help="lever_sweep rounds after the first (one per moved declaration)")
    ap.add_argument('--workers', type=int)
    ap.add_argument('--source', help="start from this copy of the unit's source (lever_sweep --source)")
    ap.add_argument('--out')
    a = ap.parse_args()

    sets = best_sets(a.result, a.sets)
    if not sets:
        sys.exit(f'{a.result}: no edit sets')
    names, manual = [], []
    for wrong, edits in sets:
        for kind, text in edits:
            if kind in DECL_EDITS:
                names += [n for n in edit_vars(text) if n not in names]
            elif f'{kind}: {text}' not in manual:
                manual.append(f'{kind}: {text}')
    out = a.out or os.path.join(ROOT, 'handoffs', 'realize', f'{a.func}.md')
    os.makedirs(os.path.dirname(out), exist_ok=True)
    print(f'{a.func}: best {sets[0][0]} wrong in the model; declaration edits on: {", ".join(names) or "none"}')
    for m in manual:
        print(f'  by hand: {m}')
    if not names:
        print('nothing mechanical to try')
        return 1
    # --always: a set's moves are often neutral one at a time, so round 0 alone rarely beats the base; the later
    # rounds build on its ties
    cmd = [sys.executable, os.path.join(HERE, 'lever_sweep.py'), a.func, '--vars', ','.join(names),
           '--only', DECL_LEVERS, '--rounds', str(a.rounds), '--always', '--out', out]
    if a.source:
        cmd += ['--source', os.path.abspath(a.source)]
    if a.workers:
        cmd += ['--workers', str(a.workers)]
    r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
    sys.stdout.write(r.stdout)
    if r.returncode:
        sys.stderr.write(r.stderr[-2000:])
        return 2
    with open(out, encoding='utf-8') as fh:
        report = fh.read()
    with open(out, 'a', encoding='utf-8', newline='\n') as fh:
        fh.write(f'\nFrom {os.path.relpath(a.result, ROOT)} ({sets[0][0]} wrong in the model); variables: '
                 f'{", ".join(names)}.\n')
        if manual:
            fh.write('\nEdits in those sets that need a person (no lever writes them):\n\n')
            fh.writelines(f'- {m}\n' for m in manual)
    base = re.search(r'base differing (\d+)', report)
    best = re.search(r'^## differing (\d+):', report, re.M)
    if base and best and int(best.group(1)) < int(base.group(1)):
        print(f'IMPROVED {a.func}: {base.group(1)} -> {best.group(1)} differing words ({os.path.relpath(out, ROOT)})')
        return 0
    print(f'no variant below the base ({os.path.relpath(out, ROOT)})')
    return 1


if __name__ == '__main__':
    sys.exit(main())
