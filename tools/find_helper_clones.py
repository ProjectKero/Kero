"""Find code written inline that a static inline helper already does.

    python tools/find_helper_clones.py [--min-tokens 14] [--helper NAME] [FILE...]

For every `static inline` helper in src/ and include/ whose body is more
than a single short statement, it builds a token pattern from the body:
parameters match any expression (the same one at every use), the helper's
own locals match any identifier (consistently), everything else must match
token for token. Declarations are compared without their type, so
`f32 d = e;` matches `d = e;`. A helper that is just `return EXPR;` is
matched as EXPR. Casts are ignored on both sides, so `(u8 *) p + 4` in a
caller matches `p + 4` in the helper and vice versa; such a match is tagged
`[casts differ]` (the helper may then need a different parameter type, or
the cast may change the code). Every place where the helper is visible (its
own file, or any file for a header helper; src/game only for include/game)
and the pattern occurs is printed
as `file:line  function  helper(args)`.

It only finds candidates. Whether a caller can use the helper is decided by
compiling it (see the kero-shape-search / register-tiebreak skills). A place
where calling the helper changed the code is marked with a comment
`Inline copy of <Helper>: calling it changes this function's code.`; those
are worth retrying after the function's other residuals are fixed.
"""
import argparse
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import source_minimize  # noqa: E402

TOKEN = re.compile(r'0[xX][0-9a-fA-F]+[uUlL]*|\d+\.\d*(?:[eE][-+]?\d+)?[fF]?|\.\d+(?:[eE][-+]?\d+)?[fF]?|\d+[uUlLfF]*'
                   r'|[A-Za-z_]\w*|->|\+\+|--|<<=|>>=|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^]=|\S')
TYPES = {'s8', 's16', 's32', 's64', 'u8', 'u16', 'u32', 'u64', 'f32', 'f64', 'int', 'char', 'short', 'long',
         'float', 'double', 'unsigned', 'signed', 'void', 'BOOL', 'const', 'volatile', 'register', 'struct',
         'union', 'enum', 'static'}


def strip_comments(text):
    text = re.sub(r'/\*.*?\*/', lambda m: '\n' * m.group(0).count('\n'), text, flags=re.S)
    return re.sub(r'//[^\n]*', '', text)


def tokens(text):
    """[(token, line offset)] of comment-free text."""
    out = []
    for m in TOKEN.finditer(text):
        out.append((m.group(0), text.count('\n', 0, m.start())))
    return out


OPERAND_START = re.compile(r'[A-Za-z_0-9.(]|[-&*!~]$|\+\+|--')


def strip_casts(toks, type_names):
    """Remove `(T)` / `(T *)` / `(struct S *)` casts: a parenthesized run of
    type words and `*` that is not a call's argument list (`f(T)`, `sizeof(T)`)
    and is followed by an operand."""
    out = []
    i = 0
    while i < len(toks):
        if toks[i][0] == '(' and not (out and re.match(r'[A-Za-z_]\w*$|[)\]]$', out[-1][0])
                                       and out[-1][0] not in ('return', 'case')):
            j = i + 1
            words = 0
            while j < len(toks) and (toks[j][0] in TYPES or toks[j][0] in type_names or toks[j][0] == '*'
                                     or (j > i + 1 and toks[j - 1][0] in ('struct', 'union', 'enum'))):
                words += toks[j][0] != '*'
                j += 1
            if words and j + 1 < len(toks) and toks[j][0] == ')' and OPERAND_START.match(toks[j + 1][0]):
                i = j + 1
                continue
        out.append(toks[i])
        i += 1
    return out


def drop_decl_types(toks, type_names):
    """Remove the type in `T a = e;` / `T *a;` at statement starts, and whole
    declarations without an initializer."""
    out = []
    i = 0
    at_start = True
    while i < len(toks):
        t = toks[i][0]
        if at_start and (t in TYPES or t in type_names):
            j = i
            while j < len(toks) and (toks[j][0] in TYPES or toks[j][0] in type_names or toks[j][0] == '*'):
                j += 1
            if j < len(toks) and re.match(r'[A-Za-z_]\w*$', toks[j][0]) and j + 1 < len(toks) \
                    and toks[j + 1][0] in ('=', ';', ',', '['):
                if toks[j + 1][0] in (';', ','):
                    # Declaration without initializer: drop up to the `;`.
                    while j < len(toks) and toks[j][0] != ';':
                        j += 1
                    i = j + 1
                    continue
                i = j
                at_start = False
                continue
        out.append(toks[i])
        at_start = t in (';', '{', '}')
        i += 1
    return out


def type_names_in(text):
    return set(re.findall(r'\btypedef\b[^;]*?\b(\w+)\s*;', text)) | set(re.findall(r'\}\s*(\w+)\s*;', text))


def parse_helpers(paths):
    helpers = []
    for path in paths:
        text = open(path, encoding='utf-8', errors='replace').read()
        for m in re.finditer(r'^static\s+inline\b([^\n;{]*?)\b(\w+)\s*\(([^;{)]*)\)\s*\{', text, re.M):
            name = m.group(2)
            span = source_minimize.function_span(text, name)
            if not span:
                continue
            body = text[text.index('{', m.start()) + 1:span[1]]
            body = body[:body.rstrip().rfind('}')]
            params = []
            for p in m.group(3).split(','):
                pm = re.search(r'(\w+)\s*(?:\[[^\]]*\])?\s*$', p.strip())
                if pm and pm.group(1) != 'void':
                    params.append(pm.group(1))
            helpers.append(dict(name=name, path=path, line=text.count('\n', 0, m.start()) + 1,
                                params=params, body=strip_comments(body)))
    return helpers


