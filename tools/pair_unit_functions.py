"""Usage: python tools/pair_unit_functions.py <unit.c> [--apply]
   e.g. python tools/pair_unit_functions.py musyx/runtime/hw_dolphin.c --apply

Pairs the functions of our compiled unit (build/GKREB2/src) with retail's
functions in the unit's .text split, by position: the n-th unmatched
function in each list, in address order. A pair is proposed for renaming
when the retail name isn't one of ours and the sizes agree within 10%.
Functions both sides already share by name anchor the pairing, so pairs
only form between the same two anchors. --apply runs
tools/rename_symbols.py.
"""
import re, struct, subprocess, sys

sys.path.insert(0, 'tools')
from elfutil import read_elf_sections, get_str  # noqa: E402

unit = sys.argv[1]
lo = hi = None
cur = None
for l in open('config/GKREB2/splits.txt', encoding='utf-8'):
    m = re.match(r'^(\S.*):\s*$', l)
    if m:
        cur = m.group(1)
        continue
    m = re.match(r'\s+\.text\s+start:0x(\w+) end:0x(\w+)', l)
    if m and cur == unit:
        lo, hi = int(m.group(1), 16), int(m.group(2), 16)
retail = []
for l in open('config/GKREB2/symbols.txt', encoding='utf-8'):
    m = re.match(r'(\S+) = \.text:0x(\w+); // type:function size:0x(\w+)', l)
    if m and lo <= int(m.group(2), 16) < hi:
        retail.append((int(m.group(2), 16), int(m.group(3), 16), m.group(1)))
retail.sort()

d = open('build/GKREB2/src/%s.o' % unit[:-2], 'rb').read()
secs, sh = read_elf_sections(d)
names = [get_str(d, s[0], sh) for s in secs]
st = [s for s in secs if s[1] == 2][0]
stro = secs[st[4]][2]
ours = []
for i in range(st[3] // 16):
    no, val, sz, info, oth, shn = struct.unpack('>IIIBBH', d[st[2] + i * 16:st[2] + i * 16 + 16])
    if info & 0xF == 2 and 0 < shn < len(names) and names[shn] == '.text' and sz:
        ours.append((val, sz, get_str(d, no, stro)))
ours.sort()

our_names = {n for _, _, n in ours}
ret_names = {n for _, _, n in retail}
ren = {}
ri = oi = 0
while ri < len(retail) and oi < len(ours):
    ra, rs, rn = retail[ri]
    oa, os_, on = ours[oi]
    if rn == on:
        ri += 1
        oi += 1
        continue
    if on in ret_names:        # ours exists later in retail; retail has an extra here
        ri += 1
        continue
    if rn in our_names:        # retail's name exists later in ours; ours has an extra (dead-stripped)
        oi += 1
        continue
    if abs(rs - os_) <= max(8, rs // 10):
        ren[rn] = on
        print('%s=%s   (%#x %#x vs %#x)' % (rn, on, ra, rs, os_))
        ri += 1
        oi += 1
    else:
        print('# size mismatch %s %#x vs %s %#x' % (rn, rs, on, os_))
        oi += 1
if '--apply' in sys.argv and ren:
    subprocess.run(['python', 'tools/rename_symbols.py'] + ['%s=%s' % kv for kv in ren.items()])
