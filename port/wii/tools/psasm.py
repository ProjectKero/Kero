#!/usr/bin/env python3
"""Gives the Wii build the game's paired-single assembly.

The game's vector, matrix, skinning and animation helpers are CodeWarrior
`asm` blocks (behind `#ifdef __MWERKS__`), with portable C versions for other
compilers. The Wii has the same CPU as the GameCube, so this script rewrites
those blocks as GCC inline assembly and the Wii build compiles the rewritten
copy of each file. The sources stay as they are.

A block is rewritten only when that is safe under GCC; otherwise the C
version stays. GCC moves floats between registers with instructions that keep
only the first half of a pair, so the rules are:

  - every variable that holds a pair must live inside a single asm block;
  - a block may return from the function itself (blr and friends) only when
    nothing but the return follows it; it then jumps to its own end;
  - globals the asm reaches through the small-data base (sym(r0)) are passed
    in by address;
  - blocks separated only by simple declarations and assignments of
    addresses become one statement, so pairs can pass between them;
  - a float from C code has its first half copied into its second before
    pair math (GCC's fmr copies only the first half).

`asm` functions (all assembly) become top-level GCC asm.

usage: psasm.py <input> <output> [--report <file>]
"""

import os
import re
import sys

SPRS = {'GQR%d' % i: 912 + i for i in range(8)}

FLOAT_TYPES = {'f32', 'f64', 'float', 'double', 'PsPair'}

# Instructions whose first operand is not written.
NO_DEST = re.compile(r'^(st|psq_st|cmp|fcmp|ps_cmp|mt|b|cror|crxor|dcb|icb|sync|isync|nop|tw)')

# Float instructions that leave a plain single in the first half (they are
# safe on a float that also lives in C).
SCALAR_FLOAT = re.compile(r'^(lfs|lfsx|lfsu|lfd|fmuls|fadds|fsubs|fdivs|fmadds|fmsubs|fnmadds|fnmsubs|fmr|fneg|fabs|fnabs|frsp|fres|frsqrte|fsel|fctiwz)\.?$')

MEMORY = re.compile(r'^(lfs|lfd|stfs|stfd|lwz|lhz|lha|lbz|stw|sth|stb)u?$')
BRANCH = re.compile(r'^(b|bl|ble|blt|bgt|bge|beq|bne|bdnz|bdz|bns|bso|bc)[+-]?$')
RETURN = re.compile(r'^b\w*lr[+-]?$')

HARD_GPR = re.compile(r'^r([0-9]|[12][0-9]|3[01])$')
HARD_FPR = re.compile(r'^(?:fp?|fr)([0-9]|[12][0-9]|3[01])$')
CR_FIELD = re.compile(r'^cr([0-7])$')
NUMBER = re.compile(r'^-?(0x[0-9a-fA-F]+|[0-9]+)$')
IDENT = re.compile(r'^[A-Za-z_]\w*$')
MEMBER = re.compile(r'^([A-Za-z_]\w*)\.([A-Za-z_][\w.]*)$')


class Unsafe(Exception):
    pass


def strip_comments(text):
    text = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), text, flags=re.S)
    return re.sub(r'//[^\n]*', '', text)


def find_block_end(text, start):
    """Index just past the `}` matching the `{` at text[start]."""
    depth = 0
    for i in range(start, len(text)):
        if text[i] == '{':
            depth += 1
        elif text[i] == '}':
            depth -= 1
            if depth == 0:
                return i + 1
    raise Unsafe('unbalanced braces')


NOT_TYPES = {'define', 'return', 'goto', 'case', 'sizeof', 'else', 'const', 'register', 'volatile'}


def declared_type(name, context):
    """The type the nearest declaration of `name` in `context` gives it, as
    (base type, is pointer), or None."""
    decl = None
    context = re.sub(r'^\s*#.*$', '', strip_comments(context), flags=re.M)
    context = re.sub(r'\basm\s*\{[^}]*\}', '', context)
    for m in re.finditer(r'\b%s\b(?=\s*[;,)=\[])' % re.escape(name), context):
        before = context[:m.start()].rstrip()
        pointer = False
        while True:
            if before.endswith('*'):
                pointer = True
                before = before[:-1].rstrip()
            elif re.search(r'\bconst$', before):
                before = before[:-5].rstrip()
            else:
                break
        word = re.search(r'([A-Za-z_]\w*)$', before)
        if word and word.group(1) not in NOT_TYPES:
            decl = (word.group(1), pointer)
        elif before.endswith(','):
            cut = max(before.rfind(';'), before.rfind('{'), before.rfind('}'), before.rfind('('))
            if cut >= 0 and before[cut] == '(':
                continue
            stmt = re.match(r'\s*(?:(?:register|const|volatile|static|unsigned|signed|struct)\s+)*([A-Za-z_]\w*)',
                            before[cut + 1:])
            if stmt and stmt.group(1) not in NOT_TYPES:
                decl = (stmt.group(1), pointer)
    return decl


