"""Usage: python tools/musyx_map_renames.py [--apply] [--min 0.85]

Proposes symbols.txt renames from the MusyX maps (build/musyx_map_2.0.1.txt
and build/musyx_map_axio_2.0.1.txt): a MusyX function name and a Kero
address pair up when each is the other's best match at >= --min similarity,
the name isn't in symbols.txt yet, and the address's current name isn't
already a MusyX name (so correct names are never overwritten). --apply
runs tools/rename_symbols.py.
"""
import os, re, subprocess, sys

minsim = float(sys.argv[sys.argv.index('--min') + 1]) if '--min' in sys.argv else 0.85
musyx_names = set()
for root, _, fs in os.walk('src/musyx'):
    for f in fs:
        musyx_names |= set(re.findall(r'\b[A-Za-z_]\w*\b', open(os.path.join(root, f), encoding='latin-1').read()))

cur = {}
names = set()
for l in open('config/GKREB2/symbols.txt', encoding='utf-8'):
    m = re.match(r'(\S+) = \.text:0x(\w+);', l)
    if m:
        cur[int(m.group(2), 16)] = m.group(1)
    m = re.match(r'(\S+) = ', l)
    if m:
        names.add(m.group(1))

pairs = []
for fn in ('build/musyx_map_2.0.1.txt', 'build/musyx_map_axio_2.0.1.txt'):
    if not os.path.exists(fn):
        continue
    for l in open(fn, encoding='utf-8'):
        m = re.match(r'\s+(\w+)\s+\d+ ins -> (0x[0-9a-f]+) (\w+)\s+\d+ ins\s+([\d.]+)', l)
        if m:
            pairs.append((float(m.group(4)), m.group(1), int(m.group(2), 16)))

best_for_name, best_for_addr = {}, {}
for sim, name, a in pairs:
    if sim > best_for_name.get(name, (0,))[0]:
        best_for_name[name] = (sim, a)
    if sim > best_for_addr.get(a, (0,))[0] or (sim == best_for_addr.get(a, (0,))[0] and name != best_for_addr[a][1]):
        best_for_addr[a] = (sim, name) if sim > best_for_addr.get(a, (0,))[0] else (sim, None)

ren = {}
for name, (sim, a) in best_for_name.items():
    if sim < minsim or name in names or a not in cur:
        continue
    if best_for_addr.get(a, (0, None))[1] != name:
        continue
    old = cur[a]
    if old in musyx_names:
        continue
    ren[old] = name
for o, n in sorted(ren.items()):
    print('%s=%s' % (o, n))
if '--apply' in sys.argv and ren:
    subprocess.run(['python', 'tools/rename_symbols.py'] + ['%s=%s' % kv for kv in ren.items()])
