"""Builds the all-source non-matching game in build_nm/ for Dolphin runs:
our C for every decompiled unit (NonMatching ones included) plus dtk's
retail assembly for the rest. Feed the result to tools/trap_dol.py.

usage: python tools/build_nm.py [-j N] [--trace] [--retail UNIT ...]

--trace builds with configure.py --trace: TRACE() calls print through
OSReport (include/game/DebugTrace.h).

--retail relinks with retail's object for the given units (e.g.
doom/z_zone game/AttractMode) in place of ours: bisecting a Dolphin fault
down to the unit whose C behaves differently.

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


def configure_nm(trace=False):
    """Writes build_nm.ninja, leaving ./build.ninja as the normal build's."""
    shutil.copyfile('build.ninja', 'build.ninja.orig')
    try:
        subprocess.run([sys.executable, 'configure.py', *NM_ARGS, *(['--trace'] if trace else [])], check=True, stdout=subprocess.DEVNULL)
        os.replace('build.ninja', 'build_nm.ninja')
    finally:
        subprocess.run([sys.executable, 'configure.py'], check=True, stdout=subprocess.DEVNULL)
        if not filecmp.cmp('build.ninja', 'build.ninja.orig', shallow=False):
            print('note: build.ninja changed (configure inputs changed since it was last generated)')
        os.remove('build.ninja.orig')


def ninja(*targets, jobs):
    subprocess.run(['ninja', '-f', 'build_nm.ninja', '-j', str(jobs), *targets], check=True)


def link_edge_inputs():
    """The explicit inputs of build_nm.ninja's main.elf link edge."""
    lines = open('build_nm.ninja', encoding='utf-8').read().split('\n')
    start = next(i for i, l in enumerate(lines) if l.startswith('build build_nm\\GKREB2\\main.elf'))
    words = []
    for line in lines[start:]:
        words += line.replace('$', ' ').split()
        if not line.rstrip().endswith('$'):
            break
    words = words[words.index('link') + 1:]
    return words[:words.index('|')] if '|' in words else words


def relink_with_retail(units):
    """Relinks main.elf with retail objects for `units`."""
    objs = []
    for path in link_edge_inputs():
        for unit in units:
            ours = os.path.join('build_nm', 'GKREB2', 'src', *unit.split('/')) + '.o'
            if os.path.normcase(path) == os.path.normcase(ours):
                path = os.path.join('build_nm', 'GKREB2', 'obj', *unit.split('/')) + '.o'
                print(f'retail object: {path}')
        objs.append(path)
    rsp = os.path.join('build_nm', 'GKREB2', 'main.elf.rsp')
    with open(rsp, 'w') as f:
        f.write('\n'.join(objs) + '\n')
    subprocess.run([os.path.join('build', 'compilers', 'GC', '1.3.2', 'mwldeppc.exe'),
                    '-fp', 'hardware', '-nodefaults', '-mapunused',
                    '-lcf', os.path.join('build_nm', 'GKREB2', 'ldscript.lcf'),
                    '-map', os.path.join('build_nm', 'GKREB2', 'main.elf.MAP'),
                    '-o', os.path.join('build_nm', 'GKREB2', 'main.elf'), '@' + rsp], check=True)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('-j', type=int, default=12, help='parallel jobs (default 12)')
    ap.add_argument('--trace', action='store_true', help='print TRACE() output through OSReport')
    ap.add_argument('--retail', nargs='+', default=[], metavar='UNIT')
    args = ap.parse_args()

    if args.retail:
        relink_with_retail(args.retail)
        return

    # Force a fresh split: splits.txt/symbols.txt may have changed.
    config = os.path.join('build_nm', 'GKREB2', 'config.json')
    if os.path.exists(config):
        os.remove(config)
    configure_nm(args.trace)
    ninja(config, jobs=args.j)
    configure_nm(args.trace)
    ninja(os.path.join('build_nm', 'GKREB2', 'main.dol'), jobs=args.j)


if __name__ == '__main__':
    main()
