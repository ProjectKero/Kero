"""Find raw byte-offset accesses through struct pointers that name the field.

python tools/fieldify_ptr.py [--apply] [files...]

For every `StructType *name` parameter or local in src/ (or the given
files), looks at accesses like

    *(T *) ((u8 *) name + 0xOFF)     M2C_FIELD(name, T *, 0xOFF)
    ((u8 *) name)[0xOFF]             *((u8 *) name + 0xOFF)

and asks the real compiler for StructType's field offsets (see
fieldify_offsets.py). An access that starts exactly at a named field is
listed as SAME (the access type is the field's type) or DIFF (another
type). --apply rewrites the SAME ones as `name->field`; DIFF ones are
left for a person, since the type difference may be the real bug or the
struct's. Always rebuild and compare report.json afterwards.
"""
import glob
import os
import re
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(__file__))
from fieldify_offsets import MWCC, NM, field_offsets, norm, struct_fields  # noqa: E402

NUM = r'(0x[0-9A-Fa-f]+|\d+)'


def struct_headers():
    out = {}
    for p in glob.glob('include/**/*.h', recursive=True):
        if not os.path.isfile(p):
            continue
        s = open(p, encoding='latin-1').read()
        for m in re.finditer(r'^\}\s*(\w+)\s*;', s, re.M):
            out.setdefault(m.group(1), p.replace(os.sep, '/'))
    return out


# Functions whose scheduling the rewrite disturbs (both views of the
# pointer stay live), measured; they keep their byte reads.
SKIP = {'UpdateChampionResultsTransitionPhase', 'UpdateChampionSwingPhase',
        'UpdateAttractModeTransitionPhase', 'ExitLevelState', 'ExitLevelStateStrokePlay',
        'ExitLevelStateAttractMode', 'TeardownChampionTexBindingCache',
        'CommitSwingHitReaction', 'UpdateHitReactionMovementState',
        'UpdateCorridorFollowVariantMovementState'}


def functions(s):
    for m in re.finditer(r'\n[A-Za-z][^;{}\n]*?(\w+)\(([^;{}]*)\)\s*\{\n', s):
        e = s.find('\n}\n', m.end())
        if e > 0 and m.group(1) not in SKIP:
            yield m.start(), e, m.group(2), s[m.end():e]


def accesses(name, body):
    n = re.escape(name)
    pats = [
        (r'\*\(([\w ]+? ?\*+)\) ?\(\(u8 \*\) ?%s ?\+ ?%s\)' % (n, NUM), lambda m: (norm(m.group(1))[:-1].strip(), int(m.group(2), 0))),
        (r'M2C_FIELD\(%s, ([\w ]+? ?\*+), %s\)' % (n, NUM), lambda m: (norm(m.group(1))[:-1].strip(), int(m.group(2), 0))),
        (r'\(\(u8 \*\) ?%s\)\[%s\]' % (n, NUM), lambda m: ('u8', int(m.group(1), 0))),
        (r'\*\(\(u8 \*\) ?%s ?\+ ?%s\)' % (n, NUM), lambda m: ('u8', int(m.group(1), 0))),
    ]
    for pat, get in pats:
        for m in re.finditer(pat, body):
            t, off = get(m)
            yield m, t, off


def alias_accesses(alias, body):
    """Accesses through `u8 *alias`, a byte view of a typed pointer."""
    n = re.escape(alias)
    pats = [
        (r'\*\(([\w ]+? ?\*+)\) ?\(%s ?\+ ?%s\)' % (n, NUM), lambda m: (norm(m.group(1))[:-1].strip(), int(m.group(2), 0))),
        (r'M2C_FIELD\(%s, ([\w ]+? ?\*+), %s\)' % (n, NUM), lambda m: (norm(m.group(1))[:-1].strip(), int(m.group(2), 0))),
        (r'(?<![\w>.])%s\[%s\]' % (n, NUM), lambda m: ('u8', int(m.group(1), 0))),
        (r'\*\(%s ?\+ ?%s\)' % (n, NUM), lambda m: ('u8', int(m.group(1), 0))),
    ]
    for pat, get in pats:
        for m in re.finditer(pat, body):
            t, off = get(m)
            yield m, t, off


def global_pointers():
    out = {}
    for p in glob.glob('include/**/*.h', recursive=True):
        if os.path.isfile(p):
            for t, n in re.findall(r'^extern (\w+) \*(\w+);', open(p, encoding='latin-1').read(), re.M):
                out.setdefault(n, t)
    return out


GLOBALS = global_pointers()
LOCAL_NAMES = {'LevelData': 'level', 'SaveSlotData': 'slot'}

INTS = {'u8': 1, 's8': 1, 'u16': 2, 's16': 2, 'u32': 4, 's32': 4, 'int': 4}


