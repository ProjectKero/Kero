"""Tries turning runs of consecutive same-value assignments into chained
assignments (`c = b = a = v;` stores a, b, c in that order, so statement
order is kept) in the NonMatching units, and keeps the change for a unit only
when the summed per-function code differences from `elfutil.py objcmp`
go down.

usage: python tools/chain_experiment.py [--apply] [UNIT ...]   (UNIT like game/Foo)
Without UNIT it tries every NonMatching game/ unit that has a run.
"""
import re, subprocess, sys

SIMPLE = re.compile(r'^(\s+)([A-Za-z_][\w\[\]\.\->\*\(\) ]*?) = ([^=;]+);(\r?)$')


def runs(lines):
    out = []
    i = 0
    while i < len(lines):
        m = SIMPLE.match(lines[i])
        if not m:
            i += 1
            continue
        j = i
        while j + 1 < len(lines):
            n = SIMPLE.match(lines[j + 1])
            if n and n.group(1) == m.group(1) and n.group(3) == m.group(3) and n.group(2) != m.group(2):
                j += 1
            else:
                break
        if j > i:
            out.append((i, j))
        i = j + 1
    return out


def chain(lines, i, j):
    ms = [SIMPLE.match(lines[k]) for k in range(i, j + 1)]
    lhs = [m.group(2) for m in ms]
    cr = ms[0].group(4)
    return ms[0].group(1) + ' = '.join(reversed(lhs)) + ' = ' + ms[0].group(3) + ';' + cr


def diffs(unit):
    r = subprocess.run(['python', 'tools/elfutil.py', 'objcmp', unit], capture_output=True, text=True)
    total = 0
    for m in re.finditer(r': (\d+) code difference', r.stdout):
        total += int(m.group(1))
    return total, r.stdout


def build():
    r = subprocess.run(['ninja', 'build/GKREB2/report.json', '-k', '0'], capture_output=True, text=True)
    return 'FAILED' not in r.stdout


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    cfg = open('configure.py', encoding='utf-8').read()
    units = args or re.findall(r'Object\(NonMatching, "(game/[\w]+)\.c"', cfg)
    for unit in units:
        path = 'src/%s.c' % unit
        try:
            src = open(path, newline='', encoding='utf-8').read()
        except OSError:
            continue
        lines = src.split('\n')
        rs = runs(lines)
        if not rs:
            continue
        before, _ = diffs(unit)
        new = list(lines)
        for i, j in reversed(rs):
            new[i:j + 1] = [chain(lines, i, j)]
        open(path, 'w', newline='', encoding='utf-8').write('\n'.join(new))
        if not build():
            open(path, 'w', newline='', encoding='utf-8').write(src)
            print(unit, 'build failed, reverted')
            continue
        after, _ = diffs(unit)
        if after < before:
            print(unit, 'improved', before, '->', after, '(%d runs)' % len(rs))
        else:
            open(path, 'w', newline='', encoding='utf-8').write(src)
            print(unit, 'no gain', before, '->', after)
    build()


main()
