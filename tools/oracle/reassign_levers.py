"""Levers that re-assign variables where the source computes a value in one
shot, the shapes that matched BlizzardMonster (2026-10-29):

  twostep   `x = E;` or a condition `a < E` becomes `t = S;` ... `t = E[S := t];`,
            S a sub-expression of E: one local with two definitions, so the
            allocator numbers it with the named locals (TickBlizzardMonster's
            cone radius, `radius = c * h;` before the FastSqrt and
            `radius = 4.5f * radius + 4.0f;` after it, 18 -> 0)
  inplace   `p = v * k;` and later `v * k` again becomes `v *= k;` `p = v;` and
            `v`: a value normalized in place (TickBlizzardMonsterIdle's
            `ox *= inv;`, every FPR right)
  earlyret  an if/else that sets a result read by a following `return r;`
            returns from each branch instead (IsPlayerInWalkingPose's
            `return walking;` ... `return FALSE;`, the last 3 GPRs)
  expand    a call of a helper whose body is `return EXPR;` replaced by EXPR
            (FaceCamera without LengthSqXZ: its inlined return was a temporary
            numbered ahead of the near check's)

lever_sweep.py runs them with its other levers (and inside helper bodies)."""
import re

TYPE_WORDS = {'s8', 'u8', 's16', 'u16', 's32', 'u32', 's64', 'u64', 'f32', 'f64', 'int', 'char', 'short', 'long',
              'float', 'double', 'void', 'unsigned', 'signed', 'const', 'struct', 'union', 'BOOL', 'volatile'}
TOK = re.compile(r'\s*(?:(?P<num>0[xX][0-9a-fA-F]+[uUlL]*|\d+\.\d*(?:[eE][-+]?\d+)?[fF]?|\.\d+(?:[eE][-+]?\d+)?[fF]?'
                 r'|\d+(?:[eE][-+]?\d+)?[fFuUlL]*)|(?P<id>[A-Za-z_]\w*)|(?P<str>"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\')'
                 r'|(?P<op>->|\+\+|--|<<=|>>=|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^]=|[-+*/%&|^!~<>=?:.,()\[\]{}]))')
BINARY = [('||',), ('&&',), ('|',), ('^',), ('&',), ('==', '!='), ('<', '>', '<=', '>='), ('<<', '>>'), ('+', '-'),
          ('*', '/', '%')]
PREC = {op: i for i, ops in enumerate(BINARY) for op in ops}


def tokenize(s):
    out, i = [], 0
    while i < len(s):
        if s[i:].strip() == '':
            break
        m = TOK.match(s, i)
        if not m or m.end() == i:
            return None
        kind = m.lastgroup
        out.append((kind, m.group(kind), m.start(kind), m.end(kind)))
        i = m.end()
    return out


class Node:
    def __init__(self, kind, a, b, op=None, kids=()):
        self.kind, self.a, self.b, self.op, self.kids = kind, a, b, op, list(kids)


