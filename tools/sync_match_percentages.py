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
  - Partial match that `tools/asm_equiv.py` proves behaves like retail
    (same instruction stream, registers renamed):
                     `@note Match: 99.89% (fuzzy) 4 (objcmp) 4 (rawdiff) equivalent`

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
import sys
from concurrent.futures import ProcessPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import elfutil  # noqa: E402
import asm_equiv  # noqa: E402

# Matches a doc-comment `@note Match: <anything>` immediately followed by
# a function definition.  Group 1 = the claimed text, group 2 = fn name.
CLAIM_RE = re.compile(
    r'@note Match: ?([^\n]*)'
    # Stay inside this note's own comment: a note whose function can't be
    # found must not borrow a later comment's function.
    r'(?:(?!\*/).)*\*/\s*\n'
    # A doc comment can be separated from its function by preprocessor
    # lines (`#pragma opt_common_subs off`) and one-line comments.
    r'(?:[ \t]*(?:#[^\n]*|/\*[^\n]*\*/)?[ \t]*\n)*'
    r'(?:static\s+)?(?:inline\s+)?[A-Za-z_][\w \*]*?\b(\w+)\s*\([^;]*?\)\s*\{',
    re.S,
)

# Function definition: return_type name(args) {
FN_DEF_RE = re.compile(
    r'^(?:static\s+)?(?:inline\s+)?(?:const\s+)?(?:struct\s+|unsigned\s+)?'
    r'\w+[\s*]+(\w+)\s*\([^;{]*\)\s*\{',
    re.MULTILINE
)
# `/* clang-format off */` and similar are not doc comments.
CLANG_FORMAT_RE = re.compile(r'^/\*\s*clang-format (on|off)\s*\*/$')

NON_FN = {'if', 'for', 'while', 'switch', 'return', 'sizeof', 'else', 'do',
          'struct', 'union', 'enum', 'typedef', 'goto', 'break', 'continue'}

# New-format claim: "100%" or "N% (fuzzy) M (objcmp) K (rawdiff)"
NEW_FMT_RE = re.compile(
    r'(?:(?P<pct>100%)'
    r'|(?P<fz>[\d.]+%) \(fuzzy\) (?P<oc>\d+) \(objcmp\) (?P<rd>\d+) \(rawdiff\)'
    r'|(?P<oc2>\d+) \(objcmp\) (?P<rd2>\d+) \(rawdiff\))'
    r'(?P<eq> equivalent)?'
)

# Old-format claims (for migration)
OLD_FUZZY_RE = re.compile(r'([\d.]+)% \(fuzzy\)')
OLD_PCT_RE = re.compile(r'([\d.]+)%')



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


def measure_unit(src_path):
    """Measure every function in a unit. Returns {fn: (objcmp_total, rawdiff,
    equivalent)} or None. Both counts come from one elfutil.raw_bytes_match
    call per function; `equivalent` is asm_equiv's proof for a function that
    still differs."""
    obj_o, src_o = unit_o_paths(src_path)
    if not os.path.exists(obj_o) or not os.path.exists(src_o):
        return None
    src_names = {sym[0] for sym in elfutil.list_symbols(src_o)}
    result = {}
    for name, value, size, info, shndx, secname in elfutil.list_symbols(obj_o):
        if info & 0xF != 2 or size == 0 or name not in src_names:
            continue
        try:
            _identical, diffs = elfutil.raw_bytes_match(obj_o, src_o, name)
        except ValueError:
            continue
        # objcmp ignores a function whose only differences are relocation
        # names (a pooled constant the unit doesn't own yet); rawdiff counts them.
        code = [d for d in diffs if not d[1].startswith("relocation differs")]
        verdict = asm_equiv.verdict(obj_o, src_o, name) if diffs else "IDENTICAL"
        if not code and verdict == "IDENTICAL":
            # only relocation names differ, and asm_equiv proves each pair
            # names the same target (e.g. two labels at one address): 100%
            result[name] = (0, 0, False)
            continue
        equivalent = bool(diffs) and verdict in ("EQUIVALENT", "IDENTICAL")
        result[name] = (len(diffs) if code else 0, len(diffs), equivalent)
    return result


def _measure_entry(path):
    return path, measure_unit(path)


def format_match(fuzzy, objcmp_total, rawdiff, equivalent=False):
    """Format the @note Match: value with all three metrics, plus
    `equivalent` when asm_equiv proves the function behaves like retail."""
    if rawdiff is None:
        return None
    if objcmp_total == 0 and rawdiff == 0:
        return '100%'
    eq = ' equivalent' if equivalent else ''
    if fuzzy is not None:
        return f'{fuzzy:.2f}% (fuzzy) {objcmp_total} (objcmp) {rawdiff} (rawdiff){eq}'
    return f'{objcmp_total} (objcmp) {rawdiff} (rawdiff){eq}'


