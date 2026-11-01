#!/usr/bin/env python3
"""Run construct_search.py over many functions in parallel, one result file each.

    MWCC_ORACLE_ROOT=... python tools/oracle/construct_survey.py [FUNC ...] [-j N] [--depth 3]
        [--beam 2000] [--per-set 4] [--classes GPR,FPR] [--out handoffs/construct_search] [--redo]
    python tools/oracle/construct_survey.py --summary [--out ...]

With no FUNC, every function under 100% in build/GKREB2/report.json (smallest
unit first). Each (function, class) runs in its own process with no time
limit and writes OUT/FUNC.CLASS.txt; existing files are skipped unless --redo,
so the command can be stopped and rerun, and two machines can share the
directory through git. --summary lists, per file, the best wrong count and
its edits.
"""
import argparse
import glob
import json
import os
import re
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))


def remaining():
    r = json.load(open(os.path.join(ROOT, 'build/GKREB2/report.json'), encoding='utf-8'))
    rows = []
    for u in r['units']:
        for f in u.get('functions', []):
            if f.get('fuzzy_match_percent', 0) < 100:
                rows.append((int(u.get('measures', {}).get('total_code', 0)), f['name']))
    return [n for _, n in sorted(rows)]


def run(job):
    func, cls, a = job
    path = os.path.join(a.out, f'{func}.{cls}.txt')
    if os.path.exists(path) and not a.redo:
        with open(path, encoding='utf-8') as fh:
            done = '# exit 0,' in fh.read(300)
        if done:
            return path, 'skipped'  # a run that failed (killed, crashed) is run again
    t0 = time.time()
    cmd = [sys.executable, os.path.join(HERE, 'construct_search.py'), func, '--class', cls,
           '--depth', str(a.depth), '--beam', str(a.beam), '--per-set', str(a.per_set),
           '--checkpoint', os.path.join(a.checkpoints or a.out, f'{func}.{cls}.ckpt')]  # resume after a kill, or deepen
    p = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
    body = p.stdout + (('\n--- stderr ---\n' + p.stderr[-4000:]) if p.returncode else '')
    with open(path + '.tmp', 'w', encoding='utf-8', newline='\n') as fh:
        fh.write(f'# construct_search.py {" ".join(cmd[2:])}\n# exit {p.returncode}, {time.time() - t0:.0f}s\n{body}')
    os.replace(path + '.tmp', path)
    return path, f'exit {p.returncode}, {time.time() - t0:.0f}s'


def summary(out):
    for path in sorted(glob.glob(os.path.join(out, '*.txt'))):
        text = open(path, encoding='utf-8').read()
        name = os.path.basename(path)[:-4]
        head = re.search(r'wrong against retail: (\[.*?\])', text)
        best = re.search(r'^   (\d+) wrong \((\d+) edits\).*?:\n((?:      - .*\n)+)', text, re.M)
        if head and head.group(1) == '[]':
            print(f'{name}: already right')
        elif best:
            print(f'{name}: base {len(json.loads(head.group(1)))} wrong -> best {best.group(1)}')
            print(best.group(3).rstrip())
        elif 'no edit set' in text:
            print(f'{name}: base {head.group(1) if head else "?"}; no edit set helps')
        else:
            print(f'{name}: {text.splitlines()[1] if len(text.splitlines()) > 1 else "?"} (see the file)')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('funcs', nargs='*')
    ap.add_argument('-j', type=int, default=os.cpu_count() or 2)
    ap.add_argument('--depth', type=int, default=3)
    ap.add_argument('--beam', type=int, default=2000)
    ap.add_argument('--per-set', type=int, default=4)
    ap.add_argument('--classes', default='GPR,FPR')
    ap.add_argument('--out', default=os.path.join(ROOT, 'handoffs', 'construct_search'))
    ap.add_argument('--checkpoints', help='where each run keeps FUNC.CLASS.ckpt (default: --out). Point a deeper survey '
                    "at a shallower one's checkpoints and each search continues from that depth")
    ap.add_argument('--redo', action='store_true')
    ap.add_argument('--summary', action='store_true')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    if a.checkpoints:
        os.makedirs(a.checkpoints, exist_ok=True)
    if a.summary:
        summary(a.out)
        return
    funcs = a.funcs or remaining()
    jobs = [(f, c, a) for f in funcs for c in a.classes.split(',')]
    print(f'{len(jobs)} runs on {a.j} workers -> {a.out}', flush=True)
    with ThreadPoolExecutor(a.j) as pool:
        for path, status in pool.map(run, jobs):
            print(f'{os.path.basename(path)}: {status}', flush=True)


if __name__ == '__main__':
    main()
