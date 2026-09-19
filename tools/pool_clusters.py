"""Usage: python tools/pool_clusters.py

Groups src units that reference the same .sdata2/.sdata pool constant. MWCC
pools constants per translation unit, so units sharing one are fragments
of one original TU. For each cluster it prints the units in .text address
order, flags whether any OTHER src unit sits between them (a clean merge
needs none; auto-split gaps are fine), and lists the shared constants.
Merge a clean cluster with tools/merge_split_unit.py, then turn its pool
into literals with tools/literalize_pool.py.
"""
import os, re
from collections import defaultdict

syms = {}
for line in open('config/GKREB2/symbols.txt', encoding='utf-8'):
    m = re.match(r'(\S+) = (\.\w+):0x([0-9A-Fa-f]+);', line)
    if m:
        syms[m.group(1)] = (m.group(2), int(m.group(3), 16))

text_ranges = defaultdict(list)
unit = None
for line in open('config/GKREB2/splits.txt', encoding='utf-8'):
    m = re.match(r'^(\S.*)\.c:\s*$', line)
    if m:
        unit = m.group(1)
        continue
    m = re.match(r'\s+\.text\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)', line)
    if m and unit:
        text_ranges[unit].append((int(m.group(1), 16), int(m.group(2), 16)))

matching = set()
for line in open('configure.py', encoding='utf-8'):
    m = re.search(r'Object\((Matching|NonMatching), "([^"]+)\.c"', line)
    if m and m.group(1) == 'Matching':
        matching.add(m.group(2))

uses = defaultdict(set)  # const -> units
for root, _, files in os.walk('src'):
    for f in files:
        if not f.endswith('.c'):
            continue
        rel = os.path.join(root, f).replace('\\', '/')[4:-2]
        if 'sweep_data' in rel:
            continue
        text = open(os.path.join(root, f), encoding='latin-1').read()
        for n in set(re.findall(r'\blbl_[0-9A-F]{8}\b|\bk[A-Z]\w+\b', text)):
            if n in syms and syms[n][0] in ('.sdata2', '.sdata'):
                uses[n].add(rel)

parent = {}


def find(x):
    while parent.setdefault(x, x) != x:
        x = parent[x]
    return x


for n, us in uses.items():
    us = [u for u in us if u in text_ranges]
    for u in us[1:]:
        parent[find(u)] = find(us[0])

clusters = defaultdict(set)
for n, us in uses.items():
    for u in us:
        if u in text_ranges:
            clusters[find(u)].add(u)

all_starts = sorted((r[0], r[1], u) for u, rs in text_ranges.items() for r in rs)
out = []
for root, us in clusters.items():
    if len(us) < 2:
        continue
    rs = sorted((r[0], r[1], u) for u in us for r in text_ranges[u])
    lo, hi = rs[0][0], rs[-1][1]
    between = [u for a, b, u in all_starts if lo <= a < hi and u not in us]
    shared = sorted(n for n, s in uses.items() if len(s & us) >= 2)
    out.append((len(between), lo, rs, between, shared))
for nb, lo, rs, between, shared in sorted(out):
    print('%s cluster @%#x: %d units, %d other units between' % ('CLEAN' if not between else 'split', lo, len(rs), nb))
    for a, b, u in rs:
        print('    %#010x-%#010x %s%s' % (a, b, u, ' (Matching)' if u in matching else ''))
    if between:
        print('    between:', ', '.join(between[:6]) + (' ...' if len(between) > 6 else ''))
    print('    shared:', ' '.join(shared[:8]) + (' ...' if len(shared) > 8 else ''))
