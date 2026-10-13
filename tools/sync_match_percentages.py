#!/usr/bin/env python3
"""Whole-project sync of every `@note Match:` doc-comment line to the
function's real byte-level match status.

Two metrics, measured against the retail .o:
  - objcmp: per-function byte differences (code + relocation) from
    `elfutil.py objcmp` on the unit's retail vs source .o files.
  - rawdiff: per-function "real difference" count from
    `elfutil.py rawdiff` (code + relocation, same total).

Line format after sync:
  - Perfect match:   `@note Match: 100%`
  - Partial match:   `@note Match: N (objcmp) M (rawdiff)`

where N is the objcmp byte-diff count and M is the rawdiff count.
For most functions N == M (objcmp code+reloc == rawdiff real), but
they can differ when objcmp and rawdiff classify a byte differently.

The old `(fuzzy)` format is migrated on first run: any line that is
not yet in the new format is rewritten.  `(instrs)`-tagged lines and
free-text remarks are left alone (different metric, per
kero-verification-discipline).

Deliberately conservative:
  - The function-name match uses the same regex shape as the project's
    manual audits: comment block closes with `*/`, then an optional
    `static`/`inline`, a return type, and `name(args) {`.
  - Never invents a count for a function the .o files don't contain.
  - Requires both .o files to exist; skips the unit if either is
    missing (run `ninja` first).

Usage:
    python tools/sync_match_percentages.py              # dry run
    python tools/sync_match_percentages.py --apply       # write changes
    python tools/sync_match_percentages.py --root src/game

After --apply, `git diff` shows exactly which claims moved.
"""
import argparse
import glob
import os
import re
import subprocess
import sys

# Matches a doc-comment `@note Match: <anything>` immediately followed by
# a function definition.  Group 1 = the claimed text, group 2 = fn name.
CLAIM_RE = re.compile(
    r'@note Match: ?([^\n]*)'
    r'.*?\*/\s*\n'
    r'(?:static\s+)?(?:inline\s+)?[A-Za-z_][\w \*]*?\b(\w+)\s*\([^;]*?\)\s*\{',
    re.S,
)

# New-format claim: "100%" or "N (objcmp) M (rawdiff)"
NEW_FMT_RE = re.compile(
    r'(?P<pct>100%)'
    r'|(?P<oc>\d+) \(objcmp\) (?P<rd>\d+) \(rawdiff\)'
)

# elfutil objcmp per-function line patterns
OBJCMP_DIFF_RE = re.compile(r'(\w+): (\d+) code difference\(s\), (\d+) relocation')
OBJCMP_ID_RE = re.compile(r'(\w+): IDENTICAL')
RAWDIFF_DIFF_RE = re.compile(r'(\d+) real difference')
RAWDIFF_ID_RE = re.compile(r'IDENTICAL')


def unit_o_paths(src_path):
    """Map a source .c path to (retail_o, source_o) under build/GKREB2/."""
    stem = src_path[:-2]  # strip .c
    src_o = os.path.join('build', 'GKREB2', stem + '.o')
    obj_o = src_o.replace(os.sep + 'src' + os.sep, os.sep + 'obj' + os.sep, 1)
    if os.sep + 'src' + os.sep not in src_o:
        # src/ is the first path component: build/GKREB2/src/...
        obj_o = src_o.replace(os.sep + 'src' + os.sep, os.sep + 'obj' + os.sep, 1)
    return obj_o, src_o


def run_objcmp(obj_o, src_o):
    """Return {fn: (code_diffs, reloc_diffs)} for every function in the unit."""
    r = subprocess.run(
        ['python', 'tools/elfutil.py', 'objcmp', obj_o, src_o],
        capture_output=True, text=True,
    )
    result = {}
    for line in r.stdout.splitlines():
        m = OBJCMP_DIFF_RE.match(line)
        if m:
            result[m.group(1)] = (int(m.group(2)), int(m.group(3)))
            continue
        m = OBJCMP_ID_RE.match(line)
        if m:
            result[m.group(1)] = (0, 0)
    return result


def run_rawdiff(obj_o, src_o, fn):
    """Return the rawdiff real-diff count for one function, or None."""
    r = subprocess.run(
        ['python', 'tools/elfutil.py', 'rawdiff', obj_o, src_o, fn],
        capture_output=True, text=True,
    )
    first = r.stdout.splitlines()[0] if r.stdout else ''
    if RAWDIFF_ID_RE.search(first):
        return 0
    m = RAWDIFF_DIFF_RE.search(first)
    if m:
        return int(m.group(1))
    return None