def split_operands(text):
    ops = []
    depth = 0
    cur = ''
    for ch in text:
        if ch == '(':
            depth += 1
        elif ch == ')':
            depth -= 1
        if ch == ',' and depth == 0:
            ops.append(cur.strip())
            cur = ''
        else:
            cur += ch
    if cur.strip():
        ops.append(cur.strip())
    return ops


class Block:
    """One CodeWarrior asm block being turned into one GCC asm statement."""

    def __init__(self, body, context, label_prefix, may_return=False):
        self.context = context
        self.may_return = may_return
        self.returns = False
        self.addrs = {}       # global -> operand name
        self.vars = {}        # name -> [is_float, written, read_first]
        self.consts = {}      # C expression -> operand name
        self.clobbers = {'memory', 'cc'}
        self.lines = []
        self.labels = set()
        self.label_prefix = label_prefix
        self.float_writes = {}  # float var -> set of mnemonics writing it
        self.order = []
        self.branches = False
        self.splat = set()  # floats from C used as pairs
        body = strip_comments(body)
        stmts = [s.strip() for s in re.split(r'[;\n]', body)]
        stmts = [s for s in stmts if s and s != '\\']
        for s in stmts:
            m = re.match(r'^([A-Za-z_]\w*)\s*:$', s)
            if m:
                self.labels.add(m.group(1))
        for s in stmts:
            self.translate(s.rstrip('\\').strip())
        if self.returns:
            self.lines.append(self.label('return') + ':')

    def var(self, name):
        if name not in self.vars:
            decl = declared_type(name, self.context)
            if decl is None:
                return None
            base, pointer = decl
            is_float = base in FLOAT_TYPES and not pointer
            if base == 'PsPair':
                raise Unsafe('PsPair variable %s' % name)
            self.vars[name] = [is_float, False, False]
            self.order.append(name)
        return self.vars[name]

    def const(self, expr):
        if expr not in self.consts:
            self.consts[expr] = 'k%d' % len(self.consts)
        return '%%[%s]' % self.consts[expr]

    def operand(self, op, mnemonic, is_dest):
        if op in SPRS:
            return str(SPRS[op])
        if NUMBER.match(op):
            return op
        m = CR_FIELD.match(op)
        if m:
            return m.group(1)
        m = HARD_FPR.match(op)
        if m:
            self.clobbers.add('fr' + m.group(1))
            return m.group(1)
        m = HARD_GPR.match(op)
        if m:
            self.clobbers.add('r' + m.group(1))
            return m.group(1)
        m = re.match(r'^(.*)\((\w+)\)$', op)
        if m:
            offset, base = m.group(1).strip(), m.group(2)
            if base == 'r0' and IDENT.match(offset) and declared_type(offset, self.context) is None:
                return '0(%s)' % self.addr(offset)
            if base == 'r0' or HARD_GPR.match(base):
                raise Unsafe('absolute or hard-register address %s' % op)
            return self.offset(offset) + '(' + self.operand(base, mnemonic, False) + ')'
        if IDENT.match(op):
            if op in self.labels:
                return self.label(op)
            v = self.var(op)
            if v is None:
                if not re.match(r'^[A-Z][A-Z0-9_]*$', op):
                    raise Unsafe('unknown name %s' % op)
                # A macro constant.
                return self.const(op)
            if is_dest:
                v[1] = True
                if v[0]:
                    self.float_writes.setdefault(op, set()).add(mnemonic)
            elif not v[1]:
                v[2] = True
                if v[0] and mnemonic.startswith('ps_'):
                    self.splat.add(op)
            return '%%[v_%s]' % op
        raise Unsafe('operand %s' % op)

    def addr(self, name):
        """A global's address, passed in as an operand."""
        if name not in self.addrs:
            self.addrs[name] = 'a%d' % len(self.addrs)
        return '%%[%s]' % self.addrs[name]

    def offset(self, expr):
        if expr == '':
            return '0'
        if NUMBER.match(expr):
            return expr
        m = MEMBER.match(expr)
        if m:
            return self.const('__builtin_offsetof(%s, %s)' % (m.group(1), m.group(2)))
        if IDENT.match(expr) and declared_type(expr, self.context) is None:
            return self.const(expr)
        raise Unsafe('offset %s' % expr)

    def label(self, name):
        return '.L%s_%s%%=' % (self.label_prefix, name)

    def translate(self, stmt):
        m = re.match(r'^([A-Za-z_]\w*)\s*:$', stmt)
        if m:
            self.lines.append(self.label(m.group(1)) + ':')
            return
        parts = stmt.split(None, 1)
        mnemonic = parts[0]
        if mnemonic in ('nofralloc', 'fralloc', 'frfree', 'entry', 'opword'):
            raise Unsafe('directive %s' % mnemonic)
        ops = split_operands(parts[1]) if len(parts) > 1 else []
        if RETURN.match(mnemonic):
            if not self.may_return:
                raise Unsafe('returns from inside the block (%s)' % mnemonic)
            # Nothing but the return follows the block: jump to its end.
            self.returns = True
            self.branches = True
            cond = re.match(r'^b(\w*)lr([+-]?)$', mnemonic)
            out = [self.operand(o, mnemonic, False) for o in ops]
            self.lines.append('b%s%s %s' % (cond.group(1), cond.group(2), ','.join(out + [self.label('return')])))
            return
        if MEMORY.match(mnemonic) and len(ops) == 2 and IDENT.match(ops[1]):
            self.named_memory(mnemonic, ops)
            return
        if MEMORY.match(mnemonic) and (len(ops) < 2 or '(' not in ops[1]):
            raise Unsafe('memory operand %s' % stmt)
        if mnemonic == 'la':
            m = re.match(r'^(.*)\((\w+)\)$', ops[1])
            if not m:
                raise Unsafe('la operand %s' % ops[1])
            if m.group(2) == 'r0' and IDENT.match(m.group(1)) and declared_type(m.group(1), self.context) is None:
                self.lines.append('mr %s,%s' % (self.operand(ops[0], 'mr', True), self.addr(m.group(1))))
                return
            mnemonic = 'addi'
            ops = [ops[0], m.group(2), m.group(1) or '0']
        if mnemonic in ('mtctr', 'bdnz', 'bdz') or mnemonic.startswith('bdnz') or mnemonic.startswith('bdz'):
            self.clobbers.add('ctr')
        if BRANCH.match(mnemonic):
            self.branches = True
            out = [self.operand(o, mnemonic, False) for o in ops]
        else:
            # Sources first: `ps_abs x, x` reads x before writing it.
            out = [None] * len(ops)
            for i in list(range(1, len(ops))) + [0]:
                out[i] = self.operand(ops[i], mnemonic, i == 0 and not NO_DEST.match(mnemonic))
        self.lines.append('%s %s' % (mnemonic, ','.join(out)) if out else mnemonic)

    def named_memory(self, mnemonic, ops):
        """`lfs f0, name`: a C variable, or a global by its address."""
        reg, name = ops
        if declared_type(name, self.context) is None:
            self.lines.append('%s %s,0(%s)' % (mnemonic, self.operand(reg, mnemonic, not mnemonic.startswith('st')),
                                               self.addr(name)))
            return
        store = mnemonic.startswith('st')
        if mnemonic in ('lfs', 'lfd', 'stfs', 'stfd'):
            move = 'fmr'
        elif mnemonic in ('lwz', 'stw'):
            move = 'mr'
        else:
            raise Unsafe('memory operand %s %s' % (mnemonic, name))
        if store:
            src = self.operand(reg, move, False)
            self.lines.append('%s %s,%s' % (move, self.operand(name, move, True), src))
        elif mnemonic == 'lfs':
            # lfs fills both halves of the pair.
            src = self.operand(name, 'fmr', False)
            self.lines.append('ps_merge00 %s,%s,%s' % (self.operand(reg, 'lfs', True), src, src))
        else:
            src = self.operand(name, move, False)
            self.lines.append('%s %s,%s' % (move, self.operand(reg, move, True), src))

    def emit(self, indent):
        outputs = []
        inputs = []
        # A float from C code is a single in the first half; GCC may have
        # moved it with fmr, which leaves the second half stale. The game's
        # asm can use both halves of such a value (ps_madd by `t`), so copy
        # the first half into the second.
        for name in sorted(self.splat):
            self.lines.insert(0, 'ps_merge00 %%[v_%s],%%[v_%s],%%[v_%s]' % (name, name, name))
            self.vars[name][1] = True
        for name in self.order:
            is_float, written, read_first = self.vars[name]
            kind = 'f' if is_float else 'b'
            if written:
                # A block with branches may skip its write on some path, so
                # it keeps a value the C code gave the variable.
                assigned = re.search(r'\b%s\s*=[^=]' % re.escape(name), strip_comments(self.context))
                tie = '+' if read_first or (self.branches and assigned) else '='
                outputs.append('[v_%s] "%s&%s" (%s)' % (name, tie, kind, name))
            else:
                inputs.append('[v_%s] "%s" (%s)' % (name, kind, name))
        for expr, name in self.consts.items():
            inputs.append('[%s] "n" (%s)' % (name, expr))
        for sym, name in self.addrs.items():
            inputs.append('[%s] "b" (&%s)' % (name, sym))
        text = '\\n\\t'.join(self.lines)
        clobbers = ', '.join('"%s"' % c for c in sorted(self.clobbers))
        return ('%s__asm__ __volatile__("%s"\n%s    : %s\n%s    : %s\n%s    : %s);' %
                (indent, text, indent, ', '.join(outputs), indent, ', '.join(inputs), indent, clobbers))


