#!/usr/bin/env python3
"""Compares instruction counts between consecutive calls, retail vs ours.

usage: python tools/segment_len_diff.py UNIT FUNC [MIN_DIFF]

When both sides make the same calls in the same order, a segment (the code
before call N) that is much longer in one side is where logic is missing or
extra. Prints the segments whose lengths differ by at least MIN_DIFF.
"""
import re
import subprocess
import sys
from pathlib import Path

DTK = str(Path('build/tools/dtk.exe').resolve())


def segments(obj, func):
    out = Path('build/scratch/_seg.s')
    subprocess.run([DTK, 'elf', 'disasm', obj, str(out)], capture_output=True)
    body = []
    cur = False
    for line in out.read_text(errors='replace').split('\n'):
        if line.startswith('.fn %s,' % func):
            cur = True
            continue
        if line.startswith('.endfn'):
            if cur:
                break
            continue
        if cur:
            body.append(line)
    segs = []
    n = 0
    for line in body:
        m = re.match(r'/\*.*?\*/\s*(\w+)\s*(.*)', line)
        if not m:
            continue
        n += 1
        if m.group(1) == 'bl':
            segs.append((m.group(2).strip(), n))
            n = 0
    segs.append(('<end>', n))
    return segs


def main():
    unit, func = sys.argv[1], sys.argv[2]
    min_diff = int(sys.argv[3]) if len(sys.argv) > 3 else 8
    r = segments('build/GKREB2/obj/%s.o' % unit, func)
    o = segments('build/GKREB2/src/%s.o' % unit, func)
    if [x[0] for x in r] != [x[0] for x in o]:
        print('call sequences differ (%d vs %d calls)' % (len(r), len(o)))
    for i, ((tr, nr), (to, no)) in enumerate(zip(r, o)):
        if abs(nr - no) >= min_diff:
            print('segment %d before %s: retail %d ours %d (%+d)' % (i, tr, nr, no, no - nr))


main()
