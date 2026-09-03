"""Look up per-function fuzzy_match_percent from build/GKREB2/report.json
for an arbitrary list of function names.

Reusable for auditing a batch of dispatch-table/cluster entries at once
(e.g. "which of these 343 named table handlers are still <100%?") without
hand-disassembling every candidate - run `ninja build/GKREB2/report.json`
first so the report is fresh.

Usage:
    python tools/fn_match_status.py names.txt
    python tools/fn_match_status.py < names.txt
    echo SomeFunctionName | python tools/fn_match_status.py

`names.txt` (or stdin) is one function name per line; tab-separated lines
are also accepted (e.g. "idx\\taddr\\tname"), in which case the LAST field
is taken as the name.
"""
import json
import sys


def load_fn_table(report_path='build/GKREB2/report.json'):
    d = json.load(open(report_path, encoding='utf-8'))
    fn_pct = {}
    for u in d['units']:
        for f in u.get('functions', []):
            fn_pct[f['name']] = (f.get('fuzzy_match_percent'), u['name'])
    return fn_pct


def read_names(source):
    names = []
    for line in source:
        line = line.rstrip('\n')
        if not line:
            continue
        parts = line.split('\t')
        names.append(parts[-1])
    return names


def main():
    if len(sys.argv) > 1:
        with open(sys.argv[1], encoding='utf-8') as f:
            names = read_names(f)
    else:
        names = read_names(sys.stdin)

    fn_pct = load_fn_table()

    print('total names:', len(names))
    missing = [n for n in names if n not in fn_pct]
    notfull = [(n, fn_pct[n]) for n in names
               if n in fn_pct and (fn_pct[n][0] is None or fn_pct[n][0] < 100.0)]

    print('not found in report:', len(missing))
    for m in missing:
        print(' MISSING', m)
    print('less than 100%:', len(notfull))
    for n, (pct, unit) in notfull:
        print(f' {pct:6.2f}%  {n}  ({unit})')


if __name__ == '__main__':
    main()
