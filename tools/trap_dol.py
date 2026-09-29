"""Builds a copy of the non-matching game in which every function we have
not decompiled starts with a `trap` instruction, so running it in Dolphin
shows whether our own code is enough to get somewhere.

usage: python tools/trap_dol.py [--elf build_nm/GKREB2/main.elf] [--out PATH]
                                [--disc DIR] [--also NAME] [--list]

Build first with `configure.py --non-matching --all-source --build-dir
build_nm --map` (see the kero-dolphin-trap-run memory for the full recipe):
that links our C for every decompiled unit, NonMatching ones included, and
dtk's retail assembly (`auto_*` objects) for the rest. The linker map says
which object each function came from; every function from an `auto_*`
object gets its first word replaced by `trap` (tw 31, 0, 0). Calling one
raises a program exception, and the SDK's unhandled-exception handler
reports it through OSReport (SRR0 is the trapped function's address),
which Dolphin writes to its log.

--disc DIR writes the trapped game as an extracted disc Dolphin can boot
(`Dolphin -e DIR/sys/main.dol`): copies of the retail disc's files, with
our DOL as sys/main.dol. Copies, not hard links: orig/ denies deletion,
and a hard link would carry that ACL. Boot this rather
than the loose ELF: without the apploader, Dolphin never loads the disc's
file table, so every file lookup after the first screen fails.
--short-movies N (with --disc) cuts every THP movie to N frames so runs
skip the cutscenes (tools/shrink_thp.py).
--no-trap leaves every function alone (a coverage run logs the calls
instead: tools/dolphin_coverage.py).
--list prints the trapped functions instead of writing anything.
--also NAME traps a decompiled function too; trapping one that surely runs
(e.g. MainLoop) checks that a hit really shows up in the log.
"""
import argparse
import os
import re
import shutil
import struct
import subprocess
import sys

sys.path.insert(0, 'tools')
from elfutil import read_elf_sections  # noqa: E402
import shrink_thp  # noqa: E402

TRAP = struct.pack('>I', 0x7FE00008)

# "  00000b78 000004 80006238  4 Nop_80006238 \tNopGameStateSentinel.o "
MAP_SYMBOL = re.compile(r'^\s+[0-9a-f]{8} ([0-9a-f]{6,8}) ([0-9a-f]{8})\s+4 (\S+)\s+(\S+\.o)\s*$')
MAP_SECTION = re.compile(r'^(\.\w+) section layout')


def untouched_functions(map_path, also=()):
    """(address, size, name) of every function linked from an auto_* object,
    plus the functions named in `also`."""
    funcs = []
    section = None
    with open(map_path, encoding='utf-8', errors='replace') as f:
        for line in f:
            m = MAP_SECTION.match(line)
            if m:
                section = m.group(1)
                continue
            if section not in ('.init', '.text'):
                continue
            m = MAP_SYMBOL.match(line)
            if m and (m.group(4).startswith('auto_') or m.group(3) in also):
                size, addr, name = int(m.group(1), 16), int(m.group(2), 16), m.group(3)
                if size:
                    funcs.append((addr, size, name))
    return funcs


def patch(elf, funcs):
    """Writes TRAP at each function's address in the ELF's code sections."""
    data = bytearray(elf)
    sections, _ = read_elf_sections(bytes(data))
    code = [(addr, offset, size) for (_, typ, offset, size, _, addr) in sections if typ == 1 and addr]
    for addr, _, name in funcs:
        for base, offset, size in code:
            if base <= addr < base + size:
                data[offset + addr - base : offset + addr - base + 4] = TRAP
                break
        else:
            raise SystemExit(f'{name} at {addr:08X} is in no loaded section')
    return bytes(data)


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
    ap.add_argument('--elf', default='build_nm/GKREB2/main.elf')
    ap.add_argument('--map', help='linker map (default: <elf>.MAP)')
    ap.add_argument('--out', default='build_nm/GKREB2/main_trapped.elf')
    ap.add_argument('--disc', help='also write the trapped game as a bootable extracted disc here')
    ap.add_argument('--short-movies', type=int, default=0, metavar='FRAMES',
                    help='with --disc, cut every THP movie to this many frames')
    ap.add_argument('--list', action='store_true')
    ap.add_argument('--no-trap', action='store_true',
                    help='trap nothing: the disc gets the all-source game as built (for tools/dolphin_coverage.py)')
    ap.add_argument('--also', action='append', default=[], metavar='NAME')
    args = ap.parse_args()

    funcs = untouched_functions(args.map or args.elf + '.MAP', args.also)
    if args.no_trap:
        funcs = []
    if args.list:
        for addr, size, name in funcs:
            print(f'{addr:08X} {size:6X} {name}')
        return
    with open(args.elf, 'rb') as f:
        elf = f.read()
    with open(args.out, 'wb') as f:
        f.write(patch(elf, funcs))
    print(f'trapped {len(funcs)} functions ({sum(s for _, s, _ in funcs)} bytes) -> {args.out}')
    if args.disc:
        make_disc(args.disc, args.short_movies)
        dol = os.path.join(args.disc, 'sys', 'main.dol')
        subprocess.run([os.path.abspath('build/tools/dtk.exe'), 'elf2dol', args.out, dol], check=True)
        print(f'boot {dol}')


if __name__ == '__main__':
    main()
