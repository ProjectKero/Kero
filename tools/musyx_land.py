"""Usage: python tools/musyx_land.py <file.c> [--text START END] [--sec .sdata2 START END ...] [--dry-run]
   e.g. python tools/musyx_land.py snd_math.c --sec .sdata2 0x8029FCA0 0x8029FCC0

Brings one MusyX runtime file from the ttyd decomp into Kero as
src/musyx/runtime/<file.c> (NonMatching, in the `musyx` lib):

- .text range: from build/musyx_map_2.0.1.txt (run tools/musyx_map.py
  --version 2.0.1 first) - first mapped function to the end of the last -
  unless --text is given.
- Kero units whose .text lies inside that range are retired (source file,
  configure.py line and splits.txt block removed; headers kept).
- Every function the map places inside the range at >= 0.9 similarity is
  renamed to its MusyX name in symbols.txt and across src/include.
- Data ranges come from --sec (see tools/range_data_refs.py).

Afterwards: rm build/GKREB2/config.json, rebuild, rawdiff, fix the data
ranges, and flip to Matching once `ninja build/GKREB2/ok` passes.
"""
import os, re, shutil, subprocess, sys

TTYD_SRC = 'C:/Dev/ttyd/libs/musyx/src/musyx/runtime'
MAP = 'build/musyx_map_2.0.1.txt'
SECTION_ORDER = ['.text', '.ctors', '.dtors', '.rodata', '.data', '.bss', '.sdata', '.sbss', '.sdata2', '.sbss2']

args = sys.argv[1:]
dry = '--dry-run' in args
rel = args[0]
unit = 'musyx/runtime/' + rel
text = None
secs = []
i = 1
while i < len(args):
    if args[i] == '--text':
        text = (int(args[i + 1], 16), int(args[i + 2], 16))
        i += 3
    elif args[i] == '--sec':
        secs.append((args[i + 1], int(args[i + 2], 16), int(args[i + 3], 16)))
        i += 4
    else:
        i += 1


def read(p):
    return open(p, encoding='utf-8', newline='').read()


def write(p, s):
    if not dry:
        open(p, 'w', encoding='utf-8', newline='').write(s)


syms = {}
sym_at = {}
for l in open('config/GKREB2/symbols.txt', encoding='utf-8'):
    m = re.match(r'(\S+) = \.text:0x(\w+); // type:function size:0x(\w+)', l)
    if m:
        a = int(m.group(2), 16)
        syms[m.group(1)] = (a, int(m.group(3), 16))
        sym_at[a] = m.group(1)

# functions of this file from the map
mapped = []
cur = None
for l in open(MAP, encoding='utf-8'):
    m = re.match(r'== (.*)', l)
    if m:
        cur = m.group(1).strip()
        continue
    m = re.match(r'\s+(\w+)\s+\d+ ins -> (0x[0-9a-f]+) (\w+)\s+\d+ ins\s+([\d.]+)', l)
    if m and cur == rel:
        mapped.append((m.group(1), int(m.group(2), 16), m.group(3), float(m.group(4))))

if text is None:
    good = [x for x in mapped if x[3] >= 0.9]
    lo = min(a for _, a, _, _ in good)
    hi_fn = max(good, key=lambda x: x[1])
    text = (lo, hi_fn[1] + syms[hi_fn[2]][1])
lo, hi = text
print('%s: .text %#x-%#x' % (unit, lo, hi))

renames = {}
seen_addr = {}
for name, a, kname, sim in mapped:
    if sim >= 0.9 and lo <= a < hi:
        seen_addr.setdefault(a, []).append((sim, name, kname))
for a, lst in seen_addr.items():
    lst.sort(reverse=True)
    sim, name, kname = lst[0]
    if kname != name:
        renames[kname] = name
for k, v in sorted(renames.items()):
    print('  rename %s -> %s' % (k, v))

# retire Kero units inside the range
sp = read('config/GKREB2/splits.txt')
nl = '\r\n' if '\r\n' in sp else '\n'
blocks = list(re.finditer(r'^(\S[^\r\n]*):\r?\n((?:\t[^\r\n]*\r?\n)*)\r?\n?', sp, re.M))
retire = []
insert_at = None
for b in blocks:
    name = b.group(1)
    if name == 'Sections':
        continue
    t = re.search(r'\.text\s+start:0x(\w+) end:0x(\w+)', b.group(2))
    if not t:
        continue
    s, e = int(t.group(1), 16), int(t.group(2), 16)
    if lo <= s and e <= hi:
        retire.append(b)
        other = [x for x in re.findall(r'\t(\.\w+)\s+start', b.group(2)) if x != '.text']
        print('  retire %s%s' % (name, (' (also has %s)' % ', '.join(other)) if other else ''))
    elif s < hi and e > lo:
        if '--retire-overlapping' not in sys.argv:
            sys.exit('%s overlaps the range partially: %#x-%#x (pass --retire-overlapping)' % (name, s, e))
        retire.append(b)
        print('  retire %s (overlaps: %#x-%#x)' % (name, s, e))
        if s < lo:
            continue
    if s >= hi and insert_at is None:
        insert_at = b.start()

ranges = [('.text', lo, hi)] + secs
ranges.sort(key=lambda r: SECTION_ORDER.index(r[0]))
block = unit + ':' + nl + ''.join('\t%-11s start:0x%08X end:0x%08X%s' % (s, a, b, nl) for s, a, b in ranges) + nl
for b in sorted(retire, key=lambda b: -b.start()):
    if insert_at is not None and b.start() < insert_at:
        insert_at -= b.end() - b.start()
    sp = sp[:b.start()] + sp[b.end():]
sp = sp[:insert_at] + block + sp[insert_at:]

cfg = read('configure.py')
for b in retire:
    src_unit = b.group(1)
    cfg, n = re.subn(r'[ \t]*Object\(\w+, "%s"[^\r\n]*\r?\n' % re.escape(src_unit), '', cfg)
    if not dry and os.path.exists('src/' + src_unit):
        subprocess.run(['git', 'rm', '-qf', 'src/' + src_unit])
anchor = re.search(r'(\s*)Object\(\w+, "musyx/runtime/[^"]+"\),\r?\n(?![ \t]*Object\(\w+, "musyx/)', cfg)
cfg = cfg[:anchor.end()] + '            Object(NonMatching, "%s"),%s' % (unit, '\r\n') + cfg[anchor.end():]

if not dry:
    os.makedirs(os.path.dirname('src/' + unit), exist_ok=True)
    shutil.copy(TTYD_SRC + '/' + rel, 'src/' + unit)
    s = read('src/' + unit).replace('\r\n', '\n').replace('\n', '\r\n')
    write('src/' + unit, s)
write('config/GKREB2/splits.txt', sp)
write('configure.py', cfg)

if renames and not dry:
    pat = re.compile(r'\b(%s)\b' % '|'.join(map(re.escape, renames)))
    st = read('config/GKREB2/symbols.txt')
    write('config/GKREB2/symbols.txt', re.sub(r'^(%s) = ' % '|'.join(map(re.escape, renames)), lambda m: renames[m.group(1)] + ' = ', st, flags=re.M))
    for top in ('src', 'include'):
        for root, _, fs in os.walk(top):
            for f in fs:
                p = os.path.join(root, f)
                if not f.endswith(('.c', '.h')) or p.replace('\\', '/').startswith(('src/musyx', 'include/musyx')):
                    continue
                s = read(p)
                # leave #include paths alone
                t = '\n'.join(l if l.lstrip().startswith('#include') else pat.sub(lambda m: renames[m.group(1)], l) for l in s.split('\n'))
                if t != s:
                    write(p, t)
