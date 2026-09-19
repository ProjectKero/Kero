"""Usage: python tools/pool_extern_scan.py [--all]

Lists src units that declare pool constants (floats, doubles, strings in
.sdata2/.rodata/.sdata) as `extern lbl_XXXXXXXX` instead of writing them as
literals. For each one it shows the symbol's section, which split unit owns
that address, and which other src files also reference it. A constant that
only one unit references, sitting in no unit's split (or in an auto split)
next to that unit's own pool, can become a literal once the unit owns that
range in splits.txt; `ninja build/GKREB2/ok` confirms it. Matching units
only unless --all.
"""
import os, re, sys
from collections import defaultdict

POOL_SECTIONS = ('.sdata2', '.rodata', '.sdata')

syms = {}
for line in open('config/GKREB2/symbols.txt', encoding='utf-8'):
    m = re.match(r'(\S+) = (\.\w+):0x([0-9A-Fa-f]+); // (.*)', line)
    if m:
        syms[m.group(1)] = (m.group(2), int(m.group(3), 16), m.group(4))

splits = []  # (section, start, end, unit)
unit = None
for line in open('config/GKREB2/splits.txt', encoding='utf-8'):
    m = re.match(r'^(\S.*):\s*$', line)
    if m:
        unit = m.group(1)
        continue
    m = re.match(r'\s+(\.\w+)\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)', line)
    if m and unit and unit != 'Sections':
        splits.append((m.group(1), int(m.group(2), 16), int(m.group(3), 16), unit))


def owner(sec, addr):
    for s, a, b, u in splits:
        if s == sec and a <= addr < b:
            return u
    return None


matching = set()
for line in open('configure.py', encoding='utf-8'):
    m = re.search(r'Object\(Matching, "([^"]+)"', line)
    if m:
        matching.add(m.group(1))

decl = re.compile(r'^extern\s+(?:const\s+)?(f32|f64|float|double|char|u8|s8)\s+(lbl_[0-9A-F]{8})\b', re.M)
refs = defaultdict(set)
units = {}
for root, _, files in os.walk('src'):
    for f in files:
        if not f.endswith('.c'):
            continue
        p = os.path.join(root, f).replace('\\', '/')
        rel = p[4:]
        text = open(p, encoding='latin-1').read()
        for n in set(re.findall(r'\blbl_[0-9A-F]{8}\b', text)):
            refs[n].add(rel)
        found = [(t, n) for t, n in decl.findall(text) if n in syms and syms[n][0] in POOL_SECTIONS]
        if found:
            units[rel] = found

show_all = '--all' in sys.argv
total = 0
for rel in sorted(units):
    if not show_all and rel not in matching:
        continue
    print(rel, '(Matching)' if rel in matching else '')
    for t, n in units[rel]:
        sec, addr, _ = syms[n]
        others = sorted(refs[n] - {rel})
        print('   %-8s %-14s %-8s owner=%-40s others=%s' % (t, n, sec, owner(sec, addr), ','.join(others) or '-'))
        total += 1
print('total extern pool constants:', total)
