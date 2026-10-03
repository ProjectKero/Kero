#!/usr/bin/env python3
"""Rewrite raw offsets through a byte view of a typed pointer as field paths.

    python tools/fieldify_view.py <file> <Struct> [--apply] [--bare] [--prefer=rot,...] [--funcs=f1,f2] [--skip=f3,f4]

Finds functions in <file> that declare a byte view of a `<Struct> *`
pointer (`u8 *ctx = (u8 *) level;`, where `level` is a parameter or local
of type `<Struct> *`, or the view is cast from a global of that type) and
rewrites, through the view:

    *(T *) (ctx + 0xOFF)   ->  level->a.b.c     (the leaf at OFF has type T)
    (T *) (ctx + 0xOFF)    ->  &level->a.b      (a field at OFF has type T)
    ctx[0xOFF]             ->  level->a         (a u8 field at OFF)
    f(ctx + 0xOFF)         ->  f(&level->a)     (--bare: a struct-typed field at OFF)

Field paths descend into nested structs and arrays (element by element),
using offsets and sizes the real compiler reports, so nothing about the
layout is guessed. Unresolved accesses are listed. Default is a dry run;
always rebuild, check the DOL and compare report.json afterwards. A view
left unused is not removed automatically - delete it by hand.
"""
import glob
import os
import re
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(__file__))
from fieldify_offsets import MWCC, NM, struct_fields  # noqa: E402

SCALARS = {'u8': 1, 's8': 1, 'u16': 2, 's16': 2, 'u32': 4, 's32': 4, 'f32': 4, 'f64': 8, 'BOOL': 4, 'char': 1, 'int': 4}
NUM = r'(0x[0-9A-Fa-f]+|\d+)'


def norm(t):
    t = re.sub(r'\bstruct\s+', '', t)
    return re.sub(r'\s+', ' ', t.replace('*', ' *')).strip()


def struct_headers():
    out = {}
    for p in glob.glob('include/**/*.h', recursive=True):
        if os.path.isfile(p):
            s = open(p, encoding='latin-1').read()
            for m in re.finditer(r'^\}\s*(\w+)\s*;', s, re.M):
                out.setdefault(m.group(1), p.replace(os.sep, '/'))
    if os.path.isfile('include/dolphin/mtx.h'):
        out.setdefault('Vec', 'include/dolphin/mtx.h')
        out.setdefault('Quaternion', 'include/dolphin/mtx.h')
    return out


def array_dims(header, struct):
    """name -> list of array dimensions as written (strings)."""
    h = open(header, encoding='latin-1').read()
    end = re.search(r'\}\s*%s\s*;' % re.escape(struct), h)
    depth, i = 0, end.start()
    while i >= 0:
        depth += {'}': 1, '{': -1}.get(h[i], 0)
        if depth == 0:
            break
        i -= 1
    body = re.sub(r'/\*.*?\*/|//[^\n]*', '', h[i + 1:end.start()], flags=re.S)
    out = {}
    for fm in re.finditer(r'^\s*[A-Za-z_][\w ]*?[\w\*]\s*\**\s*(\w+)\s*((?:\[[^\]]*\])+)\s*;', body, re.M):
        out[fm.group(1)] = re.findall(r'\[([^\]]*)\]', fm.group(2))
    return out


def layout(header, struct, fields, dims):
    """Ask the compiler for each field's offset, the struct's size and each
    array's element count."""
    inc = header.replace('include/', '', 1)
    src = '#include <dolphin/types.h>\n#include <stddef.h>\n#include "%s"\n' % inc
    src += 'char size_[sizeof(%s) + 1];\n' % struct
    for n, _, a in fields:
        src += f'char off_{n}[offsetof({struct}, {n}) + 1];\n'
        if a:
            src += f'char cnt_{n}[sizeof((({struct} *) 0)->{n}) / sizeof((({struct} *) 0)->{n}[0]) + 1];\n'
            src += f'char esz_{n}[sizeof((({struct} *) 0)->{n}[0]) + 1];\n'
    d = tempfile.mkdtemp()
    c, o = os.path.join(d, 'l.c'), os.path.join(d, 'l.o')
    open(c, 'w').write(src)
    r = subprocess.run([MWCC, '-nodefaults', '-nosyspath', '-proc', 'gekko', '-fp', 'hardware', '-align', 'powerpc', '-enum', 'int',
                        '-lang=c', '-i', 'include', '-i', 'build/GKREB2/include', '-c', c, '-o', o], capture_output=True, text=True)
    if r.returncode:
        return None
    vals = {}
    for line in subprocess.run([NM, '-S', o], capture_output=True, text=True).stdout.splitlines():
        p = line.split()
        if len(p) == 4:
            vals[p[3]] = int(p[1], 16) - 1
    return vals


class Layouts:
    def __init__(self):
        self.headers = struct_headers()
        self.cache = {}

    def get(self, struct):
        """[(offset, name, type, count, elemsize)], size"""
        if struct in self.cache:
            return self.cache[struct]
        hdr = self.headers.get(struct)
        res = None
        if hdr:
            try:
                fields = struct_fields(hdr, struct)
            except SystemExit:
                fields = None
            if fields:
                v = layout(hdr, struct, fields, None)
                if v:
                    out = []
                    for n, t, a in fields:
                        if 'off_' + n not in v:
                            continue
                        cnt = v.get('cnt_' + n, 0) if a else 0
                        esz = v.get('esz_' + n, 0) if a else 0
                        out.append((v['off_' + n], n, norm(t), cnt, esz, a))
                    res = (out, v['size_'])
        self.cache[struct] = res
        return res

    def size(self, t):
        t = norm(t)
        if t.endswith('*'):
            return 4
        if t in SCALARS:
            return SCALARS[t]
        lay = self.get(t)
        return lay[1] if lay else None

    def paths(self, struct, depth=0):
        """Yield (offset, path, type) for every field and sub-field."""
        lay = self.get(struct)
        if not lay or depth > 4:
            return
        for off, n, t, cnt, esz, adims in lay[0]:
            if adims:
                if adims != 1 or not cnt or not esz:
                    continue
                for i in range(cnt):
                    eo = off + i * esz
                    p = '%s[%d]' % (n, i)
                    yield eo, p, t
                    if not t.endswith('*') and t not in SCALARS:
                        for so, sp, st in self.paths(t, depth + 1):
                            yield eo + so, p + '.' + sp, st
            else:
                yield off, n, t
                if not t.endswith('*') and t not in SCALARS:
                    for so, sp, st in self.paths(t, depth + 1):
                        yield off + so, n + '.' + sp, st


