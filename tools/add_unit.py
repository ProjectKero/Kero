"""Adds a new code unit for a function that is still in an auto blob:
splits.txt gets `game/Name.c` with its .text range in address order, and
configure.py gets its Object line before the unit that follows it.

usage: python tools/add_unit.py game/Name SYMBOL [--matching]
       python tools/add_unit.py game/Name 0xSTART 0xEND [--matching]

SYMBOL is the function's name in symbols.txt, which gives the range.

Write src/game/Name.c first (it is not created here). The new unit is
NonMatching unless --matching is given. Delete build/GKREB2/config.json and
rerun configure.py afterwards.
"""
import re
import sys

args = [a for a in sys.argv[1:] if not a.startswith('--')]
name = args[0]
if len(args) == 2:
    m = re.search(r'^' + re.escape(args[1]) + r' = \.text:0x([0-9A-Fa-f]+); // type:function size:0x([0-9A-Fa-f]+)',
                  open('config/GKREB2/symbols.txt', encoding='utf-8').read(), re.M)
    if not m:
        sys.exit(f'{args[1]} is not a sized .text function in symbols.txt')
    start = int(m.group(1), 16)
    end = start + int(m.group(2), 16)
else:
    start, end = int(args[1], 16), int(args[2], 16)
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
