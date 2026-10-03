#!/usr/bin/env python3
"""Find loads/stores whose offset differs from retail's: real bugs the
fuzzy match percentage barely sees.

    python tools/displacement_diff.py [--unit SUBSTR] [--func NAME]
                                      [--all] [--summary]

objdiff's fuzzy score charges an operand mismatch about 1/100 of a wrong
instruction, so `lwz r3, 0x1E0(r3)` scores almost like retail's
`lwz r3, 0x14(r3)`. Such a difference is usually a wrong field, pointer
arithmetic on a retyped pointer, or a wrong struct layout - code that
touches the wrong memory.

For every function below 100% in build/GKREB2/report.json this collects
the D-form loads/stores (lwz..stfdu, lmw/stmw, psq_l/psq_st) of retail and
of our object by access kind and width (lwz and lfs both read 4 bytes) and
displacement - skipping words that carry a relocation (small-data and @l
displacements come from relocations) and stack accesses through r1 - and
keeps the (kind, offset) pairs only one side uses. Reordering cancels out.

One-sided offsets that pair up with the other side's by one common delta
(the PlayerState +0x14 base, a loop pointer started elsewhere) or that form a
run of 4+ evenly spaced offsets (an unrolled loop where the other side walks
a pointer) are counted as shifted/strided: usually benign. The rest,
UNPAIRED, are the ones to read first.

Output, one block per function, most unpaired offsets first:

    game/Foo FooFunc  92.78%  unpaired 2  shifted 4 (+20)
      retail-only load4 +0x14     @0x2c   lwz r3, 0x14(r3)
      ours-only   load4 +0x1e0    @0x2c   lwz r3, 0x1e0(r3)

--all also prints the shifted ones; --summary prints one line per
function.
"""
import contextlib
import io
import json
import os
import struct
import sys
from collections import Counter, defaultdict

sys.path.insert(0, os.path.dirname(__file__))
from elfutil import disasm, raw_symbol_bytes, read_relocations  # noqa: E402

DFORM = set(range(32, 56))                      # lwz .. stfdu, lmw (46), stmw (47)
PSQ = {56, 57, 60, 61}                          # psq_l, psq_lu, psq_st, psq_stu

# lwz and lfs read the same 4 bytes (a word copy of a float field is not a
# different field): compare by access kind and width
KIND = {32: 'load4', 33: 'load4', 48: 'load4', 49: 'load4', 34: 'load1', 35: 'load1',
        40: 'load2', 41: 'load2', 42: 'load2', 43: 'load2', 50: 'load8', 51: 'load8',
        36: 'store4', 37: 'store4', 52: 'store4', 53: 'store4', 38: 'store1', 39: 'store1',
        44: 'store2', 45: 'store2', 54: 'store8', 55: 'store8',
        56: 'psq_l', 57: 'psq_l', 60: 'psq_st', 61: 'psq_st', 46: 'lmw', 47: 'stmw'}


def words(code):
    return [struct.unpack('>I', code[i:i + 4])[0] for i in range(0, len(code) - 3, 4)]


def disp(w):
    if (w >> 26) in PSQ:
        d = w & 0xFFF
        return d - 0x1000 if d & 0x800 else d
    d = w & 0xFFFF
    return d - 0x10000 if d & 0x8000 else d


def base_reg(w):
    return (w >> 16) & 31


def text_of(code):
    """Instruction text by byte offset."""
    out = io.StringIO()
    with contextlib.redirect_stdout(out):
        disasm(code, 0)
    lines = {}
    for line in out.getvalue().splitlines():
        addr, rest = line.split(':', 1)
        lines[int(addr, 16)] = rest.strip().split(None, 1)[1] if ' ' in rest.strip() else rest.strip()
    return lines


def accesses(code, rel):
    """{(kind, disp): [byte offsets]} for unrelocated, non-stack loads/stores."""
    c = defaultdict(list)
    for i, w in enumerate(words(code)):
        op = w >> 26
        if (op in DFORM or op in PSQ) and i * 4 not in rel and base_reg(w) != 1:
            c[(KIND[op], disp(w))].append(i * 4)
    return c