def compatible(access, field):
    a, f = norm(access), norm(field)
    if a == f:
        return True
    if a.endswith('*') and f.endswith('*') and (a in ('void *', 'u8 *') or f in ('void *',)):
        return False if a.count('*') != f.count('*') else True
    return False


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    apply = '--apply' in sys.argv
    bare = '--bare' in sys.argv
    funcs = None
    skip = set()
    prefer = []
    for a in sys.argv[1:]:
        if a.startswith('--funcs='):
            funcs = set(a.split('=', 1)[1].split(','))
        if a.startswith('--skip='):
            skip = set(a.split('=', 1)[1].split(','))
        if a.startswith('--prefer='):
            prefer = a.split('=', 1)[1].split(',')
    path, struct = args[0], args[1]
    L = Layouts()
    allp = list(L.paths(struct))
    by_off = {}
    for off, p, t in allp:
        by_off.setdefault(off, []).append((p, t))
    for v in by_off.values():  # --prefer'd names, then the shallowest name, first
        v.sort(key=lambda pt: (not any(pt[0].startswith(x) for x in prefer),
                               pt[0].count('.') + pt[0].count('[')))
    s = open(path, encoding='latin-1', newline='').read()
    crlf = '\r\n' in s
    if crlf:
        s = s.replace('\r\n', '\n')
    out = []
    pos = 0
    unresolved = []
    changed = 0
    for fm in re.finditer(r'\n([A-Za-z][^\n;]*?\b(\w+)\(([^;{]*)\)\s*\{)', s):
        name = fm.group(2)
        a = fm.start()
        b = s.find('\n}\n', a)
        if b < 0 or a < pos:
            continue
        if (funcs and name not in funcs) or name in skip:
            continue
        body = s[a:b]
        views = re.findall(r'\bu8 \*(\w+) = \(u8 \*\) \(?(\w+)\)?;', body)
        typed = set(re.findall(r'\b%s \*(\w+)\b' % re.escape(struct), fm.group(3) + body))
        new = body
        for view, base in views:
            if base not in typed:
                continue
            V = re.escape(view)

            def leaf(off, t):
                for p, ft in by_off.get(off, []):
                    if compatible(t, ft):
                        return p
                return None

            def r_deref(m):
                nonlocal changed
                t, off = m.group(1), int(m.group(2), 0)
                p = leaf(off, t)
                if p is None:
                    unresolved.append((name, m.group(0)))
                    return m.group(0)
                changed += 1
                return '%s->%s' % (base, p)

            def r_addr(m):
                nonlocal changed
                t, off = m.group(1).strip(), int(m.group(2), 0)
                tt = t[:-1].strip()  # pointee
                p = leaf(off, tt)
                if p is None:
                    unresolved.append((name, m.group(0)))
                    return m.group(0)
                changed += 1
                return '&%s->%s' % (base, p)

            def r_index(m):
                nonlocal changed
                off = int(m.group(1), 0)
                p = leaf(off, 'u8')
                if p is None:
                    unresolved.append((name, m.group(0)))
                    return m.group(0)
                changed += 1
                return '%s->%s' % (base, p)

            def r_bare(m):
                # a bare `view + OFF` call argument: the address of the
                # struct-typed (Vec, ...) field starting there
                nonlocal changed
                off = int(m.group(2), 0)
                cands = by_off.get(off, [])
                cands = [c for c in cands if c[1] == 'Vec'] + [c for c in cands if c[1] != 'Vec']
                for p, ft in cands:
                    if not ft.endswith('*') and ft not in SCALARS:
                        changed += 1
                        return '%s&%s->%s' % (m.group(1), base, p)
                unresolved.append((name, m.group(0).strip()))
                return m.group(0)

            new = re.sub(r'\*\(([\w ]+?\**) \*\) \(%s \+ %s\)' % (V, NUM), r_deref, new)
            new = re.sub(r'(?<!\*)\(([\w ]+? \*+)\) \(%s \+ %s\)' % (V, NUM), r_addr, new)
            new = re.sub(r'(?<![\w\]])%s\[%s\]' % (V, NUM), r_index, new)
            if bare:
                new = re.sub(r'(?<!\) )([(,] ?)%s \+ %s(?=[,)])' % (V, NUM), r_bare, new)
        out.append(s[pos:a])
        out.append(new)
        pos = b
    out.append(s[pos:])
    res = ''.join(out)
    res = re.sub(r'\(&(\w+->[\w.\[\]]+)\)->', lambda m: m.group(1) + '.', res)
    for fn, u in unresolved:
        print('unresolved', fn, u)
    print('rewrites:', changed)
    if apply:
        if crlf:
            res = res.replace('\n', '\r\n')
        open(path, 'w', encoding='latin-1', newline='').write(res)


if __name__ == '__main__':
    main()