def function_context(text, pos):
    """The text from the start of the function around `pos` up to `pos`."""
    start = text.rfind('\n}', 0, pos)
    return text[start + 1 if start >= 0 else 0:pos]


def translate_side(side, full_text, side_pos, prefix):
    """Rewrites every asm block in `side` (CodeWarrior code). Returns the new
    text and its blocks, or raises Unsafe."""
    m = re.search(r'^asm\s+([\w\s*]*?)\b(\w+)\s*\(([^)]*)\)\s*\{', side, re.M)
    if m:
        return translate_function(side, m), [None]
    found = []
    for m in re.finditer(r'\basm\s*\{', side):
        if found and m.start() < found[-1][2]:
            continue
        found.append((m.start(), m.end(), find_block_end(side, m.end() - 1)))
    groups = merge_groups(side, found, full_text, side_pos)
    blocks = []
    pos = 0
    out = ''
    index = 0
    for group in groups:
        start, body_start, end = group['start'], group['body_start'], group['end']
        context = function_context(full_text, side_pos + start) + group['hoisted'] + group['types']
        indent = re.match(r'[ \t]*', side[side.rfind('\n', 0, start) + 1:]).group(0)
        may_return = only_return_follows(side, end, full_text, side_pos)
        block = Block(group['body'], context, '%s_%d' % (prefix, index), may_return)
        block.in_loop = in_loop(function_context(full_text, side_pos + start))
        blocks.append(block)
        line_start = side.rfind('\n', 0, start) + 1
        emitted = block.emit(indent)
        if group['hoisted']:
            emitted = indent + group['hoisted'].strip().replace('\n', '\n' + indent) + '\n' + emitted
        if side[:start].rstrip().endswith('\\') or '#define' in side[line_start:start]:
            # Inside a macro: keep the lines joined.
            emitted = emitted.replace('\n', ' \\\n')
            if '#define' in side[line_start:start]:
                line_start = start
                emitted = emitted.lstrip()
        out += side[pos:line_start] + emitted + group['rest']
        pos = end
        index += 1
    out += side[pos:]
    return out, blocks


