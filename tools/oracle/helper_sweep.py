#!/usr/bin/env python3
"""Try every declaration order of the shared inline helpers, scored across the whole game.

    python tools/oracle/helper_sweep.py [HELPER ...] [--file include/game/PsVec.h ...] [--max-decls 5]
        [--out handoffs/sweeps/helpers.md]
    python tools/oracle/helper_sweep.py HELPER --order PERM     (one order; helper_global.py HELPER PERM)

lever_sweep scores one function at a time, so an edit to a helper many
functions share is only ever judged by the function being swept. The
CrossVec fix (526d37c) was one declaration move that matched four
functions and regressed none; RejectVecByNormal's (1e95502) was another.
This takes the inline helpers of the given headers (default PsVec.h and
FastSqrt.h) that have 2..--max-decls top-level declarations and are
called, directly or through another inline, by a function under 100%;
for each non-identity order of their declarations it rewrites the header,
runs `ninja` (which rebuilds every object that includes it and
regenerates report.json) and records every function whose match changed.
The header is restored at the end, even after an error or ^C.

PERM names an order by the current declaration indexes (`02134`: the
1st, 3rd, 2nd, 4th, 5th); with --order only that one is built, every
change is printed and nothing is written unless --out is given.

Results go to --out as they come (a rerun skips the orders already in
it), best first: an order that raises some function and lowers none is a
candidate to land as is. Needs no oracle, only a configured build.
"""
import argparse
import glob
import itertools
import json
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
ROOT = os.path.dirname(os.path.dirname(HERE))

import inline_decls_lib as lib  # noqa: E402

ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument('helpers', nargs='*')
ap.add_argument('--file', action='append')
ap.add_argument('--max-decls', type=int, default=5, help='skip helpers with more declarations (6 is 720 orders)')
ap.add_argument('--order', help='score only this order of the one HELPER named')
ap.add_argument('--out')
a = ap.parse_args()
if a.order and len(a.helpers) != 1:
    sys.exit('--order needs exactly one HELPER')
if not a.out and not a.order:
    a.out = os.path.join(ROOT, 'handoffs', 'sweeps', 'helpers.md')
files = a.file or ['include/game/PsVec.h', 'include/game/FastSqrt.h']
REPORT = os.path.join(ROOT, 'build/GKREB2/report.json')
DEF = re.compile(r'^(?:static\s+)?(?:inline|PSVEC_INLINE)\s+[^;{()]*?\b(\w+)\s*\(([^;{]*?)\)\s*\{\n', re.M)
CALL = re.compile(r'(?<![\w.>])(\w+)\(')


def build():
    # ninja exits non-zero whenever main.dol stops matching, which most orders cause: only the report counts.
    # -k 0: the checksum check fails early and without it ninja stops before it regenerates report.json,
    # so the base report is read again and every order looks like 0 raised, 0 lowered.
    r = subprocess.run(['ninja', '-k', '0'], cwd=ROOT, capture_output=True, text=True)
    if not os.path.exists(REPORT):
        sys.exit('ninja produced no report.json:\n' + r.stdout[-2000:] + r.stderr[-2000:])
    rep = json.load(open(REPORT, encoding='utf-8'))
    return r.returncode, {f['name']: f.get('fuzzy_match_percent', 0) for u in rep['units'] for f in u.get('functions', [])}


def all_inline_defs():
    defs = {}
    for path in sorted(glob.glob(os.path.join(ROOT, 'include/**/*.h'), recursive=True)
                       + glob.glob(os.path.join(ROOT, 'src/**/*.c'), recursive=True)):
        if not os.path.isfile(path):  # include/Runtime.PPCEABI.H is a directory that matches *.h on a case-insensitive file system
            continue
        text = open(path, encoding='utf-8', errors='replace').read()
        for m in DEF.finditer(text):
            e = text.find('\n}\n', m.end())
            if e >= 0:
                defs.setdefault(m.group(1), text[m.end():e])
    return defs


def function_bodies():
    """name -> body text of every function defined in src/."""
    out = {}
    for path in glob.glob(os.path.join(ROOT, 'src/**/*.c'), recursive=True):
        text = open(path, encoding='utf-8', errors='replace').read()
        for m in re.finditer(r'^[A-Za-z_][^\n;=]*?\b(\w+)\([^;{]*\)\s*\{\n', text, re.M):
            e = text.find('\n}\n', m.end())
            if e >= 0:
                out[m.group(1)] = text[m.end():e]
    return out


def callers(defs, bodies):
    """helper -> functions that reach it through inline calls."""
    reach = {}
    for fn, body in bodies.items():
        seen, todo = set(), [n for n in CALL.findall(body) if n in defs]
        while todo:
            n = todo.pop()
            if n not in seen:
                seen.add(n)
                todo += [c for c in CALL.findall(defs[n]) if c in defs]
        for n in seen:
            reach.setdefault(n, set()).add(fn)
    return reach


def done_orders():
    if not a.out or a.order or not os.path.exists(a.out):
        return {}
    return {(m.group(1), m.group(2)): m.group(0)
            for m in re.finditer(r'^- `(\w+)` order `(\d+)`.*$', open(a.out, encoding='utf-8').read(), re.M)}


def write_report(rows, base_note):
    if not a.out:
        return
    rows = sorted(rows.values(), key=lambda r: (-r[0], r[1], r[2]))
    with open(a.out, 'w', encoding='utf-8', newline='\n') as fh:
        fh.write('# helper_sweep: shared inline helper declaration orders\n\n')
        fh.write(base_note + '\n\n')
        fh.write('Each line: helper, order (current declaration indexes), functions raised / lowered. '
                 'An order with raises and no lowers can land as is (rebuild with `ninja build/GKREB2/ok`).\n\n')
        for _, _, _, line in rows:
            fh.write(line + '\n')


