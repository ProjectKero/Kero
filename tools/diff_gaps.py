"""Prints runs of instructions that retail has and ours lacks (or vice versa).

usage: python tools/diff_gaps.py UNIT FUNCTION [MIN_RUN]

Runs `tools/elfutil.py diff --full` for the function and reports each run of
at least MIN_RUN (default 6) consecutive lines present on only one side, with
the instructions, so dropped logic (stores, paired-single math, calls) is
easy to spot. Register-renumbering noise shows up as `<>` lines with text on
both sides and is ignored here.
"""
import subprocess
import sys


def main():
    unit, func = sys.argv[1], sys.argv[2]
    min_run = int(sys.argv[3]) if len(sys.argv) > 3 else 6
    out = subprocess.run([sys.executable, 'tools/elfutil.py', 'diff',
                          'build/GKREB2/obj/%s.o' % unit, 'build/GKREB2/src/%s.o' % unit,
                          func, '--full'], capture_output=True, text=True).stdout
    runs = []
    cur = None
    for line in out.split('\n'):
        if '<>' not in line:
            cur = None
            continue
        left, right = line.split('<>', 1)
        left, right = left.strip(), right.strip()
        kind = 'RETAIL' if left and not right else 'OURS' if right and not left else None
        if kind is None:
            cur = None
            continue
        if cur and cur[0] == kind:
            cur[1].append(left or right)
        else:
            cur = [kind, [left or right]]
            runs.append(cur)
    for kind, lines in runs:
        if len(lines) >= min_run:
            print('--- %s only (%d):' % (kind, len(lines)))
            print('\n'.join('    ' + l for l in lines))


if __name__ == '__main__':
    main()
