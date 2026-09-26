#!/usr/bin/env python3
"""For every auto-split data range (a dtk auto_* unit), list which claimed
units' code references it, using the relocations in the split objects under
build/GKREB2/obj. A range referenced only by library units (dolphin/, MSL/,
Runtime.PPCEABI.H/, TRK_MINNOW_DOLPHIN/, musyx/, zlib/, OdemuExi2/) is
library data waiting for a claim.

    python tools/auto_data_owners.py
"""
import glob
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
from elfutil import read_elf_sections, get_str  # noqa: E402

LIB = ('dolphin/', 'MSL/', 'Runtime.PPCEABI.H/', 'TRK_MINNOW_DOLPHIN/', 'musyx/', 'zlib/', 'OdemuExi2/', 'amcstubs/')


def symbols_txt():
    """name -> address, from config/GKREB2/symbols.txt."""
    out = {}
    for line in open(os.path.join(ROOT, 'config', 'GKREB2', 'symbols.txt'), encoding='utf-8'):
        m = re.match(r'(\S+) = \.\w+:0x([0-9A-F]+);', line)
        if m:
            out.setdefault(m.group(1), int(m.group(2), 16))
    return out


def current_auto_units():
    """Auto units of the current split (stale auto_*.o files from earlier
    splits linger in build/GKREB2/obj), taken from report.json."""
    import json
    rep = json.load(open(os.path.join(ROOT, 'build', 'GKREB2', 'report.json')))
    return {u['name'][len('main/'):] for u in rep['units'] if u['name'].startswith('main/auto_')}


def auto_ranges():
    ranges = []
    current = current_auto_units()
    for path in glob.glob(os.path.join(ROOT, 'build', 'GKREB2', 'obj', 'auto_*.o')):
        if os.path.basename(path)[:-2] not in current:
            continue
        m = re.match(r'auto_\d+_([0-9A-F]{8})_(\w+)\.o$', os.path.basename(path))
        if not m or m.group(2) in ('text', 'init'):
            continue
        d = open(path, 'rb').read()
        secs, sh = read_elf_sections(d)
        size = sum(s[3] for s in secs if get_str(d, s[0], sh).lstrip('.') == m.group(2))
        start = int(m.group(1), 16)
        ranges.append((start, start + size, os.path.basename(path)[:-2]))
    return sorted(ranges)


def referenced_names(path):
    d = open(path, 'rb').read()
    secs, sh = read_elf_sections(d)
    symtab = [s for s in secs if s[1] == 2]
    if not symtab:
        return set()
    st = symtab[0]
    stro = secs[st[4]][2]
    names = []
    for i in range(st[3] // 16):
        no = struct.unpack('>I', d[st[2] + i * 16:st[2] + i * 16 + 4])[0]
        names.append(get_str(d, no, stro))
    out = set()
    for s in secs:
        if s[1] == 4:  # SHT_RELA
            for off in range(s[2], s[2] + s[3], 12):
                info = struct.unpack('>I', d[off + 4:off + 8])[0]
                out.add(names[info >> 8])
    return out


def main():
    addr = symbols_txt()
    ranges = auto_ranges()
    users = {r[2]: set() for r in ranges}
    base = os.path.join(ROOT, 'build', 'GKREB2', 'obj')
    for path in glob.glob(os.path.join(base, '**', '*.o'), recursive=True):
        unit = os.path.relpath(path, base).replace('\\', '/')[:-2]
        if unit.startswith('auto_'):
            continue
        for n in referenced_names(path):
            a = addr.get(n)
            if a is None:
                continue
            for lo, hi, name in ranges:
                if lo <= a < hi:
                    users[name].add(unit)
    for lo, hi, name in ranges:
        u = users[name]
        lib = sorted(x for x in u if x.startswith(LIB))
        game = sorted(x for x in u if not x.startswith(LIB))
        tag = 'LIBRARY-ONLY' if lib and not game else ('mixed' if lib else '')
        print(f'{name:32} 0x{hi - lo:05X} {tag:12} lib={lib[:4]} game={len(game)}')


if __name__ == '__main__':
    main()