def measure_unit(src_path):
    """Measure every function in a unit. Returns {fn: (objcmp_total, rawdiff)}."""
    obj_o, src_o = unit_o_paths(src_path)
    if not os.path.exists(obj_o) or not os.path.exists(src_o):
        return None
    objcmp = run_objcmp(obj_o, src_o)
    result = {}
    for fn, (code, reloc) in objcmp.items():
        total = code + reloc
        rd = run_rawdiff(obj_o, src_o, fn)
        result[fn] = (total, rd)
    return result


def format_match(objcmp_total, rawdiff):
    """Format the new @note Match: value."""
    if rawdiff is None:
        return None
    if objcmp_total == 0 and rawdiff == 0:
        return '100%'
    return f'{objcmp_total} (objcmp) {rawdiff} (rawdiff)'


def parse_claim(claimed_str):
    """Parse a claimed Match value. Returns (kind, objcmp, rawdiff) or None.
    kind is 'new', 'fuzzy', or 'other'."""
    claimed = claimed_str.strip()
    m = NEW_FMT_RE.fullmatch(claimed)
    if m:
        if m.group('pct'):
            return ('new', 0, 0)
        return ('new', int(m.group('oc')), int(m.group('rd')))
    if re.fullmatch(r'[\d.]+% \(fuzzy\)', claimed):
        return ('fuzzy', None, None)
    if re.fullmatch(r'[\d.]+%', claimed):
        return ('fuzzy', None, None)
    return ('other', None, None)


def scan_file(path, measured_cache, threshold):
    """Find stale @note Match: lines in one .c file."""
    text = open(path, encoding='utf-8', errors='replace').read()
    edits = []
    for m in CLAIM_RE.finditer(text):
        claimed_str = m.group(1)
        fn = m.group(2)
        kind, c_oc, c_rd = parse_claim(claimed_str)
        if kind == 'other':
            continue  # (instrs) or free-text: leave alone

        # Look up measured values
        measured = measured_cache.get(path)
        if measured is None:
            continue
        vals = measured.get(fn)
        if vals is None:
            continue
        a_oc, a_rd = vals
        new_str = format_match(a_oc, a_rd)
        if new_str is None:
            continue

        # Decide if the claim is stale
        if kind == 'new':
            if c_oc == a_oc and c_rd == a_rd:
                continue  # already correct
        else:  # fuzzy or bare %: always migrate to new format
            pass

        num_start = m.start(1)
        num_end = m.end(1)
        edits.append((path, fn, claimed_str, new_str, num_start, num_end))
    return edits


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--apply', action='store_true', help='write changes (default: dry run)')
    ap.add_argument('--threshold', type=float, default=0.0,
                    help='(legacy; ignored in byte-diff mode)')
    ap.add_argument('--root', default='src', help='directory to scan (default: src)')
    args = ap.parse_args()

    c_files = sorted(glob.glob(os.path.join(args.root, '**', '*.c'), recursive=True))
    if not c_files:
        print(f'No .c files found under {args.root}/')
        return 0

    # Measure each unique unit once
    measured_cache = {}
    units_measured = 0
    units_missing = 0
    for path in c_files:
        if path in measured_cache:
            continue
        m = measure_unit(path)
        measured_cache[path] = m
        if m is not None:
            units_measured += 1
        else:
            units_missing += 1

    all_edits = []
    for path in c_files:
        all_edits.extend(scan_file(path, measured_cache, args.threshold))

    if not all_edits:
        print(f'No stale @note Match claims found '
              f'({units_measured} units measured, {units_missing} missing .o).')
        return 0

    by_file = {}
    for path, fn, claimed, new, s, e in all_edits:
        by_file.setdefault(path, []).append((fn, claimed, new, s, e))

    total = 0
    for path, items in sorted(by_file.items()):
        print(f'{path}:')
        for fn, claimed, new, s, e in sorted(items, key=lambda x: x[3]):
            print(f'  {fn}: "{claimed}" -> "{new}"')
            total += 1
        if args.apply:
            text = open(path, encoding='utf-8').read()
            for fn, claimed, new, s, e in sorted(items, key=lambda x: -x[3]):
                text = text[:s] + new + text[e:]
            open(path, 'w', encoding='utf-8').write(text)

    print(f'\n{total} stale claim(s) across {len(by_file)} file(s) '
          f'({units_measured} units measured, {units_missing} missing .o).')
    if not args.apply:
        print('Dry run only - rerun with --apply to write changes, then `git diff` to review.')
    else:
        print('Applied. Run `ninja build/GKREB2/ok` then `git diff` to review before committing.')
    return 0


if __name__ == '__main__':
    sys.exit(main())
