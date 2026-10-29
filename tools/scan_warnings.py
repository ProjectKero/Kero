#!/usr/bin/env python3
"""Compile units with warnings on, to find source shapes that read a value
nothing wrote (TickBlizzardMonster's uninitialized `near` argument was one).

    python tools/scan_warnings.py [UNIT.c ...]     (default: every NonMatching unit)
        [--pass mwcc|clang|analyze|all] [--all-warnings]

Run after `ninja build/GKREB2/ok` (the mwcc pass reuses ninja's compile lines).

mwcc: the unit's own compile line plus `-w all`. MWCC does warn
  "variable 'x' is not initialized before being used", but only for a plain
  scalar local, and with deferred inlining it can report the line of a later
  function (the old DrawSaveSlotSelectScreen `x` showed at line 2086).
clang: clang -fsyntax-only -Wuninitialized -Wsometimes-uninitialized
  -Wconditional-uninitialized (a switch with no default shows up here), with
  the asm blocks stubbed out, so asm-only register locals are not reported.
analyze: the clang static analyzer's core checkers; it also catches an
  uninitialized value passed by value or through a struct. Its null
  dereference reports are mostly impossible paths and are left out.

Prints file:line, the enclosing function, its @note Match and the message;
--all-warnings also keeps unused arguments/variables and ignored results.
"""
import argparse
import concurrent.futures as cf
import os
import re
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CLANG_FLAGS = ['-target', 'powerpc-unknown-eabi', '-std=gnu89', '-Iinclude', '-Ibuild/GKREB2/include',
               '-DVERSION_GKREB2', '-DNDEBUG=1', '-DBUILD_VERSION=0']
CLANG_WARNINGS = ['-Wuninitialized', '-Wsometimes-uninitialized', '-Wconditional-uninitialized', '-Wreturn-type',
                  '-Wunused-value', '-Wself-assign', '-Warray-bounds', '-Wtautological-compare']
KEEP = re.compile(r'uninitiali|not initialized|garbage|undefined|return value|no side effect|has no effect|past the end|'
                  r'illegal|always evaluates|self-assign|does not return')
ASM = re.compile(r'\b(?:asm|__asm__|__asm)\b')


def nonmatching_units():
    text = open(os.path.join(ROOT, 'configure.py')).read()
    return re.findall(r'Object\(NonMatching, "([^"]+)"', text)


def skip_balanced(s, i, open_ch, close_ch):
    depth = 0
    while True:
        if s[i] == open_ch:
            depth += 1
        elif s[i] == close_ch:
            depth -= 1
            if depth == 0:
                return i + 1
        i += 1


def stub_asm(s):
    """asm { } blocks become {}, asm(...) statements (void)0, and an asm
    function keeps its signature with an empty body."""
    out, i = [], 0
    while True:
        m = ASM.search(s, i)
        if not m:
            out.append(s[i:])
            return ''.join(out)
        out.append(s[i:m.start()])
        k = m.end()
        while k < len(s) and s[k] in ' \t\n':
            k += 1
        if s[k] == '{':
            out.append('{}')
            i = skip_balanced(s, k, '{', '}')
        elif s[k] == '(':
            out.append('(void)0')
            i = skip_balanced(s, k, '(', ')')
        else:
            body, semi = s.find('{', k), s.find(';', k)
            if semi != -1 and semi < body:  # a prototype
                i = k
                continue
            out.append(s[k:body] + '{}')
            i = skip_balanced(s, body, '{', '}')


def function_at(path, line, cache={}):
    if path not in cache:
        try:
            cache[path] = open(os.path.join(ROOT, path), errors='replace').read().split('\n')
        except OSError:
            cache[path] = []
    lines = cache[path]
    for i in range(min(line, len(lines)) - 1, -1, -1):
        m = re.match(r'^[A-Za-z_][\w\s*]*?\b(\w+)\s*\(', lines[i])
        if m and not lines[i].startswith(('typedef', '#')) and not lines[i].rstrip().endswith(';'):
            match = '-'
            for j in range(i - 1, max(-1, i - 60), -1):
                mm = re.search(r'@note Match: ([\d.]+%)', lines[j])
                if mm:
                    match = mm.group(1)
                    break
                if lines[j].startswith('}'):
                    break
            return m.group(1), match
    return '?', '-'


