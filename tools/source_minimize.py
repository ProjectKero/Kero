# STOP: do not derive the permuter workflow from this script.
# To run the permuter, follow handoffs/autorun/README.md: tools/permuter_autorun.py
# builds and checks scaffolds, runs, judges, cleans up and lands results by itself.
# To work a single function by hand, load the kero-permuter-workflow skill.
# This file is one building block; the rules for trusting and landing a result
# are in those two places, not here.
"""Strip a function's source change down to the lines that change its code.

Given a function's old text (from a git revision) and its new text (in the
working tree), revert every changed hunk that the compiled code does not
need: a hunk is reverted when the function's rawdiff against retail does not
get worse and every other function in the unit compiles as before. What
survives is the smallest change that keeps the gain, and everything else
keeps the old text: comments, blank lines, named constants, formatting.

Hunks are tried whole first, then line by line, so a change that only works
as a pair (a store moved from one line to another) is kept or dropped
together, while an unneeded declaration inside a needed hunk still goes.

    python tools/source_minimize.py src/game/Foo.c Func [REV]

REV defaults to HEAD. The result is written back to the file.
"""
import builtins
import difflib
import os
import re
import subprocess
import sys


def open(file, mode='r', *args, **kw):
    """open() that reads and writes text as UTF-8, like the sources. Windows'
    default codec (cp1252) fails on some of their bytes; surrogateescape
    carries any byte through a read and write unchanged."""
    if 'b' not in mode:
        kw.setdefault('encoding', 'utf-8')
        kw.setdefault('errors', 'surrogateescape')
    return builtins.open(file, mode, *args, **kw)


ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def function_span(text, func):
    """(start, end) of `func`'s definition, from its signature line to the
    line after its closing brace."""
    m = re.search(r'^[A-Za-z][^\n;]*\b' + re.escape(func) + r'\([^;{]*\{\n', text, re.M)
    if not m:
        return None
    return m.start(), text.index('\n}\n', m.start()) + 3


def normalize(line):
    line = re.sub(r'/\*.*?\*/', '', line)
    line = re.sub(r'//.*', '', line)
    return re.sub(r'\s+', '', line)


def code_lines(text):
    """The code lines of `text`, each with the comment and blank lines
    before it attached, plus whatever trails the last code line."""
    out, pending, in_comment = [], [], False
    for raw in text.splitlines(keepends=True):
        s = raw.strip()
        if in_comment:
            pending.append(raw)
            if '*/' in s:
                in_comment = False
            continue
        if s.startswith('/*') and '*/' not in s:
            pending.append(raw)
            in_comment = True
            continue
        if not normalize(raw):
            pending.append(raw)
            continue
        out.append((normalize(raw), ''.join(pending) + raw))
        pending = []
    return out, ''.join(pending)


def unit_of_path(path):
    rel = os.path.relpath(path, ROOT)
    return rel[len('src/'):-len('.c')]


def measure(path, func):
    """Build `path`'s unit; return (rawdiff, other functions' objcmp lines),
    or None when it does not build."""
    unit = unit_of_path(path)
    obj = f'build/GKREB2/src/{unit}.o'
    r = subprocess.run(['ninja', obj], cwd=ROOT, capture_output=True, text=True, encoding='utf-8', errors='surrogateescape')
    if r.returncode:
        return None
    # A compiler warning (an uninitialized variable, above all) counts as a
    # change to the unit, so a revert that deletes an initialization is refused.
    warnings = [l.strip('# ').strip() for l in r.stdout.splitlines()
                if re.match(r'#\s+\S', l) and not re.match(r'#\s+(File:|Warning:|-+$|\d+:)', l)
                and 'mwcceppc' not in l]
    out = subprocess.run([sys.executable, 'tools/elfutil.py', 'objcmp', unit], cwd=ROOT,
                         capture_output=True, text=True, encoding='utf-8', errors='surrogateescape').stdout
    # objcmp's summary line ('N function(s) ...', or 'ALL CODE IDENTICAL'
    # once nothing differs) is not about any one function.
    rest = sorted(l for l in out.splitlines()
                  if 'function(s)' not in l and 'ALL CODE IDENTICAL' not in l and not l.startswith(func + ':'))
    rest += ['warning: ' + w for w in warnings]
    rd = subprocess.run([sys.executable, 'tools/elfutil.py', 'rawdiff', f'build/GKREB2/obj/{unit}.o', obj, func],
                        cwd=ROOT, capture_output=True, text=True, encoding='utf-8', errors='surrogateescape').stdout
    first = rd.splitlines()[0] if rd else ''
    if 'IDENTICAL' in first:
        return 0, rest
    m = re.search(r'(\d+) real', first)
    return (int(m.group(1)), rest) if m else None


