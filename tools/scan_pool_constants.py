#!/usr/bin/env python3
"""Scan NonMatching functions for anonymous-vs-named pooled-constant gaps.

A bare float/double/string literal that retail loads from a REAL, named
.sdata/.sdata2/.rodata symbol compiles to an unlinked anonymous MWCC pool
label (`@11`, `@21`, ...) at the exact same instruction position - a real,
closeable relocation-name mismatch, not a residual to accept. This scan
finds functions whose remaining gap is dominated by (or entirely made of)
this class, by rerunning `elfutil.py rawdiff` over every candidate in
report.json and looking for `relocation differs` lines naming an `@N`
anonymous label on one side.

Usage:
    python tools/scan_pool_constants.py [--max-size N] [--min-fuzzy P] [--max-fuzzy P] [--limit N]

Prints (pct, unit, function, anon_hit_count, total_diff_count) sorted by
anon_hit_count descending - the top of the list is where a real fix is
most likely to close most or all of the gap in one pass. For each hit,
cross-reference the real value via reading build/orig_main.dol directly
at the flagged address (see the `read_dol_scalar` helper below), then
rename the symbol in config/GKREB2/symbols.txt and reference it as
`extern const <type> <name>;` in place of the literal - see
kero_register_tiebreak_playbook memory's "Anonymous-vs-named pooled
constant" section for the full technique and gotchas (must use `const`,
never renamed BUT-still-bare `extern`).
"""
import argparse
import json
import re
import struct
import subprocess
import sys


def unit_to_paths(unit_name):
    rel = unit_name.split('/', 1)[1]
    return f'build/GKREB2/obj/{rel}.o', f'build/GKREB2/src/{rel}.o'


def read_dol_scalar(dol_path, addr, size):
    """Read `size` bytes at `addr` directly from a DOL's data sections."""
    with open(dol_path, 'rb') as f:
        data = f.read()
    data_off = struct.unpack('>11I', data[28:72])
    data_addr = struct.unpack('>11I', data[100:144])
    data_size = struct.unpack('>11I', data[172:216])
    for i in range(11):
        if data_addr[i] != 0 and data_addr[i] <= addr < data_addr[i] + data_size[i]:
            off = data_off[i] + (addr - data_addr[i])
            raw = data[off:off + size]
            if size == 4:
                return raw, struct.unpack('>f', raw)[0]
            if size == 8:
                return raw, struct.unpack('>d', raw)[0]
            return raw, None
    return None, None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--max-size', type=int, default=500)
    ap.add_argument('--min-fuzzy', type=float, default=50.0)
    ap.add_argument('--max-fuzzy', type=float, default=99.9)
    ap.add_argument('--limit', type=int, default=300, help='max candidates to actually rawdiff (perf)')
    ap.add_argument('--report', default='build/GKREB2/report.json')
    args = ap.parse_args()

    d = json.load(open(args.report))
    candidates = []
    for u in d['units']:
        for f in u.get('functions', []):
            pct = f.get('fuzzy_match_percent')
            size = int(f.get('size', 0) or 0)
            if pct is not None and args.min_fuzzy <= pct < args.max_fuzzy and 0 < size <= args.max_size:
                candidates.append((pct, u['name'], f['name']))
    candidates.sort(key=lambda r: -r[0])
    candidates = candidates[:args.limit]
    print(f'scanning {len(candidates)} candidates', file=sys.stderr)

    hits = []
    for pct, unit, fn in candidates:
        obj, src = unit_to_paths(unit)
        try:
            out = subprocess.run(
                ['python', 'tools/elfutil.py', 'rawdiff', obj, src, fn],
                capture_output=True, text=True, timeout=15,
            ).stdout
        except Exception:
            continue
        lines = [l for l in out.splitlines() if l.strip().startswith('+0x')]
        if not lines:
            continue
        anon_lines = [l for l in lines if re.search(r"'@\d+'", l)]
        if anon_lines:
            hits.append((pct, unit, fn, len(anon_lines), len(lines)))

    hits.sort(key=lambda r: -r[3])
    for pct, unit, fn, anon_n, total_n in hits:
        print(f'{pct:.2f}\t{unit}\t{fn}\tanon={anon_n}\ttotal={total_n}')


if __name__ == '__main__':
    main()