def scan(target_o, base_o, func):
    """(retail-only, ours-only): {(kind, disp): [offsets]} plus both texts."""
    try:
        t, tsh, tval = raw_symbol_bytes(target_o, func)
        b, bsh, bval = raw_symbol_bytes(base_o, func)
    except Exception:
        return None
    trel = {o - tval for o in read_relocations(target_o, tsh) if tval <= o < tval + len(t)}
    brel = {o - bval for o in read_relocations(base_o, bsh) if bval <= o < bval + len(b)}
    ta, ba = accesses(t, trel), accesses(b, brel)
    retail_only = {k: v for k, v in ta.items() if k not in ba}
    ours_only = {k: v for k, v in ba.items() if k not in ta}
    if not retail_only and not ours_only:
        return None
    return retail_only, ours_only, t, b


def pair_shifts(retail_only, ours_only):
    """Find the delta that pairs the most one-sided offsets of the same kind;
    return (delta, set of paired retail keys, set of paired our keys)."""
    deltas = Counter()
    for (kr, dr) in retail_only:
        for (ko, do) in ours_only:
            if kr == ko and do != dr:
                deltas[do - dr] += 1
    if not deltas:
        return None, set(), set()
    delta, n = deltas.most_common(1)[0]
    # one pair is enough for the PlayerState +0x14 base (the per-player
    # records start 0x14 into LevelData, and a pointer to the record folds
    # that into the displacement differently from retail's indexing)
    if n < 2 and abs(delta) != 0x14:
        return None, set(), set()
    pr, po = set(), set()
    for (kr, dr) in retail_only:
        if (kr, dr + delta) in ours_only:
            pr.add((kr, dr))
            po.add((kr, dr + delta))
    return delta, pr, po


def stride_runs(keys):
    """Keys belonging to runs of 4+ same-kind offsets with one constant step
    (an unrolled loop on one side where the other walks a pointer)."""
    by_kind = defaultdict(list)
    for kind, d in keys:
        by_kind[kind].append(d)
    out = set()
    for kind, ds in by_kind.items():
        ds = sorted(set(ds))
        steps = Counter(b - a for a, b in zip(ds, ds[1:]))
        for step, _ in steps.most_common():
            run = []
            for d in ds:
                if run and d - run[-1] == step:
                    run.append(d)
                else:
                    if len(run) >= 4:
                        out.update((kind, x) for x in run)
                    run = [d]
            if len(run) >= 4:
                out.update((kind, x) for x in run)
    return out


def main():
    args = sys.argv[1:]
    unit_filter = args[args.index('--unit') + 1] if '--unit' in args else None
    func_filter = args[args.index('--func') + 1] if '--func' in args else None
    show_all = '--all' in args
    summary = '--summary' in args
    rep = json.load(open('build/GKREB2/report.json'))
    blocks = []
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
            res = scan(target_o, base_o, f['name'])
            if res is None:
                continue
            retail_only, ours_only, t, b = res
            delta, pr, po = pair_shifts(retail_only, ours_only)
            unpaired = [('retail-only', k, retail_only[k]) for k in retail_only if k not in pr] + \
                       [('ours-only', k, ours_only[k]) for k in ours_only if k not in po]
            shifted = [('retail-only', k, retail_only[k]) for k in pr] + \
                      [('ours-only', k, ours_only[k]) for k in po]
            if not unpaired and not show_all:
                continue
            blocks.append((len(unpaired), rel, f['name'], pct, delta, unpaired, shifted, t, b))
    blocks.sort(key=lambda x: (-x[0], x[1], x[2]))
    total_unpaired = 0
    for n, rel, fn, pct, delta, unpaired, shifted, t, b in blocks:
        total_unpaired += n
        head = '%s %s  %.2f%%  unpaired %d' % (rel, fn, pct, n)
        if shifted:
            head += '  shifted/strided %d' % len(shifted)
            if delta is not None:
                head += ' (delta %+d)' % delta
        print(head)
        if summary:
            continue
        tt, bt = text_of(t), text_of(b)
        rows = unpaired + (shifted if show_all else [])
        rows.sort(key=lambda r: (r[1][1], r[0]))
        for side, (kind, d), offs in rows:
            src = tt if side == 'retail-only' else bt
            mark = '' if (side, (kind, d), offs) in unpaired else '  (shifted)'
            for o in offs[:3]:
                print('  %-11s %-6s %-8s @0x%-5x %s%s' % (side, kind, ('%+#x' % d), o, src.get(o, '?'), mark))
            if len(offs) > 3:
                print('  %-11s %-6s %-8s ... %d more' % (side, kind, ('%+#x' % d), len(offs) - 3))
        print()
    print('%d functions, %d unpaired offsets' % (len(blocks), total_unpaired), file=sys.stderr)


if __name__ == '__main__':
    main()
