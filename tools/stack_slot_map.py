"""Pair retail's and our stack offsets for one function.

    python tools/stack_slot_map.py game/ActorMovement UpdateJumpToFlyMovementState

For every instruction that differs only in an `N(r1)` / `r1, N` offset,
prints `retail X ours Y xCOUNT`, sorted by retail offset. A block of rows
moving together is one local in a different slot; read which statement
uses it to see which local retail places elsewhere.
"""
import re
import subprocess
import sys

OFF = re.compile(r'r1, (0x[0-9a-f]+)|(0x[0-9a-f]+)\(r1\)')


def main():
    unit, func = sys.argv[1], sys.argv[2]
    out = subprocess.run([sys.executable, 'tools/elfutil.py', 'diff', f'build/GKREB2/obj/{unit}.o',
                          f'build/GKREB2/src/{unit}.o', func, '--full'],
                         capture_output=True, text=True).stdout
    counts = {}
    for line in out.split('\n'):
        if '<>' not in line:
            continue
        left, right = line.split('<>')
        a, b = OFF.findall(left), OFF.findall(right)
        if a and b:
            x, y = a[0][0] or a[0][1], b[0][0] or b[0][1]
            if x != y:
                counts[(x, y)] = counts.get((x, y), 0) + 1
    for (x, y), n in sorted(counts.items(), key=lambda t: int(t[0][0], 16)):
        print(f'retail {x} ours {y} x{n}')


if __name__ == '__main__':
    main()
