#!/usr/bin/env python3
"""Replace every code use of the float constants in an .sdata2 range with
the literal, across src/ and include/, and delete their extern declarations.

    python tools/literalize_range.py START END [--dry-run]

literalize_pool.py rewrites only the externs a unit declares itself; a
constant declared in a shared header (SharedConstants.h, an inline helper's
header) stays a name and drops out of the unit's pool. Run this after the
unit owns the range, once every retail user of the range is in that unit
(build/scratch/pool_users.py, or check the asm). Mentions in comments are
left alone. Values come from orig/GKREB2/sys/main.dol.
"""
import os
import re
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(__file__))
from literalize_pool import float_literal, double_literal, dol_reader  # noqa: E402


def main():
    args = sys.argv[1:]
    dry = '--dry-run' in args
    lo, hi = int(args[0], 16), int(args[1], 16)
    read = dol_reader()
    lits = {}
    for line in open('config/GKREB2/symbols.txt'):
        m = re.match(r'(\S+) = \.sdata2:0x([0-9A-Fa-f]+);.*?size:0x([0-9A-Fa-f]+)', line)
        if not m:
            continue
        a, size = int(m.group(2), 16), int(m.group(3), 16)
        if not (lo <= a < hi) or m.group(1).startswith('@'):
            continue
        if size == 4:
            lits[m.group(1)] = float_literal(struct.unpack('>f', read(a, 4))[0])
        elif size == 8:
            lits[m.group(1)] = double_literal(struct.unpack('>d', read(a, 8))[0])
    if not lits:
        sys.exit('no named constants in range')
    pat = re.compile(r'\b(%s)\b' % '|'.join(map(re.escape, lits)))
    files = [f for f in subprocess.run(['git', 'ls-files', 'src', 'include'], capture_output=True,
                                       text=True).stdout.split() if f.endswith(('.c', '.h'))]
    for f in files:
        s = open(f, encoding='utf-8', newline='').read()
        if not pat.search(s):
            continue
        out = []
        in_comment = False
        for line in s.split('\n'):
            code_part = line
            # whole-line comment continuation or start
            st = line.lstrip()
            if in_comment or st.startswith(('/*', '//')) or re.match(r'\* ', st) or st == '*' or st.startswith('*/'):
                out.append(line)
                if '/*' in line and '*/' not in line[line.index('/*'):]:
                    in_comment = True
                if in_comment and '*/' in line:
                    in_comment = False
                continue
            if re.match(r'\s*extern\b', line) and pat.search(line):
                names = re.findall(r'\b\w+\b(?=\s*(?:;|,|\[|=))', line)
                if all(n in lits for n in re.findall(pat, line)):
                    continue                      # drop the declaration
            head, sep, tail = line.partition('/*')
            head = pat.sub(lambda m: lits[m.group(1)], head)
            out.append(head + sep + tail)
            if sep and '*/' not in tail:
                in_comment = True
        t = '\n'.join(out)
        if t != s:
            print('updated', f)
            if not dry:
                open(f, 'w', encoding='utf-8', newline='').write(t)


if __name__ == '__main__':
    main()
