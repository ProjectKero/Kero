#!/usr/bin/env python3
"""Build docs/retype_list.tsv: every global whose declarations disagree,
with a proposed correct type and the rule/evidence behind it.

The list is a work queue for mechanical retyping (see docs/retype_list.md
for the procedure). Regenerate after each batch:

    python tools/build_retype_list.py

Columns: name, section, size, dtk_hint, proposed_type, confidence, rule,
current_declarations (type xN @file; ...), matching_files (Object(Matching)
files that declare or use it - these need the flip-to-NonMatching check).
"""
import collections
import os
import re
import sys

sys.path.insert(0, os.path.dirname(__file__))
from scan_mistypes import load_sources, iter_top_level_decls, norm  # noqa: E402

BYTEISH = {'u8', 's8', 'char', 'void *', 'u8 *', 'const u8', 'const char'}


def load_symbols():
    syms = {}
    for line in open('config/GKREB2/symbols.txt', encoding='utf-8'):
        m = re.match(r'(\S+) = (\.\w+):0x([0-9A-Fa-f]+);.*?(?:size:0x([0-9A-Fa-f]+))?(?:.*?data:(\S+))?\s*$', line)
        if m:
            syms[m.group(1)] = (m.group(2), m.group(4) or '', m.group(5) or '')
    return syms


def matching_files():
    out = set()
    for m in re.finditer(r'Object\(Matching, "([^"]+)"', open('configure.py', encoding='utf-8').read()):
        out.add('src/' + m.group(1))
    return out


PRIMITIVE = {'u8', 's8', 'char', 'u16', 's16', 'u32', 's32', 'int', 'void *', 'u8 *'}
PLACEHOLDER_FILES =re.compile(r'OSInternalStateGap|DolphinRuntimeState|PersistentGameState')


def is_placeholder(path, typ):
    """A byte-array definition in one of the gap-claiming storage files is a
    size-only placeholder, not evidence of the real type."""
    return bool(PLACEHOLDER_FILES.search(path)) and strip_const(typ.replace(' []', '')) in ('u8', 's8', 'char')


def strip_const(t):
    return re.sub(r'\bconst\s+', '', t).strip()


def propose(name, decls, sym):
    """decls: {type_key: [(file, is_def)]} -> (proposed, confidence, rule)."""
    section, size, hint = sym
    ro = section in ('.sdata2', '.rodata')
    defs = [t for t, w in decls.items() if any(d for _, d in w)]
    types = list(decls)
    # R2: const-only disagreement
    if len({strip_const(t) for t in types}) == 1:
        base = strip_const(types[0])
        return (('const ' + base) if ro else base), 'high', f'const-only difference; {section} is {"read-only" if ro else "writable"}'
    # R1: a real (non-placeholder) definition exists - every extern matches it
    real_defs = [t for t in defs if not all(is_placeholder(f, t) for f, d in decls[t] if d)]
    if len(real_defs) == 1:
        d = real_defs[0]
        prim = strip_const(d.replace(' []', '')) in PRIMITIVE
        string_def = strip_const(d) in ('char []',) and hint == 'string'
        if prim and not string_def:
            # dtk-shaped definition (u32[]/void*[]/u8[]...): if users agree on
            # one richer type, that's the real type and the definition changes
            richer = [t for t in types if t != d and strip_const(t.replace(' []', '')) not in PRIMITIVE]
            if len(richer) == 1:
                return richer[0], 'medium', f'dtk-shaped {d} definition; users agree on {richer[0]}'
            if len(richer) > 1:
                return '?', 'investigate', f'dtk-shaped {d} definition; users disagree ({", ".join(richer)})'
            other_prims = [t for t in types if t != d and strip_const(t.replace(' []', '')) not in ('u8', 's8', 'char', 'void *', 'u8 *')]
            if other_prims:
                return '?', 'investigate', f'dtk-shaped {d} definition vs users {", ".join(other_prims)}: check access widths'
        return d, 'high', 'matches the existing definition'
    # R1b: the definition is a gap-claim byte placeholder - use the most
    # specific type its users declare
    if defs and not real_defs:
        users = collections.Counter()
        for t, w in decls.items():
            if t not in defs:
                users[t] += len(w)
        specific = [t for t in users if strip_const(t.replace(' []', '')) not in BYTEISH]
        if len(specific) == 1:
            return specific[0], 'high' if size in ('4', '8') or specific[0].endswith('*') else 'medium', \
                'placeholder u8[] definition; the one specific type its users declare'
        if not specific and set(users) <= {'void *', 'u8 *'}:
            return 'void *', 'medium', 'placeholder u8[] definition; users only ever use it as a pointer'
    # R3: void* vs one typed pointer
    ptrs = [t for t in types if t.endswith('*') and strip_const(t) not in ('void *', 'u8 *')]
    if len(ptrs) == 1 and all(strip_const(t) in ('void *', 'u8 *', 'u8 []', 's32', 'u32') or t == ptrs[0] for t in types):
        return ptrs[0], 'medium', 'the one typed pointer among void*/u8*/int declarations'
    # R4: all non-byte extern declarations agree on one real type
    real = collections.Counter()
    for t, w in decls.items():
        if strip_const(t.replace(' []', '')) not in BYTEISH:
            real[t] += len(w)
    if len(real) == 1:
        t = next(iter(real))
        return t, 'medium', 'only non-byte declared type (others are u8[]/void*)'
    # dtk float hint
    if hint in ('float', 'double') and any(strip_const(t) in ('f32', 'f64') for t in types):
        want = 'f32' if hint == 'float' else 'f64'
        return (('const ' + want) if ro else want), 'medium', f'dtk data:{hint}'
    return '?', 'investigate', 'types genuinely conflict; check every access width in disasm'


