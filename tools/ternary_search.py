"""Try the ternary/if rewrites of a function one at a time and report rawdiff.

    python tools/ternary_search.py src/game/Foo.c Func [--helpers] [--drop "OLD"]...

MWCC compiles `x = c ? a : b;` and `if (c) { x = a; } else { x = b; }` (and
`if (v < 0) { v = -v; }` vs `v = (v < 0) ? -v : v;`) differently, and in an
inlined helper the difference can move a whole function's register coloring.
This tries every such rewrite in Func (and, with --helpers, in the static
inline helpers of its file), each on its own, and prints the ones that lower
rawdiff without changing any other function's code. --drop removes a snippet
(an artificial perturbation, say) from every trial, to see whether a rewrite
can replace it. Nothing is written back.
"""
import argparse
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import source_minimize as m  # noqa: E402

IF_ELSE = re.compile(r'^(?P<ind>[ \t]*)if \((?P<c>[^\n]+)\) \{\n[ \t]*(?P<x>[\w>\-.\[\]]+) = (?P<a>[^;\n]+);\n[ \t]*\} else \{\n'
                     r'[ \t]*(?P=x) = (?P<b>[^;\n]+);\n[ \t]*\}\n', re.M)
TERNARY = re.compile(r'^(?P<ind>[ \t]*)(?P<x>[\w>\-.\[\]]+) = \((?P<c>[^?\n]+)\) \? (?P<a>[^:\n]+) : (?P<b>[^;\n]+);\n', re.M)
NEGATE = re.compile(r'^(?P<ind>[ \t]*)if \((?P<v>\w+) < (?P<z>0(?:\.0f)?)\) \{\n[ \t]*(?P=v) = -(?P=v);\n[ \t]*\}\n', re.M)
NEG_TERN = re.compile(r'^(?P<ind>[ \t]*)(?P<v>\w+) = \((?P=v) < (?P<z>0(?:\.0f)?)\) \? -(?P=v) : (?P=v);\n', re.M)


def rewrites(text):
    for mt in IF_ELSE.finditer(text):
        yield mt, '{ind}{x} = ({c}) ? {a} : {b};\n'.format(**mt.groupdict()), 'if/else -> ternary'
    for mt in TERNARY.finditer(text):
        d = mt.groupdict()
        yield mt, '{ind}if ({c}) {{\n{ind}    {x} = {a};\n{ind}}} else {{\n{ind}    {x} = {b};\n{ind}}}\n'.format(**d), 'ternary -> if/else'
    for mt in NEGATE.finditer(text):
        yield mt, '{ind}{v} = ({v} < {z}) ? -{v} : {v};\n'.format(**mt.groupdict()), 'if-negate -> ternary'
    for mt in NEG_TERN.finditer(text):
        d = mt.groupdict()
        yield mt, '{ind}if ({v} < {z}) {{\n{ind}    {v} = -{v};\n{ind}}}\n'.format(**d), 'ternary -> if-negate'


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('path')
    ap.add_argument('func')
    ap.add_argument('--helpers', action='store_true')
    ap.add_argument('--drop', action='append', default=[])
    args = ap.parse_args()
    path = os.path.join(ROOT, args.path)
    orig = open(path).read()
    base = m.measure(path, args.func)
    print(f'base {base[0]}')
    start = orig
    for d in args.drop:
        assert start.count(d) == 1, f'--drop text not found once: {d[:60]!r}'
        start = start.replace(d, '')
    spans = [m.function_span(start, args.func)]
    if args.helpers:
        for mm in re.finditer(r'^static\s+inline\b[^\n;{]*?\b(\w+)\s*\([^;{]*\)\s*\{', start, re.M):
            sp = m.function_span(start, mm.group(1))
            if sp:
                spans.append(sp)
    try:
        if args.drop:
            open(path, 'w').write(start)
            r = m.measure(path, args.func)
            print(f'with drops only: {r[0] if r else "FAIL"}')
        for a, b in spans:
            for mt, new, kind in rewrites(start[a:b]):
                s = start[:a + mt.start()] + new + start[a + mt.end():]
                open(path, 'w').write(s)
                r = m.measure(path, args.func)
                line = start.count('\n', 0, a + mt.start()) + 1
                same_rest = r is not None and m.counts(r[1]) == m.counts(base[1])
                tag = '' if same_rest else '  (other functions change)'
                print(f'  line {line} {kind}: {r[0] if r else "FAIL"}{tag}', flush=True)
    finally:
        open(path, 'w').write(orig)
        m.measure(path, args.func)


if __name__ == '__main__':
    main()
