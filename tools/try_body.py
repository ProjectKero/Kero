"""Try alternative bodies for one function and keep the best by mismatch count.

python tools/try_body.py FILE UNIT FUNC VARIANTFILE
    VARIANTFILE holds whole bodies separated by lines '===='.
python tools/try_body.py FILE UNIT FUNC --decl-orders [--max N]
    Tries every order of the function's leading declarations (the lines
    before its first blank line; a comma list like `s32 a, b;` counts as
    one declaration per name) in which each declaration still follows
    the ones its initializer names; at most N orders (default 720).

Either form takes `--score NAME` to diff NAME instead of FUNC: FUNC is
then typically a static inline helper and NAME a function it is inlined
into.

UNIT is the object path under build/GKREB2/src without .o (game/Foo). A
variant that does not compile scores 999. FILE is left holding the best
body (the original unless one scored fewer mismatches)."""
import itertools
import re
import subprocess
import sys

path, unit, func = sys.argv[1:4]
scored = sys.argv[sys.argv.index('--score') + 1] if '--score' in sys.argv else func


def rd():
    raw = open(path, 'rb').read().decode('latin-1')
    return raw.replace('\r\n', '\n'), '\r\n' in raw


def wr(s, crlf):
    open(path, 'wb').write((s.replace('\n', '\r\n') if crlf else s).encode('latin-1'))


def score():
    if subprocess.run('ninja build/GKREB2/src/%s.o' % unit, shell=True, capture_output=True).returncode:
        return (10**9, 0)
    out = subprocess.run('python tools/elfutil.py diff build/GKREB2/obj/%s.o build/GKREB2/src/%s.o %s' % (unit, unit, scored),
                         shell=True, capture_output=True, text=True).stdout
    m = re.search(r'(\d+) mismatches of (\d+)', out)
    return (int(m.group(1)), int(m.group(2))) if m else (10**9, 0)


def split_declarators(line):
    """`    u16 a, *b = f(x, y), c;` -> one declaration line per name, so a
    comma list can be permuted name by name. A line that is not a plain
    comma declaration is returned unchanged."""
    m = re.match(r'(\s+(?:const\s+)?\w+)\s+(.*);$', line)
    if not m or ',' not in m.group(2) or any(c in m.group(2) for c in '{}"\''):
        return [line]
    parts, depth, cur = [], 0, ''
    for ch in m.group(2):
        depth += ch in '([' ; depth -= ch in ')]'
        if ch == ',' and depth == 0:
            parts.append(cur)
            cur = ''
        else:
            cur += ch
    parts.append(cur)
    return ['%s %s;' % (m.group(1), part.strip()) for part in parts]


def defer_inits(body):
    """Variants that split one `T name = expr;` of the leading declaration
    block into `T name;` plus `name = expr;` placed just before the first
    top-level statement that uses `name`."""
    lines = body.split('\n')
    lead = 0
    while lead < len(lines):
        text = lines[lead].strip()
        if text == '' or text.startswith('//'):
            lead += 1
        elif text.startswith('/*'):
            while '*/' not in lines[lead]:
                lead += 1
            lead += 1
        else:
            break
    n = lead
    while n < len(lines) and lines[n] != '':
        n += 1
    out = []
    for k in range(lead, n):
        m = re.match(r'^(\s+)((?:const\s+)?\w+[\s\*]+(\w+))\s*=\s*([^;]*);\s*(/\*.*\*/)?\s*$', lines[k])
        if not m or ',' in m.group(4) or '{' in m.group(4):
            continue
        indent, decl, name, expr = m.group(1), m.group(2), m.group(3), m.group(4)
        if indent != '    ':
            continue
        use = None
        for j in range(n, len(lines)):
            if re.search(r'\b%s\b' % re.escape(name), lines[j]):
                use = j
                break
        if use is None or use == n or not lines[use].startswith('    ') or lines[use].startswith('     '):
            continue
        new = list(lines)
        new[k] = '%s%s;' % (indent, decl)
        new.insert(use, '%s%s = %s;' % (indent, name, expr))
        out.append('\n'.join(new))
    return out


