#!/usr/bin/env python3
"""Find bit masks, compare constants and immediates that differ from
retail's: wrong-flag and wrong-constant bugs the fuzzy match barely sees.

    python tools/immediate_diff.py [--unit SUBSTR] [--func NAME] [--all] [--imms]

A first cut that tests `flags & 0x100000` where retail tests `& 0x800`,
compares against 0x10 where retail compares against 0x16, or loads the
wrong small constant scores within a fraction of a percent of retail. For
every function below 100% in build/GKREB2/report.json (every function with
--all) this collects, from the disassembly of retail's object and ours:

  - rlwinm/rlwinm./rlwimi/rlwnm masks, and the andi./andis./ori/oris/xori/
    xoris constants (the bit a flag test or update touches),
  - cmpwi/cmplwi/cmpw immediates (the values a branch tests),
  - with --imms, also li/lis/addi/mulli immediates that carry no
    relocation (not stack addresses); noisy, as pointer arithmetic shows.

and prints the values only one side uses (as multisets, so reordering
cancels out). Register numbers are ignored. Read the hits against the
source: most are real bugs or wrong types (a u8 vs s8 compare shows as a
different cmpwi/cmplwi), some are benign (a constant folded differently).
See also displacement_diff.py (field offsets) and branch_diff.py.
"""
import collections
import json
import os
import re
import subprocess
import sys

OBJDUMP = os.path.abspath('build/binutils/powerpc-eabi-objdump.exe')
WITH_IMMS = '--imms' in sys.argv
MASKS = ('rlwinm', 'rlwinm.', 'rlwimi', 'rlwimi.', 'rlwnm', 'rlwnm.')
LOGIC = ('andi.', 'andis.', 'ori', 'oris', 'xori', 'xoris')
CMPS = ('cmpwi', 'cmplwi')
IMMS = ('li', 'lis', 'addi', 'subi', 'addis', 'mulli')


def functions(path):
    out = subprocess.run([OBJDUMP, '-dr', path], capture_output=True, text=True).stdout
    res, cur, prev_reloc = {}, None, False
    lines = out.splitlines()
    for i, line in enumerate(lines):
        m = re.match(r'^[0-9a-f]+ <(.+)>:$', line)
        if m:
            cur = m.group(1)
            res[cur] = collections.Counter()
            continue
        m = re.match(r'^\s+[0-9a-f]+:\s+(?:[0-9a-f]{2} ){4}\s*(\S+)\s*(.*)$', line)
        if not m or cur is None:
            continue
        op, args = m.group(1), m.group(2)
        relocated = i + 1 < len(lines) and 'R_PPC_' in lines[i + 1]
        parts = [p.strip() for p in args.split(',')]
        if op in MASKS and len(parts) >= 4:
            res[cur][(op.rstrip('.'), ','.join(parts[2:]))] += 1
        elif op in LOGIC and len(parts) == 3:
            res[cur][(op, parts[2])] += 1
        elif op in CMPS and len(parts) >= 2:
            res[cur][(op, parts[-1])] += 1
        elif op in IMMS and not relocated and WITH_IMMS:
            if op in ('addi', 'subi') and len(parts) == 3 and parts[1] == 'r1':
                continue  # stack addresses
            if op == 'addi' and len(parts) == 3 and parts[2] in ('0', '-0'):
                continue
            res[cur][(op, parts[-1])] += 1
    return res


def main():
    args = sys.argv[1:]
    unit_filter = args[args.index('--unit') + 1] if '--unit' in args else None
    func_filter = args[args.index('--func') + 1] if '--func' in args else None
    every = '--all' in args
    report = json.load(open('build/GKREB2/report.json'))
    for u in report['units']:
        name = u['name'].replace('main/', '', 1)
        if unit_filter and unit_filter not in name:
            continue
        todo = [f['name'] for f in u.get('functions', [])
                if every or f.get('fuzzy_match_percent', 0) < 100]
        if func_filter:
            todo = [f for f in todo if f == func_filter]
        if not todo:
            continue
        src, obj = 'build/GKREB2/src/%s.o' % name, 'build/GKREB2/obj/%s.o' % name
        if not (os.path.exists(src) and os.path.exists(obj)):
            continue
        ours, theirs = functions(src), functions(obj)
        for fn in todo:
            if fn not in ours or fn not in theirs:
                continue
            only_retail = theirs[fn] - ours[fn]
            only_ours = ours[fn] - theirs[fn]
            if not only_retail and not only_ours:
                continue
            fmt = lambda c: ' '.join('%s %s' % k for k in sorted(c.elements()))
            print('%s %s\n    retail-only: %s\n    ours-only:   %s' % (name, fn, fmt(only_retail), fmt(only_ours)))


if __name__ == '__main__':
    main()