HOISTABLE_DECL = re.compile(r'^(?:register\s+)?(?:const\s+)?[A-Za-z_]\w*\s*(?:const\s*)?\**\s*(?:const\s+)?([A-Za-z_]\w*)\s*(?:=\s*(&?\s*[A-Za-z_]\w*))?$')
ASSIGN_ADDR = re.compile(r'^([A-Za-z_]\w*)\s*=\s*(&?\s*[A-Za-z_]\w*)$')


def merge_groups(side, found, full_text, side_pos):
    """Groups asm blocks that only simple C separates (declarations and
    assignments of addresses or globals) into one statement each, so a pair
    can pass from one to the next. The C moves ahead of the statement; an
    assignment to a register the asm uses becomes a copy inside it."""
    groups = []
    for start, body_start, end in found:
        body = side[body_start:end - 1]
        if groups and '\\' not in body and '#' not in body:
            g = groups[-1]
            merged = merge_between(side[g['end']:start], g, body, function_context(full_text, side_pos + start))
            if merged:
                g.update(merged)
                g['end'] = end
                continue
        groups.append({'start': start, 'body_start': body_start, 'end': end, 'body': body,
                       'hoisted': '', 'rest': '', 'temps': 0, 'types': ''})
    return groups


def merge_between(between, g, body, context):
    code = strip_comments(between)
    if '#' in code or '\\' in code or '\\' in g['body']:
        return None
    labels = lambda t: set(re.findall(r'^\s*([A-Za-z_]\w*)\s*:', strip_comments(t), re.M))
    if labels(g['body']) & labels(body):
        return None
    earlier = strip_comments(g['body'])
    hoisted = g['hoisted']
    moves = []
    temps = g['temps']
    types = g['types']
    def changes(expr):
        # The value could differ ahead of the earlier asm: a variable that
        # asm names, or one whose address is taken (asm may store to it).
        ident = expr.lstrip('&').strip()
        return re.search(r'\b%s\b' % ident, earlier) or (
            not expr.startswith('&') and re.search(r'&\s*%s\b' % ident, strip_comments(context)))
    for stmt in code.split(';'):
        stmt = stmt.replace('{', ' ').replace('}', ' ').strip()
        if not stmt:
            continue
        decl = HOISTABLE_DECL.match(stmt)
        assign = ASSIGN_ADDR.match(stmt)
        if assign:
            name, expr = assign.groups()
            if changes(expr):
                return None
            temp = '__psasm_t%d' % temps
            temps += 1
            hoisted += '__typeof__(%s) %s = %s;\n' % (name, temp, expr)
            decl_type = declared_type(name, context)
            if decl_type is None:
                return None
            is_float = decl_type[0] in FLOAT_TYPES and not decl_type[1]
            moves.append('%s %s, %s' % ('fmr' if is_float else 'mr', name, temp))
            # For the asm's view of the temporary's type.
            types += '\n%s %s%s;' % ('f32' if is_float else 'void', '' if is_float else '*', temp)
        elif decl and not re.match(r'^(return|goto|if|for|while|do|switch)\b', stmt):
            name, expr = decl.groups()
            if re.search(r'\b%s\b' % name, earlier):
                return None
            if expr and changes(expr):
                return None
            hoisted += stmt + ';\n'
        else:
            return None
    # Braces stay, in order, so the scopes still close.
    rest = g['rest'] + ''.join(c for c in code if c in '{}')
    return {'body': g['body'] + '\n' + '\n'.join(moves) + '\n' + body, 'hoisted': hoisted, 'rest': rest,
            'temps': temps, 'types': types}