def hoist_inits(body):
    """Variants that merge one leading `name = expr;` statement into the
    declaration `T name;` of the block above it (only when `expr` names no
    other local, so the order of evaluation cannot change)."""
    lines = body.split('\n')
    lead = 0
    while lead < len(lines):
        text = lines[lead].strip()
        if text == '' or text.startswith('//'):
            lead += 1
        elif text.startswith('/*'):
            while '*/' not in lines[lead]:
                lead += 1
            lead += 1
        else:
            break
    n = lead
    while n < len(lines) and lines[n] != '':
        n += 1
    decls = {}
    for k in range(lead, n):
        m = re.match(r'^    ((?:const\s+)?\w+[\s\*]+(\w+));\s*(/\*.*\*/)?$', lines[k])
        if m:
            decls[m.group(2)] = k
    local_names = set(decls)
    for k in range(lead, n):
        m = re.match(r'^\s+(?:const\s+)?\w+[\s\*]+(\w+)\s*=', lines[k])
        if m:
            local_names.add(m.group(1))
    out = []
    j = n
    while j < len(lines) and lines[j] == '':
        j += 1
    while j < len(lines):
        m = re.match(r'^    (\w+) = ([^;]*);$', lines[j])
        if not m or m.group(1) not in decls:
            break
        name, expr = m.group(1), m.group(2)
        if not any(re.search(r'\b%s\b' % re.escape(x), expr) for x in local_names):
            new = list(lines)
            dl = decls[name]
            dm = re.match(r'^    ((?:const\s+)?\w+[\s\*]+\w+);(\s*/\*.*\*/)?$', lines[dl])
            new[dl] = '    %s = %s;%s' % (dm.group(1), expr, dm.group(2) or '')
            del new[j]
            out.append('\n'.join(new))
        j += 1
    return out


