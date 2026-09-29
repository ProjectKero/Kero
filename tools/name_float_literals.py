"""Rewrites long, unreadable float literals in src/game as the expressions they
are: 1/N, fractions and multiples of pi, and whole degrees.

    python tools/name_float_literals.py [--dry-run] [--files a.c b.c ...]

A literal only qualifies when its shortest float32 spelling needs 7 or more
digits (0.033333335f, 3.1415927f, -0.2617994f) and one candidate expression,
evaluated in float32, gives exactly the same bits. Every rewritten file gets
#include "game/MathConstants.h" (PI_F, DEG_TO_RAD).

Rewriting a literal can still change codegen (MWCC folds constants its own
way), so after the edit the whole project is rebuilt and every function's
fuzzy match compared with the numbers from before; a file whose functions
changed is restored. Comment text and lines that begin a comment are left
alone.
"""
import glob
import json
import math
import os
import re
import struct
import subprocess
import sys

NEWLINE = chr(10)
LITERAL = re.compile(r'(?<![\w.])(\d+\.\d+(?:e[+-]?\d+)?)f\b')


def f32(x):
    try:
        return struct.unpack('<f', struct.pack('<f', x))[0]
    except OverflowError:
        return float('inf')


def shortest(x):
    """Shortest decimal that round-trips through float32."""
    for digits in range(1, 10):
        text = f'{x:.{digits}g}'
        try:
            if f32(float(text)) == x:
                return text
        except OverflowError:
            continue
    return repr(x)


def significant(x):
    text = shortest(abs(x)).lower().split('e')[0].replace('.', '').lstrip('0')
    return len(text)


def build_table():
    """value -> expression, preferring the simplest reading. A candidate
    counts only when evaluating it in float32 at every step gives the same
    bits as evaluating it exactly, so the compiler folds it either way."""
    table = {}
    pi = f32(math.pi)

    def add(exact, in_float, expr):
        if f32(exact) == f32(in_float):
            table.setdefault(f32(exact), expr)

    add(math.pi, pi, 'PI_F')
    add(2 * math.pi, f32(2 * pi), '(2.0f * PI_F)')
    add(math.pi / 2, f32(pi / 2), '(PI_F / 2.0f)')
    add(math.pi / 4, f32(pi / 4), '(PI_F / 4.0f)')
    for k in range(1, 361):
        add(k * math.pi / 180, f32(f32(k * pi) / 180), f'DEG_TO_RAD({k}.0f)')
    for m in range(2, 49):
        add(m * math.pi, f32(m * pi), f'({m}.0f * PI_F)')
    for n in range(2, 13):
        for m in range(1, 49):
            if math.gcd(m, n) != 1:
                continue
            expr = f'({m}.0f * PI_F / {n}.0f)' if m > 1 else f'(PI_F / {n}.0f)'
            add(m * math.pi / n, f32(f32(m * pi) / n), expr)
    for n in range(2, 4001):
        add(1.0 / n, f32(1.0 / n), f'(1.0f / {n}.0f)')
    for n in range(2, 121):
        for m in range(2, 4 * n):
            if math.gcd(m, n) == 1:
                add(m / n, f32(m / n), f'({m}.0f / {n}.0f)')
    # Second tier: right to the bit only when the compiler folds in double, so
    # the build check decides whether they stay.
    table.setdefault(f32(3.4028235e38), 'FLT_MAX')
    for k in range(1, 361):
        table.setdefault(f32(k * math.pi / 180), f'DEG_TO_RAD({k}.0f)')
    return table


def in_comment(line, pos):
    stripped = line.lstrip()
    if stripped.startswith(('*', '/*', '//')):
        return True
    start = line.find('/*')
    if 0 <= start < pos:
        return True
    start = line.find('//')
    return 0 <= start < pos


def rewrite(path, table, dry):
    text = open(path, encoding='utf-8', errors='surrogateescape', newline='').read()
    out, changed = [], []
    for line in text.split('\n'):
        def sub(m):
            if in_comment(line, m.start()):
                return m.group(0)
            value = f32(float(m.group(1)))
            if value == 0 or significant(value) < 7:
                return m.group(0)
            expr = table.get(value)
            if expr is None:
                return m.group(0)
            changed.append((m.group(0), expr))
            return expr
        out.append(LITERAL.sub(sub, line))
    if not changed:
        return []
    new = '\n'.join(out)
    wanted = []
    if 'PI_F' in new or 'DEG_TO_RAD' in new:
        wanted.append('#include "game/MathConstants.h"')
    if 'FLT_MAX' in new:
        wanted.append('#include <float.h>')
    for inc in wanted:
        if inc not in new:
            includes = [m for m in re.finditer(r'^#include .*$', new, re.M)]
            if includes:
                last = includes[-1]
                new = new[:last.end()] + NEWLINE + inc + new[last.end():]
            else:
                new = inc + NEWLINE + new
    if not dry:
        open(path, 'w', encoding='utf-8', errors='surrogateescape', newline='').write(new)
    return changed


def fuzzy_by_function():
    subprocess.run(['ninja', 'build/GKREB2/report.json'], capture_output=True)
    report = json.load(open('build/GKREB2/report.json'))
    out = {}
    for unit in report['units']:
        for fn in unit.get('functions', []):
            out[(unit['name'], fn['name'])] = fn.get('fuzzy_match_percent', 0.0)
    return out


def main():
    dry = '--dry-run' in sys.argv
    if '--files' in sys.argv:
        files = sys.argv[sys.argv.index('--files') + 1:]
    else:
        files = sorted(glob.glob('src/game/**/*.c', recursive=True))
    table = build_table()
    baseline = None if dry else fuzzy_by_function()
    originals, edits = {}, {}
    for path in files:
        original = open(path, encoding='utf-8', errors='surrogateescape', newline='').read()
        changed = rewrite(path, table, dry)
        if changed:
            originals[path] = original
            edits[path] = changed
            print(f'{path}: {len(changed)} literal(s): ' + ', '.join(sorted({f"{a} -> {b}" for a, b in changed})))
    if dry or not edits:
        return
    for attempt in range(3):
        built = subprocess.run(['ninja'], capture_output=True, text=True)
        if built.returncode != 0:
            print('build failed:')
            print(NEWLINE.join(l for l in built.stdout.splitlines() if 'Error' in l or 'undefined' in l or 'File:' in l)[:2000])
            for path in edits:
                open(path, 'w', encoding='utf-8', errors='surrogateescape', newline='').write(originals[path])
            print('restored every rewritten file')
            sys.exit(1)
        after = fuzzy_by_function()
        bad = set()
        for (unit, fn), pct in after.items():
            if baseline.get((unit, fn)) is not None and abs(baseline[(unit, fn)] - pct) > 1e-9:
                bad.add(unit)
        bad_files = [p for p in edits if 'main/' + p[4:-2] in bad]
        if not bad_files:
            print('all rewritten files build and match as before')
            return
        for path in bad_files:
            print(f'restoring {path} (match changed)')
            open(path, 'w', encoding='utf-8', errors='surrogateescape', newline='').write(originals[path])
            del edits[path]
    print('gave up after 3 rounds')


if __name__ == '__main__':
    main()