def counts(rest):
    """{function: (code differences, relocation differences)} and the warnings
    from a measure() result's second element."""
    out, warnings = {}, []
    for line in rest:
        if line.startswith('warning: '):
            warnings.append(line)
            continue
        name, _, tail = line.partition(':')
        nums = [int(n) for n in re.findall(r'(\d+) (?:code|relocation)', tail)]
        out[name] = tuple(nums) if nums else (0, 0)
    return out, sorted(warnings)


def not_worse(rest, rest0):
    """No function in `rest` has more differences than in `rest0`, and no
    warning is new."""
    now, w = counts(rest)
    before, w0 = counts(rest0)
    if any(x not in w0 for x in w):
        return False
    return all(now.get(name, (0, 0)) <= c for name, c in before.items()) and set(now) <= set(before)


def dead_after_return(text):
    """Whether a statement follows a `return` in the same block: unreachable
    code compiles to nothing, so a revert can leave it behind unnoticed."""
    lines = [l.strip() for l in text.splitlines() if normalize(l)]
    for i, line in enumerate(lines[:-1]):
        if re.match(r'^return\b[^;]*;$', line):
            nxt = lines[i + 1]
            if not re.match(r'^(\}|case\b|default\b|else\b)', nxt):
                return True
    return False


def minimize(path, func, old_text, verbose=False, edit_func=None, relaxed=False):
    """Minimize `edit_func`'s change in `path` (its current text) against
    `old_text` (the whole old file), scoring `func`'s rawdiff. `edit_func`
    defaults to `func`; it can be a helper `func` inlines. Every other
    function must compile as before; with `relaxed`, it may change but not
    get worse than it is at the start. Returns (rawdiff, kept) where kept
    lists the surviving (old lines, new lines) pairs, or None when the
    current source does not build."""
    edit_func = edit_func or func
    cur = open(path).read()
    a, b = function_span(old_text, edit_func)
    c, d = function_span(cur, edit_func)
    old, old_tail = code_lines(old_text[a:b])
    new, _ = code_lines(cur[c:d])
    matcher = difflib.SequenceMatcher(None, [x[0] for x in old], [x[0] for x in new], autojunk=False)

    # ops: ('equal'|'insert'|'delete', old range, new range); hunks group the
    # single-line ops of one diff hunk.
    ops, hunks = [], []
    for tag, i1, i2, j1, j2 in matcher.get_opcodes():
        if tag == 'equal':
            ops.append((tag, i1, i2, j1, j2))
            continue
        first = len(ops)
        for j in range(j1, j2):
            ops.append(('insert', i1, i1, j, j + 1))
        for i in range(i1, i2):
            ops.append(('delete', i, i + 1, j2, j2))
        hunks.append(list(range(first, len(ops))))
    take_new = [tag != 'equal' for tag, *_ in ops]

    def render(choice):
        parts = []
        for (tag, i1, i2, j1, j2), new_side in zip(ops, choice):
            if tag == 'equal' or (tag == 'delete' and not new_side):
                parts += [g[1] for g in old[i1:i2]]
            elif tag == 'insert' and new_side:
                parts += [g[1] for g in new[j1:j2]]
        return cur[:c] + ''.join(parts) + old_tail + cur[d:]

    start = measure(path, func)
    if start is None:
        return None
    best, rest0 = start

    def attempt(indices):
        nonlocal take_new, best
        if not any(take_new[k] for k in indices):
            return
        trial = take_new[:]
        for k in indices:
            trial[k] = False
        text = render(trial)
        span = function_span(text, edit_func)
        if span and dead_after_return(text[span[0]:span[1]]):
            return
        open(path, 'w').write(text)
        res = measure(path, func)
        if verbose:
            print('  try', indices, res and res[0])
        if res and res[0] <= best and (not_worse(res[1], rest0) if relaxed else res[1] == rest0):
            take_new, best = trial, res[0]

    for h in hunks:
        attempt(h)
    for h in hunks:
        if len(h) > 1:
            for k in h:
                attempt([k])
    open(path, 'w').write(render(take_new))
    measure(path, func)

    kept = []
    for h in hunks:
        olds = [old[ops[k][1]][0] for k in h if ops[k][0] == 'delete' and take_new[k]]
        news = [new[ops[k][3]][0] for k in h if ops[k][0] == 'insert' and take_new[k]]
        if olds or news:
            kept.append((olds, news))
    return best, kept


