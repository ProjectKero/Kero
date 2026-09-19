"""Usage: python tools/name_unit_data.py <unit-prefix> [--apply]

For each src unit under <unit-prefix> whose splits.txt entry owns a data
section (.bss/.sbss/.data/.sdata), places every named symbol of our
compiled object at <section start + its offset> and compares with the
symbols.txt name at that retail address. Placeholder names (lbl_...) are
proposed for renaming to the source's name; function-local statics
(name$N) are left alone. Only meaningful when the compiled section's layout matches
retail, i.e. the section sizes agree; units where they don't are
reported and skipped.
"""
import os, re, struct, subprocess, sys

sys.path.insert(0, 'tools')
from elfutil import read_elf_sections, get_str  # noqa: E402

prefix = sys.argv[1].rstrip('/')
at = {}
for l in open('config/GKREB2/symbols.txt', encoding='utf-8'):
    m = re.match(r'(\S+) = (\.\w+):0x([0-9A-Fa-f]+);', l)
    if m:
        at[(m.group(2), int(m.group(3), 16))] = m.group(1)
names = {n for n in at.values()}

splits, unit = {}, None
for l in open('config/GKREB2/splits.txt', encoding='utf-8'):
    m = re.match(r'^(\S.*):\s*$', l)
    if m:
        unit = m.group(1)
        continue
    m = re.match(r'\s+(\.\w+)\s+start:0x(\w+) end:0x(\w+)', l)
    if m and unit:
        splits.setdefault(unit, {})[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))

ren = {}
for u, secs in sorted(splits.items()):
    if not u.startswith(prefix):
        continue
    obj = 'build/GKREB2/src/' + u[:-2] + '.o'
    if not os.path.exists(obj):
        continue
    d = open(obj, 'rb').read()
    sh_secs, sh = read_elf_sections(d)
    snames = [get_str(d, s[0], sh) for s in sh_secs]
    st = [s for s in sh_secs if s[1] == 2][0]
    stro = sh_secs[st[4]][2]
    for sec, (a, b) in secs.items():
        if sec not in ('.bss', '.sbss', '.data', '.sdata'):
            continue
        idx = [i for i, n in enumerate(snames) if n == sec]
        if not idx:
            continue
        size = sh_secs[idx[0]][3]
        if (size + 7) & ~7 != b - a and size != b - a:
            print('# %s %s: compiled %#x vs split %#x, skipped' % (u, sec, size, b - a))
            continue
        for i in range(st[3] // 16):
            no, val, sz, info, oth, shn = struct.unpack('>IIIBBH', d[st[2] + i * 16:st[2] + i * 16 + 16])
            if shn != idx[0] or info & 0xF != 1:
                continue
            n = get_str(d, no, stro)
            if n.startswith('@') or '$' in n:  # pool entries and function-local statics
                continue
            real = n
            cur = at.get((sec, a + val))
            if cur and cur != real and cur.startswith('lbl_') and real not in names:
                ren[cur] = real
                print('%s=%s' % (cur, real))
if '--apply' in sys.argv and ren:
    subprocess.run(['python', 'tools/rename_symbols.py'] + ['%s=%s' % kv for kv in ren.items()])
