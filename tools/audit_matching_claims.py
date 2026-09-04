"""Cross-reference every configure.py Object(Matching, ...) entry against
build/GKREB2/report.json's own per-unit matched_functions_percent to find
files falsely claimed Matching - proven 3 times to catch a real false claim
with zero false positives (see kero_verification_discipline_playbook /
kero_stale_matching_claims_lead memories for the incident history).

Run `ninja build/GKREB2/report.json` first so the report is fresh.

Usage:
    python tools/audit_matching_claims.py
"""
import json
import re


def load_units_by_source(report_path='build/GKREB2/report.json'):
    d = json.load(open(report_path, encoding='utf-8'))
    by_source = {}
    for u in d['units']:
        sp = u.get('metadata', {}).get('source_path')
        if sp:
            by_source[sp] = u
    return by_source


def find_matching_objects(configure_path='configure.py'):
    cfg = open(configure_path, encoding='utf-8').read()
    return [(m.group(1), m.group(2))
            for m in re.finditer(r'Object\((\w+), "([^"]+\.c)"', cfg)
            if m.group(1) == 'Matching']


def main():
    by_source = load_units_by_source()
    mismatches = []
    missing = []
    for status, path in find_matching_objects():
        u = by_source.get('src/' + path)
        if u is None:
            missing.append(path)
            continue
        pct = u.get('measures', {}).get('matched_functions_percent')
        if pct is None or pct < 100.0:
            mismatches.append((path, pct))

    print(f'Matching-labeled files with <100% matched_functions_percent: {len(mismatches)}')
    for path, pct in mismatches:
        print(f'  {pct}  {path}')
    print(f'\nMatching-labeled files with NO report unit found: {len(missing)}')
    for path in missing:
        print(f'  {path}')


if __name__ == '__main__':
    main()
