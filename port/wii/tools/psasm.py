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
  - a block may not return from the function itself (blr and friends);
  - a block may not address globals through the small-data base (sym(r0));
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

    def __init__(self, body, context, label_prefix):
        self.context = context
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
            if m.group(1) == '0':
                raise Unsafe('r0 operand')
            self.clobbers.add('r' + m.group(1))
            return m.group(1)
        m = re.match(r'^(.*)\((\w+)\)$', op)
        if m:
            offset, base = m.group(1).strip(), m.group(2)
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
        if RETURN.match(mnemonic):
            raise Unsafe('returns from inside the block (%s)' % mnemonic)
        ops = split_operands(parts[1]) if len(parts) > 1 else []
        if MEMORY.match(mnemonic) and (len(ops) < 2 or '(' not in ops[1]):
            raise Unsafe('memory operand %s' % stmt)
        if mnemonic == 'la':
            mnemonic = 'addi'
            m = re.match(r'^(.*)\((\w+)\)$', ops[1])
            if not m:
                raise Unsafe('la operand %s' % ops[1])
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
    blocks = []
    pos = 0
    out = ''
    index = 0
    for m in re.finditer(r'\basm\s*\{', side):
        if m.start() < pos:
            continue
        end = find_block_end(side, m.end() - 1)
        context = function_context(full_text, side_pos + m.start())
        indent = re.match(r'[ \t]*', side[side.rfind('\n', 0, m.start()) + 1:]).group(0)
        block = Block(side[m.end():end - 1], context, '%s_%d' % (prefix, index))
        blocks.append(block)
        line_start = side.rfind('\n', 0, m.start()) + 1
        emitted = block.emit(indent)
        if side[:m.start()].rstrip().endswith('\\') or '#define' in side[line_start:m.start()]:
            # Inside a macro: keep the lines joined.
            emitted = emitted.replace('\n', ' \\\n')
            if '#define' in side[line_start:m.start()]:
                line_start = m.start()
                emitted = emitted.lstrip()
        out += side[pos:line_start] + emitted
        pos = end
        index += 1
    out += side[pos:]
    return out, blocks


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
            if is_float and read_first and name in written_by:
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
