#!/usr/bin/env python3
"""List functions whose sequence of calls differs from retail's.

    python tools/call_sequence_diff.py [--all]

For every unit with both build/GKREB2/src/<unit>.o and obj/<unit>.o, and
every function in both, compares the ordered list of `bl` targets
(R_PPC_REL24 relocations). A call retail makes that ours doesn't (or the
reverse) is behaviour, not scheduling: a missing or extra call, a wrong
callee, or an inlined helper retail calls out of line. Calls to the
compiler's runtime helpers (_savegpr/_restgpr, __cvt_*, __div2i ...) are
ignored unless --all. Functions whose calls only reorder are reported
with "(order)".
"""
import glob
import os
import re
import subprocess
import sys

OBJDUMP = os.path.abspath('build/binutils/powerpc-eabi-objdump.exe')
RUNTIME = re.compile(r'^(_savegpr|_restgpr|_savefpr|_restfpr|__cvt_|__div|__mod|__shr|__shl|__fl|__save|__rest)')


def calls(path):
    out = subprocess.run([OBJDUMP, '-dr', path], capture_output=True, text=True).stdout
    res, cur = {}, None
    for line in out.splitlines():
        m = re.match(r'^[0-9a-f]+ <(.+)>:$', line)
        if m:
            cur = m.group(1)
            res[cur] = []
            continue
        m = re.search(r'R_PPC_REL24\s+(\S+)', line)
        if m and cur:
            res[cur].append(m.group(1))
    return res


def main():
    keep_all = '--all' in sys.argv
    for src in sorted(glob.glob('build/GKREB2/src/**/*.o', recursive=True)):
        src = src.replace(os.sep, '/')
        obj = src.replace('build/GKREB2/src/', 'build/GKREB2/obj/')
        if not os.path.exists(obj):
            continue
        a, b = calls(src), calls(obj)
        for fn in b:
            if fn not in a:
                continue
            x = [c for c in a[fn] if keep_all or not RUNTIME.match(c)]
            y = [c for c in b[fn] if keep_all or not RUNTIME.match(c)]
            if x == y:
                continue
            unit = src[len('build/GKREB2/src/'):-2]
            if sorted(x) == sorted(y):
                print('%s %s (order)' % (unit, fn))
            else:
                ours, retail = list(x), list(y)
                for c in list(ours):
                    if c in retail:
                        retail.remove(c)
                        ours.remove(c)
                print('%s %s: retail-only %s ours-only %s' % (unit, fn, retail, ours))


if __name__ == '__main__':
    main()
