#!/usr/bin/env python3
"""Find declarations whose types are obviously wrong, judged by how the code
actually uses them. Heuristic triage, not proof: confirm each hit against
disasm before retyping (and follow kero-verification-discipline for any
signature change).

Modes:
  bytearrays   globals declared as u8/s8/char arrays whose uses are mostly
               casts to some other type (`*(f32 *) (g + 4)`, `(Foo *) g`).
  externs      object globals declared with different types in different
               places (extern vs extern, or extern vs definition).
  intptr       functions with an integer (s32/u32/int) parameter that the
               body only ever uses through a pointer cast.
  callcasts    functions where EVERY call site casts the same argument -
               the parameter's declared type is probably wrong.

Usage:
    python tools/scan_mistypes.py <mode> [--min N] [--limit N]
"""
import argparse
import collections
import glob
import os
import re

TYPE_WORDS = r'(?:const\s+|volatile\s+|unsigned\s+|signed\s+|struct\s+)*[A-Za-z_]\w*'
CAST_RE = r'\(\s*(' + TYPE_WORDS + r'(?:\s*\*)+)\s*\)'
BYTE_TYPES = {'u8', 's8', 'char', 'unsigned char', 'signed char', 'const u8', 'const char', 'const s8'}
INT_TYPES = {'s32', 'u32', 'int', 'unsigned int', 'long', 's16', 'u16'}


def strip_c(src):
    """Blank out comments and string/char literals, keeping offsets/newlines."""
    out, i, n = [], 0, len(src)
    while i < n:
        c = src[i]
        if src.startswith('//', i):
            j = src.find('\n', i)
            j = n if j < 0 else j
            out.append(' ' * (j - i)); i = j
        elif src.startswith('/*', i):
            j = src.find('*/', i + 2)
            j = n if j < 0 else j + 2
            out.append(re.sub(r'[^\n]', ' ', src[i:j])); i = j
        elif c in '"\'':
            j = i + 1
            while j < n and src[j] != c:
                j += 2 if src[j] == '\\' else 1
            out.append(c + ' ' * (j - i - 1) + c); i = j + 1
        else:
            out.append(c); i += 1
    return ''.join(out)


def load_sources(roots=('src', 'include')):
    files = {}
    for root in roots:
        for p in glob.glob(f'{root}/**/*.[ch]', recursive=True):
            if not os.path.isfile(p):
                continue
            if p.replace('\\', '/').startswith(('src/musyx', 'include/musyx')):
                continue
            files[p.replace('\\', '/')] = strip_c(open(p, encoding='utf-8', errors='replace').read())
    return files


def top_level_spans(text):
    """Yield (start, end) of brace depth-0 regions, i.e. outside function bodies."""
    depth, start = 0, 0
    for i, c in enumerate(text):
        if c == '{':
            if depth == 0:
                yield start, i
            depth += 1
        elif c == '}':
            depth -= 1
            if depth == 0:
                start = i + 1
    yield start, len(text)


def norm(t):
    return re.sub(r'\s+', ' ', re.sub(r'\s*\*', ' *', t)).strip()


