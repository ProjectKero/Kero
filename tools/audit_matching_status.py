#!/usr/bin/env python3
"""Audit configure.py's Object(Matching/NonMatching, ...) status against
ground truth, in both directions.

This project's build links `src/` (freshly compiled) over `obj/` (retail
passthrough) ONLY for units marked Object(Matching, ...) in configure.py -
see the verification-discipline playbook. That makes this status the
highest-stakes claim a landing can make: wrong in one direction ships
broken code in place of known-good retail bytes; wrong in the other
direction just leaves free progress unclaimed. Both directions have found
real bugs in one session (2026-09-10): 8 false-Matching claims (one
7-function cluster all from the same unverified batch) and 9 units that
were already byte-identical but never flagged.

Usage:
    python tools/audit_matching_status.py --mode false-claims
    python tools/audit_matching_status.py --mode free-wins
    python tools/audit_matching_status.py --mode both

--mode false-claims: units with metadata.complete==True (i.e. marked
  Matching) where report.json's own fuzzy_match_percent shows a function
  below 100%. Prints the diff -0.	These MUST be independently re-verified
  via `elfutil.py rawdiff` (fuzzy% alone can be misleading) before you
  trust the finding, but a hit here is already a strong signal - flip the
  Object() status back to NonMatching immediately if rawdiff confirms it,
  since the real link is currently using broken compiled code.

--mode free-wins: units with metadata.complete==False where EVERY
  function already reports fuzzy_match_percent==100.0. Independently
  verify each via rawdiff before flipping to Matching - fuzzy 100% is a
  necessary but not sufficient signal, same caveat as the other direction.

Neither mode edits anything - this is read-only triage. Do the rawdiff
verification and configure.py edits by hand (or scripted separately)
once you have the candidate list.
"""
import argparse
import json


def audit_false_claims(d):
    suspects = []
    for u in d['units']:
        if not u.get('metadata', {}).get('complete'):
            continue
        for f in u.get('functions', []):
            pct = f.get('fuzzy_match_percent')
            if pct is not None and pct < 100.0:
                suspects.append((pct, u['name'], f['name']))
    suspects.sort()
    print(f'{len(suspects)} FALSE-CLAIM suspects (marked complete=True but fuzzy < 100%):')
    for pct, unit, fn in suspects:
        print(f'  {pct:.4f}\t{unit}\t{fn}')
    return suspects


def audit_free_wins(d):
    candidates = []
    for u in d['units']:
        if u.get('metadata', {}).get('complete'):
            continue
        fns = u.get('functions', [])
        if not fns:
            continue
        if all(f.get('fuzzy_match_percent') == 100.0 for f in fns):
            candidates.append((u['name'], u.get('metadata', {}).get('source_path'), [f['name'] for f in fns]))
    print(f'{len(candidates)} FREE-WIN candidates (complete=False but every function fuzzy==100%):')
    for unit, src, fns in candidates:
        print(f'  {unit}\t({src})\tfns={fns}')
    return candidates


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--mode', choices=['false-claims', 'free-wins', 'both'], default='both')
    ap.add_argument('--report', default='build/GKREB2/report.json')
    args = ap.parse_args()

    d = json.load(open(args.report))
    if args.mode in ('false-claims', 'both'):
        audit_false_claims(d)
    if args.mode == 'both':
        print()
    if args.mode in ('free-wins', 'both'):
        audit_free_wins(d)


if __name__ == '__main__':
    main()