def scope_decls(body, limit):
    """One variant per mode: every uninitialised `T name;` of the leading
    declaration block moves to the start of the innermost block that holds
    all its uses ('all'), and a second variant that moves only the names
    used inside a single block nested at least one level deep ('top')."""
    lines = body.split('\n')
    lead = 0
    while lead < len(lines):
        text = lines[lead].strip()
        if text == '' or text.startswith('//'):
            lead += 1
        elif text.startswith('/*'):
            while '*/' not in lines[lead]:
                lead += 1
            lead += 1
        else:
            break
    n = lead
    while n < len(lines) and lines[n] != '':
        n += 1
    decls = {}
    for k in range(lead, n):
        m = re.match(r'^    ((?:const\s+)?\w+[\s\*]+(\w+));\s*(/\*.*\*/)?$', lines[k])
        if m and '=' not in lines[k]:
            decls[m.group(2)] = k
    # block stacks per line
    stacks = []
    stack = []
    nid = 0
    for i, line in enumerate(lines):
        stacks.append(list(stack))
        opens = line.count('{') - 0
        closes = line.count('}')
        # a line like "} else {" closes then opens
        use_state = None
        for ch in line:
            if ch == '}':
                if stack:
                    stack.pop()
            elif ch == '{':
                if use_state is None:
                    use_state = list(stack)
                nid += 1
                stack.append((nid, i))
        # a use in an `if (...) {` / `} else if (...) {` condition belongs to
        # the enclosing block, not the one the line opens
        stacks[i] = use_state if use_state is not None else list(stack)
    out = []
    moves = {}
    wraps = {}
    for name, k in decls.items():
        uses = [i for i in range(n, len(lines)) if re.search(r'\b%s\b' % re.escape(name), lines[i])]
        if not uses:
            continue
        common = None
        for i in uses:
            st = [b for b in stacks[i]]
            common = st if common is None else [a for a, b in zip(common, st) if a == b]
        if not common:
            continue
        blk = common[-1]
        opener = lines[blk[1]]
        if not opener.rstrip().endswith('{') or blk[1] < n:
            continue
        if re.match(r'^\s*switch \(', opener):
            # never declare straight into a switch body: wrap the one case
            # that holds every use in a braced block and declare there
            sw_indent = re.match(r'^(\s*)', opener).group(1)
            lab = re.compile(r'^' + re.escape(sw_indent) + r'(case\b[^:]*|default):\s*(/\*.*\*/)?\s*$')
            first, last = min(uses), max(uses)
            start = None
            for i in range(first, blk[1], -1):
                if lab.match(lines[i]):
                    start = i
                    break
            if start is None:
                continue
            end = start + 1
            while end < len(lines) and not lab.match(lines[end]) and lines[end] != sw_indent + '}':
                end += 1
            if last >= end:
                continue
            wraps.setdefault(start, [end, []])[1].append((name, k))
            continue
        moves.setdefault(blk[1], []).append((name, k))
    if not moves and not wraps:
        return []
    new = list(lines)
    inserts = {}
    removed = set()
    # case wraps: `case N:` -> `case N: {`, declarations, body indented, `}`
    reindent = set()
    closers = {}
    for start, (end, items) in wraps.items():
        indent = re.match(r'^(\s*)', lines[start]).group(1) + '    '
        for name, k in sorted(items, key=lambda x: x[1]):
            inserts.setdefault(start, []).append(indent + lines[k].strip())
            removed.add(k)
        closers[end - 1] = re.match(r'^(\s*)', lines[start]).group(1)
    for opener_idx, items in moves.items():
        indent = re.match(r'^(\s*)', lines[opener_idx]).group(1) + '    '
        for name, k in sorted(items, key=lambda x: x[1]):
            decl = lines[k].strip()
            inserts.setdefault(opener_idx, []).append(indent + decl)
            removed.add(k)
    res = []
    for i, line in enumerate(lines):
        if i in removed:
            continue
        if i in wraps:
            line = re.sub(r':(\s*(?:/\*.*\*/)?\s*)$', r': {\1', line, count=1)
        res.append(line)
        if i in inserts:
            res.extend(inserts[i])
        if i in closers:
            res.append(closers[i] + '}')
    out.append('\n'.join(res))
    return out


def split_and(body, limit):
    """Variants that turn `if (A && B) { X }` (no else) into
    `if (A) { if (B) { X } }`, and the reverse for a directly nested pair."""
    lines = body.split('\n')
    out = []

    def delta(line):
        return line.count('{') - line.count('}')

    def block_end(i, indent):
        depth = 1
        j = i + 1
        while j < len(lines):
            depth += delta(lines[j])
            if depth == 0:
                return j
            j += 1
        return None
    for i, line in enumerate(lines):
        m = re.match(r'^(\s*)if \((.+)\) \{$', line)
        if not m:
            continue
        indent, cond = m.group(1), m.group(2)
        end = block_end(i, indent)
        if end is None or lines[end] != indent + '}':
            continue
        # forward: split a single top-level &&
        if cond.count('&&') == 1 and '||' not in cond and cond.count('(') == cond.count(')') and ('(' not in cond or True):
            a, b = [x.strip() for x in cond.split('&&')]
            if a.count('(') == a.count(')') and b.count('(') == b.count(')') and not lines[end + 1:end + 2][0:1] == [indent + '} else {']:
                nxt = lines[end + 1] if end + 1 < len(lines) else ''
                if not nxt.startswith(indent + 'else'):
                    body_lines = ['    ' + l if l else l for l in lines[i + 1:end]]
                    new = lines[:i] + [indent + 'if (%s) {' % a, indent + '    if (%s) {' % b] + body_lines + [indent + '    }', indent + '}'] + lines[end + 1:]
                    out.append('\n'.join(new))
        # reverse: if (A) { if (B) { ... } }
        inner = re.match(r'^' + re.escape(indent) + r'    if \((.+)\) \{$', lines[i + 1]) if i + 1 < len(lines) else None
        if inner and lines[end - 1] == indent + '    }' and block_end(i + 1, indent + '    ') == end - 1:
            nxt = lines[end + 1] if end + 1 < len(lines) else ''
            if not nxt.startswith(indent + 'else') and '&&' not in cond and '||' not in cond and '||' not in inner.group(1):
                body_lines = [l[4:] if l.startswith('    ') else l for l in lines[i + 2:end - 1]]
                new = lines[:i] + [indent + 'if (%s && %s) {' % (cond, inner.group(1))] + body_lines + [indent + '}'] + lines[end + 1:]
                out.append('\n'.join(new))
        if len(out) >= limit:
            break
    return out