def drop_dead_lines(path, func, names, edit_func=None):
    """Delete lines of `edit_func` (default `func`, or a static inline helper
    it calls) that mention one of `names` when `func`'s compiled bytes stay
    identical (so behavior cannot change) and the rest of the unit is
    unchanged: dead stores and unused declarations a candidate leaves behind.
    Returns the deleted lines."""
    edit_func = edit_func or func
    unit = unit_of_path(path)
    obj = os.path.join(ROOT, f'build/GKREB2/src/{unit}.o')
    ref = obj + '.ref'
    if measure(path, func) is None:
        return []
    import shutil
    shutil.copy(obj, ref)
    rest0 = measure(path, func)[1]
    dropped = []

    def identical():
        res = measure(path, func)
        return res and res[1] == rest0 and 'IDENTICAL' in subprocess.run(
            [sys.executable, 'tools/elfutil.py', 'rawdiff', ref, obj, func], cwd=ROOT,
            capture_output=True, text=True, encoding='utf-8', errors='surrogateescape').stdout.split('\n', 1)[0]

    # Whole names first: a local that is only declared and stored to must lose
    # its declaration and its stores together (either alone warns or fails).
    for name in names:
        text = open(path).read()
        a, b = function_span(text, edit_func)
        lines = text[a:b].splitlines(keepends=True)
        hit = [i for i in range(1, len(lines) - 1) if re.search(r'\b%s\b' % re.escape(name), lines[i])]
        if not hit or any(not lines[i].strip().endswith(';') or lines[i].strip().startswith(('return', '/*', '*'))
                          for i in hit):
            continue
        trial = text[:a] + ''.join(l for i, l in enumerate(lines) if i not in hit) + text[b:]
        open(path, 'w').write(trial)
        if identical():
            dropped += [lines[i].strip() for i in hit]
        else:
            open(path, 'w').write(text)
    pattern = re.compile(r'\b(' + '|'.join(map(re.escape, names)) + r')\b') if names else None
    changed = True
    while changed and pattern:
        changed = False
        text = open(path).read()
        a, b = function_span(text, edit_func)
        lines = text[a:b].splitlines(keepends=True)
        for i in range(1, len(lines) - 1):
            line = lines[i]
            s = line.strip()
            if not s.endswith(';') or not pattern.search(line) or s.startswith(('return', '/*', '*')):
                continue
            trial = text[:a] + ''.join(lines[:i] + lines[i + 1:]) + text[b:]
            open(path, 'w').write(trial)
            res = measure(path, func)
            same = res and res[1] == rest0 and 'IDENTICAL' in subprocess.run(
                [sys.executable, 'tools/elfutil.py', 'rawdiff', ref, obj, func], cwd=ROOT,
                capture_output=True, text=True, encoding='utf-8', errors='surrogateescape').stdout.split('\n', 1)[0]
            if same:
                dropped.append(s)
                changed = True
                break
            open(path, 'w').write(text)
    measure(path, func)
    os.remove(ref)
    return dropped


def main(argv):
    path, func = argv[0], argv[1]
    rev = argv[2] if len(argv) > 2 and not argv[2].startswith('-') else 'HEAD'
    rel = os.path.relpath(os.path.abspath(path), ROOT)
    old_text = subprocess.run(['git', 'show', f'{rev}:{rel}'], cwd=ROOT, capture_output=True, text=True, encoding='utf-8', errors='surrogateescape').stdout
    res = minimize(os.path.abspath(path), func, old_text, verbose='-v' in argv)
    if res is None:
        print(f'{func}: the current source does not build')
        return 1
    best, kept = res
    print(f'{func}: rawdiff {best}, {len(kept)} hunk(s) kept')
    for olds, news in kept:
        print('  -', ' | '.join(olds)[:160])
        print('  +', ' | '.join(news)[:160])
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
