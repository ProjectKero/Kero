"""Find candidate file-fusion groups: address-contiguous runs of .text splits
across DIFFERENT source files in config/GKREB2/splits.txt, cross-referenced
against each file's Matching/NonMatching status in configure.py.

Standing project task ("kero_file_fusion" memory): many functions were split
into their own file while landing incrementally, before their mutual .text
address-contiguity (and hence likely-same-retail-TU origin) was noticed.
Re-run this periodically as more functions land - newly-Matching files can
create new same-status contiguous runs. A "same status" run marked with ***
is the safe default to merge; a mixed-status run can still be merged (the
combined Object is governed by the worst function) but verify every function
individually post-merge since match tracking is per-symbol, not per-file.

Usage:
    python tools/fusion_scan.py                  # all contiguous runs
    python tools/fusion_scan.py --same-status     # only uniform-status runs
    python tools/fusion_scan.py --min-files 3     # only runs of >=3 files
"""
import argparse
import re


def parse_splits(splits_path='config/GKREB2/splits.txt'):
    entries = []
    cur_file = None
    with open(splits_path, encoding='utf-8') as f:
        for line in f:
            m = re.match(r'^(\S+\.c):\s*$', line)
            if m:
                cur_file = m.group(1)
                continue
            m = re.match(r'^\s*\.text\s+start:(0x[0-9A-Fa-f]+)\s+end:(0x[0-9A-Fa-f]+)', line)
            if m and cur_file:
                entries.append((int(m.group(1), 16), int(m.group(2), 16), cur_file))
    entries.sort()
    return entries


def parse_status(configure_path='configure.py'):
    with open(configure_path, encoding='utf-8') as f:
        content = f.read()
    status = {}
    for m in re.finditer(r'Object\((\w+),\s*"([^"]+\.c)"\)', content):
        status[m.group(2)] = m.group(1)
    return status


def find_runs(entries):
    runs = []
    i = 0
    while i < len(entries) - 1:
        run = [entries[i]]
        j = i
        while (j + 1 < len(entries)
               and entries[j][1] == entries[j + 1][0]
               and entries[j][2] != entries[j + 1][2]):
            run.append(entries[j + 1])
            j += 1
        if len(run) > 1:
            runs.append(run)
        i = j + 1 if j > i else i + 1
    return runs


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--same-status', action='store_true',
                     help='only print runs where every file has the same Matching/NonMatching status')
    ap.add_argument('--min-files', type=int, default=2)
    ap.add_argument('--min-size', type=int, default=0, help='minimum total byte span')
    args = ap.parse_args()

    entries = parse_splits()
    status = parse_status()
    runs = find_runs(entries)

    print(f'total .text split entries: {len(entries)}')
    print(f'contiguous multi-file runs: {len(runs)}\n')

    for run in runs:
        if len(run) < args.min_files:
            continue
        total_size = run[-1][1] - run[0][0]
        if total_size < args.min_size:
            continue
        files = [r[2] for r in run]
        statuses = [status.get(f, 'MISSING') for f in files]
        same_status = len(set(statuses)) == 1
        if args.same_status and not same_status:
            continue
        marker = '***' if same_status else '   '
        print(f'{marker} {hex(run[0][0])}-{hex(run[-1][1])} ({total_size} bytes, {len(run)} files)')
        for fname, s in zip(files, statuses):
            print(f'      {s:12s} {fname}')
        print()


if __name__ == '__main__':
    main()