def chain_assign(body, limit):
    """Variants that merge two adjacent `a = v;` / `b = v;` statements with
    the same plain right side into `b = a = v;` (or `a = b = v;`)."""
    pat = re.compile(r'^(\s+)([A-Za-z_][\w\.\->\[\]\*\(\) ]*?) = ([^;(=]+);\s*$')
    lines = body.split('\n')
    out = []
    for i in range(len(lines) - 1):
        a, b = pat.match(lines[i]), pat.match(lines[i + 1])
        if not a or not b or a.group(1) != b.group(1) or a.group(3) != b.group(3) or a.group(2) == b.group(2):
            continue
        for first, second in ((a, b), (b, a)):
            new = lines[:i] + ['%s%s = %s = %s;' % (a.group(1), second.group(2), first.group(2), a.group(3))] + lines[i + 2:]
            out.append('\n'.join(new))
        if len(out) >= limit:
            break
    return out


def invert_ifs(body, limit):
    """Variants that turn `if (a OP b) { X } else { Y }` into
    `if (a !OP b) { Y } else { X }` for one plain if/else with a single
    relational condition."""
    neg = {'==': '!=', '!=': '==', '<': '>=', '>=': '<', '>': '<=', '<=': '>'}
    lines = body.split('\n')
    cond_re = re.compile(r'^([^&|()!?]+?) (==|!=|<=|>=|<|>) ([^&|()!?]+)$')
    out = []

    def delta(line):
        return line.count('{') - line.count('}')
    for i, line in enumerate(lines):
        m = re.match(r'^(\s*)if \((.+)\) \{$', line)
        if not m:
            continue
        indent, cond = m.group(1), m.group(2)
        c = cond_re.match(cond)
        if not c:
            continue
        depth = 1
        j = i + 1
        else_at = None
        end = None
        while j < len(lines):
            d = delta(lines[j])
            if depth == 1 and lines[j] == indent + '} else {':
                else_at = j
            depth += d
            if depth == 0:
                end = j
                break
            if d != 0 and depth == 1 and lines[j] != indent + '} else {' and else_at is None and lines[j].startswith(indent + '}'):
                break
            j += 1
        if else_at is None or end is None or lines[end] != indent + '}':
            continue
        if_body = lines[i + 1:else_at]
        else_body = lines[else_at + 1:end]
        new_cond = '%s %s %s' % (c.group(1), neg[c.group(2)], c.group(3))
        new = lines[:i] + [indent + 'if (%s) {' % new_cond] + else_body + [indent + '} else {'] + if_body + [indent + '}'] + lines[end + 1:]
        out.append('\n'.join(new))
        if len(out) >= limit:
            break
    return out


