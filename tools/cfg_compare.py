#!/usr/bin/env python3
"""Compare the branch structure of retail and our build, function by function.

For every branch (not `bl`) it records (instruction index, mnemonic, target
index) on both sides and prints the branches whose distance to their target
differs by more than four instructions (a scheduling shift moves both ends
together), or LEN/BRANCHES when the instruction or branch counts differ. A
target that lands somewhere else is a control-flow difference, often a real
logic bug (a `continue` where retail breaks, a call outside the `if` retail
puts it in, a path that returns where retail falls through).

    python tools/cfg_compare.py game/ProjectileSweep SimulateProjectileLanding
    python tools/cfg_compare.py --list FILE   # lines of "main/<unit> <func>"
"""
import contextlib
import io
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
import elfutil  # noqa: E402

_syms = {}


def symbol_addrs(path):
    if path not in _syms:
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            elfutil.dump_elf_symbols(path)
        out = {}
        for line in buf.getvalue().splitlines():
            m = re.match(r'(\S+)\s+addr=0x([0-9a-f]+) ', line)
            if m:
                out[m.group(1)] = int(m.group(2), 16)
        _syms[path] = out
    return _syms[path]


def branches(lines, base):
    res = []
    for i, ins in enumerate(lines):
        m = re.match(r'(b\w*)\s+(?:cr\d, )?0x([0-9a-f]+)$', ins)
        if m and not ins.startswith('bl '):
            res.append((i, m.group(1), (int(m.group(2), 16) - base) // 4))
    return res


def compare(unit, func):
    ret = str(ROOT / f'build/GKREB2/obj/{unit}.o')
    ours = str(ROOT / f'build/GKREB2/src/{unit}.o')
    a_syms, b_syms = symbol_addrs(ret), symbol_addrs(ours)
    if func not in a_syms or func not in b_syms:
        return None
    out = subprocess.run([sys.executable, str(ROOT / 'tools/elfutil.py'), 'diff', ret, ours, func, '--full'],
                         capture_output=True, text=True).stdout.splitlines()[2:]
    left, right = [], []
    for line in out:
        if not line.strip() or line.startswith(('NOTE', '  +')) or 'mismatches' in line:
            continue
        l, r = line[:38].strip(), line[42:].strip()
        if l:
            left.append(l)
        if r:
            right.append(r)
    if len(left) != len(right):
        return f'{func} LEN {len(left)} {len(right)}'
    a, b = branches(left, a_syms[func]), branches(right, b_syms[func])
    # A scheduling shift moves a branch and its target together (or moves
    # the target by a few instructions); a branch whose target lands
    # somewhere else is a control-flow difference.
    diffs = [(x, y) for x, y in zip(a, b) if x != y and x[1] == y[1]
             and abs((x[2] - x[0]) - (y[2] - y[0])) > 4]
    if len(a) != len(b) or any(x[1] != y[1] for x, y in zip(a, b)):
        return f'{func} BRANCHES {len(a)} {len(b)}'
    if diffs:
        return f'{func} {len(diffs)} {diffs[:4]}'
    return None


def main(argv):
    if argv[:1] == ['--list']:
        jobs = [l.split()[:2] for l in open(argv[1]) if l.strip()]
        jobs = [(u.split('/', 1)[1], f) for u, f in jobs]
    else:
        jobs = [(argv[0], argv[1])]
    for unit, func in jobs:
        r = compare(unit, func)
        if r:
            print(r, flush=True)


if __name__ == '__main__':
    main(sys.argv[1:])
