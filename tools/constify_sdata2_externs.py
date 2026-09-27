"""Declare .sdata2 float constants `extern const`.

A .sdata2 float is a read-only pool constant. Declared as a plain
`extern f32`, MWCC must assume any store might change it, so it reloads it
after stores and won't schedule its loads early the way retail (compiled
with the constant as a literal) does. Where the constant can't be a literal
yet (its unit is still partly asm - see tools/pool_tus.py), `extern const`
is the closest honest declaration.

Rewrites every `extern f32/f64/float/double NAME;` (top-level or block
scope, one name or several, scalar or array) whose names all live in
.sdata2 per config/GKREB2/symbols.txt. Declarations mixing .sdata2 and other
names are reported, not changed.

Usage:
    python tools/constify_sdata2_externs.py [--dry-run] [paths...]   # default: src/ and include/
"""
import glob
import re
import sys

DECL = re.compile(r'^([ \t]*)extern([ \t]+)(volatile[ \t]+)?(f32|f64|float|double)([ \t]+)'
                  r'(\w+(?:\[[^\]]*\])?(?:[ \t]*,[ \t]*\w+(?:\[[^\]]*\])?)*)[ \t]*;', re.M)


def sdata2_names():
    names = set()
    for line in open('config/GKREB2/symbols.txt', encoding='utf-8'):
        m = re.match(r'(\S+) = \.sdata2:', line)
        if m:
            names.add(m.group(1))
    return names


def main():
    dry = '--dry-run' in sys.argv
    paths = [a for a in sys.argv[1:] if not a.startswith('--')]
    if not paths:
        paths = glob.glob('src/**/*.c', recursive=True) + glob.glob('include/**/*.h', recursive=True)
    pool = sdata2_names()
    changed = 0
    for path in paths:
        try:
            text = open(path, encoding='latin-1', newline='').read()
        except OSError:
            continue

        def fix(m):
            nonlocal changed
            names = [re.sub(r'\[.*', '', n).strip() for n in m.group(6).split(',')]
            inside = [n for n in names if n in pool]
            if not inside:
                return m.group(0)
            if len(inside) != len(names):
                print('%s: mixed declaration left alone: %s' % (path, m.group(0).strip()))
                return m.group(0)
            changed += 1
            return '%sextern%sconst %s%s%s%s;' % (m.group(1), m.group(2), m.group(3) or '', m.group(4),
                                                  m.group(5), m.group(6))

        new = DECL.sub(fix, text)
        if new != text:
            print('%s' % path)
            if not dry:
                open(path, 'w', encoding='latin-1', newline='').write(new)
    print('%d declarations' % changed)


if __name__ == '__main__':
    main()