def add_casts(body, limit):
    """Variants that put `(s32) ` before the left operand of one comparison
    against a number (the signed-compare idiom)."""
    pat = re.compile(r'(?<![\w\)\]])((?:[A-Za-z_][\w\.\->\[\]]*)) (==|!=|<=|>=|<|>) (-?\d[\w\.]*|0x[0-9A-Fa-f]+)')
    lines = body.split('\n')
    out = []
    for i, line in enumerate(lines):
        if line.lstrip().startswith(('/*', '*', '//')):
            continue
        for m in pat.finditer(line):
            if line[:m.start()].rstrip().endswith(')') and False:
                continue
            new = list(lines)
            new[i] = line[:m.start(1)] + '(s32) ' + line[m.start(1):]
            out.append('\n'.join(new))
            if len(out) >= limit:
                return out
    return out


def drop_casts(body, limit):
    """Variants that remove one scalar cast `(s32) ` / `(u8) ` / `(f32) ` ..."""
    pat = re.compile(r'\((?:s8|u8|s16|u16|s32|u32|f32|int|u64|s64)\) ')
    lines = body.split('\n')
    out = []
    for i, line in enumerate(lines):
        if line.lstrip().startswith(('/*', '*', '//')):
            continue
        for m in pat.finditer(line):
            new = list(lines)
            new[i] = line[:m.start()] + line[m.end():]
            out.append('\n'.join(new))
            if len(out) >= limit:
                return out
    return out


def retype_locals(body, limit):
    """Variants that change the type of one integer local of the leading
    declaration block: narrow types become s32, s32 becomes u32, u32 becomes
    s32."""
    alt = {'u8': 's32', 's8': 's32', 'u16': 's32', 's16': 's32', 's32': 'u32', 'u32': 's32', 'int': 'u32'}
    lines = body.split('\n')
    lead = 0
    while lead < len(lines):
        text = lines[lead].strip()
        if text == '' or text.startswith('//'):
            lead += 1
        elif text.startswith('/*'):
            while '*/' not in lines[lead]:
                lead += 1
            lead += 1
        else:
            break
    n = lead
    while n < len(lines) and lines[n] != '':
        n += 1
    out = []
    for k in range(lead, n):
        m = re.match(r'^(\s+)(u8|s8|u16|s16|s32|u32|int)(\s+\w+\s*(?:=[^,;]*)?;.*)$', lines[k])
        if not m:
            continue
        new = list(lines)
        new[k] = '%s%s%s' % (m.group(1), alt[m.group(2)], m.group(3))
        out.append('\n'.join(new))
        if len(out) >= limit:
            break
    return out


def swap_operands(body, limit):
    """Variants that swap the two operands of one `a * b` or `a + b` whose
    operands are plain names, numbers or field paths. The swap is exact
    (commutative) and only offered where the neighbouring operators cannot
    regroup the expression."""
    operand = r'(?:[A-Za-z_][\w\.\->\[\]]*|\d[\w\.]*)'
    pat = re.compile(r'(%s) ([*+]) (%s)' % (operand, operand))
    lines = body.split('\n')
    out = []
    for i, line in enumerate(lines):
        if line.lstrip().startswith(('/*', '*', '//')):
            continue
        for m in pat.finditer(line):
            op = m.group(2)
            before = line[:m.start()].rstrip()
            after = line[m.end():].lstrip()
            c0 = before[-1:] if before else '('
            c1 = after[:1] if after else ';'
            if before.endswith('return'):
                c0 = '('
            ok0 = c0 in '(=,<>?:{'
            ok1 = c1 in ');,<>?:]'
            if op == '*':
                ok0 = ok0 or c0 in '+-'
                ok1 = ok1 or c1 in '+-'
            else:
                ok1 = ok1 or c1 in '+-'
            if c0 == '=' and before.endswith(('==', '!=', '<=', '>=')):
                pass
            if not (ok0 and ok1):
                continue
            if m.group(1) == m.group(3):
                continue
            new = list(lines)
            new[i] = line[:m.start()] + '%s %s %s' % (m.group(3), op, m.group(1)) + line[m.end():]
            out.append('\n'.join(new))
            if len(out) >= limit:
                return out
    return out


