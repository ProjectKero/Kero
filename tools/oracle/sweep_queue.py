#!/usr/bin/env python3
"""Run lever_sweep.py over a queue of functions, committing and pushing each
report (handoffs/sweeps/<Func>.md) as it is written. Functions that already
have a report are skipped, so the command can be rerun after a stop.

    MWCC_ORACLE_ROOT=... python tools/oracle/sweep_queue.py handoffs/sweeps/queue.txt [--reverse]
        [--workers N] [--rounds 1] [--always]

The queue file lists one function per line (`#` starts a comment).
"""
import argparse
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
HERE = os.path.dirname(os.path.abspath(__file__))


def git(*args, check=True):
    return subprocess.run(['git', *args], cwd=ROOT, capture_output=True, text=True, check=check)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('queue')
    ap.add_argument('--reverse', action='store_true')
    ap.add_argument('--workers', type=int)
    ap.add_argument('--rounds', type=int, default=1)
    ap.add_argument('--always', action='store_true', help="passed to lever_sweep (run every round)")
    args = ap.parse_args()
    funcs = [l.split('#')[0].strip() for l in open(os.path.join(ROOT, args.queue), encoding='utf-8')]
    funcs = [f for f in funcs if f]
    if args.reverse:
        funcs.reverse()
    for func in funcs:
        git('pull', '--rebase', '-q', check=False)
        out = os.path.join(ROOT, 'handoffs', 'sweeps', func + '.md')
        if os.path.exists(out):
            print(f'{func}: report exists, skipped', flush=True)
            continue
        cmd = [sys.executable, os.path.join(HERE, 'lever_sweep.py'), func, '--rounds', str(args.rounds), '--out', out]
        if args.workers:
            cmd += ['--workers', str(args.workers)]
        if args.always:
            cmd.append('--always')
        print(f'{func}: sweeping', flush=True)
        r = subprocess.run(cmd, cwd=ROOT)
        if r.returncode or not os.path.exists(out):
            print(f'{func}: lever_sweep failed (exit {r.returncode}); continuing', flush=True)
            continue
        git('add', out)
        git('commit', '-q', '-m', f'Sweep: {func}')
        for _ in range(4):
            if git('pull', '--rebase', '-q', check=False).returncode == 0 and git('push', '-q', check=False).returncode == 0:
                break
    print('queue finished', flush=True)


if __name__ == '__main__':
    main()