def mwcc_pass(unit, tmp):
    obj = 'build/GKREB2/src/' + unit[:-2] + '.o'
    cmd = subprocess.run(['ninja', '-t', 'commands', obj], cwd=ROOT, capture_output=True, text=True).stdout
    cmd = cmd.strip().split('\n')[-1].split(' && ')[0].replace(' -MMD', '')
    cmd = re.sub(r' -o \S+', ' -o ' + tmp + '/', cmd) + ' -w all -w noimplicit -w nopadding'
    log = subprocess.run(cmd, shell=True, cwd=ROOT, capture_output=True, text=True).stdout
    rows, cur, line = [], None, None
    lines = log.split('\n')
    for i, l in enumerate(lines):
        m = re.match(r'#\s+(?:File|In): (.*)', l)
        if m:
            cur = m.group(1).strip().replace('\\', '/')
        m = re.match(r'#\s+(\d+): ', l)
        if m:
            line = int(m.group(1))
        if re.match(r'# (Warning|Error):', l) and i + 1 < len(lines):
            rows.append((cur or 'src/' + unit, line, lines[i + 1][1:].strip()))
    return rows


def clang_passes(unit, tmp, passes):
    pre = os.path.join(tmp, os.path.basename(unit))
    src = subprocess.run(['clang', '-E'] + CLANG_FLAGS + ['src/' + unit], cwd=ROOT, capture_output=True, text=True)
    with open(pre, 'w') as f:
        f.write(stub_asm(src.stdout))
    rows = []
    base = ['clang', '-target', 'powerpc-unknown-eabi', '-std=gnu89', '-fdeclspec', '-Wno-everything']
    runs = []
    if 'clang' in passes:
        runs.append(base + ['-fsyntax-only', '-ferror-limit=0'] + CLANG_WARNINGS + [pre])
    if 'analyze' in passes:
        runs.append(base + ['--analyze', '-Xclang', '-analyzer-checker=core', '-o', os.devnull, pre])
    for cmd in runs:
        err = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True).stderr
        for m in re.finditer(r'^(\S+?):(\d+):\d+: (?:warning|error): (.*)$', err, re.M):
            if 'NullDereference' not in m.group(3):
                rows.append((m.group(1), int(m.group(2)), m.group(3)))
    return rows


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('units', nargs='*')
    ap.add_argument('--pass', dest='passes', default='all', choices=['mwcc', 'clang', 'analyze', 'all'])
    ap.add_argument('--all-warnings', action='store_true')
    args = ap.parse_args()
    units = [u[4:] if u.startswith('src/') else u for u in args.units] or nonmatching_units()
    passes = {'mwcc', 'clang', 'analyze'} if args.passes == 'all' else {args.passes}

    def scan(unit):
        with tempfile.TemporaryDirectory() as tmp:
            rows = mwcc_pass(unit, tmp) if 'mwcc' in passes else []
            if passes & {'clang', 'analyze'}:
                rows += clang_passes(unit, tmp, passes)
        return rows

    seen = set()
    with cf.ThreadPoolExecutor(os.cpu_count()) as pool:
        for rows in pool.map(scan, units):
            for path, line, msg in rows:
                if not path.startswith('src/') or (not args.all_warnings and not KEEP.search(msg)):
                    continue
                if (path, line, msg) in seen:
                    continue
                seen.add((path, line, msg))
                func, match = function_at(path, line)
                print(f'{path}:{line}\t{func}\t{match}\t{msg}')
    sys.stdout.flush()


if __name__ == '__main__':
    main()