def in_loop(context):
    """Whether the end of `context` (a function up to some point) is inside a
    loop body."""
    code = re.sub(r'^\s*#.*$', '', strip_comments(context), flags=re.M)
    code = re.sub(r'\basm\s*\{[^}]*\}', '', code)
    stack = []
    for m in re.finditer(r'[{}]', code):
        if m.group(0) == '{':
            before = code[:m.start()].rstrip()
            loop = before.endswith('do') or re.search(r'\b(for|while)\s*\(', before[-200:]) is not None and before.endswith(')') \
                and re.search(r'\b(for|while)\s*\((?:[^()]|\([^()]*\))*\)$', before) is not None
            stack.append(loop)
        elif stack:
            stack.pop()
    return any(stack)


def only_return_follows(side, end, full_text, side_pos):
    """Whether the function does nothing after `side[end:]` but return a
    variable, so a block may jump to its end in place of returning."""
    tail = side[end:]
    after = full_text[side_pos + len(side):]
    m = re.search(r'^\s*#\s*endif.*$', after, re.M)
    if not m:
        return False
    after = after[m.end():]
    close = re.search(r'^\}', after, re.M)
    if not close:
        return False
    rest = strip_comments(tail + after[:close.start()])
    rest = re.sub(r'^\s*#.*$', '', rest, flags=re.M)
    return re.match(r'^[\s{}]*(return\s+[A-Za-z_]\w*\s*;)?[\s{}]*$', rest) is not None


