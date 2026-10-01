#!/usr/bin/env python3
"""Ranks functions below 100% by how much of the diff is not register noise.

For every function under 100% in build/GKREB2/report.json this runs
`tools/elfutil.py diff --full` and counts `<>` rows whose mnemonics differ
(or that exist on one side only). Rows with the same mnemonic on both sides
(register numbering, offsets, branch targets) are not counted. A high count
relative to the function size points at different logic, not scheduling.

usage: python tools/logic_gap_rank.py [MAX_PERCENT] [TOP]
"""
import json
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor


def mnemonic(text):
    text = text.strip()
    return text.split()[0] if text else ''


def score(job):
    unit, func = job
    out = subprocess.run([sys.executable, 'tools/elfutil.py', 'diff',
                          'build/GKREB2/obj/%s.o' % unit, 'build/GKREB2/src/%s.o' % unit,
                          func, '--full'], capture_output=True, text=True).stdout
    n = 0
    for line in out.split('\n'):
        if '<>' not in line:
            continue
        left, right = line.split('<>', 1)
        if mnemonic(left) != mnemonic(right):
            n += 1
    return n


def main():
    max_pct = float(sys.argv[1]) if len(sys.argv) > 1 else 99.0
    top = int(sys.argv[2]) if len(sys.argv) > 2 else 40
    report = json.load(open('build/GKREB2/report.json'))
    jobs = []
    meta = {}
    for u in report['units']:
        unit = u['name'].split('/', 1)[1]
        for f in u.get('functions', []):
            pct = f.get('fuzzy_match_percent', 100)
            if pct < max_pct:
                jobs.append((unit, f['name']))
                meta[(unit, f['name'])] = (pct, int(f['size']))
    with ThreadPoolExecutor(8) as pool:
        scores = list(pool.map(score, jobs))
    rows = sorted(((s, meta[j][0], meta[j][1], j[1], j[0]) for s, j in zip(scores, jobs)), reverse=True)
    for s, pct, size, func, unit in rows[:top]:
        print('%4d mnemonic rows  %5.1f%%  %5d bytes  %s  (%s)' % (s, pct, size, func, unit))


main()
