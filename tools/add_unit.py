"""Adds a new code unit for a function that is still in an auto blob:
splits.txt gets `game/Name.c` with its .text range in address order, and
configure.py gets its Object line before the unit that follows it.

usage: python tools/add_unit.py game/Name 0xSTART 0xEND [--matching]

Write src/game/Name.c first (it is not created here). The new unit is
NonMatching unless --matching is given. Delete build/GKREB2/config.json and
rerun configure.py afterwards.
"""
import re
import sys

name, start, end = sys.argv[1], int(sys.argv[2], 16), int(sys.argv[3], 16)
kind = 'Matching' if '--matching' in sys.argv else 'NonMatching'

p = 'config/GKREB2/splits.txt'
s = open(p, newline='').read()
nl = '\r\n' if '\r\n' in s else '\n'
entries = list(re.finditer(r'^(\S+\.c):' + nl + r'((?:\t[^\r\n]*' + nl + r')+)', s, re.M))
if any(m.group(1) == name + '.c' for m in entries):
    sys.exit(f'{name}.c is already in splits.txt')
following = None
for m in entries:
    t = re.search(r'\.text\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)', m.group(2))
    if not t:
        continue
    a, b = int(t.group(1), 16), int(t.group(2), 16)
    if a < end and b > start:
        sys.exit(f'{name}: overlaps {m.group(1)} ({a:#x}-{b:#x})')
    if a >= end and (following is None or a < following[0]):
        following = (a, m)
if following is None:
    sys.exit('no unit follows that range')
m = following[1]
new = f'{name}.c:{nl}\t.text       start:0x{start:08X} end:0x{end:08X}{nl}{nl}'
s = s[:m.start()] + new + s[m.start():]
open(p, 'w', newline='').write(s)

p = 'configure.py'
c = open(p, newline='').read()
key = f'"{m.group(1)}"'
i = c.index(key)
ls = c.rfind('\n', 0, i) + 1
c = c[:ls] + f'            Object({kind}, "{name}.c"),\n' + c[ls:]
open(p, 'w', newline='').write(c)
print(f'{name}: {kind}, before {m.group(1)}')
