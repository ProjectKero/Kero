"""Usage: python tools/report_diff.py <before.json> <after.json> [--all]

Compares two objdiff report.json files function by function and lists
every function whose fuzzy_match_percent changed (regressions first), plus
units that appeared/disappeared. Use it around any header/flag/refactor
change that should be codegen-neutral: snapshot build/GKREB2/report.json
before, regenerate after (`build/tools/objdiff-cli report generate -o
<file>` works even when some unrelated objects fail to build), then diff.
"""
import json, sys


def load(p):
    r = json.load(open(p))
    out = {}
    for u in r['units']:
        for f in u.get('functions', []) or []:
            out[(u['name'], f['name'])] = f.get('fuzzy_match_percent', 0.0)
    return out, {u['name'] for u in r['units']}


a, ua = load(sys.argv[1])
b, ub = load(sys.argv[2])
worse, better = [], []
for k in sorted(set(a) & set(b)):
    if abs(a[k] - b[k]) > 1e-6:
        (worse if b[k] < a[k] else better).append((k, a[k], b[k]))
for tag, rows in (('REGRESSED', worse), ('IMPROVED', better)):
    print('%s: %d' % (tag, len(rows)))
    for (u, f), x, y in rows if '--all' in sys.argv or tag == 'REGRESSED' else rows[:40]:
        print('  %-50s %-40s %7.2f -> %7.2f' % (u, f, x, y))
gone = sorted(set(a) - set(b))
new = sorted(set(b) - set(a))
print('functions only before: %d, only after: %d' % (len(gone), len(new)))
print('units only before: %s' % sorted(ua - ub)[:20])
print('units only after: %s' % sorted(ub - ua)[:20])