class Parser:
    def __init__(self, toks):
        self.t, self.i = toks, 0

    def peek(self, k=0):
        j = self.i + k
        return self.t[j] if j < len(self.t) else (None, None, None, None)

    def expr(self):
        cond = self.binary(0)
        if self.peek()[1] == '?':
            self.i += 1
            x = self.expr()
            if self.peek()[1] != ':':
                raise ValueError
            self.i += 1
            y = self.expr()
            return Node('ternary', cond.a, y.b, '?', [cond, x, y])
        return cond

    def binary(self, level):
        if level == len(BINARY):
            return self.unary()
        left = self.binary(level + 1)
        while self.peek()[0] == 'op' and self.peek()[1] in BINARY[level]:
            op = self.peek()[1]
            self.i += 1
            right = self.binary(level + 1)
            left = Node('bin', left.a, right.b, op, [left, right])
        return left

    def is_cast(self):
        # '(' type-words [*...] ')'
        j = self.i + 1
        words = 0
        while j < len(self.t) and (self.t[j][0] == 'id' or self.t[j][1] == '*'):
            if self.t[j][0] == 'id':
                words += 1
            j += 1
        if j >= len(self.t) or self.t[j][1] != ')' or words == 0:
            return False
        first = self.t[self.i + 1][1]
        has_star = any(self.t[k][1] == '*' for k in range(self.i + 1, j))
        return first in TYPE_WORDS or has_star or (first[0].isupper() and j == self.i + 2 and
                                                    self.t[j + 1][0] in ('id', 'num') if j + 1 < len(self.t) else False)

    def unary(self):
        k, v, a, b = self.peek()
        if k == 'op' and v in ('-', '+', '!', '~', '*', '&', '++', '--'):
            self.i += 1
            x = self.unary()
            return Node('unary', a, x.b, v, [x])
        if k == 'id' and v == 'sizeof':
            self.i += 1
            x = self.unary()
            return Node('call', a, x.b, 'sizeof', [x])
        if k == 'op' and v == '(' and self.is_cast():
            while self.peek()[1] != ')':
                self.i += 1
            self.i += 1
            x = self.unary()
            return Node('cast', a, x.b, None, [x])
        return self.postfix()

    def postfix(self):
        x = self.primary()
        while True:
            k, v, a, b = self.peek()
            if v == '(':
                self.i += 1
                args = []
                while self.peek()[1] != ')':
                    args.append(self.assign())
                    if self.peek()[1] == ',':
                        self.i += 1
                end = self.peek()[3]
                self.i += 1
                x = Node('call', x.a, end, None, [x] + args)
            elif v == '[':
                self.i += 1
                ix = self.expr()
                end = self.peek()[3]
                self.i += 1
                x = Node('index', x.a, end, None, [x, ix])
            elif v in ('.', '->'):
                self.i += 1
                end = self.peek()[3]
                self.i += 1
                x = Node('member', x.a, end, v, [x])
            elif v in ('++', '--'):
                self.i += 1
                x = Node('post', x.a, b, v, [x])
            else:
                return x

    def assign(self):
        x = self.expr()
        if self.peek()[0] == 'op' and self.peek()[1] in ('=', '+=', '-=', '*=', '/=', '|=', '&=', '^=', '<<=', '>>='):
            self.i += 1
            y = self.assign()
            return Node('assign', x.a, y.b, '=', [x, y])
        return x

    def primary(self):
        k, v, a, b = self.peek()
        if k in ('id', 'num', 'str'):
            self.i += 1
            return Node('leaf', a, b, v)
        if v == '(':
            self.i += 1
            x = self.expr()
            if self.peek()[1] != ')':
                raise ValueError
            end = self.peek()[3]
            self.i += 1
            return Node('paren', a, end, None, [x])
        raise ValueError


def parse(s):
    toks = tokenize(s)
    if not toks:
        return None
    p = Parser(toks)
    try:
        n = p.expr()
    except (ValueError, IndexError, TypeError):
        return None
    return n if p.i == len(toks) else None


def walk(n):
    yield n
    for k in n.kids:
        yield from walk(k)


def pure(s, n):
    return not any(x.kind in ('call', 'assign', 'post') or (x.kind == 'unary' and x.op in ('++', '--'))
                   for x in walk(n))


def strip_paren(n):
    while n.kind == 'paren':
        n = n.kids[0]
    return n


def subexprs(s, n):
    """Binary sub-expressions of n worth naming: arithmetic, free of calls, not n itself."""
    top = strip_paren(n)
    for x in walk(n):
        y = strip_paren(x)
        if y is top or y.kind != 'bin' or y.op not in ('+', '-', '*', '/', '<<', '>>', '&', '|'):
            continue
        if not pure(s, y):
            continue
        yield x


IDENT = re.compile(r'(?<![\w.>])[A-Za-z_]\w*')


def idents(s):
    return set(IDENT.findall(s))


def written_in(name, s):
    return re.search(r'(?<![\w.>])' + re.escape(name) + r'\s*(=[^=]|\+\+|--|[-+*/|&^]=)', s) or \
        re.search(r'(\+\+|--)\s*' + re.escape(name) + r'\b', s)


def local_types(fn):
    """name -> type for the scalar locals and parameters of fn."""
    out = {}
    head = fn.split('\n', 1)[0]
    for m in re.finditer(r'(?:^|[(,])\s*((?:const |register |unsigned |signed )*[A-Za-z_]\w*)\s+([A-Za-z_]\w*)\s*(?=[,)])',
                         head[head.find('('):]):
        out[m.group(2)] = m.group(1).replace('register ', '').replace('const ', '')
    for m in re.finditer(r'^\s+((?:register |unsigned |signed )*(?:s8|u8|s16|u16|s32|u32|f32|f64|int|BOOL|float))\s+'
                         r'([^;=()]+?)(?:\s*=[^;]+)?;', fn, re.M):
        for part in m.group(2).split(','):
            nm = part.strip().split('=')[0].strip()
            if re.match(r'^[A-Za-z_]\w*$', nm):
                out[nm] = m.group(1).replace('register ', '')
    return out


