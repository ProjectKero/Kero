#!/usr/bin/env python3
"""Show what a permuter candidate changed in the target function.

Usage: python tools/perm_diff.py tools/permuter_work/<Func>/output-N-M [<Func>]

The candidate is regenerated from an AST, so its layout differs from base.c;
this compares the two function bodies as token streams with braces,
parentheses and casts-of-literals ignored, and prints the changed spans.
"""
import difflib, re, sys
from pathlib import Path

def body(src, name):
    m = re.search(r'\b%s\s*\([^;{]*\)\s*\{' % re.escape(name), src)
    if not m:
        sys.exit('function %s not found' % name)
    i = m.start(); depth = 0; j = m.end() - 1
    while True:
        c = src[j]
        if c == '{': depth += 1
        elif c == '}':
            depth -= 1
            if depth == 0: break
        j += 1
    return src[i:j + 1]

def toks(s):
    s = re.sub(r'/\*.*?\*/', ' ', s, flags=re.S)
    s = re.sub(r'//[^\n]*', ' ', s)
    t = re.findall(r'0[xX][0-9a-fA-F]+|\d+\.?\d*[fF]?|[A-Za-z_]\w*|->|<<|>>|[<>=!]=|&&|\|\||\+\+|--|[-+*/%&|^~!<>=?:;,.\[\]]', s)
    return t

def main():
    d = Path(sys.argv[1])
    work = d.parent
    name = sys.argv[2] if len(sys.argv) > 2 else work.name
    a = toks(body((work / 'base.c').read_text(errors='ignore'), name))
    b = toks(body((d / 'source.c').read_text(errors='ignore'), name))
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == 'equal': continue
        print('%s\n  base: %s ... [%s] ...\n  cand: ... [%s] ...' % (
            tag.upper(), ' '.join(a[max(0, i1 - 8):i1]), ' '.join(a[i1:i2]),
            ' '.join(b[j1:j2])))
        print('  after: %s' % ' '.join(b[j2:j2 + 8]))
main()
