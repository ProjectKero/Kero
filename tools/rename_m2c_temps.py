#!/usr/bin/env python3
"""Rename m2c-style locals (temp_r5_2, var_f30, temp_cr0_eq, ...) after what
they hold.

    python tools/rename_m2c_temps.py src/game/Foo.c [more.c ...] [--apply] [--list]

For each function, a generated name that is only ever assigned from one
simple expression - a field path (`wizard->optionCursor`), a global
(`g_levelData`) or either one with a cast - is renamed to that expression's
last identifier (`optionCursor`), numbered if the function already uses the
name. Names assigned from arithmetic, calls or several different sources are
left alone (--list prints them with their sources so they can be named by
hand). Without --apply nothing is written. Names do not change the compiled
code; verify with tools/compare_with_head.py or a rebuild.
"""
import re
import sys

GEN = re.compile(r'\b(?:temp_[rf]\d+(?:_\d+)?|var_[rf]\d+(?:_\d+)?|temp_cr\d+\w*)\b')
FUNC = re.compile(r'(\n(?:[A-Za-z_][\w \*]*?)\b(\w+)\([^;{}]*\) \{\n)(.*?)(\n\}\n)', re.S)
SIMPLE_CAST = re.compile(r'^\(\s*[\w \*]+\)\s*')
KEYWORDS = {'default', 'case', 'switch', 'break', 'return', 'if', 'else', 'while', 'for', 'do', 'int', 'float'}


def base_name(rhs):
    r = rhs.strip()
    while True:
        m = SIMPLE_CAST.match(r)
        if not m:
            break
        r = r[m.end():].strip()
    r = r.strip('()').strip()
    if not re.fullmatch(r'[A-Za-z_][\w]*(?:(?:->|\.)[A-Za-z_]\w*|\[[^\]]*\])*', r):
        return None
    ids = re.findall(r'[A-Za-z_]\w*', re.sub(r'\[[^\]]*\]', '', r))
    if not ids:
        return None
    name = ids[-1]
    if name.startswith('g_'):
        name = name[2:]
    if name in KEYWORDS or GEN.fullmatch(name):
        return None
    if name.startswith('unk') or re.fullmatch(r'field[0-9A-F]+', name):
        return None
    return name[0].lower() + name[1:]


def process(text, list_only):
    report = []

    def repl(m):
        head, fname, body, tail = m.group(1), m.group(2), m.group(3), m.group(4)
        names = sorted(set(GEN.findall(body)))
        if not names:
            return m.group(0)
        used = set(re.findall(r'\b[A-Za-z_]\w*\b', body)) - set(names)
        mapping = {}
        for n in names:
            srcs = re.findall(r'(?m)^\s*(?:[\w \*]+?[\s\*])?%s = ([^;]+);' % re.escape(n), body)
            # `type name = expr;` declarations count as assignments too
            bases = {base_name(s) for s in srcs}
            if len(srcs) >= 1 and len(bases) == 1 and None not in bases:
                b = bases.pop()
                cand = b
                k = 2
                while cand in used or cand in mapping.values():
                    cand = '%s%d' % (b, k)
                    k += 1
                mapping[n] = cand
            else:
                report.append((fname, n, [s.strip() for s in srcs][:3]))
        for old, new in mapping.items():
            body = re.sub(r'\b%s\b' % re.escape(old), new, body)
        return head + body + tail

    new = FUNC.sub(repl, text)
    return new, report


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    apply = '--apply' in sys.argv
    list_only = '--list' in sys.argv
    for path in args:
        raw = open(path, 'rb').read().decode('latin-1')
        crlf = '\r\n' in raw
        text = raw.replace('\r\n', '\n')
        new, report = process(text, list_only)
        before = len(GEN.findall(text))
        after = len(GEN.findall(new))
        print('%s: %d -> %d generated names' % (path, before, after))
        if list_only:
            for fname, n, srcs in report:
                print('   %s %s <- %s' % (fname, n, srcs))
        if apply and new != text:
            open(path, 'wb').write((new.replace('\n', '\r\n') if crlf else new).encode('latin-1'))


if __name__ == '__main__':
    main()
