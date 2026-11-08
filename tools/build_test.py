#!/usr/bin/env python3
"""Build a bootable disc folder of the game for local testing in Dolphin.

    python tools/build_test.py                 # build + bootable disc folder
    python tools/build_test.py --dol-only      # just a copy of the DOL
    python tools/build_test.py --name mytest   # build/test/mytest (default: test_<date>_<time>)
    python tools/build_test.py --short-movies 30   # cut cutscenes to 30 frames

The DOL is the normal build's build/GKREB2/main.dol, so a local edit (for
example a debugging patch) shows up in it even when it no longer matches.

Output:
  disc folder  build/test/<name>/          boot build/test/<name>/sys/main.dol in Dolphin
  --dol-only   build/test/<name>.dol       a copy of the linked DOL

The disc folder holds copies of the retail disc's files (full-length movies
unless --short-movies is given) with our DOL as sys/main.dol. Boot it the
way you would a retail disc: Dolphin's "Open" on the folder's sys/main.dol.
Boot this rather than the loose ELF: without the apploader, Dolphin never
loads the disc's file table, so every file lookup after the first screen
fails.
"""
import argparse
import datetime
import os
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
sys.path.insert(0, 'tools')
import shrink_thp  # noqa: E402

DOL = os.path.join('build', 'GKREB2', 'main.dol')
OUT = os.path.join('build', 'test')


def run(cmd):
    print('>', ' '.join(cmd), flush=True)
    r = subprocess.run(cmd)
    if r.returncode:
        sys.exit('failed (exit %d): %s' % (r.returncode, ' '.join(cmd)))


def make_disc(disc_dir, short_movies=0, orig_dir='orig/GKREB2'):
    """Lays out an extracted disc in disc_dir from the retail one, copying
    each file once; with short_movies, every .thp holds only that many
    frames. Copies, not hard links: a link shares the original's ACL, and
    orig/ denies deletion, so a linked disc could never be cleaned up."""
    sys_dir = os.path.join(disc_dir, 'sys')
    os.makedirs(sys_dir, exist_ok=True)
    for name in os.listdir(os.path.join(orig_dir, 'sys')):
        if name != 'main.dol' and not os.path.exists(os.path.join(sys_dir, name)):
            shutil.copyfile(os.path.join(orig_dir, 'sys', name), os.path.join(sys_dir, name))
    files = os.path.join(orig_dir, 'files')
    for root, _, names in os.walk(files):
        dest = os.path.join(disc_dir, 'files', os.path.relpath(root, files))
        os.makedirs(dest, exist_ok=True)
        for name in names:
            src, dst = os.path.join(root, name), os.path.join(dest, name)
            if name.lower().endswith('.thp'):
                with open(src, 'rb') as f:
                    movie = f.read()
                if short_movies:
                    movie = shrink_thp.shrink(movie, short_movies)
                if not os.path.exists(dst) or os.path.getsize(dst) != len(movie):
                    with open(dst, 'wb') as f:
                        f.write(movie)
            elif not os.path.exists(dst):
                shutil.copyfile(src, dst)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--name', help='output name under build/test/ (default: test_<date>_<time>)')
    ap.add_argument('-j', type=int, default=8, help='parallel compile jobs (default 8; lower it if memory is short)')
    ap.add_argument('--dol-only', action='store_true', help='write only the DOL, not a disc folder')
    ap.add_argument('--short-movies', type=int, default=0, metavar='N', help='cut every movie to N frames (disc folder only)')
    ap.add_argument('--no-build', action='store_true', help='reuse the last link instead of rebuilding')
    args = ap.parse_args()

    name = args.name or datetime.datetime.now().strftime('test_%Y_%m_%d_%H%M')
    if not args.no_build:
        run(['ninja', '-j', str(args.j), DOL])
    if not os.path.exists(DOL):
        sys.exit('no %s: run without --no-build' % DOL)
    os.makedirs(OUT, exist_ok=True)

    if args.dol_only:
        out = os.path.join(OUT, name + '.dol')
        shutil.copyfile(DOL, out)
        print('\nDOL: %s' % out)
        return

    out = os.path.join(OUT, name)
    make_disc(out, args.short_movies)
    shutil.copyfile(DOL, os.path.join(out, 'sys', 'main.dol'))
    print('\nDisc folder: %s' % out)
    print('Boot: %s' % os.path.join(out, 'sys', 'main.dol'))


if __name__ == '__main__':
    main()