def guess_type(text, types):
    for v in idents(text):
        if types.get(v) in ('f32', 'float'):
            return 'f32'
    if re.search(r'\d\.\d*f\b|\d\.\d*\b', text):
        return 'f32'
    for v in idents(text):
        if v in types:
            return types[v]
    return None


def block_open(lines, i):
    """Index of the '{' line opening the block that holds line i."""
    ind = len(lines[i]) - len(lines[i].lstrip())
    for j in range(i - 1, -1, -1):
        s = lines[j]
        if s.strip() and len(s) - len(s.lstrip()) < ind and s.rstrip().endswith('{'):
            return j
    return None


def fresh(fn, base):
    names = idents(fn)
    for cand in (base, base + '2', base + '3'):
        if cand not in names:
            return cand
    return None


STMT = re.compile(r'^(\s+)(?:((?:register |const |unsigned |signed )*[A-Za-z_]\w*)\s+)?([A-Za-z_]\w*) = (.+);$')
COND = re.compile(r'^(\s+)(if|while) \((.+)\) \{$')


def twostep_levers(fn, lines):
    types = local_types(fn)
    n = 0
    for i, l in enumerate(lines):
        m = STMT.match(l)
        if m and m.group(3) in types and (m.group(2) is None or m.group(2) in ('f32', 's32', 'u32', 'int', 'f64')):
            ind, typ, name, rhs = m.groups()
            tree = parse(rhs)
            if tree is None:
                continue
            for sx in subexprs(rhs, tree):
                part = rhs[sx.a:sx.b]
                rest = rhs[:sx.a] + name + rhs[sx.b:]
                first = f'{ind}{typ + " " if typ else ""}{name} = {part};'
                new = list(lines)
                new[i:i + 1] = [first, f'{ind}{name} = {rest};']
                yield f'twostep:{name}:{n}', '\n'.join(new)
                n += 1
            continue
        m = COND.match(l)
        cond_rhs = None
        if m:
            cond_rhs = (m.group(1), m.group(3))
        else:
            m2 = re.match(r'^(\s+)([^=;]*[^=!<>])= (.+);$', l)  # memory destination: dst = E;
            if m2 and not re.match(r'^\s*[A-Za-z_]\w*\s*$', m2.group(2)) and '(' not in m2.group(2):
                cond_rhs = (m2.group(1), m2.group(3))
        if not cond_rhs:
            continue
        ind, expr = cond_rhs
        tree = parse(expr)
        if tree is None:
            continue
        # operands of a comparison, or the whole right-hand side
        roots = []
        top = strip_paren(tree)
        if top.kind == 'bin' and top.op in ('<', '>', '<=', '>=', '==', '!='):
            roots = [k for k in top.kids]
        elif m is None:
            roots = [tree]
        for root in roots:
            rtxt = expr[root.a:root.b]
            if strip_paren(root).kind not in ('bin',) or not pure(expr, root):
                continue
            typ = guess_type(rtxt, types)
            if typ is None:
                continue
            tname = fresh(fn, 'value')
            op = block_open(lines, i)
            if op is None or tname is None:
                continue
            for sx in subexprs(rtxt, parse(rtxt)):
                part = rtxt[sx.a:sx.b]
                second = rtxt[:sx.a] + tname + rtxt[sx.b:]
                newexpr = expr[:root.a] + tname + expr[root.b:]
                newline = l.replace(expr, newexpr, 1)
                # where the first step goes: just before, or ahead of the statements before it
                ups = [i]
                j = i - 1
                while j > op and len(ups) < 3:
                    s = lines[j].strip()
                    if not s:
                        j -= 1
                        continue
                    if s.endswith(('{', '}')) or s.startswith(('if', 'else', 'for', 'while', 'return', 'case')):
                        break
                    if any(written_in(v, s) for v in idents(part)):
                        break
                    ups.append(j)
                    j -= 1
                for at in ups:
                    new = list(lines)
                    new[i] = newline
                    new.insert(i, f'{ind}{tname} = {second};')
                    first = f'{ind}{tname} = {part};'
                    new.insert(at, first)
                    new.insert(op + 1, f'{ind}{typ} {tname};' if block_open(lines, at) == op else f'{ind}{typ} {tname};')
                    yield f'twostep:{tname}@{i}:{n}', '\n'.join(new)
                    n += 1
                    if at < i and lines[at].strip() and STMT.match(lines[at]) and STMT.match(lines[at]).group(2):
                        # the first step as a declaration among the declarations it precedes
                        new = list(lines)
                        new[i] = newline
                        new.insert(i, f'{ind}{tname} = {second};')
                        new.insert(at, f'{ind}{typ} {tname} = {part};')
                        yield f'twostep-decl:{tname}@{i}:{n}', '\n'.join(new)
                        n += 1


