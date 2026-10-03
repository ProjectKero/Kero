#!/usr/bin/env python3
"""Replace raw byte-offset accesses of a struct-typed global with field names.

    python tools/fieldify_offsets.py <header> <StructType> <global> [--apply] [files...]

Asks the real compiler for every named field's offset (never guesses the
layout), then rewrites, outside comments:

    *(T *) (((u8 *) &G) + 0xOFF)     ->  G.field
    *(T *) ((u8 *) &G + 0xOFF)       ->  G.field
    ((u8 *) &G)[0xOFF]               ->  G.field      (u8 fields only)

only when the offset is exactly a field's start and the access type T is
the field's type (a T* access of a void* field is also accepted). Array
fields and anything else are left alone and listed as "unmapped" so the
struct can be extended. Default is a dry run; always rebuild and compare
report.json afterwards.
"""
import os
import re
import subprocess
import sys
import tempfile

MWCC = os.path.abspath('build/compilers/GC/2.6/mwcceppc.exe')
NM = os.path.abspath('build/binutils/powerpc-eabi-nm.exe')


def struct_fields(header, struct):
    h = open(header, encoding='utf-8').read()
    end = re.search(r'\}\s*%s\s*;' % re.escape(struct), h)
    if not end:
        sys.exit(f'{struct} not found in {header}')
    depth, i = 0, end.start()
    while i >= 0:
        depth += {'}': 1, '{': -1}.get(h[i], 0)
        if depth == 0:
            break
        i -= 1
    class M:  # the struct body between its own braces
        def group(self, _):
            return h[i + 1:end.start()]
    m = M()
    body = re.sub(r'/\*.*?\*/|//[^\n]*', '', m.group(1), flags=re.S)
    fields = []
    for fm in re.finditer(r'^\s*([A-Za-z_][\w ]*?[\w\*])\s*(\**)\s*(\w+)\s*((?:\[[^\]]*\])*)\s*;', body, re.M):
        typ = re.sub(r'\s+', ' ', (fm.group(1) + ' ' + fm.group(2)).replace('*', ' *')).strip()
        # padding (pad10, pad_a8, padEnd), not real fields named pad...
        # (pads, padSlotIndex)
        if not re.match(r'pad(_|[0-9A-F]|End$|$)', fm.group(3)):
            # the number of array dimensions, 0 for a plain field
            fields.append((fm.group(3), typ, fm.group(4).count('[')))
    return fields


def field_offsets(header, struct, fields):
    src = '#include <dolphin/types.h>\n#include <stddef.h>\n#include "%s"\n' % header.replace('include/', '', 1)
    src += ''.join(f'char off_{n}[offsetof({struct}, {n}) + 1];\n' for n, _, _ in fields)
    d = tempfile.mkdtemp()
    c, o = os.path.join(d, 'offs.c'), os.path.join(d, 'offs.o')
    open(c, 'w').write(src)
    r = subprocess.run([MWCC, '-nodefaults', '-nosyspath', '-proc', 'gekko', '-fp', 'hardware', '-align', 'powerpc', '-enum', 'int', '-lang=c', '-i', 'include',
                        '-i', 'build/GKREB2/include', '-c', c, '-o', o], capture_output=True, text=True)
    if r.returncode:
        sys.exit(r.stdout + r.stderr)
    offs = {}
    for line in subprocess.run([NM, '-S', o], capture_output=True, text=True).stdout.splitlines():
        p = line.split()
        if len(p) == 4 and p[3].startswith('off_'):
            offs[p[3][4:]] = int(p[1], 16) - 1
    return {offs[n]: (n, t, a) for n, t, a in fields if n in offs}


def norm(t):
    return re.sub(r'\s+', ' ', t.replace('*', ' *')).strip()


def rewrite(text, g, by_off, unmapped):
    ge = re.escape(g)
    base = r'(?:\(\(u8 \*\) ?&%s\)|\(u8 \*\) ?&%s)' % (ge, ge)
    deref = re.compile(r'\*\(([\w ]+?\s*\*+)\) ?\(\s*' + base + r' ?\+ ?(0x[0-9A-Fa-f]+|\d+)\s*\)')
    index = re.compile(r'\(\(u8 \*\) ?&%s\)\[(0x[0-9A-Fa-f]+|\d+)\]' % ge)

    def sub_deref(m):
        t = norm(m.group(1))[:-1].strip()
        off = int(m.group(2), 0)
        f = by_off.get(off)
        if f and not f[2] and (norm(f[1]) == t or (norm(f[1]) == 'void *' and t.endswith('*'))):
            return f'{g}.{f[0]}'
        unmapped.add((off, t))
        return m.group(0)

    def sub_index(m):
        off = int(m.group(1), 0)
        f = by_off.get(off)
        if f and not f[2] and norm(f[1]) == 'u8':
            return f'{g}.{f[0]}'
        unmapped.add((off, 'u8'))
        return m.group(0)

    out, i = [], 0
    for c in re.finditer(r'/\*.*?\*/|//[^\n]*', text, re.S):
        out.append(index.sub(sub_index, deref.sub(sub_deref, text[i:c.start()])))
        out.append(c.group(0))
        i = c.end()
    out.append(index.sub(sub_index, deref.sub(sub_deref, text[i:])))
    return ''.join(out)


def main():
    args = [a for a in sys.argv[1:] if a != '--apply']
    apply = '--apply' in sys.argv
    header, struct, g = args[:3]
    files = args[3:] or [os.path.join(r, f) for r, _, fs in os.walk('src') for f in fs if f.endswith('.c')]
    by_off = field_offsets(header, struct, struct_fields(header, struct))
    unmapped = set()
    for p in files:
        try:
            s = open(p, encoding='utf-8').read()
        except UnicodeDecodeError as e:
            print(f'{p}: skipped (not valid UTF-8: {e})')
            continue
        if g not in s:
            continue
        n = rewrite(s, g, by_off, unmapped)
        if n != s:
            print(f'{p}: {sum(1 for a, b in zip(s.splitlines(), n.splitlines()) if a != b)} line(s)')
            if apply:
                open(p, 'w', encoding='utf-8', newline='').write(n)
    if unmapped:
        print('unmapped (offset, access type) - extend the struct for these:')
        for off, t in sorted(unmapped):
            print(f'  0x{off:X} {t}')


if __name__ == '__main__':
    main()
