#!/usr/bin/env python3
"""Whole-project sync of every `@note Match:` doc-comment line.
Three metrics, in the order they appear:
  - fuzzy: per-function fuzzy_match_percent from report.json (instruction-level,
    register-renumbered match; cheap triage signal, not a headline number)
  - objcmp: per-function byte differences (code + relocation) from
    `elfutil.py objcmp` on the unit's retail vs source .o files.
  - rawdiff: per-function "real difference" count from
    `elfutil.py rawdiff` (code + relocation, same total).

Line format after sync:
  - Perfect match:   `@note Match: 100%`
  - Partial match:   `@note Match: 95.67% (fuzzy) 142 (objcmp) 128 (rawdiff)`

The old `(fuzzy)`-only format is migrated on first run: any line that is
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
import json
import os
import re
import subprocess
import sys

# Matches a doc-comment `@note Match: <anything>` immediately followed by
# a function definition.  Group 1 = the claimed text, group 2 = fn name.
CLAIM_RE = re.compile(
    r'@note Match: ?([^\n]*)'
    r'.*?\*/\s*\n'
    # A doc comment can be separated from its function by preprocessor
    # lines (`#pragma opt_common_subs off`) and one-line comments.
    r'(?:[ \t]*(?:#[^\n]*|/\*[^\n]*\*/)?[ \t]*\n)*'
    r'(?:static\s+)?(?:inline\s+)?[A-Za-z_][\w \*]*?\b(\w+)\s*\([^;]*?\)\s*\{',
    re.S,
)

# Function definition: return_type name(args) {
FN_DEF_RE = re.compile(
    r'^(?:static\s+)?(?:inline\s+)?(?:void|s?8|s?16|s?32|u8|u16|u32|f32|f64|'
    r'[A-Z]\w*|[a-z]\w*)\s+(\w+)\s*\([^;]*\)\s*\{',
    re.MULTILINE
)
# `/* clang-format off */` and similar are not doc comments.
CLANG_FORMAT_RE = re.compile(r'^/\*\s*clang-format (on|off)\s*\*/$')

NON_FN = {'if', 'for', 'while', 'switch', 'return', 'sizeof', 'else', 'do',
          'struct', 'union', 'enum', 'typedef', 'goto', 'break', 'continue'}

# New-format claim: "100%" or "N% (fuzzy) M (objcmp) K (rawdiff)"
NEW_FMT_RE = re.compile(
    r'(?P<pct>100%)'
    r'|(?P<fz>[\d.]+%) \(fuzzy\) (?P<oc>\d+) \(objcmp\) (?P<rd>\d+) \(rawdiff\)'
    r'|(?P<oc2>\d+) \(objcmp\) (?P<rd2>\d+) \(rawdiff\)'
)

# Old-format claims (for migration)
OLD_FUZZY_RE = re.compile(r'([\d.]+)% \(fuzzy\)')
OLD_PCT_RE = re.compile(r'([\d.]+)%')

# elfutil objcmp per-function line patterns
OBJCMP_DIFF_RE = re.compile(r'(\w+): (\d+) code difference\(s\), (\d+) relocation')
OBJCMP_ID_RE = re.compile(r'(\w+): IDENTICAL')
OBJCMP_CODEID_RE = re.compile(r'(\w+): code identical')
RAWDIFF_DIFF_RE = re.compile(r'(\d+) real difference')
RAWDIFF_ID_RE = re.compile(r'IDENTICAL')


def unit_o_paths(src_path):
    """Map a source .c path to (retail_o, source_o) under build/GKREB2/."""
    stem = src_path[:-2]  # strip .c
    src_o = os.path.join('build', 'GKREB2', stem + '.o')
    # Normalize to forward slashes for reliable string replacement
    src_o_norm = src_o.replace(os.sep, '/')
    obj_o_norm = src_o_norm.replace('/src/', '/obj/', 1)
    obj_o = obj_o_norm.replace('/', os.sep)
    return obj_o, src_o


def load_fuzzy(report_path):
    """Load {fn_name: fuzzy_match_percent} from report.json."""
    if not os.path.exists(report_path):
        return {}
    r = json.load(open(report_path, encoding='utf-8'))
    result = {}
    for u in r.get('units', []):
        for f in u.get('functions', []):
            fp = f.get('fuzzy_match_percent')
            if fp is not None:
                result.setdefault(f['name'], []).append(fp)
    # Deduplicate: if a fn appears in multiple units with the same value, keep it
    out = {}
    for fn, vals in result.items():
        if len(set(round(v, 4) for v in vals)) == 1:
            out[fn] = vals[0]
    return out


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
            continue
        m = OBJCMP_CODEID_RE.match(line)
        if m:
            # Code is identical; relocation name differences don't affect bytes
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
    """Measure every function in a unit. Returns {fn: (objcmp_total, rawdiff)} or None."""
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


def format_match(fuzzy, objcmp_total, rawdiff):
    """Format the @note Match: value with all three metrics."""
    if rawdiff is None:
        return None
    if objcmp_total == 0 and rawdiff == 0:
        return '100%'
    if fuzzy is not None:
        return f'{fuzzy:.2f}% (fuzzy) {objcmp_total} (objcmp) {rawdiff} (rawdiff)'
    return f'{objcmp_total} (objcmp) {rawdiff} (rawdiff)'


def parse_claim(claimed_str):
    """Parse a claimed Match value.
    Returns (kind, fuzzy, objcmp, rawdiff) where kind is 'new', 'new2',
    'old_fuzzy', 'old_pct', or 'other'."""
    claimed = claimed_str.strip()
    m = NEW_FMT_RE.fullmatch(claimed)
    if m:
        if m.group('pct'):
            return ('new', 100.0, 0, 0)
        if m.group('fz'):
            return ('new', float(m.group('fz').rstrip('%')), int(m.group('oc')), int(m.group('rd')))
        return ('new2', None, int(m.group('oc2')), int(m.group('rd2')))
    m = OLD_FUZZY_RE.fullmatch(claimed)
    if m:
        return ('old_fuzzy', float(m.group(1)), None, None)
    m = OLD_PCT_RE.fullmatch(claimed)
    if m:
        return ('old_pct', float(m.group(1)), None, None)
    return ('other', None, None, None)


def scan_file(path, measured_cache, fuzzy_map, threshold):
    """Find stale @note Match: lines in one .c file."""
    text = open(path, encoding='utf-8', errors='replace').read()
    edits = []
    for m in CLAIM_RE.finditer(text):
        claimed_str = m.group(1)
        fn = m.group(2)
        kind, c_fz, c_oc, c_rd = parse_claim(claimed_str)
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
        a_fz = fuzzy_map.get(fn)
        new_str = format_match(a_fz, a_oc, a_rd)
        if new_str is None:
            continue

        # Decide if the claim is stale by comparing byte counts.
        # The fuzzy % is a derived value; the byte counts are ground truth.
        if kind == 'new':
            if c_oc == a_oc and c_rd == a_rd:
                continue  # byte counts unchanged (fuzzy may differ, but bytes are truth)
        elif kind == 'new2':
            if c_oc == a_oc and c_rd == a_rd and a_fz is None:
                continue  # 2-part, no fuzzy available: already correct
        # else: old format or new2-with-fuzzy-available: always migrate

        num_start = m.start(1)
        num_end = m.end(1)
        edits.append((path, fn, claimed_str, new_str, num_start, num_end))
    return edits


def find_missing_match(path, measured_cache, fuzzy_map):
    """Find function defs in one .c file that lack a @note Match: line."""
    text = open(path, encoding='utf-8', errors='replace').read()
    lines = text.split('\n')
    additions = []

    for m in FN_DEF_RE.finditer(text):
        fn = m.group(1)
        if fn in NON_FN:
            continue
        line_no = text[:m.start()].count('\n')  # 0-based

        # Walk back through the immediately-preceding comment block
        has_match = False
        has_comment = False
        j = line_no - 1
        while j >= 0:
            stripped = lines[j].strip()
            if CLANG_FORMAT_RE.match(stripped):
                j -= 1
                continue
            if stripped.startswith(('*', '/*', '*/')):
                has_comment = True
                if '@note Match:' in lines[j]:
                    has_match = True
                j -= 1
            elif stripped == '' or stripped.startswith('#'):
                # Blank and preprocessor lines (`#pragma ...`) can sit
                # between a doc comment and its function.
                j -= 1
            else:
                break

        if has_match:
            continue

        # Look up measured values
        measured = measured_cache.get(path)
        if measured is None:
            continue
        vals = measured.get(fn)
        if vals is None:
            continue
        a_oc, a_rd = vals
        a_fz = fuzzy_map.get(fn)
        new_str = format_match(a_fz, a_oc, a_rd)
        if new_str is None:
            continue

        additions.append((path, fn, new_str, line_no, has_comment))
    return additions


def apply_additions(path, additions):
    """Insert @note Match: lines for functions that lack them."""
    text = open(path, encoding='utf-8').read()
    lines = text.split('\n')

    # Apply back-to-front so line numbers stay valid
    for fn, new_str, line_no, has_comment in sorted(additions, key=lambda x: -x[2]):
        if has_comment:
            # Find the end of the comment block and add the line before it.
            j = line_no - 1
            while j >= 0:
                stripped = lines[j].strip()
                if CLANG_FORMAT_RE.match(stripped) or stripped == '' or stripped.startswith('#'):
                    j -= 1
                    continue
                if stripped == '*/':
                    lines.insert(j, f' * @note Match: {new_str}')
                elif stripped.endswith('*/'):
                    # The comment closes on a line with text: end that line
                    # without the terminator and close after the new line.
                    lines[j] = lines[j].rstrip()[:-2].rstrip()
                    lines[j + 1:j + 1] = [f' * @note Match: {new_str}', ' */']
                break
        else:
            # No comment block: insert a new one before the function def
            lines.insert(line_no, f'/**\n * @note Match: {new_str}\n */')

    open(path, 'w', encoding='utf-8').write('\n'.join(lines))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--apply', action='store_true', help='write changes (default: dry run)')
    ap.add_argument('--threshold', type=float, default=0.0,
                    help='(legacy; ignored in byte-diff mode)')
    ap.add_argument('--root', default='src', help='directory to scan (default: src)')
    ap.add_argument('--report', default='build/GKREB2/report.json',
                    help='path to report.json for fuzzy percentages')
    args = ap.parse_args()

    c_files = sorted(glob.glob(os.path.join(args.root, '**', '*.c'), recursive=True))
    if not c_files:
        print(f'No .c files found under {args.root}/')
        return 0

    fuzzy_map = load_fuzzy(args.report)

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
    all_additions = []
    for path in c_files:
        all_edits.extend(scan_file(path, measured_cache, fuzzy_map, args.threshold))
        all_additions.extend(find_missing_match(path, measured_cache, fuzzy_map))

    if not all_edits and not all_additions:
        print(f'No stale or missing @note Match claims found '
              f'({units_measured} units measured, {units_missing} missing .o).')
        return 0

    by_file = {}
    for path, fn, claimed, new, s, e in all_edits:
        by_file.setdefault(path, []).append((fn, claimed, new, s, e))

    add_by_file = {}
    for path, fn, new, line_no, has_comment in all_additions:
        add_by_file.setdefault(path, []).append((fn, new, line_no, has_comment))

    total_edits = 0
    for path, items in sorted(by_file.items()):
        print(f'{path}:')
        for fn, claimed, new, s, e in sorted(items, key=lambda x: x[3]):
            print(f'  {fn}: "{claimed}" -> "{new}"')
            total_edits += 1
        if args.apply:
            text = open(path, encoding='utf-8').read()
            for fn, claimed, new, s, e in sorted(items, key=lambda x: -x[3]):
                text = text[:s] + new + text[e:]
            open(path, 'w', encoding='utf-8').write(text)

    total_adds = 0
    for path, items in sorted(add_by_file.items()):
        print(f'{path}:')
        for fn, new, line_no, has_comment in sorted(items, key=lambda x: x[2]):
            tag = 'comment' if has_comment else 'new'
            print(f'  {fn}: + "@note Match: {new}" ({tag})')
            total_adds += 1
        if args.apply:
            apply_additions(path, items)

    print(f'\n{total_edits} stale claim(s) + {total_adds} missing line(s) '
          f'across {len(by_file) + len(add_by_file)} file(s) '
          f'({units_measured} units measured, {units_missing} missing .o).')
    if not args.apply:
        print('Dry run only - rerun with --apply to write changes, then `git diff` to review.')
    else:
        print('Applied. Run `ninja build/GKREB2/ok` then `git diff` to review before committing.')
    return 0


if __name__ == '__main__':
    sys.exit(main())
