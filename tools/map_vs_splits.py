"""Usage: python tools/map_vs_splits.py [section ...]
   e.g. python tools/map_vs_splits.py .sdata .sbss .sdata2

After a link with `python configure.py --map`, compares every object's linked
size per section (build/GKREB2/main.elf.MAP) with its splits.txt claim, and
lists objects whose linked size differs - the ones shifting everything after
them when `ninja build/GKREB2/ok` fails. Also lists linked objects with no
claim in that section (they add bytes retail doesn't have there).
"""
import re, sys

secs = sys.argv[1:] or ['.init', '.text', '.rodata', '.data', '.bss', '.sdata', '.sbss', '.sdata2']
claims = {}
unit = None
for l in open('config/GKREB2/splits.txt', encoding='utf-8'):
    m = re.match(r'^(\S.*):\s*$', l)
    if m:
        unit = m.group(1)
        continue
    m = re.match(r'\s+(\.\w+)\s+start:0x(\w+) end:0x(\w+)', l)
    if m and unit and unit != 'Sections':
        base = unit.split('/')[-1].rsplit('.', 1)[0]
        claims[(base, m.group(1))] = (int(m.group(2), 16), int(m.group(3), 16))
linked = {}
sec = None
for l in open('build/GKREB2/main.elf.MAP', encoding='latin-1'):
    m = re.match(r'^(\.\w+) section layout', l)
    if m:
        sec = m.group(1)
        continue
    m = re.match(r'^\s+[0-9a-f]{8} ([0-9a-f]{6}) ([0-9a-f]{8})(?: [0-9a-f]{8})?\s+\d+ (\S+)\s+(\S+)', l)
    if m and sec in secs:
        obj = m.group(4).rsplit('.', 1)[0]
        size, addr = int(m.group(1), 16), int(m.group(2), 16)
        k = (obj, sec)
        lo, hi = linked.get(k, (addr, addr))
        linked[k] = (min(lo, addr), max(hi, addr + size))
for (obj, sec), (lo, hi) in sorted(linked.items(), key=lambda kv: kv[1][0]):
    c = claims.get((obj, sec))
    if obj.startswith('auto_'):
        continue
    if not c:
        if hi > lo:
            print('%-8s %-40s linked %#x..%#x (%#x) but no claim' % (sec, obj, lo, hi, hi - lo))
        continue
    if (hi - lo) != (c[1] - c[0]) and not (hi - lo) <= (c[1] - c[0]) < (hi - lo) + 8:
        print('%-8s %-40s linked %#x vs claimed %#x (%+d)  at %#x' % (sec, obj, hi - lo, c[1] - c[0], (hi - lo) - (c[1] - c[0]), lo))
