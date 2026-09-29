"""Builds the all-source non-matching game in build_nm/ for Dolphin runs:
our C for every decompiled unit (NonMatching ones included) plus dtk's
retail assembly for the rest. Feed the result to tools/trap_dol.py.

usage: python tools/build_nm.py [-j N]

configure.py always writes ./build.ninja, which the normal build (and any
other session in this checkout) uses, so this generates the non-matching
file, moves it to build_nm.ninja and regenerates the normal build.ninja
right away. The first pass only knows how to split the DOL; the second,
after the split, knows every unit.
"""
import argparse
import filecmp
import os
import shutil
import subprocess
import sys

NM_ARGS = [
    '--non-matching', '--all-source', '--build-dir', 'build_nm', '--map',
    '--dtk', 'build/tools/dtk.exe', '--objdiff', 'build/tools/objdiff-cli.exe',
    '--compilers', 'build/compilers', '--binutils', 'build/binutils', '--no-progress',
]


def configure_nm():
    """Writes build_nm.ninja, leaving ./build.ninja as the normal build's."""
    shutil.copyfile('build.ninja', 'build.ninja.orig')
    try:
        subprocess.run([sys.executable, 'configure.py', *NM_ARGS], check=True, stdout=subprocess.DEVNULL)
        os.replace('build.ninja', 'build_nm.ninja')
    finally:
        subprocess.run([sys.executable, 'configure.py'], check=True, stdout=subprocess.DEVNULL)
        if not filecmp.cmp('build.ninja', 'build.ninja.orig', shallow=False):
            print('note: build.ninja changed (configure inputs changed since it was last generated)')
        os.remove('build.ninja.orig')


def ninja(*targets, jobs):
    subprocess.run(['ninja', '-f', 'build_nm.ninja', '-j', str(jobs), *targets], check=True)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('-j', type=int, default=12, help='parallel jobs (default 12)')
    args = ap.parse_args()

    # Force a fresh split: splits.txt/symbols.txt may have changed.
    config = os.path.join('build_nm', 'GKREB2', 'config.json')
    if os.path.exists(config):
        os.remove(config)
    configure_nm()
    ninja(config, jobs=args.j)
    configure_nm()
    ninja(os.path.join('build_nm', 'GKREB2', 'main.dol'), jobs=args.j)


if __name__ == '__main__':
    main()
