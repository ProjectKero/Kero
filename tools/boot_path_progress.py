"""Progress toward the boot-to-title goal: how much of the code that runs
between power-on and the title screen's first frame matches retail.

usage: python tools/boot_path_progress.py [report.json ...] [--list]

The function set is everything reachable by direct calls (`bl`) in
retail's disassembly (build/GKREB2/asm) from main, the front end's init
and update, its phase handlers up to the title screen, and the callbacks
and threads started during boot. That over-approximates what actually
runs, but it is fixed, so scores from different commits compare. Each
report is scored by function address, so renames don't matter:
  matched  - bytes in functions at 100%
  fuzzy    - size-weighted fuzzy match
"""
import collections
import glob
import json
import re
import sys

SEEDS = [
    'main', 'InitFrontEndState', 'UpdateFrontEndState', 'FrontEndEntry', 'FrontEndFirstBoot',
    'RunFrontEndLoadSequence', 'UpdateTitleScreenState', 'PollForResetOrDiscError',
    'DvdDriveStatusThreadMain', 'CardWorkerThreadMain',
]


def boot_path_addresses():
    calls = collections.defaultdict(set)
    addr = {}
    cur = None
    for path in glob.glob('build/GKREB2/asm/**/*.s', recursive=True):
        for line in open(path, errors='replace'):
            m = re.match(r'\.fn (\S+),', line)
            if m:
                cur = m.group(1)
                continue
            if line.startswith('.endfn'):
                cur = None
                continue
            if cur is None:
                continue
            if cur not in addr:
                m = re.match(r'/\* ([0-9A-F]{8}) ', line.strip())
                if m:
                    addr[cur] = int(m.group(1), 16)
            m = re.search(r'\bbl\s+(\w+)', line)
            if m:
                calls[cur].add(m.group(1))
    seen = set()
    stack = list(SEEDS)
    while stack:
        f = stack.pop()
        if f in seen:
            continue
        seen.add(f)
        stack.extend(calls.get(f, ()))
    return {addr[f]: f for f in seen if f in addr}


def score(report_path, addresses):
    rep = json.load(open(report_path))
    by_addr = {}
    for unit in rep['units']:
        for fn in unit.get('functions', []):
            va = int(fn.get('metadata', {}).get('virtual_address', 0))
            by_addr[va] = (fn['name'], int(fn.get('size', 0)), fn.get('fuzzy_match_percent', 0.0))
    total = matched = fuzzy = n100 = 0
    rows = []
    for va in addresses:
        if va not in by_addr:
            continue
        name, size, pct = by_addr[va]
        total += size
        fuzzy += size * pct / 100
        if pct >= 100:
            matched += size
            n100 += 1
        rows.append((pct, size, name))
    return total, matched, fuzzy, n100, len(rows), rows


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    reports = args or ['build/GKREB2/report.json']
    addresses = boot_path_addresses()
    first = None
    for path in reports:
        total, matched, fuzzy, n100, n, rows = score(path, addresses)
        print('%s: %d functions, %d bytes' % (path, n, total))
        print('  matched %6.2f%%  (%d/%d functions at 100%%)' % (100 * matched / total, n100, n))
        print('  fuzzy   %6.2f%%' % (100 * fuzzy / total))
        if first is None:
            first = (matched, n100)
        elif first != (matched, n100):
            # How much of what the first (baseline) report left unmatched is now done.
            base_matched, base_n100 = first
            print('  gap closed since %s: %.1f%% of bytes, %d of %d functions (%.1f%%)' % (
                reports[0], 100 * (matched - base_matched) / (total - base_matched),
                n100 - base_n100, n - base_n100, 100 * (n100 - base_n100) / (n - base_n100)))
        if '--list' in sys.argv:
            for pct, size, name in sorted(rows):
                if pct < 100:
                    print('  %6.2f %6d %s' % (pct, size, name))


if __name__ == '__main__':
    main()
