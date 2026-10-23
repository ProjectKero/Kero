#!/usr/bin/env python3
"""For a function whose diff against retail is register numbering only, show
which register retail gives each of our variables.

    python tools/coloring_compare.py src/game/DrawShapePrimitive.c DrawIndexedTriangles

Pairs every register that differs between retail's and our instruction at
the same position (from `elfutil.py diff --full`), and joins that with
tools/coloring_trace.py's view of our build: for each callee-saved GPR
it prints the variable that holds it, its virtual register number and
degree, and the register retail uses there. Read it with the rules in
.claude/skills/kero-register-tiebreak/SKILL.md ("How MWCC picks
callee-saved registers"): among values simplified in the same pass the
higher virtual register is colored first and gets the higher register,
parameters are numbered below all locals, and locals in reverse
declaration order.
"""
import collections
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
REG = re.compile(r'\br(\d+)\b')


def register_pairs(unit, func):
    out = subprocess.run([sys.executable, 'tools/elfutil.py', 'diff', f'build/GKREB2/obj/{unit}.o',
                          f'build/GKREB2/src/{unit}.o', func, '--full'], cwd=ROOT, capture_output=True,
                         text=True).stdout
    votes = collections.defaultdict(collections.Counter)
    for line in out.splitlines():
        if '<>' not in line:
            continue
        retail, ours = (part.strip() for part in line.split('<>', 1))
        if not retail or not ours or retail.split()[0] != ours.split()[0]:
            continue
        a, b = REG.findall(retail), REG.findall(ours)
        if len(a) != len(b):
            continue
        for ra, rb in zip(a, b):
            if ra != rb:
                votes[int(rb)][int(ra)] += 1
    return votes


def main():
    src, func = sys.argv[1], sys.argv[2]
    unit = src[len('src/'):-len('.c')]
    subprocess.run(['ninja', f'build/GKREB2/src/{unit}.o'], cwd=ROOT, capture_output=True)
    votes = register_pairs(unit, func)
    trace = subprocess.run([sys.executable, 'tools/coloring_trace.py', src, func], cwd=ROOT,
                           capture_output=True, text=True).stdout
    print(trace.splitlines()[0] if trace else f'no trace for {func}')
    for line in trace.splitlines()[1:]:
        m = re.match(r'\s+v(\d+) (\S+) deg=(\d+) flags=\w+ (?:cost=\d+ )?-> r(\d+)', line)
        if not m or int(m.group(4)) < 13:
            continue
        reg = int(m.group(4))
        retail = ', '.join(f'r{r} x{n}' for r, n in votes[reg].most_common()) if reg in votes else 'same'
        print(f'  r{reg:<3} v{m.group(1):<4} {m.group(2):<20} deg={m.group(3):<4} retail: {retail}')


if __name__ == '__main__':
    main()