def translate_function(side, m):
    """An `asm` function (all assembly, CodeWarrior's nofralloc) as a
    top-level GCC asm definition with the same prototype."""
    name = m.group(2)
    end = find_block_end(side, m.end() - 1)
    body = strip_comments(side[m.end():end - 1])
    out = []
    for stmt in [l.strip() for l in re.split(r'[;\n]', body)]:
        if not stmt or stmt == 'nofralloc':
            continue
        label = re.match(r'^([A-Za-z_]\w*)\s*:$', stmt)
        if label:
            out.append('.L%s_%s:' % (name, label.group(1)))
            continue
        parts = stmt.split(None, 1)
        mnemonic = parts[0]
        if mnemonic in ('fralloc', 'frfree', 'entry', 'opword'):
            raise Unsafe('directive %s' % mnemonic)
        ops = split_operands(parts[1]) if len(parts) > 1 else []
        if mnemonic == 'la':
            sym = re.match(r'^([A-Za-z_]\w*)\(r0\)$', ops[1])
            if not sym:
                raise Unsafe('la operand %s' % ops[1])
            reg = ops[0].lstrip('r')
            out.append('lis %s,%s@ha' % (reg, sym.group(1)))
            out.append('addi %s,%s,%s@l' % (reg, reg, sym.group(1)))
            continue
        fixed = []
        for op in ops:
            if op in SPRS:
                op = str(SPRS[op])
            elif re.match(r'^L_\w+$', op) or re.match(r'^[A-Za-z_]\w*$', op) and BRANCH.match(mnemonic):
                op = '.L%s_%s' % (name, op)
            elif re.search(r'\(r0\)', op):
                raise Unsafe('small-data operand %s' % op)
            else:
                op = re.sub(r'\b(?:r|fp?|fr)([0-9]|[12][0-9]|3[01])\b', r'\1', op)
            fixed.append(op)
        out.append('%s %s' % (mnemonic, ','.join(fixed)) if fixed else mnemonic)
    proto = side[m.start() + 4:m.end() - 1].strip()
    text = ['%s;' % proto,
            '__asm__(".section .text.%s,\\"ax\\",@progbits\\n"' % name,
            '        "\\t.globl %s\\n\\t.type %s,@function\\n\\t.align 2\\n%s:\\n"' % (name, name, name)]
    text += ['        "\\t%s\\n"' % l if not l.endswith(':') else '        "%s\\n"' % l for l in out]
    text += ['        "\\t.size %s,.-%s\\n\\t.previous\\n");' % (name, name)]
    return side[:m.start()] + '\n'.join(text) + side[end:]


def check_pairs(blocks, new_side):
    """Rejects a float that carries a pair out of its block."""
    written_by = {}
    for i, b in enumerate(blocks):
        for name, (is_float, written, read_first) in b.vars.items():
            if not is_float:
                continue
            paired = any(not SCALAR_FLOAT.match(mn) for mn in b.float_writes.get(name, ()))
            if paired:
                written_by.setdefault(name, set()).add(i)
    for i, b in enumerate(blocks):
        for name, (is_float, written, read_first) in b.vars.items():
            if not (is_float and read_first and name in written_by):
                continue
            # A block may read a value from C and then make it a pair, unless
            # a loop brings the pair back around to the read.
            if written_by[name] != {i} or getattr(b, 'in_loop', True):
                raise Unsafe('pair %s carried between blocks' % name)
    # A pair read by C code outside the blocks (other than as a returned or
    # scalar value) is also unsafe; returning ps0 is what the C side expects.
    c_only = re.sub(r'__asm__ __volatile__\(.*?\);', '', strip_comments(new_side), flags=re.S)
    for name in written_by:
        for m in re.finditer(r'\b%s\b' % re.escape(name), c_only):
            line = c_only[c_only.rfind('\n', 0, m.start()) + 1:c_only.find('\n', m.start())]
            if re.match(r'^\s*(register\s+)?(f32|f64|float|double)\s', line):
                continue
            if re.match(r'^\s*return\s+%s\s*;' % re.escape(name), line.strip() + ';'):
                continue
            raise Unsafe('pair %s used by C code: %s' % (name, line.strip()))


COND = re.compile(r'^\s*#\s*(if|ifdef|ifndef|elif|else|endif)\b(.*)$')


