#!/usr/bin/env python3
"""Find loads/stores whose offset differs from retail's: real bugs the
fuzzy match percentage cannot see.

    python tools/displacement_diff.py [--unit SUBSTR] [--func NAME]

objdiff's fuzzy score compares instruction mnemonics, so `lwz r3, 0x1E0(r3)`
scores the same as retail's `lwz r3, 0x14(r3)`. Such a difference is almost
always a wrong field, wrong pointer arithmetic on a retyped pointer, or a
wrong struct layout - code that reads or writes the wrong memory.

For every function below 100% in build/GKREB2/report.json, this collects
the D-form loads/stores (lwz..stfdu, lmw/stmw, psq_l/psq_st) of retail and
of our object as (opcode, displacement) pairs - skipping words that carry a
relocation (small-data and @l displacements come from relocations) and stack
accesses through r1 (frame layout differs legitimately) - and reports pairs
that only one side has. Reordering cancels out; what remains is an offset
retail never touches (ours-only) or one we never touch (retail-only).
"""
import json
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(__file__))
from elfutil import raw_symbol_bytes, read_relocations  # noqa: E402

DFORM = set(range(32, 56)) | {46, 47}           # lwz .. stfdu, lmw, stmw
PSQ = {56, 57, 60, 61}                          # psq_l, psq_lu, psq_st, psq_stu
NAMES = {32: 'lwz', 33: 'lwzu', 34: 'lbz', 35: 'lbzu', 36: 'stw', 37: 'stwu', 38: 'stb', 39: 'stbu',
         40: 'lhz', 41: 'lhzu', 42: 'lha', 43: 'lhau', 44: 'sth', 45: 'sthu', 46: 'lmw', 47: 'stmw',
         48: 'lfs', 49: 'lfsu', 50: 'lfd', 51: 'lfdu', 52: 'stfs', 53: 'stfsu', 54: 'stfd', 55: 'stfdu',
         56: 'psq_l', 57: 'psq_lu', 60: 'psq_st', 61: 'psq_stu'}


def words(code):
    return [struct.unpack('>I', code[i:i + 4])[0] for i in range(0, len(code) - 3, 4)]


def disp(w):
    op = w >> 26
    if op in PSQ:
        d = w & 0xFFF
        return d - 0x1000 if d & 0x800 else d
    d = w & 0xFFFF
    return d - 0x10000 if d & 0x8000 else d


def base_reg(w):
    return (w >> 16) & 31


def accesses(code, rel, val):
    """Counter of (op, disp) for unrelocated, non-stack loads/stores."""
    from collections import Counter
    c = Counter()
    for i, w in enumerate(words(code)):
        op = w >> 26
        if (op in DFORM or op in PSQ) and i * 4 not in rel and base_reg(w) != 1:
            c[(NAMES.get(op, str(op)), disp(w))] += 1
    return c


def scan(target_o, base_o, func):
    """(op, disp, retail count, our count) for every access whose count
    differs: offsets only one side uses. Reordering cancels out."""
    try:
        t, tsh, tval = raw_symbol_bytes(target_o, func)
        b, bsh, bval = raw_symbol_bytes(base_o, func)
    except Exception:
        return []
    trel = {o - tval for o in read_relocations(target_o, tsh) if tval <= o < tval + len(t)}
    brel = {o - bval for o in read_relocations(base_o, bsh) if bval <= o < bval + len(b)}
    tc, bc = accesses(t, trel, tval), accesses(b, brel, bval)
    out = []
    for key in sorted(set(tc) | set(bc)):
        if tc[key] != bc[key]:
            # only report offsets one side never uses: count changes on a
            # shared offset are usually CSE/reload differences
            if tc[key] == 0 or bc[key] == 0:
                out.append((key[0], key[1], tc[key], bc[key]))
    return out


def main():
    unit_filter = None
    func_filter = None
    args = sys.argv[1:]
    if '--unit' in args:
        unit_filter = args[args.index('--unit') + 1]
    if '--func' in args:
        func_filter = args[args.index('--func') + 1]
    rep = json.load(open('build/GKREB2/report.json'))
    total = 0
    for u in rep['units']:
        name = u['name']
        if unit_filter and unit_filter not in name:
            continue
        rel = name.split('/', 1)[1]
        target_o = 'build/GKREB2/obj/%s.o' % rel
        base_o = 'build/GKREB2/src/%s.o' % rel
        if not (os.path.exists(target_o) and os.path.exists(base_o)):
            continue
        for f in u.get('functions', []):
            if func_filter and f['name'] != func_filter:
                continue
            if f.get('fuzzy_match_percent', 0) >= 100.0 and not func_filter:
                continue
            hits = scan(target_o, base_o, f['name'])
            for op, d, tn, bn in hits:
                side = 'retail-only' if bn == 0 else 'ours-only'
                print('%s %s %s %s %s' % (rel, f['name'], side, op, hex(d)))
            total += len(hits)
    print('total', total, file=sys.stderr)


if __name__ == '__main__':
    main()
