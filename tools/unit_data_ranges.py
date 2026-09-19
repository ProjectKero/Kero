"""Usage: python tools/unit_data_ranges.py <unit-prefix> [--sections .bss,.sbss]
   e.g. python tools/unit_data_ranges.py musyx/runtime

For each compiled src unit under <unit-prefix> (build/GKREB2/src/...), reads
the named data symbols it defines per section and looks up where retail
keeps each one (config/GKREB2/symbols.txt). Prints each unit's proposed
range per section: from the lowest retail address among its named symbols,
sized by the compiled section size and rounded up to 8. Flags units whose
symbols don't form one contiguous block, and ranges that overlap. Only
named symbols count; anonymous pool entries (@N) need the rawdiff mapping.
"""
import os, re, struct, sys

sys.path.insert(0, 'tools')
from elfutil import read_elf_sections, get_str  # noqa: E402

prefix = sys.argv[1].rstrip('/')
want = sys.argv[sys.argv.index('--sections') + 1].split(',') if '--sections' in sys.argv else ['.bss', '.sbss', '.data', '.sdata']

addr = {}
for l in open('config/GKREB2/symbols.txt', encoding='utf-8'):
    m = re.match(r'(\S+) = (\.\w+):0x([0-9A-Fa-f]+); // .*?size:0x([0-9A-Fa-f]+)', l)
    if m:
        addr.setdefault(m.group(1), []).append((m.group(2), int(m.group(3), 16), int(m.group(4), 16)))


def section_symbols(path):
    d = open(path, 'rb').read()
    secs, sh = read_elf_sections(d)
    names = [get_str(d, s[0], sh) for s in secs]
    st = [s for s in secs if s[1] == 2][0]
    stro = secs[st[4]][2]
    sizes = {names[i]: secs[i][3] for i in range(len(secs))}
    out = {}
    for i in range(st[3] // 16):
        no, val, sz, info, oth, shn = struct.unpack('>IIIBBH', d[st[2] + i * 16:st[2] + i * 16 + 16])
        if info & 0xF == 1 and 0 < shn < len(names):
            n = get_str(d, no, stro)
            if not n.startswith('@') and names[shn] in want:
                out.setdefault(names[shn], []).append((val, sz, n))
    return out, sizes


rows = []
for root, _, files in os.walk('build/GKREB2/src/' + prefix):
    for f in files:
        if not f.endswith('.o'):
            continue
        p = os.path.join(root, f).replace(os.sep, '/')
        unit = p[len('build/GKREB2/src/'):-2] + '.c'
        syms, sizes = section_symbols(p)
        for sec, lst in syms.items():
            hits = []
            for off, sz, n in lst:
                for s, a, rs in addr.get(n, []):
                    if s == sec:
                        hits.append((a - off, n, a, off))
            if not hits:
                print('%-40s %-6s no retail names among %s' % (unit, sec, [n for _, _, n in lst][:4]))
                continue
            bases = sorted(set(h[0] for h in hits))
            size = (sizes[sec] + 7) & ~7
            note = '' if len(bases) == 1 else '  NONCONTIGUOUS bases=%s' % [hex(b) for b in bases]
            rows.append((sec, bases[0], bases[0] + size, unit, note))
rows.sort()
prev = {}
for sec, a, b, unit, note in rows:
    ov = ''
    if sec in prev and prev[sec] > a:
        ov = '  OVERLAPS previous'
    prev[sec] = max(prev.get(sec, 0), b)
    print('%-6s %#010x-%#010x %-40s%s%s' % (sec, a, b, unit, note, ov))
