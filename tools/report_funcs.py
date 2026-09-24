"""Usage: python tools/report_funcs.py <report.json> <unit-suffix>...
Prints fuzzy_match_percent of every function in units whose name ends with
one of the given suffixes (e.g. os/OSFatal)."""
import json, sys
r = json.load(open(sys.argv[1]))
for u in r['units']:
    if u['name'].endswith(tuple(sys.argv[2:])):
        for f in u.get('functions', []) or []:
            print('%-40s %-36s %7.2f' % (u['name'], f['name'], f.get('fuzzy_match_percent', 0)))