def norm(s):
    return re.sub(r'\s+', ' ', s.strip())


def inplace_levers(fn, lines):
    types = local_types(fn)
    found = []
    for i, l in enumerate(lines):
        m = re.match(r'^(\s+)(.+?) = \(?([A-Za-z_]\w*) ([-+*/]) ([^;]+?)\)?;$', l)
        if not m or m.group(3) not in types:
            continue
        ind, dst, v, op, k = m.groups()
        if v in idents(k) or dst.strip() == v or not parse(k):
            continue
        body_after = '\n'.join(lines[i + 1:])
        pat = re.compile(r'\(?\s*' + re.escape(v) + r'\s*' + re.escape(op) + r'\s*' + re.escape(k) + r'\s*\)?')
        rest = pat.sub(v, body_after)
        later_uses = [x for x in re.finditer(r'(?<![\w.>])' + re.escape(v) + r'\b', body_after)]
        # every later read of v must be inside a `v op k` (the in-place value replaces them)
        stripped = pat.sub('', body_after)
        if re.search(r'(?<![\w.>])' + re.escape(v) + r'\b', stripped) and written_in(v, body_after) is None:
            continue
        if any(written_in(x, body_after) for x in idents(k)):
            continue
        found.append((i, ind, dst, v, op, k, pat))
        new = lines[:i] + [f'{ind}{v} {op}= {k};', f'{ind}{dst} = {v};'] + rest.split('\n')
        yield f'inplace:{v}', '\n'.join(new)
    # a run of them at once (ox, oz), the compound assignments first
    for a in range(len(found)):
        run = [found[a]]
        for b in range(a + 1, len(found)):
            if found[b][0] == run[-1][0] + 1:
                run.append(found[b])
        if len(run) < 2:
            continue
        i0, i1 = run[0][0], run[-1][0]
        tail = '\n'.join(lines[i1 + 1:])
        for _, _, _, v, _, _, pat in run:
            tail = pat.sub(v, tail)
        head = [f'{r[1]}{r[3]} {r[4]}= {r[5]};' for r in run] + [f'{r[1]}{r[2]} = {r[3]};' for r in run]
        yield f'inplace-run:{run[0][3]}', '\n'.join(lines[:i0] + head + tail.split('\n'))


def match_brace(lines, i):
    """Index of the line closing the block opened at the end of line i."""
    depth = 0
    for j in range(i, len(lines)):
        depth += lines[j].count('{') - lines[j].count('}')
        if depth == 0:
            return j
    return None


