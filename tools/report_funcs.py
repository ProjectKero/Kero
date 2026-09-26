"""Usage:
    python tools/report_funcs.py <report.json> <unit-suffix>...
        Prints fuzzy_match_percent of every function in units whose name ends
        with one of the given suffixes (e.g. os/OSFatal).
    python tools/report_funcs.py <report.json> --near [MIN_FUZZY] [--top N]
        Lists functions that aren't at 100% but are at least MIN_FUZZY
        (default 90), largest first, with the bytes a full match would add.
    python tools/report_funcs.py <report.json> --unclaimed [--top N]
        Lists functions in units with no source (dtk auto_ blobs), largest
        first."""
import json, sys


def functions(report):
    for u in report['units']:
        for f in u.get('functions', []) or []:
            yield u, f


def main(argv):
    report = json.load(open(argv[1]))
    args = argv[2:]
    top = 50
    if '--top' in args:
        i = args.index('--top')
        top = int(args[i + 1])
        del args[i:i + 2]

    if args and args[0] in ('--near', '--unclaimed'):
        rows = []
        for u, f in functions(report):
            size = int(f.get('size', 0))
            fuzzy = f.get('fuzzy_match_percent', 0)
            auto = '/auto_' in u['name'] or u['name'].startswith('auto_')
            if args[0] == '--near':
                lo = float(args[1]) if len(args) > 1 else 90.0
                if not auto and lo <= fuzzy < 100:
                    rows.append((size, fuzzy, u['name'], f['name']))
            elif auto:
                rows.append((size, fuzzy, u['name'], f['name']))
        rows.sort(reverse=True)
        print('total %d functions, %d bytes' % (len(rows), sum(r[0] for r in rows)))
        for size, fuzzy, unit, name in rows[:top]:
            print('%6d %7.2f  %-44s %s' % (size, fuzzy, unit, name))
        return

    for u, f in functions(report):
        if u['name'].endswith(tuple(args)):
            print('%-40s %-36s %7.2f' % (u['name'], f['name'], f.get('fuzzy_match_percent', 0)))


if __name__ == '__main__':
    main(sys.argv)
