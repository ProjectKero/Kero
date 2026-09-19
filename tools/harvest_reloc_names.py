"""Usage: python tools/harvest_reloc_names.py <unit-prefix> [--apply]
   e.g. python tools/harvest_reloc_names.py musyx/runtime --apply

For every function in src units under <unit-prefix>, rawdiffs retail
(build/GKREB2/obj) against ours (build/GKREB2/src) and collects
relocations where retail targets a placeholder symbol (lbl_/fn_/jumptable_
or an old hand-given name) and our source targets a real name with the
same relocation type. A placeholder that maps to exactly one real name
across all functions is a rename candidate; --apply runs
tools/rename_symbols.py with them. Anonymous pool/string symbols (@N) are
skipped: those need the unit to own its pool instead.
"""
import os, re, subprocess, sys
from collections import defaultdict

prefix = sys.argv[1].rstrip('/')
apply = '--apply' in sys.argv

sys.path.insert(0, 'tools')
from elfutil import read_elf_sections, get_str  # noqa: E402
import struct


def text_functions(path):
    d = open(path, 'rb').read()
    secs, sh = read_elf_sections(d)
    names = [get_str(d, s[0], sh) for s in secs]
    st = [s for s in secs if s[1] == 2][0]
    stro = secs[st[4]][2]
    out = []
    for i in range(st[3] // 16):
        no, val, sz, info, oth, shn = struct.unpack('>IIIBBH', d[st[2] + i * 16:st[2] + i * 16 + 16])
        if info & 0xF == 2 and 0 < shn < len(names) and names[shn] == '.text':
            out.append(get_str(d, no, stro))
    return out


cands = defaultdict(set)
for root, _, files in os.walk('build/GKREB2/src/' + prefix):
    for f in files:
        if not f.endswith('.o'):
            continue
        src = os.path.join(root, f).replace(os.sep, '/')
        obj = src.replace('build/GKREB2/src/', 'build/GKREB2/obj/')
        if not os.path.exists(obj):
            continue
        funcs = text_functions(src)
        for fn in funcs:
            r = subprocess.run(['python', 'tools/elfutil.py', 'rawdiff', obj, src, fn], capture_output=True, text=True).stdout
            for m in re.finditer(r"relocation differs: target=\[\('([^']+)', (\d+), (-?\d+)\)\] base=\[\('([^']+)', (\d+), (-?\d+)\)\]", r):
                t, tt, to, b, bt, bo = m.groups()
                if tt != bt or to != bo or b.startswith('@') or t == b:
                    continue
                cands[t].add(b)

renames = {}
for t, bs in sorted(cands.items()):
    if len(bs) == 1:
        renames[t] = next(iter(bs))
        print('%s=%s' % (t, renames[t]))
    else:
        print('# ambiguous %s -> %s' % (t, sorted(bs)))
if apply and renames:
    subprocess.run(['python', 'tools/rename_symbols.py'] + ['%s=%s' % kv for kv in renames.items()])
