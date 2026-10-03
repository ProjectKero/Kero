"""List functions whose retail prologue realigns the stack frame and ours
does not (or the reverse).

MWCC realigns the frame (clrlwi r11, r1, 28 / subfic / stwux) when a local
is 16-byte aligned, which in this game means an AlignedMtx44. A function
retail realigns but we don't usually wants one of its Mtx44 locals to be
an AlignedMtx44. Reads build/GKREB2/report.json and the obj/ (retail) and
src/ (ours) objects; run `ninja build/GKREB2/report.json` first.

    python tools/scan_aligned_frames.py
"""
import json
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
from elfutil import raw_symbol_bytes  # noqa: E402

CLRLWI_R11_R1_28 = bytes.fromhex('542b073e')


def first_word(path, name):
    data = raw_symbol_bytes(path, name)
    if isinstance(data, tuple):
        data = data[0]
    return data[:4] if data else None


def main():
    report = json.load(open('build/GKREB2/report.json'))
    for unit in report['units']:
        if not unit['name'].startswith('main/'):
            continue
        rel = unit['name'][len('main/'):]
        target = 'build/GKREB2/obj/%s.o' % rel
        base = 'build/GKREB2/src/%s.o' % rel
        if not (os.path.exists(target) and os.path.exists(base)):
            continue
        for func in unit.get('functions', []):
            if (func.get('fuzzy_match_percent') or 0) >= 100:
                continue
            try:
                t = first_word(target, func['name'])
                b = first_word(base, func['name'])
            except Exception:
                continue
            if t is None or b is None:
                continue
            if (t == CLRLWI_R11_R1_28) != (b == CLRLWI_R11_R1_28):
                print('%-40s %-40s retail %s, ours %s' % (
                    func['name'], rel,
                    'realigns' if t == CLRLWI_R11_R1_28 else 'plain',
                    'realigns' if b == CLRLWI_R11_R1_28 else 'plain'))


if __name__ == '__main__':
    main()
