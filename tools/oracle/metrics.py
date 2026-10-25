"""Scores from inside the compiler, for lever_sweep.py's --metric.

The differing-instruction count is flat when a function is a few
instructions from retail: most variants tie it, so a search cannot tell
which ones move towards retail. A metric measures the cause instead (where
code generation cuts a basic block, which virtual register is numbered
first) and keeps changing when the output does not. lever_sweep ranks by
metric * weight + differing, so a variant that halves the distance is kept
even when its bytes are no closer yet.

A metric is a spec string, `KIND:ARGS`:

  cut:TARGET[|TARGET...]
      Distance, in raw instructions, from the basic-block cut retail has.
      Code generation starts a new block at a statement once the block
      holds more than 100 raw instructions (mwcc-tools
      docs/oracle/blocks.md; tools/oracle/cutlim.py finds which limits
      match retail). Each TARGET is
        before=TEXT  the cut falls just before the first statement whose
                     line contains TEXT;
        none=TEXT    no size cut in the block that holds that statement.
      The distance is the smallest over the targets: how many raw
      instructions the source must gain or lose before that point. 0 means
      this source's blocks are cut where retail's are.

Each metric compiles a reduced copy of the unit (the function, and the
functions it reaches, keep their bodies; every other definition becomes a
prototype), traced by the oracle: about 1.5 s a variant against 0.35 s for
a plain score.
"""
import re

LIMIT = 100  # code generation's block limit (raw instructions)


def _skip(text, k):
    """The index after a comment or string literal starting at k, else k."""
    if text.startswith('/*', k):
        return text.index('*/', k) + 2
    if text.startswith('//', k):
        e = text.find('\n', k)
        return len(text) if e < 0 else e
    if text[k] in '"\'':
        q, k = text[k], k + 1
        while text[k] != q:
            k += 2 if text[k] == '\\' else 1
        return k + 1
    return k


def top_level_functions(text):
    """(name, body_open, body_close) of each top-level function definition."""
    out, depth, k, n = [], 0, 0, len(text)
    while k < n:
        j = _skip(text, k)
        if j != k:
            k = j
            continue
        c = text[k]
        if c == '{' and depth == 0 and text[:k].rstrip().endswith(')'):
            pre = text[:k].rstrip()
            p, d = len(pre) - 1, 0
            while p >= 0:
                d += {')': 1, '(': -1}.get(pre[p], 0)
                if d == 0:
                    break
                p -= 1
            name = re.search(r'([A-Za-z_]\w*)\s*$', pre[:p])
            e, d = k, 0
            while True:
                j = _skip(text, e)
                if j != e:
                    e = j
                    continue
                d += {'{': 1, '}': -1}.get(text[e], 0)
                if d == 0:
                    break
                e += 1
            if name:
                out.append((name.group(1), k, e))
            k = e + 1
            continue
        depth += {'{': 1, '}': -1}.get(c, 0)
        k += 1
    return out


def reduce_to(text, func):
    """`text` with every function definition that `func` does not reach (by
    name, transitively) replaced by its prototype. Code generation of `func`
    is unchanged: it depends on the function and what it inlines."""
    fns = top_level_functions(text)
    body = {name: text[o:c + 1] for name, o, c in fns}
    keep, todo = set(), [func]
    while todo:
        f = todo.pop()
        if f in keep or f not in body:
            continue
        keep.add(f)
        todo += [w for w in re.findall(r'[A-Za-z_]\w*', body[f]) if w in body and w not in keep]
    out, last = [], 0
    for name, o, c in fns:
        if name not in keep:
            out.append(text[last:o].rstrip() + ';')
            last = c + 1
    out.append(text[last:])
    return ''.join(out)


def statement_counts(engine, info, src_path, text, func, scratch):
    """[(line, block, count before, block after, count after)] for each
    expression statement of `func`, compiled with no size cuts, so a count is
    the raw instructions since its block began (after a call, a branch or a
    label). Lines are those of the reduced source in `scratch`."""
    with open(scratch, 'w', encoding='utf-8') as fh:
        fh.write(reduce_to(text, func))
    r = engine.call_one('oracle.trace', source=info['source'], flags=info['flags'], directory=info['directory'],
                        version=info['version'], function=func, views={'raw': True}, streams={'blocks': True},
                        check=False, cut_limit='none', overrides=[f'{src_path}={scratch}'])
    out = []
    for line in r.get('raw', []):
        m = re.match(r'bk\.stmt line=(\d+) before=(\w+):(\d+) after=(\w+):(\d+)', line)
        if m:
            out.append((int(m.group(1)), m.group(2), int(m.group(3)), m.group(4), int(m.group(5))))
    return out


def cut_distance(stmts, reduced, targets):
    lines = reduced.split('\n')
    best = None
    for kind, needle in targets:
        hit = next((i + 1 for i, l in enumerate(lines) if needle in l), None)
        idx = next((i for i, s in enumerate(stmts) if s[0] == hit), None) if hit else None
        if idx is None:
            continue  # the variant lost that statement
        block = stmts[idx][1]
        same = [s for s in stmts if s[1] == block]
        if kind == 'none':
            d = max(0, max(s[2] for s in same) - LIMIT)
        else:
            # cut just before stmts[idx]: it starts past the limit, and the
            # statement before it in the block does not
            prev = [s for s in stmts[:idx] if s[1] == block and s[0] != stmts[idx][0]]
            d = max(0, LIMIT + 1 - stmts[idx][2]) + (max(0, prev[-1][2] - LIMIT) if prev else 0)
        best = d if best is None else min(best, d)
    return best


class Metric:
    """A parsed --metric spec; call it with a worker's engine and unit."""

    def __init__(self, spec):
        kind, _, args = spec.partition(':')
        if kind != 'cut':
            raise SystemExit(f'unknown metric {kind!r} (known: cut)')
        self.targets = []
        for t in args.split('|'):
            k, _, v = t.partition('=')
            if k not in ('before', 'none') or not v:
                raise SystemExit(f'bad cut target {t!r}: before=TEXT or none=TEXT')
            self.targets.append((k, v))

    def __call__(self, engine, info, src_path, text, func, scratch):
        stmts = statement_counts(engine, info, src_path, text, func, scratch)
        with open(scratch, encoding='utf-8') as fh:
            reduced = fh.read()
        return cut_distance(stmts, reduced, self.targets)
