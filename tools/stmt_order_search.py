#!/usr/bin/env python3
"""Greedy statement-order search for one function.

MWCC's register allocation and scheduling follow source order, so a
NonMatching function that is "right but differently ordered" often climbs by
moving statements. This moves each statement of the function to every
position it can legally reach, compiles the variants in parallel (scratch
copies only), keeps the move that raises the function's objdiff match the
most without lowering any other symbol in the unit, and repeats.

Legality is deliberately conservative: only simple assignments, declarations
and declarations with initializers move, and never across a line that is not
one of those (control flow, braces, memory writes through pointers, calls as
statements). Two lines may not swap if one defines what the other uses or
defines; a line with a call may not cross one that reads memory, calls, or
assigns a non-local.

Besides moves it tries small rewrites that often flip codegen: flipped
comparisons, `!= 0`/`== 0` forms, compound assignment <-> expanded,
swapped if/else arms, splitting a `T v = e;` initializer into a
declaration and an assignment placed later, and inlining a single-use
local (`T *p = &x;` -> `x.` at each use) back into its uses.

Env: SOS_MAXDIST caps how far a statement moves (default: unlimited for
functions up to 80 lines, 8 beyond); SOS_TMP holds scratch objects.

usage: python tools/stmt_order_search.py src/game/Foo.c FunctionName [-j N] [--passes N] [--apply]
"""
import concurrent.futures as cf
import json
import os
import re
import subprocess
import sys
import tempfile

ROOT = os.environ.get('KERO_ROOT') or os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)

TYPE = r'(?:const\s+|volatile\s+|unsigned\s+|signed\s+|struct\s+|union\s+)*[A-Za-z_]\w*'
DECL = re.compile(r'^\s*' + TYPE + r'[\s\*]+\**([A-Za-z_]\w*)(\[[^\]]*\])*\s*(?:=\s*(.+))?;\s*$')
ASSIGN = re.compile(r'^\s*([A-Za-z_]\w*(?:\.\w+)*(?:\[[^\]]*\])?(?:\.\w+)*)\s*(=|\+=|-=|\*=|/=|\|=|&=|\^=|<<=|>>=)\s*(.+);\s*$')
CALL = re.compile(r'\b([A-Za-z_]\w*)\s*\(')
KEYWORDS = {'if', 'for', 'while', 'switch', 'return', 'sizeof', 'do', 'else', 'goto', 'case'}
IDENT = re.compile(r'[A-Za-z_]\w*(?:\.\w+)*')


def find_function(text, name):
    m = re.search(r'^[^\n;#]*\b%s\(([^;{]*)\)\s*\{\n' % re.escape(name), text, re.M)
    if not m:
        sys.exit('function %s not found' % name)
    end = text.index('\n}\n', m.end()) + 1
    return m.start(), m.end(), end, m.group(1)


def has_call(expr):
    return any(c not in KEYWORDS for c in CALL.findall(expr))


def reads_mem(expr):
    return '->' in expr or '[' in expr or re.search(r'(?:^|[^\w\)\]\s])\s*\*\s*[A-Za-z_(]', expr) is not None


class Line:
    def __init__(self, text):
        self.text = text
        self.ok = False
        self.defs, self.uses = set(), set()
        self.call = self.mem = self.decl = False
        s = text.strip()
        if not s or s.startswith('/*') or s.startswith('//'):
            return
        m = DECL.match(text)
        if m and m.group(1) not in KEYWORDS and not s.startswith('return'):
            self.decl = True
            self.defs = {m.group(1)}
            rhs = m.group(3) or ''
            self._rhs(rhs)
            self.ok = True
            return
        m = ASSIGN.match(text)
        if m:
            lhs, op, rhs = m.groups()
            base = lhs.split('[')[0]
            self.defs = {base}
            if '[' in lhs:
                self.uses |= set(IDENT.findall(lhs[lhs.index('['):]))
                self.mem = True
            if op != '=':
                self.uses.add(base)
            self._rhs(rhs)
            self.ok = True

    def _rhs(self, rhs):
        self.uses |= set(IDENT.findall(rhs)) - KEYWORDS
        for v in re.findall(r'&\s*([A-Za-z_]\w*)', rhs):
            self.uses.add(v)
        self.call = has_call(rhs)
        self.mem = self.mem or reads_mem(rhs) or self.call


def overlap(a, b):
    for x in a:
        for y in b:
            if x == y or x.startswith(y + '.') or y.startswith(x + '.') or x.split('.')[0] == y or y.split('.')[0] == x:
                return True
    return False