def earlyret_levers(fn, lines):
    n = 0
    for i, l in enumerate(lines):
        m = re.match(r'^(\s+)return ([A-Za-z_]\w*);$', l)
        if not m:
            continue
        ind, r = m.groups()
        # the if/else chain ending just above
        j = i - 1
        while j >= 0 and not lines[j].strip():
            j -= 1
        if j < 0 or lines[j] != ind + '}':
            continue
        # find the chain's opening `if`
        k = j
        start = None
        while k >= 0:
            if re.match(r'^' + re.escape(ind) + r'(?:\} else )?if \(.*\) \{$', lines[k]) or lines[k] == ind + '} else {':
                if re.match(r'^' + re.escape(ind) + r'if \(', lines[k]):
                    start = k
                    break
            elif lines[k].startswith(ind) and not lines[k].startswith(ind + ' ') and lines[k].strip() and k != j:
                break
            k -= 1
        if start is None:
            continue
        heads = [x for x in range(start, j + 1) if re.match(r'^' + re.escape(ind) + r'(?:\} else )?(?:if \(.*\) )?\{$|^'
                                                              + re.escape(ind) + r'(?:\} else )?if \(.*\) \{$|^'
                                                              + re.escape(ind) + r'\} else \{$', lines[x])]
        branches = []  # (head line, last line inside)
        for h_i, h in enumerate(heads):
            end = (heads[h_i + 1] if h_i + 1 < len(heads) else j)
            branches.append((h, end))
        has_else = lines[heads[-1]] == ind + '} else {'
        bi = ind + '    '
        # A: every branch returns r at its end
        new = list(lines)
        for h, end in reversed(branches):
            new.insert(end, f'{bi}return {r};')
        if has_else:
            del new[i + len(branches)]
            yield f'earlyret-all:{r}:{n}', '\n'.join(new)
            n += 1
        # B: an else that only sets r becomes the return after the chain
        if has_else:
            h, end = branches[-1]
            body = [x for x in lines[h + 1:end] if x.strip()]
            mm = re.match(r'^\s+' + re.escape(r) + r' = (.+);$', body[0]) if len(body) == 1 else None
            if mm:
                new = list(lines)
                new[i] = f'{ind}return {mm.group(1)};'
                del new[h:end]
                new[h] = ind + '}'
                ins = []
                for hh, ee in reversed(branches[:-1]):
                    new.insert(ee, f'{bi}return {r};')
                yield f'earlyret-else:{r}:{n}', '\n'.join(new)
                n += 1
        # C: each branch that only sets r to a constant returns it directly
        new = list(lines)
        changed = False
        for h, end in reversed(branches):
            body = [x for x in range(h + 1, end) if lines[x].strip()]
            for x in body:
                mm = re.match(r'^(\s+)' + re.escape(r) + r' = (.+);$', lines[x])
                if mm and x == body[-1]:
                    new[x] = f'{mm.group(1)}return {mm.group(2)};'
                    changed = True
        if changed and has_else:
            del new[i]
            yield f'earlyret-const:{r}:{n}', '\n'.join(new)
            n += 1


def reassign_levers(fn, lines):
    for gen in (twostep_levers, inplace_levers, earlyret_levers):
        try:
            yield from gen(fn, lines)
        except Exception:  # a shape the small parser does not follow: skip the lever
            continue


EXPR_HELPER = re.compile(r'^(?:static inline|inline|PSVEC_INLINE) [^;{()]+?\b([A-Za-z_]\w*)\(([^;{)]*)\)\s*\{\n'
                         r'\s+return ([^;]+);\n\}\n', re.M)


def expr_helpers(texts):
    out = {}
    for t in texts:
        for m in EXPR_HELPER.finditer(t):
            if 'asm' in m.group(3):
                continue
            params = []
            for p in m.group(2).split(','):
                p = p.strip()
                if not p or p == 'void':
                    continue
                pm = re.search(r'([A-Za-z_]\w*)\s*$', p)
                if not pm:
                    break
                params.append(pm.group(1))
            else:
                out.setdefault(m.group(1), (params, m.group(3)))
    return out


def split_args(s):
    parts, depth, cur = [], 0, ''
    for c in s:
        depth += {'(': 1, ')': -1, '[': 1, ']': -1}.get(c, 0)
        if c == ',' and depth == 0:
            parts.append(cur.strip())
            cur = ''
        else:
            cur += c
    if cur.strip():
        parts.append(cur.strip())
    return parts


def expand_levers(fn, helpers):
    n = 0
    for name, (params, body) in helpers.items():
        for m in re.finditer(r'(?<![\w.>])' + re.escape(name) + r'\(', fn):
            depth, i = 1, m.end()
            while depth and i < len(fn):
                depth += {'(': 1, ')': -1}.get(fn[i], 0)
                i += 1
            args = split_args(fn[m.end():i - 1])
            if len(args) != len(params):
                continue
            e = body
            ok = True
            for p, a in zip(params, args):
                uses = len(re.findall(r'(?<![\w.>])' + p + r'\b', body))
                simple = re.match(r'^[\w.\->\[\]]+$', a)
                if uses > 1 and not simple and re.search(r'\w\s*\(|\+\+|--', a):
                    ok = False
                e = re.sub(r'(?<![\w.>])' + p + r'\b', a if simple else '(' + a + ')', e)
            if not ok:
                continue
            before = fn[:m.start()].rstrip()
            after = fn[i:].lstrip()
            whole = before.endswith('=') and after.startswith(';')
            rep = e if whole else '(' + e + ')'
            yield f'expand:{name}:{n}', fn[:m.start()] + rep + fn[i:]
            n += 1
