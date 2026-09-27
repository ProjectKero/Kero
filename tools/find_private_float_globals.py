"""Usage: python tools/find_private_float_globals.py [--min-fuzzy N]

Lists extern float/double constants declared in src/ that live in .sdata2
and are referenced by exactly one retail object. Those are usually that
unit's own pool literals (`1.0f`, `0.5f`, ...) written as globals, and
turning them back into literals often fixes float scheduling (a global load
can't move past stores the way a constant can). For each, prints the
value, the owning unit, and that unit's NonMatching functions at or above
--min-fuzzy (default 90). Needs a current build and report.json.
"""
import glob
import json
import os
import re
import struct
import sys
from collections import defaultdict


def sdata2_symbols():
    syms = {}
    for line in open('config/GKREB2/symbols.txt', encoding='latin-1'):
        m = re.match(r'(\w+) = \.sdata2:0x([0-9A-Fa-f]+); // type:object size:0x([0-9A-Fa-f]+)', line)
        if m:
            syms[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))
    return syms


def values():
    """Symbol -> float value text, from dtk's .sdata2 asm."""
    vals = {}
    for f in glob.glob('build/GKREB2/asm/**/*.s', recursive=True):
        text = open(f, encoding='latin-1').read()
        for m in re.finditer(r'^\.obj (\w+), \w+\n(.*?)^\.endobj', text, re.S | re.M):
            body = m.group(2)
            fm = re.search(r'\.(float|double) (\S+)', body)
            if fm:
                vals[m.group(1)] = '%s %s' % (fm.group(1), fm.group(2))
            else:
                wm = re.search(r'\.4byte 0x([0-9A-Fa-f]{8})', body)
                if wm:
                    vals[m.group(1)] = 'float %g' % struct.unpack('>f', bytes.fromhex(wm.group(1)))[0]
    return vals


def main():
    min_fuzzy = 90.0
    if '--min-fuzzy' in sys.argv:
        min_fuzzy = float(sys.argv[sys.argv.index('--min-fuzzy') + 1])
    syms = sdata2_symbols()
    refs = defaultdict(set)
    for f in glob.glob('build/GKREB2/asm/**/*.s', recursive=True):
        if 'sdata2' in os.path.basename(f):
            continue
        unit = os.path.relpath(f, 'build/GKREB2/asm').replace('\\', '/')[:-2]
        for m in re.finditer(r'\b(\w+)@sda21', open(f, encoding='latin-1').read()):
            if m.group(1) in syms:
                refs[m.group(1)].add(unit)
    declared = defaultdict(set)
    for f in glob.glob('src/**/*.c', recursive=True):
        text = open(f, encoding='latin-1').read()
        for m in re.finditer(r'^extern\s+(?:const\s+)?(?:f32|f64|float|double)\s+(\w+)\s*;', text, re.M):
            if m.group(1) in syms:
                declared[m.group(1)].add(os.path.relpath(f, 'src').replace('\\', '/')[:-2])
    report = json.load(open('build/GKREB2/report.json'))
    funcs = {}
    for u in report['units']:
        funcs[u['name'][len('main/'):]] = [(f['name'], f.get('fuzzy_match_percent', 0))
                                          for f in u.get('functions', [])]
    vals = values()
    rows = []
    for sym, units in declared.items():
        owners = refs.get(sym, set())
        if len(owners) != 1:
            continue
        owner = next(iter(owners))
        near = [(n, fm) for n, fm in funcs.get(owner, []) if min_fuzzy <= fm < 100]
        if not near:
            continue
        rows.append((owner, sym, vals.get(sym, '?'), near))
    for owner, sym, val, near in sorted(rows):
        print('%-45s %-22s %-18s %s' % (owner, sym, val,
                                        ', '.join('%s %.2f' % x for x in near)))


if __name__ == '__main__':
    main()