def regions(lines):
    """Yields (start, else_line or None, end, negated) for each
    #ifdef __MWERKS__ / #ifndef __MWERKS__ conditional."""
    stack = []
    for i, line in enumerate(lines):
        m = COND.match(line)
        if not m:
            continue
        kind, rest = m.group(1), m.group(2)
        if kind in ('if', 'ifdef', 'ifndef'):
            mw = None
            if re.match(r'\s*__MWERKS__\b', rest) and kind == 'ifdef':
                mw = False
            elif re.match(r'\s*__MWERKS__\b', rest) and kind == 'ifndef':
                mw = True
            elif re.match(r'\s*defined\s*\(?\s*__MWERKS__\s*\)?\s*(//.*)?$', rest) and kind == 'if':
                mw = False
            stack.append([i, None, mw, False])
        elif kind == 'elif':
            stack[-1][3] = True
        elif kind == 'else':
            stack[-1][1] = i
        elif kind == 'endif':
            start, els, mw, has_elif = stack.pop()
            if mw is not None and not has_elif and not stack_has_mwerks(stack):
                yield start, els, i, mw


def stack_has_mwerks(stack):
    return any(s[2] is not None for s in stack)


def function_start(lines, line):
    """The line a top-level `}` last closed before `line` (functions are
    decided as a whole)."""
    for i in range(line - 1, -1, -1):
        if lines[i].startswith('}'):
            return i
    return -1


def process(path, text):
    lines = text.split('\n')
    report = []
    # function start -> list of (start, end, mw_lines, new text, blocks, error)
    functions = {}
    for start, els, end, negated in regions(lines):
        if negated:
            mw_lines = (els + 1, end) if els is not None else None
        else:
            mw_lines = (start + 1, els if els is not None else end)
        if mw_lines is None:
            continue
        side = '\n'.join(lines[mw_lines[0]:mw_lines[1]])
        group = functions.setdefault(function_start(lines, start), [])
        if not re.search(r'\basm\b', strip_comments(side)):
            # Locals that only the asm uses: harmless to declare.
            body = [l for l in lines[mw_lines[0]:mw_lines[1]] if l.strip()]
            if not negated and els is None and body and all(re.match(r'^\s+register\s+[\w\s*]+;\s*$', l) for l in body):
                group.append((start, end, mw_lines, side, [], None))
            continue
        side_pos = len('\n'.join(lines[:mw_lines[0]])) + 1
        try:
            new, blocks = translate_side(side, text, side_pos, 'b%d' % start)
            group.append((start, end, mw_lines, new, blocks, None))
        except Unsafe as e:
            group.append((start, end, mw_lines, side, [], str(e)))

    edits = []
    for fstart, group in sorted(functions.items()):
        if not any(blocks or error for _, _, _, _, blocks, error in group):
            continue
        error = next((e for _, _, _, _, _, e in group if e), None)
        if error is None:
            # The function as it reads with every region rewritten.
            fend = group[-1][1]
            body = []
            line = fstart + 1
            for start, end, mw_lines, new, blocks, _ in group:
                body.extend(lines[line:start])
                body.append(new)
                line = end + 1
            try:
                check_pairs([b for g in group for b in g[4] if b is not None], '\n'.join(body))
            except Unsafe as e:
                error = str(e)
        first = group[0][0] + 1
        if error:
            report.append('%s:%d: kept C: %s' % (path, first, error))
            continue
        report.append('%s:%d: paired singles' % (path, first))
        edits.extend((start, end, mw_lines, new) for start, end, mw_lines, new, _, _ in group)

    out = []
    line = 0
    for start, end, mw_lines, new in sorted(edits):
        out.extend(lines[line:start])
        out.append('#line %d' % (mw_lines[0] + 1))
        out.append(new)
        out.append('#line %d' % (end + 2))
        line = end + 1
    out.extend(lines[line:])
    return '#line 1 "%s"\n' % path + '\n'.join(out), report


def main():
    args = sys.argv[1:]
    report_path = None
    if '--report' in args:
        i = args.index('--report')
        report_path = args[i + 1]
        del args[i:i + 2]
    src, dst = args
    with open(src) as f:
        text = f.read()
    if os.path.basename(src) in os.environ.get('PSASM_OFF', '').split():
        # For tracking down a bad rewrite: this file keeps its C versions.
        out, report = '#line 1 "%s"\n' % src + text, ['%s: off' % src]
    else:
        out, report = process(src, text)
    with open(dst, 'w') as f:
        f.write(out)
    if report_path:
        with open(report_path, 'w') as f:
            f.write('\n'.join(report) + ('\n' if report else ''))


if __name__ == '__main__':
    main()
