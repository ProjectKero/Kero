#!/usr/bin/env python3
"""Find conditional branches that skip a different amount of code than
retail's: control-flow bugs the fuzzy match percentage barely sees.

    python tools/branch_diff.py [--unit SUBSTR] [--func NAME]

objdiff's fuzzy score charges a different branch target about as little as
a different operand, so a statement on the wrong side of an `if` (the
sparkle glow ticks' follow copy, fixed in f4764ef1: 99.81% while reading
through 1.0f every frame) scores nearly 100.

For every function below 100% whose byte length equals retail's, this
lists the conditional branches (bc, opcode 16) in order on both sides and
reports the pairs whose jump distance differs. Equal length means the two
bodies line up instruction for instruction except for scheduling, so a
different distance is a different block being skipped. The printout gives
both instructions with their targets.
"""
import contextlib
import io
import json
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(__file__))
from elfutil import disasm, raw_symbol_bytes  # noqa: E402


def cond_branches(code):
    out = []
    for i in range(0, len(code) - 3, 4):
        w = struct.unpack('>I', code[i:i + 4])[0]
        if w >> 26 == 16 and not (w & 1):            # bc without link
            bd = w & 0xFFFC
            if bd & 0x8000:
                bd -= 0x10000
            out.append((i, bd))
    return out


def text_of(code):
    out = io.StringIO()
    with contextlib.redirect_stdout(out):
        disasm(code, 0)
    lines = {}
    for line in out.getvalue().splitlines():
        addr, rest = line.split(':', 1)
        parts = rest.strip().split(None, 1)
        lines[int(addr, 16)] = parts[1] if len(parts) > 1 else parts[0]
    return lines


def main():
    args = sys.argv[1:]
    unit_filter = args[args.index('--unit') + 1] if '--unit' in args else None
    func_filter = args[args.index('--func') + 1] if '--func' in args else None
    rep = json.load(open('build/GKREB2/report.json'))
    found = 0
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
            pct = f.get('fuzzy_match_percent', 0)
            if func_filter and f['name'] != func_filter:
                continue
            if pct >= 100.0 and not func_filter:
                continue
            try:
                t, _, _ = raw_symbol_bytes(target_o, f['name'])
                b, _, _ = raw_symbol_bytes(base_o, f['name'])
            except Exception:
                continue
            if len(t) != len(b):
                continue
            tb, bb = cond_branches(t), cond_branches(b)
            if len(tb) != len(bb):
                print('%s %s  %.2f%%  branch count %d vs %d' % (rel, f['name'], pct, len(tb), len(bb)))
                found += 1
                continue
            diffs = [(x, y) for x, y in zip(tb, bb) if x[1] != y[1]]
            if not diffs:
                continue
            found += 1
            print('%s %s  %.2f%%  %d branch(es) differ' % (rel, f['name'], pct, len(diffs)))
            tt, bt = text_of(t), text_of(b)
            for (ti, td), (bi, bd) in diffs:
                print('  retail @0x%-4x %-28s -> 0x%x' % (ti, tt.get(ti, '?'), ti + td))
                print('  ours   @0x%-4x %-28s -> 0x%x' % (bi, bt.get(bi, '?'), bi + bd))
            print()
    print('%d functions' % found, file=sys.stderr)


if __name__ == '__main__':
    main()