def sizes(header, struct, names, names2=()):
    """{field: (sizeof field, sizeof element[, sizeof inner element])} for
    array fields, from the compiler; the inner size is for the 2-D arrays in
    `names2`."""
    if not names:
        return {}
    src = '#include <dolphin/types.h>\n#include <stddef.h>\n#include "%s"\n' % header.replace('include/', '', 1)
    for n in names:
        src += 'char sz_%s[sizeof(((%s *) 0)->%s)];\n' % (n, struct, n)
        src += 'char el_%s[sizeof(((%s *) 0)->%s[0])];\n' % (n, struct, n)
        if n in names2:
            src += 'char e2_%s[sizeof(((%s *) 0)->%s[0][0])];\n' % (n, struct, n)
    d = tempfile.mkdtemp()
    c, o = os.path.join(d, 'sz.c'), os.path.join(d, 'sz.o')
    open(c, 'w').write(src)
    r = subprocess.run([MWCC, '-nodefaults', '-nosyspath', '-proc', 'gekko', '-fp', 'hardware', '-align', 'powerpc', '-enum', 'int',
                        '-lang=c', '-i', 'include', '-i', 'build/GKREB2/include', '-c', c, '-o', o],
                       capture_output=True, text=True)
    if r.returncode:
        return {}
    out = {}
    for line in subprocess.run([NM, '-S', o], capture_output=True, text=True).stdout.splitlines():
        p = line.split()
        if len(p) == 4 and p[3][:3] in ('sz_', 'el_', 'e2_'):
            out.setdefault(p[3][3:], {})[p[3][:2]] = int(p[1], 16)
    return {n: (v['sz'], v['el']) + ((v['e2'],) if 'e2' in v else ())
            for n, v in out.items() if 'sz' in v and 'el' in v}