def main():
    defs, bodies = all_inline_defs(), function_bodies()
    reach = callers(defs, bodies)
    code, base = build()
    if code:
        sys.exit('the base build fails; fix it first')
    under = {n for n, p in base.items() if p < 100}
    plan = []
    for rel in files:
        path = os.path.join(ROOT, rel)
        text = open(path, encoding='utf-8').read()
        for m in DEF.finditer(text):
            name = m.group(1)
            if a.helpers and name not in a.helpers:
                continue
            s, e = lib.body_span(text, m.start())
            defn = lib.split_decls(text[s:e])
            lines, run = lib.decl_lines(defn)
            if a.order:
                if sorted(map(int, a.order)) != list(range(len(run))):
                    sys.exit(f'{name} has {len(run)} declarations: {[lines[i].strip() for i in run]}')
            elif not 2 <= len(run) <= a.max_decls:
                continue
            hit = sorted(reach.get(name, set()) & under)
            if not hit and not a.helpers:
                continue
            plan.append((rel, name, len(run), hit))
    missing = set(a.helpers) - {name for _, name, _, _ in plan}
    if a.order and missing:
        sys.exit(f'{", ".join(sorted(missing))}: no inline definition in {", ".join(files)} (pass --file)')
    plan.sort(key=lambda x: (-len(x[3]), x[2]))  # the most callers under 100% first
    total = sum(len(list(itertools.permutations(range(n)))) - 1 for _, _, n, _ in plan)
    print(f'{len(plan)} helpers, {total} orders; base {len(under)} functions under 100%', flush=True)
    rows, done = {}, done_orders()
    for key, line in done.items():
        mm = re.search(r'(\d+) raised, (\d+) lowered(?: \((\d+) were 100%(?:, (\d+) equivalent)?\))?', line)
        lost = int(mm.group(3)) if mm.group(3) else int(mm.group(2))  # an old line does not say: count them all
        eq = int(mm.group(4)) if mm.group(4) else int(mm.group(2)) - lost
        rows[key] = (int(mm.group(1)) - 100 * lost - 0.05 * eq, key[0], key[1], line)
    note = (f'Base: {len(under)} functions under 100%. Helpers: '
            + ', '.join(f'{n} ({k} decls, {len(h)} callers under 100%)' for _, n, k, h in plan) + '.')
    originals = {rel: open(os.path.join(ROOT, rel), encoding='utf-8').read() for rel, _, _, _ in plan}
    original_bytes = {rel: open(os.path.join(ROOT, rel), 'rb').read() for rel, _, _, _ in plan}  # put back exactly, line endings included
    try:
        for rel, name, n, _ in plan:
            # every header back to its original first: a helper in another file (FastSqrt.h) would otherwise keep its
            # last order through the helpers that follow and taint all of their results
            for other, data in original_bytes.items():
                open(os.path.join(ROOT, other), 'wb').write(data)
            path = os.path.join(ROOT, rel)
            text = originals[rel]
            m = re.search(lib.DEF(name), text, re.M)
            s, e = lib.body_span(text, m.start())
            defn = lib.split_decls(text[s:e])
            lines, run = lib.decl_lines(defn)
            perms = [tuple(map(int, a.order))] if a.order else itertools.permutations(range(n))
            for perm in perms:
                key = (name, ''.join(map(str, perm)))
                if list(perm) == list(range(n)) or key in rows:
                    continue
                new = lines[:]
                for slot, j in zip(run, perm):
                    new[slot] = lines[run[j]]
                open(path, 'w', encoding='utf-8', newline='\n').write(text[:s] + ''.join(new) + text[e:])
                code, after = build()
                up = sorted((f, base.get(f, 0), p) for f, p in after.items() if p > base.get(f, 0) + 1e-9)
                down = sorted((f, base.get(f, 0), p) for f, p in after.items() if p < base.get(f, 0) - 1e-9)
                decls = ', '.join(lines[run[j]].strip().rstrip(';').split()[-1] for j in perm)
                lost = sum(1 for _, b, _ in down if b >= 100)  # only a function that stops matching is a real loss: the rest were not matches
                eq = len(down) - lost  # every function below 100% is equivalent: a drop there is a clue the order is not retail's, not a loss
                line = (f'- `{name}` order `{key[1]}` ({decls}): {len(up)} raised, {len(down)} lowered ({lost} were 100%, {eq} equivalent)'
                        + ''.join(f'\n  - + {f} {b:.2f} -> {p:.2f}' for f, b, p in up)
                        + ''.join(f'\n  - - {f} {b:.2f} -> {p:.2f}' for f, b, p in (down if a.order else down[:10]))
                        + (f'\n  - ... {len(down) - 10} more lowered' if len(down) > 10 and not a.order else ''))
                rows[key] = (len(up) - 100 * lost - 0.05 * eq, name, key[1], line)
                print(line if a.order else line.split('\n')[0], flush=True)
                write_report(rows, note)
    finally:
        for rel, data in original_bytes.items():
            open(os.path.join(ROOT, rel), 'wb').write(data)
        build()
    write_report(rows, note)
    if a.out:
        print(f'wrote {os.path.relpath(a.out, ROOT)}', flush=True)


if __name__ == '__main__':
    main()