def conflict(a, b, locals_):
    if not (a.ok and b.ok):
        return True
    if overlap(a.defs, b.uses) or overlap(a.uses, b.defs) or overlap(a.defs, b.defs):
        return True
    for x, y in ((a, b), (b, a)):
        if x.call and (y.call or y.mem or any(d.split('.')[0] not in locals_ for d in y.defs)):
            return True
    return False


FLIP = {'<': '>', '>': '<', '<=': '>=', '>=': '<=', '==': '==', '!=': '!='}
OPERAND = r'[A-Za-z_0-9][\w\.\->\[\]]*(?:\([^()]*\))?|\([^()]*\)'


def rewrites(lines):
    """Behaviour-preserving single-line rewrites: (index, new_line) pairs."""
    out = []
    for i, l in enumerate(lines):
        m = re.match(r'^(\s*(?:if|while|\} else if) \()(.*)(\) \{\s*)$', l)
        if m and '&&' not in m.group(2) and '||' not in m.group(2) and '?' not in m.group(2):
            pre, cond, post = m.groups()
            c = re.fullmatch(r'\s*(%s)\s*(<=|>=|==|!=|<|>)\s*(%s)\s*' % (OPERAND, OPERAND), cond)
            if c:
                a, op, b = c.groups()
                out.append((i, pre + '%s %s %s' % (b, FLIP[op], a) + post))
                if b in ('0', 'NULL') and op == '!=':
                    out.append((i, pre + a + post))
                if b in ('0', 'NULL') and op == '==':
                    out.append((i, pre + '!' + a + post))
            elif re.fullmatch(r'\s*!\s*(%s)\s*' % OPERAND, cond):
                v = re.fullmatch(r'\s*!\s*(%s)\s*' % OPERAND, cond).group(1)
                out.append((i, pre + '%s == 0' % v + post))
            elif re.fullmatch(r'\s*(%s)\s*' % OPERAND, cond) and not re.fullmatch(r'\s*\d+\s*', cond):
                out.append((i, pre + '%s != 0' % cond.strip() + post))
        m = re.match(r'^(\s*)([A-Za-z_][\w\.\->\[\]]*) = \2 ([+\-*|&^]) (.+);\s*$', l)
        if m:
            ind, v, op, rhs = m.groups()
            out.append((i, '%s%s %s= %s;' % (ind, v, op, rhs)))
        m = re.match(r'^(\s*)([A-Za-z_][\w\.\->\[\]]*) ([+\-*|&^])= (.+);\s*$', l)
        if m:
            ind, v, op, rhs = m.groups()
            if op in '*&|^' or ('(' not in rhs and ' ' not in rhs.strip()):
                out.append((i, '%s%s = %s %s %s;' % (ind, v, v, op, rhs)))
    return out


def if_else_swaps(lines):
    """if (C) { A } else { B }  ->  if (!(C)) { B } else { A }  (whole-line braces only)."""
    out = []
    for i, l in enumerate(lines):
        m = re.match(r'^(\s*)if \((.*)\) \{\s*$', l)
        if not m:
            continue
        ind, cond = m.groups()
        depth, j = 1, i + 1
        while j < len(lines) and depth:
            depth += lines[j].count('{') - lines[j].count('}')
            if depth == 0:
                break
            j += 1
        if j >= len(lines) or lines[j].strip() != '} else {':
            continue
        depth, k = 1, j + 1
        while k < len(lines) and depth:
            depth += lines[k].count('{') - lines[k].count('}')
            if depth == 0:
                break
            k += 1
        if k >= len(lines) or lines[k].strip() != '}':
            continue
        neg = cond[1:].strip() if cond.startswith('!') and '(' not in cond[1:2] and '&&' not in cond and '||' not in cond else '!(%s)' % cond
        new = lines[:i] + ['%sif (%s) {' % (ind, neg)] + lines[j + 1:k] + ['%s} else {' % ind] + lines[i + 1:j] + lines[k:]
        out.append(new)
    return out


def compile_cmd(src):
    obj = 'build/GKREB2/' + src[:-2] + '.o'
    out = subprocess.run(['ninja', '-t', 'commands', obj], capture_output=True, text=True).stdout
    line = [l for l in out.splitlines() if 'mwcceppc' in l][-1].split(' && ')[0]
    return line.replace(' -MMD', '')


def tool(name):
    exe = 'build/tools/%s.exe' % name
    return exe if os.path.exists(exe) else 'build/tools/' + name


