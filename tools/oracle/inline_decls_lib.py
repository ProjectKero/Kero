"""Helpers shared by inline_decls.py and helper_global.py: find an inline
helper's definition and its run of local declarations."""
import re
import sys


def DEF(name):
    return r'^(?:static\s+)?(?:inline|PSVEC_INLINE)\b[^;{]*?\b' + re.escape(name) + r'\s*\([^;{]*\)\s*\{'
DECL = re.compile(r'^\s+(?:register\s+)?(?:const\s+)?(?:unsigned\s+|signed\s+|struct\s+)?[A-Za-z_]\w*[\s*]+[A-Za-z_]\w*(\s*\[[^\]]*\])?(\s*=[^;]*)?;\s*$')


def body_span(text, start):
    i = text.index('{', start)
    depth = 0
    for j in range(i, len(text)):
        depth += {'{': 1, '}': -1}.get(text[j], 0)
        if depth == 0:
            return start, j + 1
    sys.exit('unbalanced')


def find_def(name, texts):
    for path, text in texts:
        m = re.search(DEF(name), text, re.M)
        if m:
            s, e = body_span(text, m.start())
            return text[s:e]
    return None


def calls_in(code):
    return set(re.findall(r'\b([A-Z][A-Za-z0-9_]*)\s*\(', code))


def split_decls(defn):
    """`register f32 a, b, c;` as one declaration per line (the same order)."""
    def one(m):
        ind, ty, names = m.group(1), m.group(2), [n.strip() for n in m.group(3).split(',')]
        return ''.join(f'{ind}{ty} {n};\n' for n in names)
    return re.sub(r'^(\s+)((?:register\s+)?(?:const\s+)?[A-Za-z_]\w*)\s+([A-Za-z_]\w*(?:\s*,\s*[A-Za-z_]\w*)+);\n', one, defn, flags=re.M)


def decl_lines(defn):
    """The helper's top-level declarations (inside an `#ifdef __MWERKS__` too), as line indexes."""
    lines = defn.splitlines(True)
    out, depth = [], 0
    for i, l in enumerate(lines):
        if depth == 1 and DECL.match(l) and not l.strip().startswith('return'):
            out.append(i)
        depth += l.count('{') - l.count('}')
    # one contiguous run
    runs, cur = [], []
    for i in out:
        if cur and i != cur[-1] + 1:
            runs.append(cur)
            cur = []
        cur.append(i)
    if cur:
        runs.append(cur)
    return lines, max(runs, key=len) if runs else []