def parse_claim(claimed_str):
    """Parse a claimed Match value.
    Returns (kind, fuzzy, objcmp, rawdiff) where kind is 'new', 'new2',
    'old_fuzzy', 'old_pct', or 'other'."""
    claimed = claimed_str.strip()
    m = NEW_FMT_RE.fullmatch(claimed)
    if m:
        eq = bool(m.group('eq'))
        if m.group('pct'):
            return ('new', 100.0, 0, 0, eq)
        if m.group('fz'):
            return ('new', float(m.group('fz').rstrip('%')), int(m.group('oc')), int(m.group('rd')), eq)
        return ('new2', None, int(m.group('oc2')), int(m.group('rd2')), eq)
    m = OLD_FUZZY_RE.fullmatch(claimed)
    if m:
        return ('old_fuzzy', float(m.group(1)), None, None, False)
    m = OLD_PCT_RE.fullmatch(claimed)
    if m:
        return ('old_pct', float(m.group(1)), None, None, False)
    return ('other', None, None, None, False)


# Notes that no function definition follows (a doc comment separated from
# its function, or a second Match line in one comment). These never get
# measured, so they are reported every run.
UNBOUND = []
# Complete libraries whose K&R definitions the claim pattern can't parse.
QUIET_DIRS = ('src/zlib/', 'src/MSL/')


def scan_file(path, measured_cache, fuzzy_map, threshold):
    """Find stale @note Match: lines in one .c file."""
    text = open(path, encoding='utf-8', errors='replace').read()
    edits = []
    bound = {m.start(1) for m in CLAIM_RE.finditer(text)}
    for m in re.finditer(r'@note Match: ?', text):
        if m.end() not in bound:
            line = text.count('\n', 0, m.start()) + 1
            UNBOUND.append(f'{path}:{line}')
    for m in CLAIM_RE.finditer(text):
        claimed_str = m.group(1)
        fn = m.group(2)
        kind, c_fz, c_oc, c_rd, c_eq = parse_claim(claimed_str)
        if kind == 'other':
            continue  # (instrs) or free-text: leave alone

        # Look up measured values
        measured = measured_cache.get(path)
        if measured is None:
            continue
        vals = measured.get(fn)
        if vals is None:
            continue
        a_oc, a_rd, a_eq = vals
        a_fz = fuzzy_map.get(fn)
        new_str = format_match(a_fz, a_oc, a_rd, a_eq)
        if new_str is None:
            continue

        # Decide if the claim is stale by comparing byte counts and the
        # equivalence proof. The fuzzy % is a derived value; the byte counts
        # are ground truth.
        if kind == 'new':
            fuzzy_ok = a_fz is None or c_fz is None or abs(c_fz - a_fz) < 0.006
            if c_oc == a_oc and c_rd == a_rd and c_eq == a_eq and fuzzy_ok:
                continue  # unchanged; a fuzzy percent off by a rounding step or more is stale too
        elif kind == 'new2':
            if c_oc == a_oc and c_rd == a_rd and c_eq == a_eq and a_fz is None:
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
    # A function with a Match note anywhere in the file is already covered:
    # an `#ifdef __MWERKS__` asm definition's note covers the C fallback in
    # its `#else` branch (FN_DEF_RE can't see `asm void f(...)` itself).
    claimed = {m.group(2) for m in CLAIM_RE.finditer(text)}

    for m in FN_DEF_RE.finditer(text):
        fn = m.group(1)
        if fn in NON_FN or fn in claimed:
            continue
        line_no = text[:m.start()].count('\n')  # 0-based

        # Walk back over blank lines, preprocessor lines and one-line
        # comments to the doc comment directly above, and read only that one
        # block (never an earlier function's).
        has_match = False
        has_comment = False
        j = line_no - 1
        while j >= 0:
            stripped = lines[j].strip()
            if stripped == '' or stripped.startswith('#') or CLANG_FORMAT_RE.match(stripped):
                j -= 1
                continue
            if stripped.startswith('/*') and stripped.endswith('*/'):
                has_comment = True
                has_match = has_match or '@note Match:' in stripped
                j -= 1
                continue
            if stripped.endswith('*/'):
                has_comment = True
                while j >= 0:
                    if '@note Match:' in lines[j]:
                        has_match = True
                    if '/*' in lines[j]:
                        break
                    j -= 1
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
        a_oc, a_rd, a_eq = vals
        a_fz = fuzzy_map.get(fn)
        new_str = format_match(a_fz, a_oc, a_rd, a_eq)
        if new_str is None:
            continue

        if re.search(r'^asm\b[^\n(]*\b' + re.escape(fn) + r'\s*\(', text, re.M):
            # The C fallback of an asm definition that has no doc comment:
            # the note belongs above the `#ifdef __MWERKS__`, with the
            # Address and Size lines, which only a person can write.
            print(f'warning: {path}: asm {fn} has no doc comment with a @note Match: line '
                  f'(write one above its #ifdef; nothing inserted)', file=sys.stderr)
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
    ap.add_argument('-j', '--jobs', type=int, default=os.cpu_count(),
                    help='units measured in parallel (default: all cores)')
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
    with ProcessPoolExecutor(max_workers=args.jobs) as pool:
        for path, m in pool.map(_measure_entry, c_files, chunksize=8):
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

    for where in UNBOUND:
        if not where.replace(os.sep, '/').startswith(QUIET_DIRS):
            print(f'WARNING: {where}: @note Match is not directly above a function definition')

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
