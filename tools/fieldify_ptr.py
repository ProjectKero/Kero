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
import sys

sys.path.insert(0, os.path.dirname(__file__))
from fieldify_offsets import field_offsets, norm, struct_fields  # noqa: E402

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
        'ExitLevelStateAttractMode'}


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


def replacement(name, by_off, off, t, write):
    """(text or None, kind, field) for an access of type `t` at `off`.

    SAME: the field's own type. SIGN: a same-size integer (a load keeps a
    cast, a store needs none). PTR: a pointer access of a void * field.
    VEC: an f32 access of a Vec field's component. DIFF: anything else,
    left alone."""
    f = by_off.get(off)
    if f and not f[2]:
        ft = re.sub(r'^struct ', '', norm(f[1]))
        if ft == t:
            return '%s->%s' % (name, f[0]), 'SAME', f
        if ft in INTS and t in INTS and INTS[ft] == INTS[t]:
            return ('%s->%s' % (name, f[0]) if write else '(%s) %s->%s' % (t, name, f[0])), 'SIGN', f
        # a void * on either side converts implicitly (and a void * result
        # used in arithmetic fails to compile rather than miscompiling)
        if ft.endswith('*') and t.endswith('*') and 'void *' in (ft, t):
            return '%s->%s' % (name, f[0]), 'PTR', f
        if ft == 'Vec' and t == 'f32':
            return '%s->%s.x' % (name, f[0]), 'VEC', f
        return None, 'DIFF', f
    for k in (4, 8):
        g = by_off.get(off - k)
        if g and not g[2] and norm(g[1]) == 'Vec' and t == 'f32':
            return '%s->%s.%s' % (name, g[0], 'y' if k == 4 else 'z'), 'VEC', g
    return None, None, None


def main():
    apply = '--apply' in sys.argv
    files = [a for a in sys.argv[1:] if a != '--apply'] or glob.glob('src/game/**/*.c', recursive=True)
    headers = struct_headers()
    cache = {}
    total = {'SAME': 0, 'SIGN': 0, 'PTR': 0, 'VEC': 0, 'DIFF': 0}
    for p in files:
        raw = open(p, 'rb').read().decode('latin-1')
        crlf = '\r\n' in raw
        s = raw.replace('\r\n', '\n')
        edits = []
        for start, end, params, body in functions(s):
            decls = re.findall(r'\b(\w+)\s*\*\s*(\w+)\s*[,;=)]', params + ',' + body)
            # a name declared twice (block-scoped locals) may have two types
            counts = {}
            for typ, name in decls:
                counts[name] = counts.get(name, 0) + 1
            typed = [(typ, name) for typ, name in decls if counts[name] == 1]
            # `u8 *a = (u8 *) b;` with b a typed local, parameter or global:
            # accesses through `a` are accesses of b's fields
            for a, b in re.findall(r'\bu8 \*(\w+) = \(u8 \*\) (\w+);', body):
                if counts.get(a) != 1 or re.search(r'(?<![\w*])%s = ' % re.escape(a), body.replace('u8 *%s = ' % a, '')):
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
            seen = set()
            for typ, name in typed:
                if typ not in headers or name in seen:
                    continue
                seen.add(name)
                if typ not in cache:
                    try:
                        cache[typ] = field_offsets(headers[typ], typ, struct_fields(headers[typ], typ))
                    except SystemExit:
                        cache[typ] = {}
                by_off = cache[typ]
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
                        continue
                    total[kind] += 1
                    line = s.count('\n', 0, body_start + m.start()) + 1
                    print('%s:%d %s %s->%s (%s) via %s' % (p, line, kind, name, f[0], f[1], t))
                    if apply and new:
                        edits.append((body_start + m.start(), body_start + m.end(), new))
                        rewritten += 1
                if glob_src and rewritten:
                    d = re.search(r'^([ \t]*)u8 \*%s = \(u8 \*\) %s;' % (re.escape(alias), re.escape(glob_src)), body, re.M)
                    edits.append((body_start + d.start(), body_start + d.end(),
                                  '%s%s *%s = %s;\n%su8 *%s = (u8 *) %s;' % (d.group(1), typ, name, glob_src, d.group(1), alias, name)))
        if edits:
            for a, b, r in sorted(edits, reverse=True):
                s = s[:a] + r + s[b:]
            open(p, 'wb').write((s.replace('\n', '\r\n') if crlf else s).encode('latin-1'))
    print(total)


if __name__ == '__main__':
    main()