def build_pattern(h, type_names, casts=True):
    toks = tokens(h['body'])
    if not casts:
        toks = strip_casts(toks, type_names)
    locals_ = set(re.findall(r'(?:^|[;{}])\s*(?:(?:const|register|unsigned|signed|struct|union)\s+)*\w+[\s*]+(\w+)\s*(?:=|;|\[|,)',
                             h['body']))
    locals_ -= set(h['params'])
    toks = drop_decl_types(toks, type_names)
    words = [t for t, _ in toks]
    if words[:1] == ['return'] and words[-1:] == [';'] and words.count(';') == 1:
        words = words[1:-1]
    elif words[-1:] == [';'] and 'return' in words:
        # Multi-statement helper ending in `return X;`: match the statements
        # before the return.
        r = len(words) - 1 - words[::-1].index('return')
        words = words[:r]
    pat = []
    for idx, w in enumerate(words):
        field = idx > 0 and words[idx - 1] in ('->', '.')
        if field:
            pat.append(('T', w))
        elif w in h['params']:
            pat.append(('P', w))
        elif w in locals_ and not field:
            pat.append(('L', w))
        else:
            pat.append(('T', w))
    return pat


STOP = {';', '{', '}'}


def match_at(pat, toks, i, binds, k=0):
    """Match pat[k:] at toks[i:]; return end index or None."""
    if k == len(pat):
        return i
    kind, w = pat[k]
    if kind == 'T':
        if i < len(toks) and toks[i][0] == w:
            return match_at(pat, toks, i + 1, binds, k + 1)
        return None
    if kind == 'L':
        if i < len(toks) and re.match(r'[A-Za-z_]\w*$', toks[i][0]):
            prev = binds.get(('L', w))
            if prev is None or prev == (toks[i][0],):
                b = dict(binds)
                b[('L', w)] = (toks[i][0],)
                return match_at(pat, toks, i + 1, b, k + 1)
        return None
    # Parameter: a balanced run of tokens, the same text at every use.
    prev = binds.get(('P', w))
    if prev is not None:
        n = len(prev)
        if tuple(t for t, _ in toks[i:i + n]) == prev:
            return match_at(pat, toks, i + n, binds, k + 1)
        return None
    depth = 0
    for j in range(i, min(len(toks), i + 40)):
        t = toks[j][0]
        if t in STOP:
            return None
        if t in '([':
            depth += 1
        elif t in ')]':
            depth -= 1
            if depth < 0:
                return None
        elif t == ',' and depth == 0:
            return None
        if depth == 0:
            b = dict(binds)
            b[('P', w)] = tuple(x for x, _ in toks[i:j + 1])
            end = match_at(pat, toks, j + 1, b, k + 1)
            if end is not None:
                binds.update(b)
                return end
    return None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('files', nargs='*', help='C files to search (default: all of src/)')
    ap.add_argument('--min-tokens', type=int, default=14)
    ap.add_argument('--helper', help='only this helper')
    args = ap.parse_args()
    os.chdir(ROOT)
    srcs = args.files or sorted(glob.glob('src/**/*.c', recursive=True))
    headers = sorted(glob.glob('include/**/*.h', recursive=True))
    all_text = ''.join(open(p, encoding='utf-8', errors='replace').read()
                       for p in headers + glob.glob('src/**/*.c', recursive=True))
    type_names = type_names_in(all_text)
    helpers = [h for h in parse_helpers(sorted(set(srcs + headers + glob.glob('src/**/*.c', recursive=True))))
               if not args.helper or h['name'] == args.helper]
    pats = []
    for h in helpers:
        pat = build_pattern(h, type_names)
        literal = sum(1 for k, _ in pat if k == 'T')
        if len(pat) >= args.min_tokens and literal >= args.min_tokens // 2:
            pats.append((h, pat, build_pattern(h, type_names, casts=False)))
    for path in srcs:
        text = open(path, encoding='utf-8', errors='replace').read()
        clean = strip_comments(text)
        for fm in re.finditer(r'^[A-Za-z][^\n;]*?\b(\w+)\s*\([^;{]*\)\s*\{', clean, re.M):
            fn = fm.group(1)
            span = source_minimize.function_span(clean, fn)
            if not span or span[0] != fm.start():
                continue
            body = clean[fm.end():span[1]]
            base_line = clean.count('\n', 0, fm.end()) + 1
            raw = tokens(body)
            toks = drop_decl_types(raw, type_names)
            bare = drop_decl_types(strip_casts(raw, type_names), type_names)
            for h, pat, bare_pat in pats:
                # Only where the helper can be called: its own file, or a header.
                if h['name'] == fn or (not h['path'].startswith('include/') and h['path'] != path):
                    continue
                # A game header's helpers are not for the SDK and libraries.
                if h['path'].startswith('include/game/') and not path.startswith('src/game/'):
                    continue
                exact = {line for line, _ in find(pat, toks, h)}
                for line, argv in find(bare_pat, bare, h):
                    tag = '' if line in exact else '  [casts differ]'
                    print(f'{path}:{base_line + line}  {fn}  {h["name"]}({", ".join(argv)})'
                          f'  [{os.path.relpath(h["path"])}:{h["line"]}]{tag}', flush=True)


def find(pat, toks, h):
    """[(line offset, [arg text])] of each place `pat` matches in `toks`."""
    out = []
    first = pat[0]
    for i in range(len(toks)):
        if first[0] == 'T' and toks[i][0] != first[1]:
            continue
        binds = {}
        if match_at(pat, toks, i, binds) is None:
            continue
        out.append((toks[i][1], [' '.join(binds.get(('P', p), ('?',))) for p in h['params']]))
    return out


if __name__ == '__main__':
    main()
