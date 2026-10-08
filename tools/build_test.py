#!/usr/bin/env python3
"""Build a DOL (or a bootable disc folder) of our own code for local testing.

    python tools/build_test.py                 # all-source DOL + bootable disc
    python tools/build_test.py --dol-only      # just the DOL, fast
    python tools/build_test.py --name mytest   # build_nm/mytest (default: test_<date>_<time>)
    python tools/build_test.py --short-movies 30   # cut cutscenes to 30 frames
    python tools/build_test.py --trap          # trap every function we have not decompiled
    python tools/build_test.py --trace         # TRACE() calls print through OSReport

The build is the all-source one (tools/build_nm.py): our C for every
decompiled unit, NonMatching ones included, plus dtk's retail assembly for
the rest. It runs in build_nm/ and does not touch the normal build/.

Output:
  disc folder  build_nm/<name>/          boot build_nm/<name>/sys/main.dol in Dolphin
  --dol-only   build_nm/<name>.dol       a copy of the linked DOL

The disc folder holds copies of the retail disc's files (full-length movies
unless --short-movies is given) with our DOL as sys/main.dol. Boot it the
way you would a retail disc: Dolphin's "Open" on the folder's sys/main.dol.
"""
import argparse
import datetime
import os
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
DOL = os.path.join('build_nm', 'GKREB2', 'main.dol')
ELF = os.path.join('build_nm', 'GKREB2', 'main.elf')


def run(cmd):
    print('>', ' '.join(cmd), flush=True)
    r = subprocess.run(cmd)
    if r.returncode:
        sys.exit('failed (exit %d): %s' % (r.returncode, ' '.join(cmd)))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--name', help='output name under build_nm/ (default: test_<date>_<time>)')
    ap.add_argument('-j', type=int, default=8, help='parallel compile jobs (default 8; lower it if memory is short)')
    ap.add_argument('--dol-only', action='store_true', help='write only the DOL, not a disc folder')
    ap.add_argument('--trap', action='store_true', help='trap every function that is still retail assembly')
    ap.add_argument('--short-movies', type=int, metavar='N', help='cut every movie to N frames (disc folder only)')
    ap.add_argument('--no-build', action='store_true', help='reuse the last build_nm link instead of rebuilding')
    ap.add_argument('--trace', action='store_true', help='print TRACE() output through OSReport (include/game/DebugTrace.h)')
    args = ap.parse_args()

    name = args.name or datetime.datetime.now().strftime('test_%Y_%m_%d_%H%M')
    if not args.no_build:
        run([sys.executable, 'tools/build_nm.py', '-j', str(args.j), *(['--trace'] if args.trace else [])])
    if not os.path.exists(DOL):
        sys.exit('no %s: run without --no-build' % DOL)

    if args.dol_only and not args.trap:
        out = os.path.join('build_nm', name + '.dol')
        shutil.copyfile(DOL, out)
        print('\nDOL: %s' % out)
        return

    cmd = [sys.executable, 'tools/trap_dol.py', '--elf', ELF]
    if not args.trap:
        cmd.append('--no-trap')
    if args.dol_only:
        out = os.path.join('build_nm', name + '.dol')
        cmd += ['--out', out]
    else:
        out = os.path.join('build_nm', name)
        cmd += ['--disc', out]
        if args.short_movies:
            cmd += ['--short-movies', str(args.short_movies)]
    run(cmd)
    if args.dol_only:
        print('\nDOL: %s' % out)
    else:
        print('\nDisc folder: %s' % out)
        print('Boot: %s' % os.path.join(out, 'sys', 'main.dol'))


if __name__ == '__main__':
    main()
