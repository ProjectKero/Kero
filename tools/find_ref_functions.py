#!/usr/bin/env python3
"""Find reference-project functions in the retail DOL.

Compiles reference C files (e.g. an SDK library from another decomp) with
the given MWCC version and flags, then searches the retail main.dol .text
for every compiled function. Words touched by a relocation (calls, address
loads, small-data accesses) are masked out of the comparison, so a hit means
the code is identical up to symbol addresses. Each hit is reported with the
Kero unit that currently claims that address.

    python tools/find_ref_functions.py --include C:/Dev/ttyd/libs/dolsdk2004/include \\
        C:/Dev/ttyd/libs/dolsdk2004/src/mtx/*.c

Functions shorter than --min-size bytes are skipped (too generic to place).
"""
import argparse
import glob
import os
import re
import struct
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
from elfutil import read_elf_sections, get_str  # noqa: E402

SDK_FLAGS = [
    '-nodefaults', '-proc', 'gekko', '-align', 'powerpc', '-enum', 'int', '-fp', 'hardware',
    '-Cpp_exceptions', 'off', '-O4,p', '-inline', 'auto', '-pragma', 'cats off',
    '-pragma', 'warn_notinlined off', '-maxerrors', '1', '-nosyspath', '-RTTI', 'off',
    '-str', 'reuse', '-use_lmw_stmw', 'on', '-multibyte', '-DNDEBUG=1', '-DDOLPHIN_SDK',
]


MIN_UNMASKED = 12  # instructions that must compare exactly (see --min-unmasked)


def load_dol(path):
    d = open(path, 'rb').read()
    offs = struct.unpack('>18I', d[0:72])
    addrs = struct.unpack('>18I', d[72:144])
    sizes = struct.unpack('>18I', d[144:216])
    # sections 0-6 are text
    return [(addrs[i], d[offs[i]:offs[i] + sizes[i]]) for i in range(7) if sizes[i]]


def load_claims(path):
    claims = []
    cur = None
    for line in open(path, encoding='utf-8'):
        line = line.rstrip('\n')
        if line and not line.startswith('\t') and line.endswith(':'):
            cur = line[:-1]
        m = re.match(r'\t\.(?:text|init)\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)', line)
        if m and cur:
            claims.append((int(m.group(1), 16), int(m.group(2), 16), cur))
    return claims


def owner(claims, addr):
    for a, b, unit in claims:
        if a <= addr < b:
            return unit
    return '(unclaimed)'


def functions(obj):
    """Yield (name, bytes, masked-word-offsets) for each .text function."""
    sections, shstr = read_elf_sections(obj)
    names = [get_str(obj, s[0], shstr) for s in sections]
    text_idx = [i for i, n in enumerate(names) if n == '.text']
    if not text_idx:
        return
    ti = text_idx[0]
    text = obj[sections[ti][2]:sections[ti][2] + sections[ti][3]]
    symtab = sections[names.index('.symtab')]
    strtab = sections[names.index('.strtab')]
    masked = set()
    for i, n in enumerate(names):
        if n == '.rela.text':
            s = sections[i]
            for off in range(s[2], s[2] + s[3], 12):
                r_off = struct.unpack('>I', obj[off:off + 4])[0]
                masked.add(r_off & ~3)
    syms = []
    for off in range(symtab[2], symtab[2] + symtab[3], 16):
        st_name, st_value, st_size, st_info, _, st_shndx = struct.unpack('>IIIBBH', obj[off:off + 16])
        if st_shndx == ti and (st_info & 0xF) == 2 and st_size:
            syms.append((get_str(obj, st_name, strtab[2]), st_value, st_size))
    for name, value, size in syms:
        body = text[value:value + size]
        mask = {o - value for o in masked if value <= o < value + size}
        yield name, body, mask


def search(dol, body, mask):
    words = len(body) // 4
    # anchor on the longest run of unmasked words
    best, run_start, i = (0, 0), None, 0
    for i in range(words + 1):
        if i < words and i * 4 not in mask:
            if run_start is None:
                run_start = i
        else:
            if run_start is not None and i - run_start > best[0]:
                best = (i - run_start, run_start)
            run_start = None
    length, start = best
    # Short call-forwarding thunks (prologue, one bl, epilogue) match every
    # function of the same shape once the call is masked; demand real content.
    if length < 2 or words - len(mask) < MIN_UNMASKED:
        return []
    anchor = body[start * 4:(start + length) * 4]
    hits = []
    for base, data in dol:
        pos = data.find(anchor)
        while pos != -1:
            fstart = pos - start * 4
            if fstart >= 0 and fstart % 4 == 0 and fstart + len(body) <= len(data):
                ok = all(w * 4 in mask or data[fstart + w * 4:fstart + w * 4 + 4] == body[w * 4:w * 4 + 4]
                         for w in range(words))
                if ok:
                    hits.append(base + fstart)
            pos = data.find(anchor, pos + 4)
    return hits


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('sources', nargs='+')
    ap.add_argument('--include', action='append', default=[], help='extra -i directory (repeatable)')
    ap.add_argument('--mw', default='GC/1.2.5n', help='compiler version under build/compilers')
    ap.add_argument('--flag', action='append', default=[], help='extra compiler flag (repeatable)')
    ap.add_argument('--min-size', type=int, default=0x20)
    ap.add_argument('--verbose', action='store_true', help='also list functions with no hit')
    ap.add_argument('--min-unmasked', type=int, default=12,
                    help='minimum exactly-compared instructions; lower it to see short functions')
    args = ap.parse_args()
    global MIN_UNMASKED
    MIN_UNMASKED = args.min_unmasked

    mwcc = os.path.join(ROOT, 'build', 'compilers', *args.mw.split('/'), 'mwcceppc.exe')
    dol = load_dol(os.path.join(ROOT, 'orig', 'GKREB2', 'sys', 'main.dol'))
    claims = load_claims(os.path.join(ROOT, 'config', 'GKREB2', 'splits.txt'))
    sources = [p for pat in args.sources for p in (glob.glob(pat) or [pat])]
    tmp = tempfile.mkdtemp()
    for src in sources:
        out = os.path.join(tmp, os.path.basename(src) + '.o')
        inc = []
        for d in args.include + [os.path.dirname(os.path.abspath(src))]:
            inc += ['-i', d]
        cmd = [mwcc] + SDK_FLAGS + [f for fl in args.flag for f in fl.split()] + inc + ['-c', src, '-o', out]
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode != 0 or not os.path.exists(out):
            err = [l for l in (r.stdout + r.stderr).split('\n') if 'Error' in l or l.startswith('#   ')]
            print(f'{src}: compile failed {err[:3]}')
            continue
        obj = open(out, 'rb').read()
        for name, body, mask in functions(obj):
            if len(body) < args.min_size:
                continue
            hits = search(dol, body, mask)
            for h in hits:
                print(f'{os.path.basename(src):24} {name:36} 0x{len(body):04X} -> 0x{h:08X}  {owner(claims, h)}')
            if not hits and args.verbose:
                print(f'{os.path.basename(src):24} {name:36} 0x{len(body):04X}    (no match)')


if __name__ == '__main__':
    main()
