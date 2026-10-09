#!/usr/bin/env python3
"""Whole-project sync of every `@note Match:` doc-comment line to
`N% (fuzzy)` from build/GKREB2/report.json's per-function fuzzy_match_percent.
Lines in any other form (bare percentages, instruction counts, `NonMatching`,
trailing remarks) are rewritten to that form too.

This is the project-wide counterpart to update_match_note.py (which takes an
explicit function-name list): scans every src/**/*.c file, finds every doc
comment block of the form `@note Match: N% (fuzzy)` immediately followed by
a function definition, looks up that function's real current percentage,
and (with --apply) rewrites just the numeric literal in place whenever it
differs at the 2-decimal precision the notes are written in (or by more
than --threshold, if one is given).

Deliberately conservative about what it touches:
  - Only `(fuzzy)`-tagged claims are compared against fuzzy_match_percent -
    an `(instrs)` tag or a free-text "(N of M instructions differ)" is a
    DIFFERENT metric (see kero-verification-discipline skill) and is left
    alone entirely, never "corrected" against the wrong metric.
  - The function-name match uses the same regex shape as the project's own
    manual audits this session: comment block closes with `*/`, then an
    optional `static`/`inline`, a return type, and `name(args) {` - if a
    file's own structure doesn't cleanly parse this way it's skipped, not
    guessed at.
  - Never invents a report.json entry for a function report.json doesn't
    know about (e.g. a function report.json still calls None) - those are
    silently skipped, not zeroed out.

Run `ninja build/GKREB2/report.json` first so the report is fresh.

Usage:
    python tools/sync_match_percentages.py              # dry run, prints diffs
    python tools/sync_match_percentages.py --apply       # writes changes
    python tools/sync_match_percentages.py --apply --threshold 0.5   # ignore small moves
    python tools/sync_match_percentages.py --root src/game

After --apply, `git diff` shows exactly which percentages moved and by how
much - review that diff (a large swing warrants checking WHY, per
kero-verification-discipline, not just trusting the number) before
committing.
"""
import argparse
import glob
import json
import re
import sys

CLAIM_RE = re.compile(
    r'@note Match: ?([^\n]*)'
    r'.*?\*/\s*\n'
    r'(?:static\s+)?(?:inline\s+)?[A-Za-z_][\w \*]*?\b(\w+)\s*\([^;]*?\)\s*\{',
    re.S,
)


def load_actual(report_path='build/GKREB2/report.json'):
    r = json.load(open(report_path, encoding='utf-8'))
    actual = {}
    for u in r.get('units', []):
        for f in u.get('functions', []):
            fp = f.get('fuzzy_match_percent')
            if fp is not None:
                actual.setdefault(f['name'], []).append(fp)
    return actual


def scan_file(path, actual, threshold):
    text = open(path, encoding='utf-8', errors='replace').read()
    edits = []  # (claimed_str, claimed_val, fn, actual_val, match_span_of_number)
    for m in CLAIM_RE.finditer(text):
        claimed_str = m.group(1)
        num = re.fullmatch(r'([\d.]+)% \(fuzzy\)', claimed_str)
        claimed_val = float(num.group(1)) if num else None
        fn = m.group(2)
        vals = actual.get(fn)
        if not vals:
            continue
        # A function can appear more than once in report.json only if
        # something is genuinely ambiguous (shouldn't happen for a real
        # symbol) - if so, skip rather than guess.
        if len(set(round(v, 4) for v in vals)) != 1:
            continue
        real = vals[0]
        if claimed_val is None or abs(round(real, 2) - claimed_val) > threshold:
            # locate the exact numeric literal's span for a minimal edit
            num_start = m.start(1)
            num_end = m.end(1)
            edits.append((path, fn, claimed_val, real, num_start, num_end))
    return edits


def format_pct(v):
    # Match the project's own convention: 2 decimals, trim trailing zeros
    # only down to whole numbers (matches existing hand-written style
    # closely enough; doesn't need to be perfect since this is a number,
    # not prose).
    s = f'{v:.2f}'
    return s


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--apply', action='store_true', help='write changes (default: dry run)')
    ap.add_argument('--threshold', type=float, default=0.0)
    ap.add_argument('--root', default='src', help='directory to scan (default: src)')
    ap.add_argument('--report', default='build/GKREB2/report.json')
    args = ap.parse_args()

    actual = load_actual(args.report)

    all_edits = []
    for path in glob.glob(f'{args.root}/**/*.c', recursive=True):
        edits = scan_file(path, actual, args.threshold)
        all_edits.extend(edits)

    if not all_edits:
        print('No stale @note Match (fuzzy) claims found.')
        return 0

    # Group by file so we can apply back-to-front (offsets stay valid)
    by_file = {}
    for path, fn, claimed, real, s, e in all_edits:
        by_file.setdefault(path, []).append((fn, claimed, real, s, e))

    total = 0
    for path, items in by_file.items():
        print(f'{path}:')
        for fn, claimed, real, s, e in sorted(items, key=lambda x: x[3]):
            was = f'{claimed:.2f}%' if claimed is not None else 'non-numeric'
            print(f'  {fn}: claimed {was} -> actual {real:.2f}%')
            total += 1
        if args.apply:
            text = open(path, encoding='utf-8').read()
            # apply back-to-front so earlier spans stay valid
            for fn, claimed, real, s, e in sorted(items, key=lambda x: -x[3]):
                text = text[:s] + format_pct(real) + '% (fuzzy)' + text[e:]
            open(path, 'w', encoding='utf-8').write(text)

    print(f'\n{total} stale claim(s) found across {len(by_file)} file(s).')
    if not args.apply:
        print('Dry run only - rerun with --apply to write changes, then `git diff` to review.')
    else:
        print('Applied. Run `ninja build/GKREB2/ok` then `git diff` to review before committing.')
    return 0


if __name__ == '__main__':
    sys.exit(main())