def swap_stmts(body, limit):
    """Variants that swap two adjacent single-line assignment statements
    `lhs = rhs;` (same indentation, no calls, no shared names between one's
    left side and the other's text)."""
    lines = body.split('\n')
    pat = re.compile(r'^(\s+)([A-Za-z_][\w\.\->\[\]\*\(\) ]*?) (=|\+=|-=|\*=|\|=|&=) ([^;(]*);\s*$')

    def names(t):
        return set(re.findall(r'[A-Za-z_]\w*', t))
    out = []
    for i in range(len(lines) - 1):
        a, b = pat.match(lines[i]), pat.match(lines[i + 1])
        if not a or not b or a.group(1) != b.group(1):
            continue
        if a.group(2) == b.group(2):
            continue
        la, lb = names(a.group(2)), names(b.group(2))
        ta, tb = names(a.group(2) + ' ' + a.group(4)), names(b.group(2) + ' ' + b.group(4))
        # a plain scalar left side is a dependence if the other line mentions it
        if a.group(2).isidentifier() and a.group(2) in tb:
            continue
        if b.group(2).isidentifier() and b.group(2) in ta:
            continue
        if not a.group(2).isidentifier() and (names(a.group(2)) & names(b.group(4))):
            continue
        if not b.group(2).isidentifier() and (names(b.group(2)) & names(a.group(4))):
            continue
        new = list(lines)
        new[i], new[i + 1] = lines[i + 1], lines[i]
        out.append('\n'.join(new))
        if len(out) >= limit:
            break
    return out


def decl_orders(body, limit):
    lines = body.split('\n')
    # leading blank lines and comments stay where they are
    lead = 0
    while lead < len(lines):
        text = lines[lead].strip()
        if text == '' or text.startswith('//'):
            lead += 1
        elif text.startswith('/*'):
            while '*/' not in lines[lead]:
                lead += 1
            lead += 1
        else:
            break
    lead_text = '\n'.join(lines[:lead])
    lines = lines[lead:]
    n = lines.index('') if '' in lines else 0
    decls, rest = lines[:n], lines[n:]
    decls = [d for line in decls for d in split_declarators(line)]

    def code(d):
        # a declaration line without its trailing /* comment */
        return re.sub(r'\s*/\*.*\*/\s*$', '', d)
    decl_re = r'\s+(?:const\s+)?\w+[\s\*]+\w+\s*(?:\[[^\]]*\])*(?:\s*=[^;]*)?(?:\s*,\s*\**\s*\w+\s*(?:\[[^\]]*\])*(?:\s*=[^;,]*)?)*;$'
    if len(decls) < 2 or any(not re.match(decl_re, code(d)) for d in decls):
        sys.exit('no single-line declaration block at the top of %s' % func)

    def declared(d):
        # every name a declaration line introduces (`u16 a, *b = x, c;`)
        rest = re.sub(r'^\s+(?:const\s+)?\w+', '', code(d).rstrip(';'))
        return [re.search(r'(\w+)\s*(?:\[[^\]]*\])*\s*$', part.split('=', 1)[0]).group(1) for part in rest.split(',')]
    names = [declared(d) for d in decls]
    needs = [{j for j, ns in enumerate(names) if j != i and '=' in code(d)
              and any(re.search(r'\b%s\b' % n, code(d).split('=', 1)[1]) for n in ns)} for i, d in enumerate(decls)]
    out = []
    for p in itertools.permutations(range(len(decls))):
        pos = {k: i for i, k in enumerate(p)}
        if list(p) != list(range(len(decls))) and all(pos[j] < pos[i] for i in p for j in needs[i]):
            out.append(('%s\n' % lead_text if lead else '') + '\n'.join([decls[k] for k in p] + rest))
            if len(out) >= limit:
                break
    return out


s, crlf = rd()
m = re.search(r'(\n[^\n]*\b%s\([^)]*\) \{\n)(.*?)(\n\}\n)' % re.escape(func), s, re.S)
if not m:
    sys.exit('%s not found in %s' % (func, path))
