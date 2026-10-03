"""List NonMatching functions whose float comparisons differ in kind from retail's.

python tools/float_compare_scan.py

Counts, per function, three instructions in retail's object and ours:
cror (MWCC's `>=`/`<=` on floats), fcmpu (`==`/`!=`) and fcmpo (ordered
compares). A difference usually means a comparison written with the
wrong operator:

- retail fcmpo + cror where ours has fcmpu: `==` that should be `>=`/`<=`
  (often a real bug; TickAimCurve's events tested `t == 1.0f`)
- ours has a cror retail lacks: retail wrote `!(x > k)` or swapped the
  branches (`if (x < k) B else A`)
- an fcmpo count difference: a comparison missing or extra

Only units built from game source (main/game/*) are scanned.
"""
import json
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(__file__))
import elfutil  # noqa: E402


def counts(code):
    cror = fcmpu = fcmpo = 0
    for i in range(0, len(code) - 3, 4):
        w = struct.unpack('>I', code[i:i + 4])[0]
        op, xo = w >> 26, (w >> 1) & 0x3FF
        cror += op == 19 and xo == 449
        fcmpu += op == 63 and xo == 0
        fcmpo += op == 63 and xo == 32
    return cror, fcmpu, fcmpo


def code_of(path, name):
    b = elfutil.raw_symbol_bytes(path, name)
    return b[0] if isinstance(b, tuple) else b


def main():
    report = json.load(open('build/GKREB2/report.json'))
    rows = []
    for unit in report['units']:
        if not unit['name'].startswith('main/game/'):
            continue
        rel = unit['name'][len('main/'):]
        ours, retail = 'build/GKREB2/src/%s.o' % rel, 'build/GKREB2/obj/%s.o' % rel
        if not (os.path.exists(ours) and os.path.exists(retail)):
            continue
        for f in unit.get('functions', []):
            pct = f.get('fuzzy_match_percent') or 0
            if pct >= 100:
                continue
            try:
                a, b = code_of(retail, f['name']), code_of(ours, f['name'])
            except Exception:
                continue
            if a is None or b is None:
                continue
            ca, cb = counts(a), counts(b)
            if ca != cb:
                rows.append((pct, f['name'], ca, cb, rel))
    print('fuzzy  function  retail(cror, fcmpu, fcmpo)  ours')
    for pct, name, ca, cb, rel in sorted(rows):
        print('%6.2f %-44s %-12s %-12s %s' % (pct, name, ca, cb, rel))


if __name__ == '__main__':
    main()