# ---------------------------------------------------------------- bytearrays
def scan_bytearrays(files, args):
    decl_re = re.compile(r'^\s*(?:extern\s+)?(?:static\s+)?(?:const\s+)?(u8|s8|char)\s+(\w+)\s*\[', re.M)
    names = collections.defaultdict(set)
    for p, t in files.items():
        for _, typ, name, is_array, _ in iter_top_level_decls(t):
            if is_array and typ.replace('const ', '') in ('u8', 's8', 'char'):
                names[name].add(p)
    casts = collections.defaultdict(collections.Counter)
    plain = collections.Counter()
    use_re = re.compile(r'\b(' + '|'.join(map(re.escape, names)) + r')\b')
    cast_tail = re.compile(CAST_RE + r'\s*\(*\s*(?:\(\s*u8\s*\*\s*\)\s*)?&?\s*$')
    for p, t in files.items():
        for m in use_re.finditer(t):
            name = m.group(1)
            line_start = t.rfind('\n', 0, m.start()) + 1
            dm = decl_re.match(t, line_start)
            if dm and dm.group(2) == name:
                continue
            cm = cast_tail.search(t, max(0, m.start() - 60), m.start())
            if cm and norm(cm.group(1)).rstrip(' *') not in BYTE_TYPES:
                casts[name][norm(cm.group(1))] += 1
            else:
                plain[name] += 1
    rows = []
    for name, decl_files in names.items():
        c = sum(casts[name].values())
        total = c + plain[name]
        if c >= args.min and c * 10 >= 3 * total:
            rows.append((c, plain[name], name, casts[name].most_common(4), sorted(decl_files)[:2]))
    rows.sort(reverse=True)
    for c, pl, name, top, df in rows[:args.limit]:
        print(f'{name:32s} casts={c:3d} plain={pl:3d}  {top}  decl: {df}')
    print(f'\n{len(rows)} candidate(s)')


# ------------------------------------------------------------------ externs
def iter_top_level_decls(t):
    """Yield (is_extern, type, name, is_array, is_def) for each object
    declarator in file-scope statements (skips functions/typedefs/tags)."""
    for s, e in top_level_spans(t):
        for stmt in t[s:e].split(';'):
            stmt = re.sub(r'^\s*#.*$', '', stmt, flags=re.M).strip()
            if not stmt or stmt.startswith('typedef') or '(' in stmt.split('=')[0]:
                continue
            head = stmt.split('=')[0].strip()
            if head.startswith(('struct', 'union', 'enum')) and '{' in head:
                continue
            is_extern = head.startswith('extern ')
            head = re.sub(r'^(extern|static)\s+', '', head)
            if head.startswith('static '):
                continue
            m = re.match(r'^((?:(?:const|volatile|unsigned|signed|struct|union|enum)\s+)*[A-Za-z_]\w*)\s*(.*)$', head, re.S)
            if not m:
                continue
            base, rest = m.group(1), m.group(2)
            for d in rest.split(','):
                dm = re.match(r'^\s*(\**)\s*([A-Za-z_]\w*)\s*((?:\[[^\]]*\])*)\s*$', d)
                if dm:
                    yield is_extern, norm(base + ' ' + dm.group(1)), dm.group(2), bool(dm.group(3)), not is_extern


def scan_externs(files, args):
    seen = collections.defaultdict(lambda: collections.defaultdict(list))
    for p, t in files.items():
        for is_extern, typ, name, is_array, is_def in iter_top_level_decls(t):
            key = typ + (' []' if is_array else '')
            seen[name][key].append(p + (' (def)' if is_def else ''))
    n = 0
    for name, types in sorted(seen.items(), key=lambda kv: -sum(len(v) for v in kv[1].values())):
        if len(types) > 1:
            n += 1
            if n <= args.limit:
                print(name)
                for typ, where in sorted(types.items(), key=lambda kv: -len(kv[1])):
                    print(f'    {typ:34s} {len(where):3d}x  e.g. {where[0]}')
    print(f'\n{n} global(s) with disagreeing declarations')


# ------------------------------------------------------------------- intptr
FUNC_RE = re.compile(r'^[A-Za-z_][\w \t\*]*?\b(\w+)\s*\(([^;{)]*)\)\s*\{', re.M)


def function_bodies(t):
    for m in FUNC_RE.finditer(t):
        depth, i = 0, m.end() - 1
        while i < len(t):
            if t[i] == '{':
                depth += 1
            elif t[i] == '}':
                depth -= 1
                if depth == 0:
                    break
            i += 1
        yield m.group(1), m.group(2), t[m.end():i]


