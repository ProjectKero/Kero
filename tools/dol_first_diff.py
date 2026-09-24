"""Usage: python tools/dol_first_diff.py [--all]

Compares build/GKREB2/main.dol against orig/GKREB2/sys/main.dol section by
section and, for the first differing word in each DOL section, names the
object that owns that address in build/GKREB2/main.elf.MAP (build with
`python configure.py --map`). --all lists every differing object instead of
just the first per section. The DOL only matches (`ninja build/GKREB2/ok`)
once every section is identical.
"""
import re, struct, sys

ours = open('build/GKREB2/main.dol', 'rb').read()
retail = open('orig/GKREB2/sys/main.dol', 'rb').read()


def header(d):
    return (struct.unpack('>18I', d[0:72]), struct.unpack('>18I', d[0x48:0x90]), struct.unpack('>18I', d[0x90:0xD8]))


# map: (start, size, section, object) for each object-level line (alignment column == 1)
objs = []
sec = None
for line in open('build/GKREB2/main.elf.MAP', encoding='latin-1'):
    m = re.match(r'^(\.\w+) section layout', line)
    if m:
        sec = m.group(1)
        continue
    # the file-offset column is absent in some mwld versions' maps
    m = re.match(r'^\s+[0-9a-f]{8} ([0-9a-f]{6}) ([0-9a-f]{8})(?: [0-9a-f]{8})?\s+1 (\S+)\s+(\S+)', line)
    if m and sec:
        objs.append((int(m.group(2), 16), int(m.group(1), 16), sec, m.group(4)))
objs.sort()


def owner(addr):
    best = None
    for start, size, s, o in objs:
        if start <= addr < start + max(size, 1):
            best = (s, o, start)
        if start > addr:
            break
    return best


(oo, oa, os_), (ro, ra, rs) = header(ours), header(retail)
show_all = '--all' in sys.argv
total = 0
for i in range(18):
    if not (os_[i] or rs[i]):
        continue
    a = ours[oo[i]:oo[i] + os_[i]]
    b = retail[ro[i]:ro[i] + rs[i]]
    diffs = [j for j in range(0, min(len(a), len(b)), 4) if a[j:j + 4] != b[j:j + 4]]
    total += len(diffs) + (1 if os_[i] != rs[i] else 0)
    status = 'size %#x vs retail %#x' % (os_[i], rs[i]) if os_[i] != rs[i] else 'size ok'
    print('section %2d @%#010x: %6d differing words, %s' % (i, oa[i], len(diffs), status))
    seen = []
    for j in diffs:
        addr = oa[i] + j
        o = owner(addr)
        key = o[1] if o else '?'
        if key in seen:
            continue
        seen.append(key)
        print('    first diff %#010x ours=%s retail=%s in %s' % (addr, a[j:j + 4].hex(), b[j:j + 4].hex(), o))
        if not show_all:
            break
print('TOTAL differing words: %d' % total)
