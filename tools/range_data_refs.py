"""Usage: python tools/range_data_refs.py <start> <end> [<compiled.o>]
   e.g. python tools/range_data_refs.py 0x8011B0EC 0x8011B4AC build/musyx_map/snd_math.o

Lists every data symbol that retail code in [start, end) references (read
from dtk's disassembly under build/GKREB2/asm), grouped by section with its
address and size and the split unit that currently owns it. With a
compiled object, also prints that object's data section sizes, which is
what the unit's split ranges must add up to. Used to work out a
reassembled TU's .data/.bss/.sdata/.sbss/.sdata2/.rodata ranges.
"""
import glob, re, struct, sys

sys.path.insert(0, 'tools')
from elfutil import read_elf_sections, get_str  # noqa: E402

lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)

syms = {}
for l in open('config/GKREB2/symbols.txt', encoding='utf-8'):
    m = re.match(r'(\S+) = (\.\w+):0x([0-9A-Fa-f]+); // .*?size:0x([0-9A-Fa-f]+)', l)
    if m:
        syms[m.group(1)] = (m.group(2), int(m.group(3), 16), int(m.group(4), 16))

splits, unit = [], None
for l in open('config/GKREB2/splits.txt', encoding='utf-8'):
    m = re.match(r'^(\S.*):\s*$', l)
    if m:
        unit = m.group(1)
        continue
    m = re.match(r'\s+(\.\w+)\s+start:0x(\w+) end:0x(\w+)', l)
    if m and unit and unit != 'Sections':
        splits.append((m.group(1), int(m.group(2), 16), int(m.group(3), 16), unit))


def owner(sec, a):
    for s, x, y, u in splits:
        if s == sec and x <= a < y:
            return u
    return '-'


refs = set()
for f in glob.glob('build/GKREB2/asm/**/*.s', recursive=True):
    for l in open(f, encoding='latin-1'):
        m = re.match(r'/\* ([0-9A-F]{8}) ', l)
        if not m or not lo <= int(m.group(1), 16) < hi:
            continue
        for n in re.findall(r'\b([A-Za-z_@$][\w@$.]*)@(?:sda21|ha|l)\b', l):
            refs.add(n)
        for n in re.findall(r'\bli r\d+, ([A-Za-z_][\w]*)@sda21', l):
            refs.add(n)

rows = sorted((syms[n][0], syms[n][1], syms[n][2], n) for n in refs if n in syms and syms[n][0] != '.text')
for sec, a, sz, n in rows:
    print('%-8s %#010x %#6x %-36s %s' % (sec, a, sz, n, owner(sec, a)))

if len(sys.argv) > 3:
    d = open(sys.argv[3], 'rb').read()
    secs, sh = read_elf_sections(d)
    print('compiled object sections:')
    for s in secs:
        name = get_str(d, s[0], sh)
        if name.startswith('.') and name not in ('.text', '.symtab', '.strtab', '.shstrtab', '.comment') and not name.startswith(('.rela', '.debug', '.line', '.mwcats')):
            print('   %-8s %#x' % (name, s[3]))