def scan_intptr(files, args):
    rows = []
    for p, t in files.items():
        if not p.endswith('.c'):
            continue
        for name, params, body in function_bodies(t):
            for prm in params.split(','):
                pm = re.match(r'\s*((?:unsigned\s+)?\w+)\s+(\w+)\s*$', prm)
                if not pm or pm.group(1) not in INT_TYPES:
                    continue
                pn = pm.group(2)
                uses = [m for m in re.finditer(r'\b%s\b' % re.escape(pn), body)]
                if not uses:
                    continue
                ptr = [m for m in uses if re.search(CAST_RE + r'\s*\(?\s*$', body[max(0, m.start() - 50):m.start()])]
                if len(ptr) >= args.min and len(ptr) == len(uses):
                    types = collections.Counter(norm(re.search(CAST_RE + r'\s*\(?\s*$', body[max(0, m.start() - 50):m.start()]).group(1)) for m in ptr)
                    rows.append((len(ptr), p, name, pn, pm.group(1), types.most_common(2)))
    rows.sort(key=lambda r: (-r[0], r[1]))
    for c, p, name, pn, ty, types in rows[:args.limit]:
        print(f'{name:40s} {ty} {pn:12s} {c:2d} cast use(s) {types}  {p}')
    print(f'\n{len(rows)} candidate(s)')


# ---------------------------------------------------------------- callcasts
def split_args(t, i):
    """t[i] is just past '('; return (list of arg strings, index after ')')."""
    depth, cur, out = 1, i, []
    j = i
    while j < len(t) and depth:
        c = t[j]
        if c in '([':
            depth += 1
        elif c in ')]':
            depth -= 1
            if depth == 0:
                out.append(t[cur:j]); break
        elif c == ',' and depth == 1:
            out.append(t[cur:j]); cur = j + 1
        j += 1
    return [a.strip() for a in out], j + 1


def scan_callcasts(files, args):
    defined = set()
    for p, t in files.items():
        if p.endswith('.c'):
            for m in FUNC_RE.finditer(t):
                defined.add(m.group(1))
    calls = collections.defaultdict(list)
    call_re = re.compile(r'\b([A-Za-z_]\w*)\s*\(')
    for p, t in files.items():
        if not p.endswith('.c'):
            continue
        for m in call_re.finditer(t):
            name = m.group(1)
            if name not in defined:
                continue
            line_start = t.rfind('\n', 0, m.start()) + 1
            prefix = t[line_start:m.start()]
            if re.match(r'^\s*(extern\s+)?[A-Za-z_][\w \t\*]*$', prefix) and not re.search(r'(=|return|\()', prefix):
                continue  # declaration or definition, not a call
            a, _ = split_args(t, m.end())
            calls[name].append((p, a))
    rows = []
    for name, sites in calls.items():
        if len(sites) < args.min:
            continue
        nargs = collections.Counter(len(a) for _, a in sites).most_common(1)[0][0]
        for k in range(nargs):
            casts = []
            for p, a in sites:
                if len(a) != nargs or not a[k]:
                    casts = None; break
                cm = re.match(r'^' + CAST_RE.replace(r'(?:\s*\*)+', r'(?:\s*\*)*'), a[k])
                if not cm:
                    casts = None; break
                casts.append(norm(cm.group(1)))
            if casts:
                rows.append((len(sites), name, k, collections.Counter(casts).most_common(3)))
    rows.sort(key=lambda r: (-r[0], r[1]))
    for c, name, k, casts in rows[:args.limit]:
        print(f'{name:40s} arg{k}  all {c} call sites cast: {casts}')
    print(f'\n{len(rows)} candidate(s)')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('mode', choices=['bytearrays', 'externs', 'intptr', 'callcasts'])
    ap.add_argument('--min', type=int, default=2)
    ap.add_argument('--limit', type=int, default=60)
    args = ap.parse_args()
    files = load_sources()
    {'bytearrays': scan_bytearrays, 'externs': scan_externs,
     'intptr': scan_intptr, 'callcasts': scan_callcasts}[args.mode](files, args)


if __name__ == '__main__':
    main()