orig = m.group(2)
if sys.argv[4] == '--decl-orders':
    limit = int(sys.argv[sys.argv.index('--max') + 1]) if '--max' in sys.argv else 720
    variants = decl_orders(orig, limit)
    if '--parse-only' in sys.argv:
        print('variants', len(variants))
        sys.exit(0)
elif sys.argv[4] == '--scope-decls':
    variants = scope_decls(orig, 1)
    if '--parse-only' in sys.argv:
        print('variants', len(variants))
        sys.exit(0)
elif sys.argv[4] == '--split-and':
    limit = int(sys.argv[sys.argv.index('--max') + 1]) if '--max' in sys.argv else 30
    variants = split_and(orig, limit)
    if '--parse-only' in sys.argv:
        print('variants', len(variants))
        sys.exit(0)
elif sys.argv[4] == '--chain-assign':
    limit = int(sys.argv[sys.argv.index('--max') + 1]) if '--max' in sys.argv else 30
    variants = chain_assign(orig, limit)
    if '--parse-only' in sys.argv:
        print('variants', len(variants))
        sys.exit(0)
elif sys.argv[4] == '--invert-ifs':
    limit = int(sys.argv[sys.argv.index('--max') + 1]) if '--max' in sys.argv else 30
    variants = invert_ifs(orig, limit)
    if '--parse-only' in sys.argv:
        print('variants', len(variants))
        sys.exit(0)
elif sys.argv[4] == '--add-casts':
    limit = int(sys.argv[sys.argv.index('--max') + 1]) if '--max' in sys.argv else 40
    variants = add_casts(orig, limit)
    if '--parse-only' in sys.argv:
        print('variants', len(variants))
        sys.exit(0)
elif sys.argv[4] == '--drop-casts':
    limit = int(sys.argv[sys.argv.index('--max') + 1]) if '--max' in sys.argv else 40
    variants = drop_casts(orig, limit)
    if '--parse-only' in sys.argv:
        print('variants', len(variants))
        sys.exit(0)
elif sys.argv[4] == '--retype-locals':
    limit = int(sys.argv[sys.argv.index('--max') + 1]) if '--max' in sys.argv else 30
    variants = retype_locals(orig, limit)
    if '--parse-only' in sys.argv:
        print('variants', len(variants))
        sys.exit(0)
elif sys.argv[4] == '--swap-operands':
    limit = int(sys.argv[sys.argv.index('--max') + 1]) if '--max' in sys.argv else 60
    variants = swap_operands(orig, limit)
    if '--parse-only' in sys.argv:
        print('variants', len(variants))
        sys.exit(0)
elif sys.argv[4] == '--swap-stmts':
    limit = int(sys.argv[sys.argv.index('--max') + 1]) if '--max' in sys.argv else 60
    variants = swap_stmts(orig, limit)
    if '--parse-only' in sys.argv:
        print('variants', len(variants))
        sys.exit(0)
elif sys.argv[4] == '--hoist-inits':
    variants = hoist_inits(orig)
    if '--parse-only' in sys.argv:
        print('variants', len(variants))
        sys.exit(0)
elif sys.argv[4] == '--defer-inits':
    variants = defer_inits(orig)
    if '--parse-only' in sys.argv:
        print('variants', len(variants))
        sys.exit(0)
else:
    variants = [b.strip('\n') for b in open(sys.argv[4]).read().split('\n====\n')]
best = (score(), orig)
print('orig', best[0])
for i, body in enumerate(variants):
    wr(s[:m.start(2)] + body + s[m.end(2):], crlf)
    sc = score()
    print(i, sc, flush=True)
    if sc[0] < best[0][0]:
        best = (sc, body)
        if sc[0] == 0:
            break
wr(s[:m.start(2)] + best[1] + s[m.end(2):], crlf)
score()
print('kept', best[0])
