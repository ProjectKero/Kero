"""Cross-reference every configure.py Object(Matching, ...) entry against
build/GKREB2/report.json's own per-unit matched_functions_percent (and,
for units with real data content, complete_data_percent) to find files
falsely claimed Matching - proven 3 times to catch a real false claim
with zero false positives (see kero_verification_discipline_playbook /
kero_stale_matching_claims_lead memories for the incident history).

The data-completeness check exists because a data-only unit (zero
functions) trivially "passes" the functions check regardless of whether
its actual bytes match - matched_functions_percent is 100% of zero
either way. Use complete_data_percent for this, NOT matched_data/
matched_data_percent - dtk leaves those None for some fully-complete
data-only units (a real reporting quirk, confirmed 2026-09-04), which
would make this script cry wolf on files that are actually fine.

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
    data_mismatches = []
    missing = []
    for status, path in find_matching_objects():
        u = by_source.get('src/' + path)
        if u is None:
            missing.append(path)
            continue
        m = u.get('measures', {})
        pct = m.get('matched_functions_percent')
        if pct is None or pct < 100.0:
            mismatches.append((path, pct))
        total_data = m.get('total_data')
        if total_data is not None and int(total_data) > 0:
            data_pct = m.get('complete_data_percent')
            if data_pct is None or data_pct < 100.0:
                data_mismatches.append((path, data_pct, total_data))

    print(f'Matching-labeled files with <100% matched_functions_percent: {len(mismatches)}')
    for path, pct in mismatches:
        print(f'  {pct}  {path}')
    print(f'\nMatching-labeled files with NO report unit found: {len(missing)}')
    for path in missing:
        print(f'  {path}')
    print(f'\nMatching-labeled files with real data content but <100% complete_data_percent: {len(data_mismatches)}')
    for path, data_pct, total_data in data_mismatches:
        print(f'  {data_pct}  {path}  (total_data={total_data})')


if __name__ == '__main__':
    main()
