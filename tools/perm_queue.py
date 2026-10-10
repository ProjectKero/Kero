#!/usr/bin/env python3
"""Run the permuter over a list of functions, one at a time.

Usage: python tools/perm_queue.py <list.txt> [--jobs N] [--wall SECONDS]

list.txt: one `game/<Unit> <Function>` per line. Results are appended to
perm_queue_results.txt (function, base score, best score, output dir).
A score of 0 means a candidate with identical mnemonics and registers;
read it with `python tools/perm_diff.py <dir>` before applying.
"""
import re, subprocess, sys, time, argparse
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ap = argparse.ArgumentParser()
ap.add_argument('list'); ap.add_argument('--jobs', type=int, default=16)
ap.add_argument('--wall', type=int, default=900); ap.add_argument('--stall', type=int, default=420)
a = ap.parse_args()
ansi = re.compile(r'\x1b\[[0-9;]*m')
res = open(ROOT / 'perm_queue_results.txt', 'a')
for line in Path(a.list).read_text().split('\n'):
    line = line.strip()
    if not line or line.startswith('#'): continue
    unit, fn = line.split()[:2]
    work = ROOT / 'tools' / 'permuter_work' / fn
    if not work.exists():
        r = subprocess.run([sys.executable, 'tools/permuter_new.py', fn, 'build/GKREB2/asm/%s.s' % unit,
                            str(work), '--base', 'src/%s.c' % unit, '--src-path', 'src/%s.c' % unit],
                           cwd=ROOT, capture_output=True, text=True)
        if not work.exists():
            res.write('%s SCAFFOLD-FAILED\n' % fn); res.flush(); continue
    log = ROOT / 'tools' / 'permuter_work' / (fn + '.log')
    with open(log, 'wb') as lf:
        p = subprocess.Popen([sys.executable, 'tools/permuter_run.py', str(work), '-j', str(a.jobs),
                              '--best-only', '--stop-on-zero', '--stall-timeout', str(a.stall)],
                             cwd=ROOT, stdout=lf, stderr=subprocess.STDOUT)
        t0 = time.time()
        while p.poll() is None and time.time() - t0 < a.wall:
            time.sleep(5)
        if p.poll() is None:
            subprocess.run(['taskkill', '/PID', str(p.pid), '/T', '/F'], capture_output=True)
    txt = ansi.sub('', log.read_bytes().decode('utf8', 'ignore').replace('\r', '\n'))
    base = re.findall(r'base score = (\d+)', txt)
    best = re.findall(r'new best score! \((\d+) vs', txt)
    zero = 'Found zero score' in txt
    iters = re.findall(r'iteration (\d+)', txt)
    outs = sorted(work.glob('output-*'), key=lambda d: d.stat().st_mtime)
    res.write('%s base=%s best=%s zero=%s iters=%s out=%s\n' % (
        fn, base[-1] if base else '?', best[-1] if best else (base[-1] if base else '?'), zero,
        iters[-1] if iters else '?', outs[-1].name if outs else '-'))
    res.flush()
