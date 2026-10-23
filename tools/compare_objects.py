"""Compare every built object with the split retail object, symbol by symbol.

    python tools/compare_objects.py [--baseline FILE] [--all]

For each unit with both build/GKREB2/obj/<unit>.o (split from the retail DOL)
and build/GKREB2/src/<unit>.o (built from this checkout), compares the size and
bytes of every function and data symbol the retail object defines (.bss
symbols by size only) and prints one line per symbol that differs, then a
count. Even where main.dol matches, some lines remain (renumbered static
locals, split padding, a few asm functions):
handoffs/compare_objects.baseline.txt holds them, and --baseline FILE prints
only the lines not in FILE. Units that are not Matching in configure.py are
skipped unless --all is given.

Use it when `ninja build/GKREB2/ok` fails on a new machine: functions in
compiled units mean the compiler differs; data symbols or assembled units
point at the assembler or linker.
"""
import argparse
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import elfutil  # noqa: E402


def matching_units():
    text = open(os.path.join(ROOT, 'configure.py'), encoding='utf-8').read()
    return {m.group(1)[:-2] for m in re.finditer(r'Object\(Matching, "([^"]+)"', text)}


def symbols(path):
    out = {}
    for name, value, size, info, shndx, secname in elfutil.list_symbols(path):
        # Split padding (gap_*) and anonymous pool labels (@N, ...data.N) have
        # no counterpart by name in a built object.
        if size > 0 and (info & 0xF) in (1, 2) and shndx and not re.match(r'gap_|@|\.\.\.', name):
            out[name] = (size, secname)
    return out


def report(line, known):
    if line in known:
        return 0
    print(line, flush=True)
    return 1


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--all', action='store_true', help='also list units that are not Matching')
    ap.add_argument('--baseline', help='a file of lines from a machine whose main.dol matches; print only new ones')
    args = ap.parse_args()
    known = set()
    if args.baseline:
        known = set(open(args.baseline, encoding='utf-8').read().splitlines())
    os.chdir(ROOT)
    matching = matching_units()
    bad = 0
    for target in sorted(glob.glob('build/GKREB2/obj/**/*.o', recursive=True)):
        unit = os.path.relpath(target, 'build/GKREB2/obj')[:-2].replace(os.sep, '/')
        built = os.path.join('build/GKREB2/src', unit + '.o')
        if not os.path.exists(built) or (not args.all and unit not in matching):
            continue
        ours = symbols(built)
        for name, (size, secname) in symbols(target).items():
            if name not in ours:
                bad += report(f'{unit}: {name} ({secname}) missing', known)
                continue
            if ours[name][0] != size:
                bad += report(f'{unit}: {name} ({secname}) size {ours[name][0]:#x}, retail {size:#x}', known)
                continue
            if secname in ('.bss', '.sbss', '.sbss2'):
                continue  # no file bytes, only the size
            a = elfutil.raw_symbol_bytes(target, name)[0]
            b = elfutil.raw_symbol_bytes(built, name)[0]
            if a != b:
                bad += report(f'{unit}: {name} ({secname}) bytes differ', known)
    print(f'{bad} symbol(s) differ')


if __name__ == '__main__':
    main()
