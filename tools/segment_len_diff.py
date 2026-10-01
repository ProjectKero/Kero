#!/usr/bin/env python3
"""Compares instruction counts between consecutive calls, retail vs ours.

usage: python tools/segment_len_diff.py UNIT FUNC [MIN_DIFF | --dump=N]

When both sides make the same calls in the same order, a segment (the code
before call N) that is much longer in one side is where logic is missing or
extra. Prints the segments whose lengths differ by at least MIN_DIFF.
"""
import re
import subprocess
import sys
from pathlib import Path

DTK = str(Path('build/tools/dtk.exe').resolve())


def segments(obj, func, keep=None):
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
    text = []
    for line in body:
        m = re.match(r'/\*.*?\*/\s*(\w+)\s*(.*)', line)
        if not m:
            continue
        n += 1
        text.append('%s %s' % (m.group(1), m.group(2).strip()))
        if m.group(1) == 'bl':
            segs.append((m.group(2).strip(), n))
            if keep is not None:
                keep.append(text)
            text = []
            n = 0
    segs.append(('<end>', n))
    if keep is not None:
        keep.append(text)
    return segs


def main():
    unit, func = sys.argv[1], sys.argv[2]
    dump = None
    if len(sys.argv) > 3 and sys.argv[3].startswith('--dump='):
        dump = int(sys.argv[3].split('=')[1])
        min_diff = 10 ** 9
    else:
        min_diff = int(sys.argv[3]) if len(sys.argv) > 3 else 8
    kr, ko = [], []
    r = segments('build/GKREB2/obj/%s.o' % unit, func, kr)
    o = segments('build/GKREB2/src/%s.o' % unit, func, ko)
    if dump is not None:
        print('--- retail segment %d' % dump)
        print(chr(10).join('  ' + l for l in kr[dump]))
        print('--- ours segment %d' % dump)
        print(chr(10).join('  ' + l for l in ko[dump]))
        return
    if [x[0] for x in r] != [x[0] for x in o]:
        print('call sequences differ (%d vs %d calls)' % (len(r), len(o)))
    for i, ((tr, nr), (to, no)) in enumerate(zip(r, o)):
        if abs(nr - no) >= min_diff:
            print('segment %d before %s: retail %d ours %d (%+d)' % (i, tr, nr, no, no - nr))


main()