def layout(typ, headers, cache, depth=0):
    """{offset: [(path, type)]}: the struct's fields, its nested structs'
    fields under dotted paths, and its arrays' elements as path[k]."""
    if typ in cache:
        return cache[typ]
    cache[typ] = {}
    if typ not in headers or depth > 3:
        return cache[typ]
    try:
        fields = struct_fields(headers[typ], typ)
        by_off = field_offsets(headers[typ], typ, fields)
    except SystemExit:
        return cache[typ]
    arr = sizes(headers[typ], typ, [n for n, t, a in fields if a], [n for n, t, a in fields if a == 2])
    out = {}
    for off, (n, t, a) in by_off.items():
        t = re.sub(r'^struct ', '', norm(t))
        if a:
            if n not in arr or a > 2:
                continue
            total, el = arr[n][:2]
            # each element of a 1-D array, each inner element of a 2-D one
            elems = [('[%d]' % k, k * el) for k in range(total // el)]
            if a == 2:
                el2 = arr[n][2]
                elems = [('[%d][%d]' % (k, j), k * el + j * el2)
                         for k in range(total // el) for j in range(el // el2)]
            for idx, eo in elems:
                out.setdefault(off + eo, []).append((n + idx, t))
                if not t.endswith('*') and t in headers:
                    for so, subs in layout(t, headers, cache, depth + 1).items():
                        for sp, st in subs:
                            out.setdefault(off + eo + so, []).append(('%s%s.%s' % (n, idx, sp), st))
            continue
        out.setdefault(off, []).append((n, t))
        if not t.endswith('*') and t in headers:
            for so, subs in layout(t, headers, cache, depth + 1).items():
                for sp, st in subs:
                    out.setdefault(off + so, []).append(('%s.%s' % (n, sp), st))
    cache[typ] = out
    return out


def replacement(name, by_off, off, t, write):
    """(text or None, kind, field) for an access of type `t` at `off`.

    SAME: the field's own type. SIGN: a same-size integer (a load keeps a
    cast, a store needs none). PTR: a pointer access of a void * field.
    VEC: an f32 access of a Vec field's component. DIFF: anything else,
    left alone. With several fields at one offset (a struct and its first
    member), the closest match wins."""
    cands = by_off.get(off, [])
    for path, ft in cands:
        if ft == t:
            return '%s->%s' % (name, path), 'SAME', (path, ft)
    for path, ft in cands:
        if ft in INTS and t in INTS and INTS[ft] == INTS[t]:
            return ('%s->%s' % (name, path) if write else '(%s) %s->%s' % (t, name, path)), 'SIGN', (path, ft)
    for path, ft in cands:
        # a void * on either side converts implicitly (and a void * result
        # used in arithmetic fails to compile rather than miscompiling; a
        # store of a non-void pointer into a typed field fails to compile
        # too, so the build catches it)
        if ft.endswith('*') and t.endswith('*') and (ft == 'void *' or t == 'void *'):
            return '%s->%s' % (name, path), 'PTR', (path, ft)
    for k, comp in ((0, 'x'), (4, 'y'), (8, 'z')):
        if t != 'f32':
            break
        for path, ft in by_off.get(off - k, []):
            if ft == 'Vec':
                return '%s->%s.%s' % (name, path, comp), 'VEC', (path, ft)
    if cands:
        return None, 'DIFF', cands[0]
    return None, None, None


def main():
    apply = '--apply' in sys.argv
    files = [a for a in sys.argv[1:] if not a.startswith('--')] or glob.glob('src/game/**/*.c', recursive=True)
    headers = struct_headers()
    cache = {}
    total = {'SAME': 0, 'SIGN': 0, 'PTR': 0, 'VEC': 0, 'DIFF': 0}
    unnamed = {}
    for p in files:
        raw = open(p, 'rb').read().decode('latin-1')
        crlf = '\r\n' in raw
        s = raw.replace('\r\n', '\n')
        edits = []
        for start, end, params, body in functions(s):
            # (a cast like `(u8 *) b;` is not a declaration of b)
            decls = re.findall(r'(?<!\()\b(\w+)\s*\*\s*(\w+)\s*[,;=)]', params + ',' + body)
            # a name declared twice (block-scoped locals) may have two types
            counts = {}
            for typ, name in decls:
                counts[name] = counts.get(name, 0) + 1
            typed = [(typ, name) for typ, name in decls if counts[name] == 1]
            retype = []
            used = set()
            # `u8 *a = (u8 *) b;` with b a typed local, parameter or global:
            # accesses through `a` are accesses of b's fields
            for a, b in re.findall(r'\bu8 \*(\w+) = \(u8 \*\) (\w+);', body):
                # the view must stay put: any assignment, += or ++ moves it
                rest = body.replace('u8 *%s = ' % a, '')
                ea = re.escape(a)
                if counts.get(a) != 1 or re.search(r'(?<![\w*])%s\s*([-+*/|&^]?=(?!=)|\+\+|--)|(\+\+|--)%s\b' % (ea, ea), rest):
                    continue
                btype = next((t for t, n in typed if n == b), None)
                if btype:
                    typed.append((btype, (a, b, None)))
                elif b in GLOBALS:
                    # name the global's value in a typed local first:
                    # reading the global itself again after a call would
                    # change the code
                    t = GLOBALS[b]
                    local = LOCAL_NAMES.get(t, t[0].lower() + t[1:])
                    if not re.search(r'\b%s\b' % local, params + body):
                        typed.append((t, (a, local, b)))
            # `void *a = g;` with g a typed global: a void * takes part in
            # no arithmetic, so giving it g's type changes nothing but the
            # field names its casts can now use
            for a, b in re.findall(r'\bvoid \*(\w+) = (\w+);', body):
                if counts.get(a) == 1 and b in GLOBALS and not re.search(r'(?<![\w*])%s\s*=[^=]' % re.escape(a), body.replace('void *%s = ' % a, '')):
                    typed.append((GLOBALS[b], a))
                    retype.append((a, b, GLOBALS[b]))
            # typed global pointers used directly, after the byte views so a
            # view of a global still goes through a typed local (each direct
            # read reloads the global either way)
            for g, gt in GLOBALS.items():
                if g not in counts and re.search(r'\*\([\w ]+ ?\*+\) ?\(\(u8 \*\) ?%s ?\+|M2C_FIELD\(%s,' % (g, g), body):
                    typed.append((gt, g))
            seen = set()
            for typ, name in typed:
                if typ not in headers or name in seen:
                    continue
                seen.add(name)
                by_off = layout(typ, headers, cache)
                body_start = s.index(body, start)
                glob_src = None
                if isinstance(name, tuple):
                    alias, name, glob_src = name
                    found = alias_accesses(alias, body)
                else:
                    found = accesses(name, body)
                rewritten = 0
                for m, t, off in found:
                    write = re.match(r'\s*([-+*/|&^]?=(?!=)|\+\+|--)', body[m.end():]) is not None
                    new, kind, f = replacement(name, by_off, off, t, write)
                    if not f:
                        unnamed[(typ, off, t)] = unnamed.get((typ, off, t), 0) + 1
                        continue
                    total[kind] += 1
                    line = s.count('\n', 0, body_start + m.start()) + 1
                    print('%s:%d %s %s->%s (%s) via %s' % (p, line, kind, name, f[0], f[1], t))
                    if apply and new:
                        edits.append((body_start + m.start(), body_start + m.end(), new))
                        rewritten += 1
                        used.add(name)
                if glob_src and rewritten:
                    d = re.search(r'^([ \t]*)u8 \*%s = \(u8 \*\) %s;' % (re.escape(alias), re.escape(glob_src)), body, re.M)
                    edits.append((body_start + d.start(), body_start + d.end(),
                                  '%s%s *%s = %s;\n%su8 *%s = (u8 *) %s;' % (d.group(1), typ, name, glob_src, d.group(1), alias, name)))
            if apply:
                body_start = s.index(body, start)
                for a, b, t in retype:
                    if a not in used:
                        continue
                    d = re.search(r'\bvoid \*%s = %s;' % (re.escape(a), re.escape(b)), body)
                    edits.append((body_start + d.start(), body_start + d.end(), '%s *%s = %s;' % (t, a, b)))
        if edits:
            for a, b, r in sorted(edits, reverse=True):
                s = s[:a] + r + s[b:]
            open(p, 'wb').write((s.replace('\n', '\r\n') if crlf else s).encode('latin-1'))
    if '--unnamed' in sys.argv:
        print('accesses at offsets no field starts at (struct, offset, type: count):')
        for (typ, off, t), n in sorted(unnamed.items(), key=lambda x: -x[1])[:60]:
            print('  %s +0x%X %s: %d' % (typ, off, t, n))
    print(total)


if __name__ == '__main__':
    main()