def scores(obj, target):
    r = subprocess.run([tool('objdiff-cli'), 'diff', '-1', target, '-2', obj, '-o', '-', '--format', 'json'],
                       capture_output=True, text=True)
    try:
        return {s['name']: s.get('match_percent', 0.0) or 0.0 for s in json.loads(r.stdout)['left']['symbols']}
    except Exception:
        return None


PTRDECL = re.compile(r'^(\s*)[A-Za-z_][\w ]*?\*\s*(\w+)\s*=\s*&([^;]+);\s*$')
SCALDECL = re.compile(r'^(\s*)(?:const\s+)?(?:s8|u8|s16|u16|s32|u32|int|f32|f64|BOOL)\s+(\w+)\s*=\s*([^;]+);\s*$')
SIMPLE = re.compile(r'^[\w\.\[\]\->\s\+\*]+$')


def inline_locals(cur, b, e, lines):
    """Candidates that drop a single-assignment local and substitute its
    initializer at every use: `T *p = &x.y;` (p-> becomes x.y.) and scalar
    `T v = expr;` where expr is a plain load."""
    out = []
    body = '\n'.join(lines)
    for i, l in enumerate(lines):
        m = PTRDECL.match(l)
        kind = 'ptr'
        if not m:
            m = SCALDECL.match(l)
            kind = 'scal'
        if not m:
            continue
        name, expr = m.group(2), m.group(3).strip()
        if not SIMPLE.match(expr) or re.search(r'\b(\w+)\s*\(', expr):
            continue
        rest = lines[:i] + lines[i + 1:]
        rb = '\n'.join(rest)
        if re.search(r'(?<![\w.>])%s\s*(?:[-+*/|&^]?=(?!=)|\+\+|--)|(?:\+\+|--)\s*%s\b|&\s*%s\b' % (name, name, name), rb):
            continue
        if not re.search(r'(?<![\w.>])%s\b' % name, rb):
            continue
        # every variable the initializer reads must not be written later
        deps = set(re.findall(r'(?<![\w.>])([A-Za-z_]\w*)', expr))
        if any(re.search(r'(?<![\w.>])%s\s*(?:[-+*/|&^]?=(?!=)|\+\+|--)' % d, '\n'.join(lines[i + 1:])) for d in deps):
            continue
        def code_sub(pat, fn, text):
            # substitute outside comments only
            parts = re.split(r'(/\*.*?\*/|//[^\n]*)', text, flags=re.S)
            return ''.join(x if k % 2 else re.sub(pat, fn, x) for k, x in enumerate(parts))
        if kind == 'ptr':
            nb = code_sub(r'(?<![\w.>])%s\s*->' % name, lambda _: '(%s).' % expr if not re.match(r'^[\w\.\[\]\->]+$', expr) else expr + '.', rb)
            nb = code_sub(r'(?<![\w.>])%s\b' % name, lambda _: '&' + expr, nb)
        else:
            nb = code_sub(r'(?<![\w.>])%s\b' % name, lambda _: '(%s)' % expr if not re.match(r'^[\w\.\[\]\->]+$', expr) else expr, rb)
        out.append(cur[:b] + nb + cur[e:])
    return out


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('-')]
    if len(args) < 2:
        sys.exit(__doc__.strip().splitlines()[-1])
    src, func = args[0], args[1]
    jobs = int(sys.argv[sys.argv.index('-j') + 1]) if '-j' in sys.argv else 4
    passes = int(sys.argv[sys.argv.index('--passes') + 1]) if '--passes' in sys.argv else 8
    apply = '--apply' in sys.argv
    unit = src[len('src/'):-2]
    target = 'build/GKREB2/obj/%s.o' % unit
    if not os.path.exists(target):
        sys.exit('no retail object for %s' % unit)
    text = open(src, encoding='latin-1', newline='').read()
    crlf = '\r\n' in text
    text = text.replace('\r\n', '\n')
    cmd = compile_cmd(src)
    m = re.search(r' -c (\S+) -o (\S+)', cmd)
    work = tempfile.mkdtemp(prefix='sos_', dir=os.environ.get('SOS_TMP'))
    srcdir = os.path.dirname(src)

    def compile_score(full, k):
        tmp = os.path.join(srcdir, '.sos_%d_%s.c' % (os.getpid(), k))
        obj = os.path.join(work, '%s.o' % k)
        open(tmp, 'w', encoding='latin-1', newline='').write(full)
        c = cmd.replace(' -c %s -o %s' % (m.group(1), m.group(2)), ' -c %s -o %s' % (tmp, obj))
        subprocess.run(c, shell=True, capture_output=True)
        try:
            os.remove(tmp)
        except OSError:
            pass
        if not os.path.exists(obj):
            return None
        s = scores(obj, target)
        os.remove(obj)
        return s

    cur = text
    base = compile_score(cur, 'base')
    if base is None or func not in base:
        sys.exit('baseline compile failed')
    start = base[func]
    print('%s: start %.2f' % (func, start), flush=True)
    for p in range(passes):
        a, b, e, params = find_function(cur, func)
        body = cur[b:e]
        lines = body.split('\n')
        objs = [Line(l) for l in lines]
        locals_ = {o.defs and next(iter(o.defs)) for o in objs if o.decl} | set(re.findall(r'(\w+)\s*(?:,|$)', params))
        cands = []
        for i, o in enumerate(objs):
            if not o.ok:
                continue
            md = int(os.environ.get('SOS_MAXDIST', '0')) or (8 if len(lines) > 80 else 10**6)
            for j in range(max(0, i - md), min(len(lines), i + md + 1)):
                if j == i:
                    continue
                rng = range(j, i) if j < i else range(i + 1, j + 1)
                if all(not conflict(o, objs[k], locals_) for k in rng):
                    l = lines[:]
                    x = l.pop(i)
                    l.insert(j, x)
                    cands.append(cur[:b] + '\n'.join(l) + cur[e:])
        for i, nl in rewrites(lines):
            l = lines[:]
            l[i] = nl
            cands.append(cur[:b] + '\n'.join(l) + cur[e:])
        for l in if_else_swaps(lines):
            cands.append(cur[:b] + '\n'.join(l) + cur[e:])
        # split a leading `T v = e;` into `T v;` + `v = e;` and place the
        # assignment at each legal point after the declarations
        nd = 0
        while nd < len(lines) and (objs[nd].decl or not lines[nd].strip()):
            nd += 1
        for i in range(nd):
            o = objs[i]
            dm = DECL.match(lines[i])
            if not (o.decl and dm and dm.group(3) and dm.group(2) is None):
                continue
            # a later declaration's initializer that reads the variable
            # must keep seeing it initialized
            if any(re.search(r'(?<![\w.>])%s\b' % re.escape(dm.group(1)), lines[k]) for k in range(i + 1, nd)):
                continue
            ind = re.match(r'^(\s*)', lines[i]).group(1)
            declonly = lines[i][:lines[i].index('=')].rstrip() + ';'
            asg = '%s%s = %s;' % (ind, dm.group(1), dm.group(3).strip())
            base_l = lines[:i] + [declonly] + lines[i + 1:nd] + [asg] + lines[nd:]
            ao = Line(asg)
            bobjs = [Line(x) for x in base_l]
            k0 = nd
            for j in range(k0, len(base_l)):
                rng = range(k0 + 1, j + 1)
                if all(not conflict(ao, bobjs[k], locals_) for k in rng):
                    l = base_l[:]
                    x = l.pop(k0)
                    l.insert(j, x)
                    cands.append(cur[:b] + '\n'.join(l) + cur[e:])
        cands += inline_locals(cur, b, e, lines)
        if not cands:
            break
        with cf.ThreadPoolExecutor(jobs) as ex:
            res = list(ex.map(compile_score, cands, range(len(cands))))
        best, bi = base[func], None
        for k, r in enumerate(res):
            if r is None or func not in r:
                continue
            if any(r.get(n, 0) < v - 1e-6 for n, v in base.items() if n != func):
                continue
            if r[func] > best + 1e-6:
                best, bi = r[func], k
        print('  pass %d: %d candidates, best %.2f' % (p, len(cands), best), flush=True)
        if bi is None:
            break
        cur, base = cands[bi], res[bi]
    print('%s: %.2f -> %.2f' % (func, start, base[func]), flush=True)
    if apply and base[func] > start + 1e-6:
        now = open(src, encoding='latin-1', newline='').read().replace('\r\n', '\n')
        if now != text:
            # file edited meanwhile: splice just this function's new body in
            a0, b0, e0, _ = find_function(cur, func)
            a1, b1, e1, _ = find_function(now, func)
            if now[a1:e1] != text[slice(*find_function(text, func)[0:3:2])]:
                open(os.path.join(os.environ.get('SOS_TMP', '.'), 'conflict_%s.c' % func), 'w').write(cur[a0:e0])
                print('conflict, saved', flush=True)
                return
            cur = now[:a1] + cur[a0:e0] + now[e1:]
        open(src, 'w', encoding='latin-1', newline='').write(cur.replace('\n', '\r\n') if crlf else cur)
        print('applied', flush=True)


if __name__ == '__main__':
    main()