def bytearray_rows(files, decls, syms, mfiles):
    """Globals every declaration agrees are u8[]/char[], but whose uses are
    mostly casts to one other type."""
    from scan_mistypes import CAST_RE, BYTE_TYPES
    cand = {n for n, d in decls.items() if len(d) == 1 and strip_const(next(iter(d))) in ('u8 []', 's8 []', 'char []')}
    if not cand:
        return []
    use_re = re.compile(r'\b(' + '|'.join(map(re.escape, cand)) + r')\b')
    cast_tail = re.compile(CAST_RE + r'\s*\(*\s*(?:\(\s*u8\s*\*\s*\)\s*)?&?\s*$')
    casts = collections.defaultdict(collections.Counter)
    plain = collections.Counter()
    for p, t in files.items():
        if p.startswith(('src/zlib/', 'include/zlib')):
            continue
        for m in use_re.finditer(t):
            cm = cast_tail.search(t, max(0, m.start() - 60), m.start())
            ct = norm(cm.group(1)) if cm else ''
            if cm and ct.rstrip(' *') not in BYTE_TYPES and ct not in ('void *', 'const void *'):
                casts[m.group(1)][ct] += 1
            else:
                plain[m.group(1)] += 1
    rows = []
    for n in cand:
        c = casts[n]
        tot = sum(c.values())
        if tot < 2 or tot * 10 < 6 * (tot + plain[n]):
            continue
        top, k = c.most_common(1)[0]
        if k * 10 < 8 * tot:
            if tot >= 4:
                d = decls[n]
                cur = '; '.join(f'{t} x{len(w)} @{w[0][0].replace("src/", "")}' for t, w in d.items())
                sym = syms.get(n, ('?', '', ''))
                rows.append((n, sym[0], sym[1], sym[2], '? (struct)', 'investigate',
                             f'declared u8[] but used as a struct: casts {dict(c.most_common(4))}', cur, ''))
            continue
        elem = top[:-1].strip() if top.endswith('*') else top
        d = decls[n]
        cur = '; '.join(f'{t} x{len(w)} @{w[0][0].replace("src/", "")}' for t, w in d.items())
        users = {p for w in d.values() for p, _ in w}
        mf = ','.join(sorted(u.replace('src/', '') for u in users if u in mfiles))
        sym = syms.get(n, ('?', '', ''))
        rows.append((n, sym[0], sym[1], sym[2], elem + ' []', 'medium',
                     f'declared u8[] but {k}/{tot + plain[n]} uses cast to {top}', cur, mf))
    return rows


def main():
    files = load_sources()
    syms = load_symbols()
    mfiles = matching_files()
    decls = collections.defaultdict(lambda: collections.defaultdict(list))
    for p, t in files.items():
        if p.startswith(('src/zlib/', 'include/zlib')):
            continue  # verbatim upstream source; `local` file-statics aren't globals
        for is_extern, typ, name, is_array, is_def in iter_top_level_decls(t):
            decls[name][typ + (' []' if is_array else '')].append((p, is_def))
    rows = []
    for name, d in decls.items():
        if len(d) < 2:
            continue
        sym = syms.get(name, ('?', '', ''))
        prop, conf, rule = propose(name, d, sym)
        ndefs = sum(1 for w in d.values() for _, is_def in w if is_def)
        if ndefs > 1:
            conf, rule = 'investigate', f'DEFINED {ndefs}x - decide which file owns it first; proposed {prop} ({rule})'
        cur = '; '.join(f'{t} x{len(w)} @{w[0][0].replace("src/", "")}{" (def)" if any(x for _, x in w) else ""}'
                        for t, w in sorted(d.items(), key=lambda kv: -len(kv[1])))
        users = {p for w in d.values() for p, _ in w}
        mf = ','.join(sorted(u.replace('src/', '') for u in users if u in mfiles))
        rows.append((name, sym[0], sym[1], sym[2], prop, conf, rule, cur, mf))
    rows += bytearray_rows(files, decls, syms, mfiles)
    order = {'high': 0, 'medium': 1, 'investigate': 2}
    rows.sort(key=lambda r: (order[r[5]], r[0]))
    os.makedirs('docs', exist_ok=True)
    with open('docs/retype_list.tsv', 'w', encoding='utf-8', newline='\n') as f:
        f.write('name\tsection\tsize\tdtk_hint\tproposed_type\tconfidence\trule\tcurrent_declarations\tmatching_files\n')
        for r in rows:
            f.write('\t'.join(r) + '\n')
    c = collections.Counter(r[5] for r in rows)
    print(f'{len(rows)} globals -> docs/retype_list.tsv  ({dict(c)})')


if __name__ == '__main__':
    main()
