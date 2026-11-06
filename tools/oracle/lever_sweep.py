#!/usr/bin/env python3
"""Generate source variants of one function from the levers that have closed
register and scheduling gaps in this project, score each with the oracle,
beam-search from the best, and write a ranked report. It never edits source:
a person (or the cloud session) reviews the report, checks semantics and
lands a candidate the usual way.

    MWCC_ORACLE_ROOT=... python tools/oracle/lever_sweep.py FUNC [--rounds 1] [--always] [--keep 6]
        [--workers N] [--out handoffs/sweeps/FUNC.md]

The unit comes from build/GKREB2/report.json. Each lever is a small textual
change inside the function:

  declorder  move one declaration up or down within its declaration block
  commaorder the names of one `T a, b;` declaration in another order, and
  declsplit  the same names one per line in each order (declorder can then move
             them): DrawDentedShapePrimitive's `f32 centerX, centerZ;` 179 -> 135
  split      `T x = e;` -> `T x;` plus `x = e;` where the block's statements start
  join       the reverse, for a local assigned once right after the declarations
  type       s32 <-> int, u32 <-> unsigned int (same meaning, different C type)
  forincr    swap the two increments of `for (...; ...; a, b)`
  chain      `a = b = v;` -> `b = v;` `a = b;` and `a = v;` `b = v;`
  u32index   `[i]` -> `[(u32) i]` for a loop counter used as an index
  swap       swap two adjacent simple statements, neither a call, that share no identifier
  reuse      one local for two same-typed values whose uses don't overlap
  inline     a single-assignment local replaced by its expression at each use
  load       `if (x < e) { x = e; }` reads e into a new local declared last
  pair       two adjacent same-typed scalars become a two-element array, or
             (pairstruct) a two-field struct
  vecdelta   f32 locals named by axis (dx, dz) become one Vec's fields
  unpair     a local anonymous struct of scalars becomes one local per field (the
             reverse of pairstruct)
  hoist      an inner block's declaration (no initializer) moved into the function's
             top declaration block, at each place
  helper     one `for` loop moved into a static inline helper (and the same with
             the caller wrapped in `#pragma auto_inline off`)
  findhelper a loop that leaves one result in a caller variable moved into a static
             inline helper returning it (`r = Find(...)`)
  block      a run of 1..--block-max statements of one block moved into a static
             inline helper: free variables by value, by pointer, returned or moved
             in; also with a following `if (F(local))` as its return value, and a
             repeated indexed global (`g_rects[i].`) as a pointer parameter

  macro      a void static inline helper the function calls becomes a block macro
             (and a do-while macro) of the same name: the helper's locals become
             the caller's own, numbered with its locals instead of after the
             expansion's temporaries (DrawWeightBlendedActor: 261 -> 191)
  macro-shared  the same macro, but some (or all) of the helper's locals become
             the caller's function-scope variables, assigned at every expansion
             (initializers become assignments); `+args` also names each compound
             argument of the body's calls as a shared caller local typed like the
             callee's parameter. Multiply assigned, they survive copy propagation
             and number below every inline object (DrawPulledShapePrimitive's
             bend/x/z: 217 -> 55; the block-scope macro changes nothing)
  inline-assign  `T x;` assigned once by `x = e;` and read only after it in that
             block: e at each use
  ternary    `x = a;` ... `if (c) { x = b; }` -> `x = c ? b : a;`, and the reverse
             (DrawShapePrimitiveWithVertices' stride, with indexwalk: 8 -> 0)
  indexwalk  a pointer stepped by `p += k` at the end of a counted loop becomes
             `base + i * k` at each use
  hoistexpr  `g_actorTable[...]` reads on statement lines hoisted into `slot = ...;`
             lines, slot a new or existing `Actor *` local: all, each alone, each two
             in a row (hoist_local.py's lever: DrawScorecardHeadToHead)
  sink       a top-block declaration used only inside one inner block moves into
             that block's declarations (the reverse of hoist)
  selects    every ternary and indexwalk at once, alone and after each unpair, and
             then every sink as well (each lever alone ties;
             DrawShapePrimitiveWithVertices needed unpair+sinks+selects)
  ucast      `x + K` / `x - K` on a signed int local -> `(u32) x + K`: a typecon
             makes the sum one the optimizer will CSE and hoist, which it never
             does for a register local plus a constant (DrawVsArenaPlayerRows'
             row edges: 8 -> 0); each use alone and every use of x at once
  plushelper `x + K` -> `NextK(x)`, an identity-style inline returning x + K: the
             inline return is a temp of its own (HandleHelpPopupInput's
             `index + 1`); each use alone and every use at once
  castlocal  a call argument `(T *) p` -> a new `T *` local of the enclosing block
             assigned just before the call: one more inline object, which renumbers
             the ones made after it (SendMarkerFace's `(ClipVertex *) cursor`:
             DrawActorMarkerGeometry 2 -> 0)
  pragma     the function wrapped in `#pragma opt_X off` ... `#pragma opt_X reset` for
             each optimizer switch (loop invariants, common subexpressions, copy
             propagation, strength reduction, dead assignments, lifetimes, loop
             unrolling): a value the front end would have hoisted or merged is
             left for the backend, which keeps its own register number
             (DrawCourseMeshNodeSlot uses opt_loop_invariants off)
  twostep, inplace, earlyret, expand
             re-assignment levers (reassign_levers.py): a value built in two
             steps in one local, normalized in place, returned from each branch,
             or an expression helper written out (BlizzardMonster, 2026-10-29)
  body       the simple levers above (declorder, split, join, type, inline, load,
             reuse, chain, forincr, swap) inside the body of a helper the function
             calls (StepSalamanderCarry: SteerHeadingToward's `step` inlined -> 0)
Both also reach helpers in the game headers the unit includes, called
directly or through another inline, `PSVEC_INLINE` ones too: the edited
header is pasted ahead of the unit's first #include (its guard then skips
the real one), as the oracle cannot overlay headers for every compiler. A
helper whose body is inline asm gets declorder alone (CrossVec's az/bxy
swap, 526d37c). A header edit changes every caller: the report says so,
and helper_sweep.py (helper_global.py for one order) scores it game-wide.
Some levers can change what the code computes (u32index for a negative
index, swap when an identifier hides an alias): every candidate needs a
person's semantic check before it lands, and asm_equiv/rawdiff after.

With --equiv the climb stays inside the equivalence class: a variant is kept
only if it passes tools/asm_equiv.py (registers aside, the same instructions
reading the same values), so a lower count bought by swapping which operand an
fmadds squares, or by moving the schedule, never enters the beam.

Score is the oracle's differing-instruction count (0 = byte-identical), counted
by position like rawdiff when a variant emits a different number of
instructions (_env.differing).
"""
import argparse
import difflib
import itertools
import json
import multiprocessing as mp
import os
import re
import sys
import tempfile
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from reassign_levers import reassign_levers, expand_levers, expr_helpers  # noqa: E402
from _env import Engine, Unit, ROOT, differing as fn_differing  # noqa: E402

DECL_RE = re.compile(r'^(\s+)((?:const |static |volatile |register |unsigned |signed |struct |union |enum )*'
                     r'[A-Za-z_]\w*(?:\s+[A-Za-z_]\w*)*[\s\*]+)([A-Za-z_]\w*)((?:\[[^\]]*\])*)(\s*=\s*(.+))?;\s*$')
KEYWORDS = {'return', 'goto', 'break', 'continue', 'case', 'default', 'else', 'do', 'if', 'for', 'while',
            'switch', 'sizeof'}


def unit_of(func):
    rep = json.load(open(os.path.join(ROOT, 'build/GKREB2/report.json'), encoding='utf-8'))
    for u in rep['units']:
        for f in u.get('functions', []):
            if f['name'] == func:
                return u['name']
    sys.exit(f'{func}: not in build/GKREB2/report.json')


def function_span(text, func):
    m = re.search(r'^[A-Za-z_][^\n;]*\b' + re.escape(func) + r'\([^;{]*\)\s*\{\n', text, re.M)
    if not m:
        sys.exit(f'{func}: definition not found')
    end = text.index('\n}\n', m.end()) + 2
    return m.start(), end


def is_decl(line):
    m = DECL_RE.match(line)
    if not m:
        return None
    words = m.group(2).split()
    if words and words[0] in KEYWORDS:
        return None
    if '(' in m.group(2) or (m.group(6) and m.group(6).count('(') != m.group(6).count(')')):
        return None
    return m


def decl_blocks(lines):
    """Runs of consecutive declaration lines (any indent), as index lists."""
    blocks, cur = [], []
    for i, l in enumerate(lines):
        if is_decl(l):
            if cur and DECL_RE.match(lines[cur[-1]]).group(1) != DECL_RE.match(l).group(1):
                blocks.append(cur)
                cur = []
            cur.append(i)
        else:
            if cur:
                blocks.append(cur)
            cur = []
    if cur:
        blocks.append(cur)
    return blocks


def idents(s):
    return set(re.findall(r'(?<![\w.])[A-Za-z_]\w*', s)) - KEYWORDS


def simple_stmt(l):
    s = l.strip()
    return (s.endswith(';') and not s.startswith(('return', 'goto', 'break', 'continue', 'case', 'default'))
            and '{' not in s and '}' not in s and not is_decl(l) and s.count(';') == 1)


UNVOLATILE_RES = (
    # (*(T *volatile *) &x)  ->  x
    re.compile(r'\(\*\(\s*[\w\s]+?\s*\*\s*volatile\s*\*\s*\)\s*&\s*([A-Za-z_]\w*)\s*\)'),
    # *(volatile T *) &x  ->  x
    re.compile(r'\*\(\s*volatile\s+[\w\s]+?\s*\*\s*\)\s*&\s*([A-Za-z_][\w.]*)'),
    # volatile T x;  ->  T x;
    re.compile(r'(?m)^(\s+)volatile\s+(?=[\w])'),
)


def unvolatile_levers(fn):
    """Drop one `volatile` (a cast that forces a reload, or a local's qualifier): the compiler may reuse the
    earlier load, so these only pay off together with another lever. Never adds one."""
    n = 0
    for rx in UNVOLATILE_RES:
        for m in rx.finditer(fn):
            yield f'unvolatile:{n}', fn[:m.start()] + m.group(1) + fn[m.end():]
            n += 1


COMMA_RE = re.compile(r'^(\s+)((?:const |volatile |unsigned |signed |struct |union |enum )*[A-Za-z_]\w*)\s+'
                      r'(\**\s*[A-Za-z_]\w*(?:\s*,\s*\**\s*[A-Za-z_]\w*)+)\s*;\s*$')


def comma_levers(lines):
    """commaorder / declsplit on each `T a, b;` declaration line (no initializers, at most 4 names)."""
    for i, l in enumerate(lines):
        m = COMMA_RE.match(l)
        if not m or m.group(2) in KEYWORDS:
            continue
        ind, typ = m.group(1), m.group(2)
        names = [re.sub(r'\s+', '', x) for x in m.group(3).split(',')]
        if len(names) > 4:
            continue
        for perm in itertools.permutations(names):
            tag = '/'.join(x.lstrip('*') for x in perm)
            if list(perm) != names:
                yield f'commaorder:{tag}', '\n'.join(lines[:i] + [f'{ind}{typ} {", ".join(perm)};'] + lines[i + 1:])
            yield f'declsplit:{tag}', '\n'.join(lines[:i] + [f'{ind}{typ} {x};' for x in perm] + lines[i + 1:])


def levers(fn):
    """Yield (name, new_fn) single-lever variants of the function text."""
    lines = fn.split('\n')
    yield from comma_levers(lines)
    blocks = decl_blocks(lines)
    for b in blocks:
        for j in range(len(b)):
            for k in range(len(b)):
                if k == j:
                    continue
                order = [lines[i] for i in b]
                item = order.pop(j)
                order.insert(k, item)
                new = lines[:b[0]] + order + lines[b[-1] + 1:]
                yield f'declorder:{DECL_RE.match(item).group(3)}->{k}', '\n'.join(new)
        # split / join around the block's first statements
        after = b[-1] + 1
        while after < len(lines) and not lines[after].strip():
            after += 1
        for i in b:
            m = DECL_RE.match(lines[i])
            ind, typ, name, arr, init = m.group(1), m.group(2), m.group(3), m.group(4), m.group(6)
            later = ' '.join((is_decl(lines[j]).group(6) or '') for j in b if j > i)
            if init and not arr and name not in idents(later):
                new = list(lines)
                new[i] = f'{ind}{typ}{name};'
                new.insert(after, f'{ind}{name} = {init};')
                yield f'split:{name}', '\n'.join(new)
        if after < len(lines):
            mm = re.match(r'^(\s+)([A-Za-z_]\w*) = (.+);$', lines[after])
            if mm:
                for i in b:
                    m = DECL_RE.match(lines[i])
                    if m.group(3) == mm.group(2) and not m.group(6) and not m.group(4):
                        rest = '\n'.join(lines[after + 1:])
                        if re.search(r'\b' + mm.group(2) + r'\s*=[^=]', rest) or mm.group(2) in idents(mm.group(3)):
                            continue
                        new = list(lines)
                        new[i] = f'{m.group(1)}{m.group(2)}{mm.group(2)} = {mm.group(3)};'
                        del new[after]
                        yield f'join:{mm.group(2)}', '\n'.join(new)
    for i, l in enumerate(lines):
        m = is_decl(l)
        if m:
            t = m.group(2)
            for a, b2 in (('s32 ', 'int '), ('int ', 's32 '), ('u32 ', 'unsigned int '), ('unsigned int ', 'u32 ')):
                if t.strip() + ' ' == a or t.startswith(a):
                    new = list(lines)
                    new[i] = l.replace(t, t.replace(a, b2, 1), 1)
                    yield f'type:{m.group(3)}:{b2.strip()}', '\n'.join(new)
        m = re.match(r'^(\s+for \(([^;]*);([^;]*);\s*)([^,()]+),\s*([^()]+)\) \{$', l)
        if m:
            new = list(lines)
            new[i] = f'{m.group(1)}{m.group(5).strip()}, {m.group(4).strip()}) {{'
            yield f'forincr:{i}', '\n'.join(new)
        m = re.match(r'^(\s+)([^=;]+?) = ([^=;]+?) = ([^=;]+);$', l)
        if m:
            ind, a, b2, v = m.groups()
            new = list(lines)
            new[i:i + 1] = [f'{ind}{b2} = {v};', f'{ind}{a} = {b2};']
            yield f'chain-copy:{i}', '\n'.join(new)
            new = list(lines)
            new[i:i + 1] = [f'{ind}{b2} = {v};', f'{ind}{a} = {v};']
            yield f'chain-split:{i}', '\n'.join(new)
    yield from newform_levers(fn, lines)
    if not SIMPLE_ONLY:
        yield from pragma_levers(fn)
    yield from unvolatile_levers(fn)
    yield from reassign_levers(fn, lines)
    yield from select_levers(fn, lines)
    yield from value_levers(fn, lines)
    if not SIMPLE_ONLY:
        yield from structural_levers(fn, lines)
    for i in range(len(lines) - 1):
        a, b2 = lines[i], lines[i + 1]
        calls = re.compile(r'(?<![\w.>])(?!sizeof\b)[A-Za-z_]\w*\s*\(')
        if calls.search(a) or calls.search(b2):
            continue  # calls have side effects: never reorder them
        if simple_stmt(a) and simple_stmt(b2) and not (idents(a) & idents(b2) - {'state', 'self', 'actor'}):
            if re.match(r'\s*', a).group(0) == re.match(r'\s*', b2).group(0):
                new = list(lines)
                new[i], new[i + 1] = b2, a
                yield f'swap:{i}', '\n'.join(new)


def written(name, text):
    return re.search(r'(?<![\w.>])' + re.escape(name) + r'\s*(=[^=]|\+\+|--|[-+*/|&]=)', text)


def select_levers(fn, lines):
    """ternary: `x = a;` then, a few statements later, `if (c) { x = b; }` becomes
    `x = c ? b : a;` at the if (DrawShapePrimitiveWithVertices' stride: the
    conditional expression's result is numbered with the temporaries, not
    with the named locals), and the reverse. indexwalk: a pointer `p = base;`
    stepped by `p += k;` at the end of a counted loop's body and not read
    after it becomes `base + i * k` at each use."""
    for i, l in enumerate(lines):
        m = re.match(r'^(\s+)([A-Za-z_][\w.]*) = ([^=;?]+);$', l)
        if not m:
            continue
        ind, x, a = m.groups()
        for j in range(i + 1, min(i + 6, len(lines) - 2)):
            mm = re.match(r'^' + ind + r'if \((.+)\) \{$', lines[j])
            if mm and lines[j + 2] == ind + '}':
                mb = re.match(r'^\s+' + re.escape(x) + r' = ([^=;?]+);$', lines[j + 1])
                between = '\n'.join(lines[i + 1:j])
                if mb and not written(x, between) and not re.search(r'(?<![\w.>])' + re.escape(x) + r'\b', between) \
                        and not any(written(v, between) for v in idents(a)):
                    new = lines[:i] + lines[i + 1:j] + [f'{ind}{x} = {mm.group(1)} ? {mb.group(1)} : {a};'] + lines[j + 3:]
                    yield f'ternary:{x}', '\n'.join(new)
                break
            if re.match(r'^\s*(if|for|while|do|switch|\}|return)\b', lines[j]):
                break
    for i, l in enumerate(lines):
        m = re.match(r'^(\s+)([A-Za-z_][\w.]*) = ([^=;]+?) \? ([^=;:]+?) : ([^=;:]+);$', l)
        if m:
            ind, x, c, b, a = m.groups()
            new = lines[:i] + [f'{ind}{x} = {a};', f'{ind}if ({c}) {{', f'{ind}    {x} = {b};', f'{ind}}}'] + lines[i + 1:]
            yield f'unternary:{x}', '\n'.join(new)
    for i, l in enumerate(lines):
        m = re.match(r'^(\s+)([A-Za-z_]\w*) = ([A-Za-z_]\w*);$', l)
        if not m:
            continue
        ind, ptr, base = m.groups()
        f = next((j for j in range(i + 1, min(i + 4, len(lines))) if lines[j].startswith(ind + 'for (')), None)
        if f is None:
            continue
        mf = re.match(r'^\s+for \(([A-Za-z_][\w.]*) = 0; [^;]+; \1\+\+\) \{$', lines[f])
        end = next((j for j in range(f + 1, len(lines)) if lines[j] == ind + '}'), None)
        if not mf or end is None:
            continue
        step = re.match(r'^\s+' + re.escape(ptr) + r' \+= (\w+);$', lines[end - 1])
        rest = '\n'.join(lines[end:])
        body = lines[f + 1:end - 1]
        if not step or re.search(r'(?<![\w.>])' + re.escape(ptr) + r'\b', rest) or written(ptr, '\n'.join(body)) \
                or written(base, '\n'.join(lines[i + 1:end])) or re.search(r'(?<![\w.>])' + re.escape(ptr) + r'\b', '\n'.join(lines[i + 1:f])):
            continue
        expr = f'{base} + {mf.group(1)} * {step.group(1)}'
        nb = [re.sub(r'(?<=[(,] )' + re.escape(ptr) + r'\b(?=[,)])|(?<=\()' + re.escape(ptr) + r'\b(?=[,)])', expr, x) for x in body]
        nb = [re.sub(r'(?<![\w.>])' + re.escape(ptr) + r'\b', '(' + expr + ')', x) for x in nb]
        new = lines[:i] + lines[i + 1:f + 1] + nb + lines[end:]
        decl = next((k for k, x in enumerate(new) if (d := is_decl(x)) and d.group(3) == ptr and not d.group(6)), None)
        if decl is not None and not re.search(r'(?<![\w.>])' + re.escape(ptr) + r'\b', '\n'.join(new[:decl] + new[decl + 1:])):
            del new[decl]
        yield f'indexwalk:{ptr}', '\n'.join(new)


def sink_levers(fn, lines):
    """sink: a top-block declaration (no initializer) whose every use sits in one
    inner block moves to the end of that block's declarations (the reverse of
    hoist)."""
    blocks = decl_blocks(lines)
    if len(blocks) < 2:
        return
    tind = DECL_RE.match(lines[blocks[0][0]]).group(1)
    for i in blocks[0]:
        m = DECL_RE.match(lines[i])
        if m.group(6):
            continue
        name = m.group(3)
        occ = [k for k, l in enumerate(lines) if k != i and re.search(r'(?<![\w.>])' + re.escape(name) + r'\b', l)]
        if not occ:
            continue
        for b in blocks[1:]:
            ind = DECL_RE.match(lines[b[0]]).group(1)
            if ind == tind or any(DECL_RE.match(lines[k]).group(3) == name for k in b):
                continue
            end = next((k for k in range(b[-1] + 1, len(lines)) if lines[k].startswith(ind[:-4] + '}')), None)
            if end is None or not all(b[-1] < k < end for k in occ):
                continue
            new = list(lines)
            new.insert(b[-1] + 1, ind + lines[i].strip())
            del new[i]
            yield f'sink:{name}', '\n'.join(new)
            break


def apply_all_sinks(fn):
    for _ in range(8):
        step = next((t for _, t in sink_levers(fn, fn.split('\n'))), None)
        if step is None:
            return fn
        fn = step
    return fn


def apply_all_selects(fn):
    """Every ternary and indexwalk lever applied in turn, or None if none applies."""
    done, cur = False, fn
    for _ in range(8):
        step = next((t for n, t in select_levers(cur, cur.split('\n'))
                     if n.split(':')[0] in ('ternary', 'indexwalk')), None)
        if step is None:
            break
        cur, done = step, True
    return cur if done else None


def structural_levers(fn, lines):
    yield from vec_levers(fn, lines)
    for name, text in unpair_levers(fn, lines):
        yield name, text
        both = apply_all_selects(text)
        if both is not None:
            yield name + '+selects', both
            yield name + '+sinks+selects', apply_all_sinks(both)
    both = apply_all_selects(fn)
    if both is not None:
        yield 'selects', both
    yield from hoist_levers(fn, lines)
    yield from hoistexpr_levers(fn, lines)
    yield from sink_levers(fn, lines)
    yield from helper_levers(fn, lines)
    yield from find_helper_levers(fn, lines)
    yield from block_helper_levers(fn, lines)
    counters = set(re.findall(r'for \(([A-Za-z_]\w*) = ', fn))
    for c in sorted(counters):
        if re.search(r'\[' + c + r'\]', fn):
            yield f'u32index:{c}', re.sub(r'\[' + c + r'\]', f'[(u32) {c}]', fn)


def loop_spans(lines):
    """The text of every for/while/do loop (header to closing brace)."""
    out = []
    for i, l in enumerate(lines):
        m = re.match(r'^(\s+)(for|while|do)\b.*\{$', l)
        if m:
            end = next((j for j in range(i + 1, len(lines)) if lines[j].startswith(m.group(1) + '}')), None)
            if end is not None:
                out.append('\n'.join(lines[i:end + 1]))
    return out


def uses(fn, name):
    return [m.start() for m in re.finditer(r'(?<![\w.>])' + re.escape(name) + r'\b', fn)]


INT_TYPES = {'s32', 'int', 's16', 's8', 'signed int', 'short'}
PLUS_K_RE = r'(?<![\w.>)\]])(?<![-+*/%&|^]\s)(?<![-+*/%&|^])(?<!\(u32\) )({name}) ([+-]) (0x[0-9A-Fa-f]+|\d+)\b(?!\s*[*/%(\[])'


def int_locals(lines):
    """Signed int scalars declared in the text (parameters too): name -> type."""
    out = {}
    for v, t in signature_params(lines).items():
        if t in INT_TYPES:
            out[v] = t
    for l in lines:
        m = is_decl(l)
        if m and not m.group(4) and m.group(2).strip() in INT_TYPES:
            out[m.group(3)] = m.group(2).strip()
    return out


def header_index(lines):
    """The line of the first top-level definition's signature (`... ) {`)."""
    return next((i for i, l in enumerate(lines) if not l.startswith((' ', '\t', '#', '/', ' *'))
                 and l.rstrip().endswith(') {')), None)


OPT_PRAGMAS = ('opt_loop_invariants', 'opt_common_subs', 'opt_propagation', 'opt_strength_reduction',
               'opt_dead_assignments', 'opt_lifetimes', 'opt_unroll_loops')


def pragma_levers(fn):
    """The function between `#pragma opt_X off` and `#pragma opt_X reset`, one
    switch at a time (a beam round can stack two). Only for the function
    itself: an inline helper is compiled with its caller's settings."""
    for name in OPT_PRAGMAS:
        if f'#pragma {name} off' in fn:
            continue
        yield f'pragma:{name}', f'#pragma {name} off\n' + fn.rstrip('\n') + f'\n#pragma {name} reset\n'


def newform_levers(fn, lines):
    """ucast, plushelper and castlocal (see the module docstring)."""
    h = header_index(lines)
    if h is None:
        return
    ints = int_locals(lines)
    body = lines[h + 1:]
    for v, t in ints.items():
        rx = re.compile(PLUS_K_RE.format(name=re.escape(v)))
        sites = []
        for i, l in enumerate(body, h + 1):
            start = 0
            if is_decl(l):  # only a declaration's initializer
                start = l.find(' = ') + 3 if ' = ' in l else len(l)
            sites += [(i, m) for m in rx.finditer(l, start)]
        if not sites:
            continue
        # ucast
        def cast_at(chosen):
            new = list(lines)
            for i, m in sorted(chosen, key=lambda x: (x[0], -x[1].start())):
                l = new[i]
                new[i] = l[:m.start()] + '(u32) ' + l[m.start():]
            return '\n'.join(new)
        for n, site in enumerate(sites):
            yield f'ucast:{v}:{n}', cast_at([site])
        if len(sites) > 1:
            yield f'ucast:{v}:all', cast_at(sites)
        # plushelper, one helper per distinct constant
        for op, k in dict.fromkeys((m.group(2), m.group(3)) for _, m in sites):
            same = [(i, m) for i, m in sites if (m.group(2), m.group(3)) == (op, k)]
            hname = f'Lever{"Next" if op == "+" else "Prev"}{v[:1].upper()}{v[1:]}{k}'
            helper = [f'static inline {t} {hname}({t} v) {{', f'    return v {op} {k};', '}', '']
            def call_at(chosen):
                new = list(lines)
                for i, m in sorted(chosen, key=lambda x: (x[0], -x[1].start())):
                    l = new[i]
                    new[i] = l[:m.start()] + f'{hname}({v})' + l[m.end():]
                return '\n'.join(new[:h] + helper + new[h:])
            for n, site in enumerate(same):
                yield f'plushelper:{v}{op}{k}:{n}', call_at([site])
            if len(same) > 1:
                yield f'plushelper:{v}{op}{k}:all', call_at(same)
    # castlocal
    used = set(idents(fn))
    cast_rx = re.compile(r'([(,]\s*)\(([A-Z]\w*) \*\) ([A-Za-z_]\w*)(?=\s*[,)])')
    for i, l in enumerate(lines):
        if i <= h or not l.rstrip().endswith(';') or is_decl(l) or re.match(r'\s*(for|if|while|return)\b', l):
            continue
        for m in cast_rx.finditer(l):
            typ, src = m.group(2), m.group(3)
            if not re.search(r'\b[A-Za-z_]\w*\s*\($', l[:m.start(1) + 1]) and m.group(1).strip() != ',':
                continue  # a parenthesized cast, not a call argument
            ind = re.match(r'\s*', l).group(0)
            opener = next((j for j in range(i - 1, h - 1, -1) if lines[j].rstrip().endswith('{')
                           and len(re.match(r'\s*', lines[j]).group(0)) < len(ind)), None)
            if opener is None:
                continue
            at = opener + 1
            while at < i and is_decl(lines[at]):
                at += 1
            name = typ[:1].lower() + typ[1:]
            while name in used:
                name += '2'
            new = list(lines)
            new[i] = l[:m.start(1)] + m.group(1) + name + l[m.end():]
            new.insert(i, f'{ind}{name} = ({typ} *) {src};')
            new.insert(at, f'{ind}{typ} *{name};')
            if at == opener + 1:
                new.insert(at + 1, '')  # a new declaration block: a blank line before the statements
            yield f'castlocal:{name}:{i}', '\n'.join(new)


def value_levers(fn, lines):
    """Levers on which locals hold which values (they move coloring the way no
    declaration order can): reuse, inline and pair."""
    decls = []
    for i, l in enumerate(lines):
        m = is_decl(l)
        if m and not m.group(4):
            decls.append((i, m.group(1), m.group(2).strip(), m.group(3), m.group(6)))
    # reuse: B's first use comes after A's last use, same type -> B becomes A.
    for ia, _, ta, a, _ in decls:
        for ib, _, tb, b, _ in decls:
            if a == b or ta != tb:
                continue
            ua, ub = uses(fn, a), uses(fn, b)
            decl_b = sum(len(x) + 1 for x in lines[:ib])
            ub_body = [p for p in ub if p > decl_b + len(lines[ib])]
            if not ua or not ub_body or max(ua) >= min(ub_body):
                continue
            if any(uses(span, a) and uses(span, b) for span in loop_spans(lines)):
                continue  # inside one loop, a's value may still be needed on the next pass
            new = list(lines)
            del new[ib]
            text = '\n'.join(new)
            text = re.sub(r'(?<![\w.>])' + re.escape(b) + r'\b', a, text)
            yield f'reuse:{b}->{a}', text
    # inline: `T x = e;` assigned once, e's names unassigned afterwards -> e at each use.
    for i, ind, t, x, init in decls:
        if not init or '(' in init or re.search(r'\b' + re.escape(x) + r'\s*(=[^=]|\+\+|--|[-+*/|&]=)', fn.split('\n', 1)[1].replace(lines[i], '')):
            continue
        rest = '\n'.join(lines[i + 1:])
        if any(re.search(r'\b' + re.escape(v) + r'\s*(=[^=]|\+\+|--|[-+*/|&]=)', rest) for v in idents(init)):
            continue
        new = lines[:i] + lines[i + 1:]
        text = '\n'.join(new)
        text = re.sub(r'(?<![\w.>])' + re.escape(x) + r'\b', '(' + init + ')' if re.search(r'[-+*/|&<>?]', init) else init, text)
        text = text.replace('(' + init + ') + ', init + ' + ')
        yield f'inline:{x}', text
    # inline-assign: `T x;` assigned once by `x = e;`, read only after that inside
    # the assignment's block, e's names not written in between -> e at each use.
    for i, ind, t, x, init in decls:
        if init:
            continue
        assigns = [j for j, l in enumerate(lines) if re.match(r'^\s+' + re.escape(x) + r' = [^=].*;$', l)]
        if len(assigns) != 1:
            continue
        j = assigns[0]
        e = re.match(r'^\s+' + re.escape(x) + r' = (.+);$', lines[j]).group(1)
        if '(' in e and not re.fullmatch(r'[\w\s.\->\[\]*+/-]+', e.replace('(', '').replace(')', '')):
            continue
        depth, end = 0, len(lines)
        for k in range(j + 1, len(lines)):
            depth += lines[k].count('{') - lines[k].count('}')
            if depth < 0:
                end = k
                break
        occ = [k for k, l in enumerate(lines) if k not in (i, j) and re.search(r'(?<![\w.>])' + re.escape(x) + r'\b', l)]
        if not occ or any(k < j or k >= end for k in occ):
            continue
        between = '\n'.join(lines[j + 1:max(occ) + 1])
        if re.search(r'(?<![\w.>])' + re.escape(x) + r'\s*(=[^=]|\+\+|--|[-+*/|&]=)', between):
            continue
        if any(re.search(r'(?<![\w.>])' + re.escape(v) + r'\s*(=[^=]|\+\+|--|[-+*/|&]=)', between) for v in idents(e)):
            continue
        rep = '(' + e + ')' if re.search(r'[-+*/|&<>?]', e) else e
        new = [re.sub(r'(?<![\w.>])' + re.escape(x) + r'\b', rep, l) if k in occ else l
               for k, l in enumerate(lines) if k not in (i, j)]
        yield f'inline-assign:{x}', '\n'.join(new)
    # load: `if (x < e) { ... x = e; }` -> `t = e; if (x < t) { ... x = t; }`, with t
    # declared after the function's other locals (so it is numbered first).
    top = decl_blocks(lines)
    if top:
        last_decl = top[0][-1]
        k = max([int(n) for n in re.findall(r'\bload(\d+)\b', fn)] or [0])
        for i, l in enumerate(lines):
            m = re.match(r'^(\s+)if \((\S+) (<=?|>=?) ([^()]+?(?:\[[^\]]+\])?(?:(?:\.|->)\w+)+)\) \{$', l)
            if not m:
                continue
            ind, x, op, e = m.groups()
            body_end = next((j for j in range(i + 1, len(lines)) if lines[j] == ind + '}'), None)
            if body_end is None or not any(lines[j].strip() == f'{x} = {e};' for j in range(i + 1, body_end)):
                continue
            k += 1
            for t in ('s32', 'f32'):
                name = f'load{k}'
                new = list(lines)
                for j in range(i + 1, body_end):
                    if new[j].strip() == f'{x} = {e};':
                        new[j] = new[j].replace(f'= {e};', f'= {name};')
                new[i] = f'{ind}if ({x} {op} {name}) {{'
                new.insert(i, f'{ind}{name} = {e};')
                new.insert(last_decl + 1, f'{DECL_RE.match(lines[last_decl]).group(1)}{t} {name};')
                yield f'load:{x}:{t}', '\n'.join(new)
    # pair: two adjacent same-type scalar declarations -> a two-element array.
    for (ia, inda, ta, a, inita), (ib, indb, tb, b, initb) in zip(decls, decls[1:]):
        if ib != ia + 1 or ta != tb or inita or initb or '*' in ta:
            continue
        arr = a + 'Pair'
        new = list(lines)
        new[ia] = f'{inda}{ta} {arr}[2];'
        del new[ib]
        text = '\n'.join(new)
        text = re.sub(r'(?<![\w.>])' + re.escape(a) + r'\b', arr + '[0]', text)
        text = re.sub(r'(?<![\w.>])' + re.escape(b) + r'\b', arr + '[1]', text)
        text = text.replace(f'{ta} {arr}[0]Pair[2];', f'{ta} {arr}[2];')
        yield f'pair:{a},{b}', text
        # the same pair as a two-field struct: not indexable, so it is scalarized
        # differently from the array (TickChomp's dx/dz)
        st = a + b[:1].upper() + b[1:]
        new = list(lines)
        new[ia] = f'{inda}struct {{ {ta} {a}; {tb} {b}; }} {st};'
        del new[ib]
        text = '\n'.join(new)
        decl_line = new[ia]
        text = re.sub(r'(?<![\w.>])' + re.escape(a) + r'\b', f'{st}.{a}', text)
        text = re.sub(r'(?<![\w.>])' + re.escape(b) + r'\b', f'{st}.{b}', text)
        text = text.replace(re.sub(r'(?<![\w.>])' + re.escape(b) + r'\b', f'{st}.{b}',
                                   re.sub(r'(?<![\w.>])' + re.escape(a) + r'\b', f'{st}.{a}', decl_line)), decl_line)
        yield f'pairstruct:{a},{b}', text

def unpair_levers(fn, lines):
    """unpair: a local anonymous struct of scalars (`struct { s32 a; s32 b; }
    row;`, on one line or several) becomes one plain local per field, the
    reverse of pairstruct (DrawResultsScreen's tally row, which only paid off
    together with the rolling-digit helper)."""
    code = [x.rstrip() for x in code_lines(lines)]
    for i, l in enumerate(code):
        one = re.match(r'^(\s+)struct \{ (.*) \} ([A-Za-z_]\w*);$', l)
        if one:
            ind, fields, name, end = one.group(1), one.group(2).split(';'), one.group(3), i
            fields = [f.strip() for f in fields if f.strip()]
        else:
            m = re.match(r'^(\s+)struct \{$', l)
            if not m:
                continue
            ind = m.group(1)
            end = next((j for j in range(i + 1, len(code)) if code[j].startswith(ind + '}')), None)
            mm = re.match(r'^\s*\}\s*([A-Za-z_]\w*);$', code[end]) if end is not None else None
            if not mm:
                continue
            name = mm.group(1)
            fields = [x.strip().rstrip(';') for x in code[i + 1:end] if x.strip()]
        parsed = [re.match(r'^((?:unsigned |signed )?[A-Za-z_]\w*(?:\s*\*)*)\s*([A-Za-z_]\w*)$', f) for f in fields]
        if not parsed or not all(parsed):
            continue
        rest = '\n'.join(lines[:i] + lines[end + 1:])
        if re.search(r'(?<![\w.>])' + re.escape(name) + r'\b(?!\s*\.)', rest) or re.search(r'&\s*' + re.escape(name) + r'\b', rest):
            continue  # the struct is used whole (copied, passed or address taken)
        new_names = {}
        for p in parsed:
            f = p.group(2)
            new_names[f] = f if not uses(rest, f) else name + f[:1].upper() + f[1:]
        decls = [f'{ind}{p.group(1)} {new_names[p.group(2)]};' for p in parsed]
        text = '\n'.join(lines[:i] + decls + lines[end + 1:])
        for f, nf in new_names.items():
            text = re.sub(r'(?<![\w.>])' + re.escape(name) + r'\s*\.\s*' + re.escape(f) + r'\b', nf, text)
        yield f'unpair:{name}', text


def hoist_levers(fn, lines):
    """hoist: a declaration without initializer in an inner block moves to each
    place in the function's top declaration block (DrawResultsScreen's
    `column`), when no other declaration has that name."""
    blocks = decl_blocks(lines)
    if not blocks:
        return
    top = blocks[0]
    tind = DECL_RE.match(lines[top[0]]).group(1)
    for b in blocks[1:]:
        for i in b:
            m = DECL_RE.match(lines[i])
            if m.group(6) or m.group(1) == tind:
                continue
            name = m.group(3)
            if sum(1 for l in lines if (mm := is_decl(l)) and mm.group(3) == name) != 1:
                continue
            for pos in range(len(top) + 1):
                new = list(lines)
                del new[i]
                new.insert(top[0] + pos, tind + lines[i].strip())
                yield f'hoist:{name}->{pos}', '\n'.join(new)


def hoist_exprs(l):
    """(column, text) of each `g_actorTable[...]` on the line, brackets balanced."""
    for m in re.finditer(r'(?<![\w.>])g_actorTable\[', l):
        depth, i = 1, m.end()
        while depth and i < len(l):
            depth += {'[': 1, ']': -1}.get(l[i], 0)
            i += 1
        if not depth:
            yield m.start(), l[m.start():i]


def hoistexpr_levers(fn, lines):
    """hoistexpr: occurrences of a repeated `g_actorTable[...]` read on statement
    lines become `slot = g_actorTable[...];` just before their statements, with
    slot a new `Actor *` local (declared first or last in the top block) or an
    existing one: all of them, each alone, and each two in a row (hoist_local.py
    searches every subset; DrawScorecardHeadToHead, DrawGashaponPrizePopup)."""
    sites = []
    for i, l in enumerate(lines[1:-1], 1):
        s = l.strip()
        if s.endswith(';') and not s.startswith(('for', 'if', 'while', 'return', '//', '/*')) and '{' not in s \
                and not is_decl(l):
            for col, e in hoist_exprs(l):
                rest = l[col + len(e):]
                if re.match(r'\s*(=[^=]|\+\+|--|[-+*/|&^]=)', rest):
                    continue  # a write
                if rest.strip() == ';' and re.match(r'\s*[A-Za-z_]\w* = $', l[:col]):
                    continue  # already `x = g_actorTable[...];`
                sites.append((i, col, e))
    if len(sites) < 2:
        return
    top = decl_blocks(lines)
    top = top[0] if top and top[0][0] <= 2 else None
    if top is None:
        return
    existing = [m.group(3) for i in top for m in [DECL_RE.match(lines[i])]
                if re.sub(r'\s+', '', m.group(2)) == 'Actor*' and not m.group(4) and not m.group(6)]
    name = 'slot'
    while re.search(r'\b' + name + r'\b', fn):
        name += '_'
    subsets = [('all', sites)] + [(f'{k}', [s]) for k, s in enumerate(sites)]
    subsets += [(f'{k}+{k + 1}', sites[k:k + 2]) for k in range(len(sites) - 1) if len(sites) > 2]

    def variant(sub, local, where):
        new = list(lines)
        for i in sorted({s[0] for s in sub}):
            here = sorted((s for s in sub if s[0] == i), key=lambda s: s[1])
            l = lines[i]
            for _, col, e in reversed(here):  # right to left keeps the earlier columns valid
                l = l[:col] + local + l[col + len(e):]
            ind = re.match(r'\s*', l).group(0)
            new[i] = ''.join(f'{ind}{local} = {e};\n' for _, _, e in here) + l
        if where is not None:
            d = top[0] if where == 'first' else top[-1]
            decl = f'{DECL_RE.match(lines[d]).group(1)}Actor *{local};'
            new[d] = decl + '\n' + new[d] if where == 'first' else new[d] + '\n' + decl
        return '\n'.join(new)
    for tag, sub in subsets:
        for where in ('first', 'last'):
            yield f'hoistexpr:{tag}:new-{where}', variant(sub, name, where)
        for local in existing:
            yield f'hoistexpr:{tag}:{local}', variant(sub, local, None)


def vec_levers(fn, lines):
    """vecdelta: f32 locals of one declaration block named by axis (dx/dz,
    offX/offZ) become the fields of one Vec (TickChomp's ground-plane delta).
    Initializers become assignments where the block's statements start."""
    for b in decl_blocks(lines):
        groups = {}
        for i in b:
            m = DECL_RE.match(lines[i])
            if m.group(2).strip() != 'f32' or m.group(4):
                continue
            mm = re.match(r'^([A-Za-z_]\w*?)([xyzXYZ])$', m.group(3))
            if mm:
                groups.setdefault(mm.group(1), []).append((i, mm.group(2).lower(), m.group(3), m.group(6)))
        for prefix, members in groups.items():
            axes = [a for _, a, _, _ in members]
            if len(members) < 2 or len(set(axes)) != len(axes):
                continue
            names = ['delta', 'diff', 'offset'] if prefix in ('d', 'delta') else [prefix.rstrip('_') + 'Vec']
            name = next((x for x in names if not re.search(r'(?<![\w.>])' + x + r'\b', fn)), None)
            if name is None:
                continue
            ind = DECL_RE.match(lines[members[0][0]]).group(1)
            drop = {i for i, _, _, _ in members}
            new = []
            for j, l in enumerate(lines):
                if j == members[0][0]:
                    new.append(f'{ind}Vec {name};')
                elif j not in drop:
                    new.append(l)
                if j == b[-1]:
                    inits = [f'{ind}{name}.{a} = {init};' for _, a, _, init in members if init]
                    if inits:
                        new += [''] + inits
            text = '\n'.join(new)
            for _, a, var, _ in members:
                text = re.sub(r'(?<![\w.>])' + var + r'\b', f'{name}.{a}', text)
            text = text.replace(f'Vec {name}.{members[0][1]};', f'Vec {name};')
            yield f'vecdelta:{",".join(v for _, _, v, _ in members)}', text


ASSIGN = r'\s*(=[^=]|\+\+|--|[-+*/|&^]=)'


def signature_params(lines):
    """name -> type of the function's parameters (the header is the first line
    ending in `) {` that is not indented)."""
    for l in lines:
        if not l.startswith((' ', '\t', '#', '/', ' *')) and l.rstrip().endswith(') {'):
            inside = l[l.index('(') + 1:l.rindex(')')]
            out = {}
            for p in inside.split(','):
                m = re.match(r'^\s*(.*?[\s\*])([A-Za-z_]\w*)\s*$', p)
                if m and m.group(2) != 'void':
                    out[m.group(2)] = m.group(1).strip()
            return out
    return {}


def helper_levers(fn, lines):
    """Move one `for` loop into a static inline helper (its locals are then
    numbered after the caller's: DrawVsArenaPlayerRows). Also the same with the
    caller wrapped in `#pragma auto_inline off`, for when the move leaves it
    small enough for -inline auto. Skips loops that return, goto, take an
    address of a caller local, or assign a caller variable other than their
    counter (whose value must not be read after the loop)."""
    header = next((i for i, l in enumerate(lines) if not l.startswith((' ', '\t', '#', '/', ' *'))
                   and l.rstrip().endswith(') {')), None)
    if header is None:
        return
    fname = re.search(r'([A-Za-z_]\w*)\(', lines[header]).group(1)
    known = dict(signature_params(lines))
    for l in lines[header:]:
        m = is_decl(l)
        if m:
            t = m.group(2).strip()
            known[m.group(3)] = (t + ' *') if m.group(4) else t
    k = 0
    for i, l in enumerate(lines):
        m = re.match(r'^(\s+)for \(([A-Za-z_]\w*) = ', l)
        if not m or i < header:
            continue
        ind = m.group(1)
        end = next((j for j in range(i + 1, len(lines)) if lines[j] == ind + '}'), None)
        if end is None:
            continue
        body = '\n'.join(lines[i:end + 1])
        if re.search(r'\breturn\b|\bgoto\b', body):
            continue
        counter = m.group(2)
        inner = {mm.group(3) for mm in (is_decl(x) for x in lines[i + 1:end]) if mm}
        order = [w for w in re.findall(r'(?<![\w.])[A-Za-z_]\w*', body)]
        used = [v for v in dict.fromkeys(order) if v in known and v not in inner and v not in KEYWORDS]
        bad = False
        moved = []  # caller locals used only by this loop: their declarations move in
        for v in used:
            if v == counter:
                continue
            if re.search(r'&\s*' + re.escape(v) + r'\b(?!\s*(\[|->|\.))', body):
                bad = True
            elif re.search(r'(?<![\w.>])' + re.escape(v) + ASSIGN, body) or re.search(r'(\+\+|--)' + re.escape(v) + r'\b', body):
                decl = next((j for j, x in enumerate(lines) if (mm := is_decl(x)) and mm.group(3) == v), None)
                outside = [x for j, x in enumerate(lines) if (j < i or j > end) and j != decl and j > header]
                init = is_decl(lines[decl]).group(6) if decl is not None else None
                if decl is None or decl < header or uses('\n'.join(outside), v) or (init and idents(init)):
                    bad = True
                else:
                    moved.append((v, decl))
        after = '\n'.join(lines[end + 1:])
        if bad or counter not in known or uses(after, counter):
            continue
        k += 1
        params = [v for v in used if v != counter and v not in dict(moved)]
        hname = f'{fname}Loop{k}'
        sig = ', '.join(f'{known[v]}{"" if known[v].endswith("*") else " "}{v}' for v in params) or 'void'
        dedent = len(ind) - 4
        hbody = [x[dedent:] if x.startswith(' ' * dedent) else x for x in lines[i:end + 1]]
        mdecls = ['    ' + lines[d].strip() for _, d in moved]
        helper = [f'static inline void {hname}({sig}) {{', f'    {known[counter]} {counter};'] + mdecls + [''] + hbody + ['}', '']
        drop = {d for _, d in moved}
        new = [x for j, x in enumerate(lines[:i]) if j not in drop] + [f'{ind}{hname}({", ".join(params)});'] + \
            [x for j, x in enumerate(lines[end + 1:], end + 1) if j not in drop]
        cdecl = re.compile(r'^\s+' + re.escape(known[counter]) + r'\s+' + re.escape(counter) + r';$')
        rest = '\n'.join(x for x in new[header + 1:] if not cdecl.match(x))
        if not uses(rest, counter):
            new = [x for x in new if not cdecl.match(x)]
        h = next(j for j, x in enumerate(new) if x == lines[header])
        plain = new[:h] + helper + new[h:]
        yield f'helper:{hname}', '\n'.join(plain)
        guarded = new[:h] + helper + ['#pragma auto_inline off'] + new[h:] + ['#pragma auto_inline reset']
        if guarded[-2] == '':
            guarded = guarded[:-2] + ['#pragma auto_inline reset', '']
        yield f'helper+noauto:{hname}', '\n'.join(guarded)


def find_helper_levers(fn, lines):
    """Move one `for` loop that leaves a result in a caller variable (read
    after the loop) into a static inline helper that returns it: `r = Find(...)`.
    The helper's locals, the result among them, are numbered after the
    caller's, which matters most for a result read unset when the loop never
    sets it (InitFrogLauncher). The assignments just before the loop to the
    result or to variables the loop sets move in with it. Only when that keeps
    the meaning: the result is unset before the loop or set right before it,
    and no other variable the loop sets is read after it. Skips loops that
    return, goto or take an address of a caller local."""
    header = next((i for i, l in enumerate(lines) if not l.startswith((' ', '\t', '#', '/', ' *'))
                   and l.rstrip().endswith(') {')), None)
    if header is None:
        return
    fname = re.search(r'([A-Za-z_]\w*)\(', lines[header]).group(1)
    known = dict(signature_params(lines))
    decls = {}
    for j, l in enumerate(lines[header:], header):
        m = is_decl(l)
        if m:
            t = m.group(2).strip()
            known[m.group(3)] = (t + ' *') if m.group(4) else t
            decls.setdefault(m.group(3), (j, m))
    k = 0
    for i, l in enumerate(lines):
        m = re.match(r'^(\s+)for \(([A-Za-z_]\w*) = ', l)
        if not m or i < header:
            continue
        ind = m.group(1)
        end = next((j for j in range(i + 1, len(lines)) if lines[j] == ind + '}'), None)
        if end is None:
            continue
        body = '\n'.join(lines[i:end + 1])
        if re.search(r'\breturn\b|\bgoto\b', body):
            continue
        counter = m.group(2)
        after = '\n'.join(lines[end + 1:])
        if counter not in known or uses(after, counter):
            continue
        inner = {mm.group(3) for mm in (is_decl(x) for x in lines[i + 1:end]) if mm}
        used = [v for v in dict.fromkeys(re.findall(r'(?<![\w.])[A-Za-z_]\w*', body))
                if v in known and v not in inner and v not in KEYWORDS]
        if any(re.search(r'&\s*' + re.escape(v) + r'\b(?!\s*(\[|->|\.))', body) for v in used):
            continue
        assigned = [v for v in used if v != counter and (re.search(r'(?<![\w.>])' + re.escape(v) + ASSIGN, body)
                                                        or re.search(r'(\+\+|--)' + re.escape(v) + r'\b', body))]
        results = [v for v in assigned if uses(after, v)]
        if len(results) != 1:
            continue
        res = results[0]
        rdecl = decls.get(res)
        if rdecl is None or rdecl[1].group(4) or rdecl[1].group(6) or rdecl[0] > i:
            continue
        # the simple assignments right before the loop to variables it sets move in with it
        pre = i
        while pre - 1 > header:
            mm = re.match(r'^' + re.escape(ind) + r'([A-Za-z_]\w*) = ([^;]+);$', lines[pre - 1])
            if not mm or mm.group(1) not in assigned or mm.group(1) in idents(mm.group(2)):
                break
            pre -= 1
        before = '\n'.join(x for j, x in enumerate(lines[header + 1:pre], header + 1) if j != rdecl[0])
        if uses(before, res) and not any(re.match(r'^\s*' + re.escape(res) + r' = ', x) for x in lines[pre:i]):
            continue  # the result's earlier value could survive the loop
        k += 1
        hname = f'{fname}Find{k}'
        pre_text = '\n'.join(lines[pre:i])
        params = [v for v in dict.fromkeys(used + [w for w in re.findall(r'(?<![\w.])[A-Za-z_]\w*', pre_text)])
                  if v in known and v != counter and v != res and v not in assigned and v not in KEYWORDS]
        sig = ', '.join(f'{known[v]}{"" if known[v].endswith("*") else " "}{v}' for v in params) or 'void'
        local = [res, counter] + [v for v in assigned if v != res]
        hdecls = [f'    {known[v]}{"" if known[v].endswith("*") else " "}{v};' for v in local]
        dedent = len(ind) - 4
        hbody = [x[dedent:] if x.startswith(' ' * dedent) else x for x in lines[pre:end + 1]]
        rtype = known[res] if known[res].endswith('*') else known[res] + ' '
        helper = [f'static inline {rtype}{hname}({sig}) {{'] + hdecls + [''] + hbody + [f'    return {res};', '}', '']
        new = lines[:pre] + [f'{ind}{res} = {hname}({", ".join(params)});'] + lines[end + 1:]
        # drop caller declarations no longer used (the counter, the loop's own scratch)
        for v in local[1:]:
            d = decls.get(v)
            if d and not uses('\n'.join(x for x in new[header + 1:] if x != lines[d[0]]), v) and not d[1].group(6):
                new = [x for x in new if x != lines[d[0]]]
        h = next(j for j, x in enumerate(new) if x == lines[header])
        yield f'findhelper:{hname}', '\n'.join(new[:h] + helper + new[h:])


BLOCK_MAX = 8  # most non-declaration statements in one block helper (--block-max)
BLOCK_PLAIN = False  # also generate block helpers that own nothing (they always tie)
ROUND = 0  # the beam round being generated (set by main)
UNIT_TEXT = ''  # the unit's source, for prototypes and global array types
SCALARS = {'s8', 's16', 's32', 's64', 'u8', 'u16', 'u32', 'u64', 'int', 'unsigned int', 'unsigned', 'char',
           'unsigned char', 'signed char', 'short', 'unsigned short', 'long', 'unsigned long', 'f32', 'f64',
           'float', 'double', 'BOOL', 'bool', 'size_t'}
LABEL_RE = re.compile(r'^(case\b[^:]*|default|[A-Za-z_]\w*)\s*:(?!:)')
_headers = None


def code_lines(lines):
    """Each line with its comments and string/char literals blanked, so braces
    and keywords can be counted on the code alone."""
    out, in_comment = [], False
    for l in lines:
        s = ''
        i = 0
        while i < len(l):
            if in_comment:
                j = l.find('*/', i)
                if j < 0:
                    i = len(l)
                else:
                    in_comment, i = False, j + 2
            elif l.startswith('/*', i):
                in_comment, i = True, i + 2
            elif l.startswith('//', i):
                break
            elif l[i] in '"\'':
                q = l[i]
                j = i + 1
                while j < len(l) and l[j] != q:
                    j += 2 if l[j] == '\\' else 1
                s += q + q
                i = j + 1
            else:
                s += l[i]
                i += 1
        out.append(s)
    return out


def header_text():
    global _headers
    if _headers is None:
        parts = []
        for d in ('include', 'src'):
            for dp, _, fs in os.walk(os.path.join(ROOT, d)):
                parts += [open(os.path.join(dp, f), encoding='utf-8', errors='replace').read()
                          for f in fs if f.endswith('.h')]
        _headers = '\n'.join(parts)
    return _headers


def lookup_type(pattern):
    """The first group of `pattern` in the unit's source, else in the headers."""
    for t in (UNIT_TEXT, header_text()):
        m = re.search(pattern, t, re.M)
        if m:
            return re.sub(r'\s+', ' ', m.group(1)).strip()
    return None


def parse_stmts(code, i, end):
    """The statements of the block contents code[i:end], each as
    (first line, last line, kind, [(a, b) line ranges of its inner blocks])."""
    out = []
    j = i
    while j < end:
        c = code[j].strip()
        if not c:
            j += 1
            continue
        lab = LABEL_RE.match(c)
        skip = 0
        if c.startswith('#') or (lab and not c[lab.end():].strip()):
            out.append((j, j, 'label', []))
            j += 1
            continue
        if lab:
            # `case 8: {`: the label opens a block on its own line. Runs must not
            # take the label with them, so the whole statement stays a label
            # (a breaker), but its inner block is parsed like any other.
            skip = code[j].index(c) + lab.end()
        depth = paren = 0
        blocks, opened = [], None
        k = j
        while k < end:
            for ch in (code[k][skip:] if k == j else code[k]):
                if ch == '(':
                    paren += 1
                elif ch == ')':
                    paren -= 1
                elif ch == '{':
                    depth += 1
                    if depth == 1:
                        opened = k
                elif ch == '}':
                    depth -= 1
                    if depth == 0 and opened is not None:
                        if k > opened:
                            blocks.append((opened + 1, k))
                        opened = None
            s = code[k].strip()
            if depth == 0 and paren == 0 and (s.endswith(';') or s.endswith('}')):
                nxt = next((m for m in range(k + 1, end) if code[m].strip()), None)
                if nxt is None or not re.match(r'else\b', code[nxt].strip()):
                    break
            k += 1
        word = re.match(r'[A-Za-z_]\w*|\{', c)
        word = word.group(0) if word else ''
        if lab:
            kind = 'label'
        elif word in ('if', 'for', 'while', 'do', 'switch'):
            kind = 'compound'
        elif word == '{':
            kind = 'bare'
        elif k == j and is_decl(code[j]):
            kind = 'decl'
        else:
            kind = 'simple'
        out.append((j, min(k, end - 1), kind, blocks))
        j = k + 1
    return out


def indent(l):
    return len(l) - len(l.lstrip())


def addr_before(text, pos):
    """The start of a unary `&` just before text[pos] (not `&&`, not a binary
    `a & b`), else None."""
    i = pos - 1
    while i >= 0 and text[i] in ' \t':
        i -= 1
    if i < 0 or text[i] != '&' or (i > 0 and text[i - 1] == '&'):
        return None
    j = i - 1
    while j >= 0 and text[j] in ' \t':
        j -= 1
    if j >= 0 and (text[j].isalnum() or text[j] in '_)]'):
        return None
    return i


def addr_taken(text, v):
    """Whether `&v` or `&v.f` occurs (`&v->f` and `&v[i]` go through v's value)."""
    return any(addr_before(text, m.start()) is not None and not re.match(r'\s*(->|\[)', text[m.end():])
               for m in re.finditer(r'(?<![\w.>])' + re.escape(v) + r'\b', text))


def to_pointer(text, v):
    """Rewrite uses of the variable v as uses through a pointer named v: `&v`
    -> `v`, `v.f` -> `v->f`, otherwise `(*v)`."""
    out, last = [], 0
    for m in re.finditer(r'(?<![\w.>])' + re.escape(v) + r'\b', text):
        amp = addr_before(text, m.start())
        tail = text[m.end():]
        dot = re.match(r'\s*\.(?!\.)', tail)
        if dot:
            out.append(text[last:m.start()] + v + '->')
            last = m.end() + dot.end()
        elif amp is not None and not re.match(r'\s*(->|\[)', tail):
            out.append(text[last:amp] + v)
            last = m.end()
        else:
            out.append(text[last:m.start()] + f'(*{v})')
            last = m.end()
    return ''.join(out) + text[last:]


def jumps_ok(lines, code, a, b):
    """No return, goto or label in lines[a..b], and every break/continue binds
    to a loop (or, for break, a switch) inside the range."""
    for L in range(a, b + 1):
        c = code[L].strip()
        if re.search(r'\breturn\b|\bgoto\b', c):
            return False
        if LABEL_RE.match(c) and not re.match(r'(case\b|default\b)', c):
            return False
        m = re.search(r'\b(break|continue)\s*;', c)
        if not m:
            continue
        want = ('for', 'while', 'do') + (('switch',) if m.group(1) == 'break' else ())
        cur = indent(lines[L])
        ok = False
        for M in range(L - 1, a - 1, -1):
            cm = code[M].strip()
            if not cm or re.match(r'(case\b|default\b)', cm) or indent(lines[M]) >= cur:
                continue
            cur = indent(lines[M])
            w = re.match(r'[A-Za-z_]\w*', cm)
            if w and w.group(0) in want:
                ok = True
                break
            if w and w.group(0) in ('for', 'while', 'do', 'switch'):
                break  # the nearest enclosing loop or switch is the wrong kind
        if not ok:
            return False
    return True


def block_helper_levers(fn, lines):
    """Move a contiguous run of 1..BLOCK_MAX statements of one compound
    statement (a bare `{ }` block's contents, a branch, part of a loop body)
    into a static inline helper (DrawRollingDigit, LaunchSweepAlongMoveDir). The
    helper's locals and parameters are numbered as temporaries after the
    caller's own variables. Free variables the run only reads are passed by
    value (structs by pointer); ones it assigns or takes the address of are
    passed by pointer, or returned when there is exactly one, or become the
    helper's own locals when the caller uses them nowhere else and the run
    assigns them first. Also tried: an `if` right after the run whose
    condition calls a function on the run's own locals becomes the helper's
    return value (`if (!H(...))`), and an indexed global read twice or more
    (`g_rects[i].x0`) becomes a pointer parameter. Skips runs that return,
    goto, or break/continue out of themselves."""
    code = code_lines(lines)
    tops = [i for i, l in enumerate(lines) if l and not l[0].isspace() and '(' in code[i]
            and not l.startswith(('#', '/', '*', '}', 'static inline')) and not code[i].rstrip().endswith(';')]
    if not tops:
        return
    h = tops[-1]
    body = next((i for i in range(h, len(lines)) if code[i].rstrip().endswith('{')), None)
    if body is None or lines[-1].rstrip() != '}':
        return
    fname = re.search(r'([A-Za-z_]\w*)\s*\(', lines[h]).group(1)
    sig_text = ' '.join(code[h:body + 1])
    known, arrays = {}, set()
    for p in sig_text[sig_text.index('(') + 1:sig_text.rindex(')')].split(','):
        m = re.match(r'^\s*(.*?[\s\*])([A-Za-z_]\w*)\s*$', p)
        if m and m.group(2) != 'void':
            known[m.group(2)] = m.group(1).strip()
    decl_line = {}
    for j in range(body + 1, len(lines)):
        m = is_decl(code[j])
        if m and m.group(3) not in known:
            t = m.group(2).strip()
            known[m.group(3)] = (t + ' *') if m.group(4) else t
            decl_line[m.group(3)] = j
            if m.group(4):
                arrays.add(m.group(3))
    # locals declared in a form is_decl does not read (`struct { ... } row;`,
    # `s32 a, b;`): a run that uses one cannot pass it on
    opaque = set()
    for j in range(body + 1, len(lines)):
        m = re.match(r'^\s*\}\s*([A-Za-z_]\w*)\s*;\s*$', code[j]) or \
            re.match(r'^\s+[A-Za-z_][\w \*]*\s[\s\*]*([A-Za-z_]\w*(?:\s*,\s*\**\s*[A-Za-z_]\w*)+)\s*;\s*$', code[j])
        if m and not re.match(r'^\s*(return|goto)\b', code[j]):
            opaque |= {x.strip(' *') for x in m.group(1).split(',')} - set(known)
    blocks = []

    def collect(a, b):
        st = parse_stmts(code, a, b)
        blocks.append(st)
        for s in st:
            for x, y in s[3]:
                collect(x, y)
    collect(body + 1, len(lines) - 1)
    k = max([int(n) for n in re.findall(r'\b' + re.escape(fname) + r'Block(\d+)\b', fn)] or [0])
    done = set()
    for st in blocks:
        for s0 in range(len(st)):
            if st[s0][2] == 'label':
                continue
            count = 0
            for s1 in range(s0, len(st)):
                if st[s1][2] == 'label':
                    break
                if st[s1][2] != 'decl':
                    count += 1
                if count > BLOCK_MAX:
                    break
                if st[s1][2] == 'decl' or (count == 1 and st[s1][2] == 'simple' and s1 + 1 >= len(st)):
                    continue
                a, b = st[s0][0], st[s1][1]
                if (a, b) in done or not jumps_ok(lines, code, a, b) or \
                        idents('\n'.join(code[a:b + 1])) & opaque:
                    continue
                done.add((a, b))
                nxt = st[s1 + 1] if s1 + 1 < len(st) and st[s1 + 1][2] == 'compound' else None
                # the run's leading declarations can also stay in the caller (moved
                # first, passed in): LaunchSweepAlongMoveDir's radius
                lead = [j for j in range(a, b + 1) if st[s0][2] == 'decl' and j - a < sum(
                    1 for x in st[s0:s1 + 1] if x[2] == 'decl') and is_decl(code[j])]
                if len(lead) > 3:
                    lead = []
                for mask in range(1 << len(lead)):
                    keep = [lead[i] for i in range(len(lead)) if mask >> i & 1]
                    if len(keep) == len(lead) and keep:
                        continue  # that is the run without its declarations, generated anyway
                    order = keep + [j for j in lead if j not in keep]
                    ls = lines[:a] + [lines[j] for j in order] + lines[a + len(lead):]
                    cs = code[:a] + [code[j] for j in order] + code[a + len(lead):]
                    dl = {v: (a + order.index(j) if j in order else j) for v, j in decl_line.items()}
                    for name, new in _block_variants(ls, cs, body, a + len(keep), b, nxt, count, known, arrays,
                                                     dl, h, fname, k + 1):
                        yield name + (f'+keep{len(keep)}:{mask}' if keep else ''), new


def _block_variants(lines, code, body, a, b, nxt, count, known, arrays, decl_line, h, fname, num):
    hname = f'{fname}Block{num}'
    ind = re.match(r'\s*', lines[a]).group(0)
    run_code = '\n'.join(code[a:b + 1])
    rlocals = [m.group(3) for m in (is_decl(code[j]) for j in range(a, b + 1)
                                    if indent(lines[j]) == len(ind)) if m]
    inner = {m.group(3) for m in (is_decl(code[j]) for j in range(a, b + 1)) if m}
    after = '\n'.join(code[b + 1:])
    before = '\n'.join(code[body + 1:a])
    outside = before + '\n' + after
    # absorb: `if (... F(args on run locals) ...) {` right after the run
    absorb = None
    if nxt is not None:
        cond = re.match(r'^\s*if \((.*)\) \{$', code[nxt[0]])
        if cond:
            calls = [m for m in re.finditer(r'(?<![\w.>])([A-Za-z_]\w*)\(([^()]*)\)', cond.group(1))
                     if idents(m.group(2)) & set(rlocals)]
            # The run moves to where the call is evaluated, so the call must be
            # evaluated first and always: nothing before it that could
            # short-circuit (`flag && F(x)` would skip the run) or call out.
            prefix = cond.group(1)[:calls[0].start()] if len(calls) == 1 else ''
            first = not re.search(r'&&|\|\||\?|,|[\w\]\)]\s*\(', prefix)
            if len(calls) == 1 and first:
                rest_cond = cond.group(1).replace(calls[0].group(0), '')
                if not idents(rest_cond) & set(rlocals):
                    absorb = (nxt[0], calls[0].group(0), calls[0].group(1))
    used_after = [v for v in rlocals if uses(after, v)]
    if used_after:
        if absorb is None:
            return
        rest = '\n'.join([code[absorb[0]].replace(absorb[1], '')] + code[absorb[0] + 1:])
        if any(uses(rest, v) for v in rlocals):
            return
        absorbs = [absorb]
    else:
        if count < 2 and not any(re.match(r'\s*(if|for|while|do|switch)\b|\s*\{', code[j]) for j in range(a, b + 1)) \
                and absorb is None:
            return
        absorbs = [None] + ([absorb] if absorb else [])
    # indexed global reads repeated in the run: `NAME[idx].`
    subs = [None]
    reps = {}
    for m in re.finditer(r'(?<![\w.>])([A-Za-z_]\w*)\[([^\[\]]+)\]\.', run_code):
        if (m.group(1) not in known or m.group(1) in arrays) and m.group(1) not in inner:
            reps.setdefault(m.group(0)[:-1], []).append(m)
    for expr, ms in reps.items():
        nm, idx = ms[0].group(1), ms[0].group(2)
        if len(ms) < 2 or any(re.search(r'(?<![\w.>])' + re.escape(v) + ASSIGN, run_code) for v in idents(idx)):
            continue
        et = known[nm][:-2].strip() if nm in arrays else \
            lookup_type(r'^[ \t]*(?:extern\s+)?(?:static\s+)?(?:const\s+)?([A-Za-z_]\w*(?:\s*\*)*)\s+'
                        + re.escape(nm) + r'\s*\[')
        if not et:
            continue
        words = re.findall(r'[A-Z][a-z0-9]*|^[a-z]+', et)
        pn = (words[-1].lower() if words else 'p')
        while re.search(r'(?<![\w.>])' + pn + r'\b', '\n'.join(lines)):
            pn += '_'
        subs.append((expr, et, pn))
    for sub in subs[:3]:
        rtext = '\n'.join(lines[a:b + 1])
        rcode = run_code
        extra = {}
        if sub:
            expr, et, pn = sub
            pat = re.compile(r'(?<![\w.>])' + re.escape(expr) + r'\.')
            rtext, rcode = pat.sub(pn + '->', rtext), pat.sub(pn + '->', rcode)
            extra[pn] = (et + ' *', '&' + expr)
        for ab in absorbs:
            full = rcode + ('\n' + ab[1] if ab else '')
            order = [v for v in dict.fromkeys(re.findall(r'(?<![\w.>])[A-Za-z_]\w*', full))
                     if (v in known or v in extra) and v not in inner and v not in KEYWORDS]
            kinds = {}
            for v in order:
                if v in extra:
                    kinds[v] = 'val'
                    continue
                t = known[v]
                ptr_t = t.endswith('*')
                scalar = ptr_t or t in SCALARS or v in arrays
                direct = re.search(r'(?<![\w.>])' + re.escape(v) + ASSIGN, full) or \
                    re.search(r'(\+\+|--)\s*' + re.escape(v) + r'\b', full) or \
                    re.search(r'(?<![\w.>])' + re.escape(v) + r'\s*(<<=|>>=)', full)
                field = not ptr_t and v not in arrays and re.search(
                    r'(?<![\w.>])' + re.escape(v) + r'(?:\.\w+|\[[^\]]*\])+' + ASSIGN, full)
                addr = v not in arrays and addr_taken(full, v)
                if v in arrays:
                    if re.search(r'sizeof\s*\(?\s*' + re.escape(v) + r'\b', full) or direct:
                        break
                    kinds[v] = 'val'
                elif not (direct or field or addr):
                    kinds[v] = 'val' if scalar else 'ptr'
                else:
                    first = re.search(r'(?<![\w.>])' + re.escape(v) + r'\b', rcode)
                    top = False
                    if first:
                        line = rcode[:first.start()].count('\n')
                        lt = code[a + line]
                        top = indent(lines[a + line]) == len(ind) and (
                            re.match(r'^\s*' + re.escape(v) + r' = ', lt) or re.match(r'^\s*for \(' + re.escape(v) + r' = ', lt))
                        top = top and v not in idents(lt.split('=', 1)[1].split(';')[0])
                    d = decl_line.get(v)
                    init = is_decl(code[d]).group(6) if d is not None else None
                    other = outside.replace(code[d], '') if d is not None else outside
                    if not uses(other, v) and top and d is not None and not (init and '(' in init):
                        kinds[v] = 'local'
                    elif scalar and not addr and not field:
                        kinds[v] = 'ret?' if not top else 'ret'
                    else:
                        kinds[v] = 'ptr'
            else:
                rets = [v for v in order if kinds[v] in ('ret', 'ret?')]
                choices = [None] if not rets else ([rets[0], None] if len(rets) == 1 and not ab else [None])
                for ret in choices:
                    ks = dict(kinds)
                    for v in rets:
                        if v != ret:
                            ks[v] = 'ptr'
                    decl_order = [v for v in known if v in ks] + [v for v in extra if v in ks]
                    for oname, ordr in (('', order), ('decl', decl_order)):
                        yield from _emit(lines, code, a, b, ind, h, hname, rtext, ks, ordr, known, extra,
                                         ret, ab, decl_line, sub, oname)


def _emit(lines, code, a, b, ind, h, hname, rtext, ks, order, known, extra, ret, ab, decl_line, sub, oname):
    def typed(t, v):
        return f'{t}{"" if t.endswith("*") else " "}{v}'
    params, args, hdecls = [], [], []
    body_text = rtext
    for v in order:
        kd = ks[v]
        t = extra[v][0] if v in extra else known[v]
        if kd == 'val':
            params.append(typed(t, v))
            args.append(extra[v][1] if v in extra else v)
        elif kd == 'ptr':
            params.append(typed(t + ' *' if not t.endswith('*') else t + '*', v))
            args.append('&' + v)
            body_text = to_pointer(body_text, v)
        elif kd == 'local' or (kd in ('ret', 'ret?') and v == ret and kd == 'ret'):
            hdecls.append('    ' + typed(t, v) + ';')
        elif kd == 'ret?' and v == ret:
            params.append(typed(t, v))
            args.append(v)
    dedent = len(ind) - 4
    hbody = [x[dedent:] if x.startswith(' ' * dedent) else x for x in body_text.split('\n')]
    lead = [x for x in hbody if is_decl(x) and indent(x) == 4]
    hbody = [x for x in hbody if x not in lead] if hdecls else hbody
    decls = lead + hdecls if hdecls else []
    # A helper that owns nothing (no declaration, no returned value, every
    # parameter a plain copy of a caller variable) inlines away without a trace:
    # it ties its parent, so it is skipped (BLOCK_PLAIN keeps it, tagged +plain).
    plain = not hdecls and not ab and not ret and not any(is_decl(x) for x in hbody) and \
        all(ks[v] == 'val' and v not in extra for v in order)
    if plain and not BLOCK_PLAIN:
        return
    # One that owns no local and returns nothing (its parameters only point at
    # caller variables) ties its parent nineteen times in twenty (FindSteppable-
    # NodeAhead 263 of 277, ComputeQuatSplineTangents 194 of 214): it is tried
    # in round 0, where one that does change the score is carried on by
    # --per-block, and not again on every frontier entry after that.
    if ROUND > 0 and not hdecls and not ab and not ret and not sub and not any(is_decl(x) for x in hbody):
        return
    call = f'{hname}({", ".join(args)})'
    if ab:
        rt = lookup_type(r'^[ \t]*(?:extern\s+)?(?:static\s+)?(?:inline\s+)?([A-Za-z_][\w \t]*?[\s\*]+)'
                         + re.escape(ab[2]) + r'\s*\(') or 's32'
        rt = re.sub(r'\b(static|inline|extern)\b\s*', '', rt).strip()
        tail = [f'    return {ab[1]};']
    elif ret:
        rt = known[ret]
        tail = [f'    return {ret};']
    else:
        rt = 'void'
        tail = []
    helper = [f'static inline {typed(rt, hname)}({", ".join(params) or "void"}) {{'] + \
        (decls + [''] if decls else []) + hbody + tail + ['}', '']
    drop = {decl_line[v] for v in order if ks[v] == 'local' and v in decl_line}
    if ret and ks[ret] == 'ret' and ret in decl_line and not uses(
            '\n'.join(x for j, x in enumerate(code) if j > h and (j < a or j > b) and j != decl_line[ret]), ret):
        drop.add(decl_line[ret])
    if ab:
        cond_line = lines[ab[0]].replace(ab[1], call, 1)
        new = [x for j, x in enumerate(lines[:a]) if j not in drop] + \
            [x for j, x in enumerate(lines[b + 1:ab[0]], b + 1) if j not in drop and x.strip()] + [cond_line] + \
            [x for j, x in enumerate(lines[ab[0] + 1:], ab[0] + 1) if j not in drop]
    else:
        stmt = f'{ind}{ret} = {call};' if ret else f'{ind}{call};'
        new = [x for j, x in enumerate(lines[:a]) if j not in drop] + [stmt] + \
            [x for j, x in enumerate(lines[b + 1:], b + 1) if j not in drop]
    hh = next(j for j, x in enumerate(new) if x == lines[h])
    tag = '+'.join(x for x in (f'L{a - h}-{b - h}', 'ret' if (ab or ret) else '', 'ptr' if sub else '', oname,
                               'plain' if plain else '') if x)
    yield f'block:{hname}:{tag}', '\n'.join(new[:hh] + helper + new[hh:])


_engine = None
_unit = None
_metric = None
_weight = 1000
_scratch = None


SIMPLE_ONLY = False
PREFIX_SEP = '\x00'
INLINE_DEF = re.compile(r'^static inline ([^;{()]+?)\b([A-Za-z_]\w*)\(([^;{]*?)\)\s*\{\n', re.M | re.S)
# Headers also define helpers as PSVEC_INLINE (PsVec.h: `inline` under MWCC).
HEADER_INLINE_DEF = re.compile(r'^(?:static inline|inline|PSVEC_INLINE) ([^;{()]+?)\b([A-Za-z_]\w*)\(([^;{]*?)\)\s*\{\n',
                               re.M | re.S)


def split_state(f):
    """A candidate is the function's text, or prefix + PREFIX_SEP + function when a
    lever also changed the unit text above the function (or pasted a header)."""
    return f.split(PREFIX_SEP, 1) if PREFIX_SEP in f else (None, f)


def inline_helpers(text, pattern=INLINE_DEF):
    """(name, start, end, return type, params) of each static inline helper defined in text."""
    for m in pattern.finditer(text):
        end = text.find('\n}\n', m.end())
        if end >= 0:
            yield m.group(2), m.start(), end + 3, m.group(1).strip(), m.group(3)


def call_args(text, name):
    """The argument text of every call of `name` in text."""
    for m in re.finditer(r'(?<![\w.>])' + name + r'\(', text):
        depth, i = 1, m.end()
        while depth and i < len(text):
            depth += {'(': 1, ')': -1}.get(text[i], 0)
            i += 1
        yield text[m.end():i - 1]


def as_macro(defn, name, params, unit_text, form):
    """The helper definition rewritten as a macro, or None when that could change
    what the code does (a return, a written parameter, an argument with side
    effects read twice) or the body cannot sit in a macro."""
    body = defn[defn.index('{\n') + 2:defn.rindex('\n}')]
    if re.search(r'\breturn\b|//|^\s*#', body, re.M):
        return None
    names = []
    for prm in params.split(','):
        prm = prm.strip()
        if not prm or prm == 'void':
            continue
        mm = re.search(r'([A-Za-z_]\w*)\s*(?:\[[^\]]*\])*$', prm)
        if not mm:
            return None
        names.append(mm.group(1))
    for n in names:
        if re.search(r'(?<![\w.>])' + n + r'\s*(?:[-+*/%|&^]|<<|>>)?=(?!=)|(?:\+\+|--)\s*' + n + r'\b|\b' + n + r'\s*(?:\+\+|--)', body):
            return None
    reads = {n: len(re.findall(r'(?<![\w.>])' + n + r'\b', body)) for n in names}
    for args in call_args(unit_text, name):
        parts, depth, cur = [], 0, ''
        for ch in args:
            depth += {'(': 1, ')': -1}.get(ch, 0)
            if ch == ',' and depth == 0:
                parts.append(cur); cur = ''
            else:
                cur += ch
        parts.append(cur)
        for n, arg in zip(names, parts):
            if reads.get(n, 0) > 1 and re.search(r'\+\+|--|[^=!<>]=[^=]|\w\s*\(', arg):
                return None
    for n in names:
        body = re.sub(r'(?<![\w.>])' + n + r'\b', '(' + n + ')', body)
    opener, closer = ('{', '}') if form == 'block' else ('do {', '} while (0)')
    lines = ['#define %s(%s) %s' % (name, ', '.join(names), opener)] + ['    ' + l.rstrip() for l in body.split('\n')] + [closer]
    width = max(len(l) for l in lines) + 1
    return ' \\\n'.join(l.ljust(width) for l in lines[:-1]) + ' \\\n' + lines[-1] + '\n'


def macro_shared_variants(defn, name, params, unit_text, defs, fn):
    """(tag, macro text, caller declarations) for the macro-shared lever. The
    macro writes the caller's variables; None-safe: skips a variant whose names
    clash with the caller's or whose kept initializers read a shared local."""
    if as_macro(defn, name, params, unit_text, 'do') is None:
        return
    body = defn[defn.index('{\n') + 2:defn.rindex('\n}')]
    names = []
    for prm in params.split(','):
        prm = prm.strip()
        if prm and prm != 'void':
            names.append(re.search(r'([A-Za-z_]\w*)\s*(?:\[[^\]]*\])*$', prm).group(1))
    lines = body.split('\n')
    decls = []
    k = 0
    while k < len(lines) and (is_decl(lines[k]) or not lines[k].strip()):
        m = is_decl(lines[k])
        if m:
            if m.group(4):
                return  # an array local: leave it
            decls.append((m.group(2).strip(), m.group(3), m.group(6)))
        k += 1
    rest = lines[k:]
    used = set(idents(fn))

    def args_named(stmts):
        """Name compound call arguments: `f(a + b, c)` -> `x = a + b; f(x, c)`."""
        out, extra = [], []
        for l in stmts:
            mm = re.match(r'^(\s*)([A-Za-z_]\w*)\((.*)\);$', l)
            callee = mm and mm.group(2)
            gx = callee and re.fullmatch(r'GX\w+?([1-4])(f32|s16|u16|s8|u8|u32|s32)', callee)
            if not mm or (callee not in defs and not gx):
                out.append(l)
                continue
            if callee in defs:
                cps = [x.strip() for x in re.search(r'\(([^)]*)\)', defs[callee]).group(1).split(',')]
            else:  # GXVert.h's token-pasted writers: GXPosition3f32(f32 x, f32 y, f32 z)
                cps = [f'{gx.group(2)} {v}' for v in 'xyzw'[:int(gx.group(1))]]
            parts, depth, cur = [], 0, ''
            for ch in mm.group(3):
                depth += {'(': 1, ')': -1}.get(ch, 0)
                if ch == ',' and depth == 0:
                    parts.append(cur.strip()); cur = ''
                else:
                    cur += ch
            parts.append(cur.strip())
            if len(parts) != len(cps):
                out.append(l)
                continue
            new = []
            for a, cp in zip(parts, cps):
                pm = re.match(r'^(.*?[\s*])([A-Za-z_]\w*)$', cp)
                simple = re.fullmatch(r'\(?[A-Za-z_]\w*\)?|[-+]?[\d.]+f?|\(?[A-Za-z_]\w*\)?(->|\.)\w+', a)
                if simple or not pm:
                    new.append(a)
                    continue
                v = pm.group(2)
                if v in used or v in names or any(v == e[1] for e in extra):
                    new.append(a)
                    continue
                extra.append((pm.group(1).strip(), v))
                out.append(f'{mm.group(1)}{v} = {a};')
                new.append(v)
            out.append(f'{mm.group(1)}{callee}({", ".join(new)});')
        return out, extra

    subsets = []
    n = len(decls)
    if n:
        if n <= 4:
            subsets = [c for r in range(1, n + 1) for c in itertools.combinations(range(n), r)]
        else:
            subsets = [(i,) for i in range(n)] + [tuple(range(n))]
    subsets.append(())
    for sub in subsets:
        for with_args in (False, True):
            if not sub and not with_args:
                continue
            shared = [decls[i] for i in sub]
            kept = [d for i, d in enumerate(decls) if i not in sub]
            if any(d[1] in used for d in shared):
                continue
            if any(d[2] and any(re.search(r'\b' + re.escape(x[1]) + r'\b', d[2]) for x in shared) for d in kept):
                continue
            stmts = [f'    {t} {v}' + (f' = {i}' if i else '') + ';' for t, v, i in kept]
            assigns = [f'    {v} = {i};' for t, v, i in shared if i]
            body_rest = assigns + rest
            extra = []
            if with_args:
                body_rest, extra = args_named(body_rest)
                if not extra:
                    continue
            new_body = '\n'.join(stmts + ([''] if stmts else []) + body_rest)
            for nm in names:
                new_body = re.sub(r'(?<![\w.>])' + nm + r'\b', '(' + nm + ')', new_body)
            ml = ['#define %s(%s) do {' % (name, ', '.join(names))] + ['    ' + l.rstrip() for l in new_body.split('\n')] + ['} while (0)']
            width = max(len(l) for l in ml) + 1
            mac = ' \\\n'.join(l.ljust(width) for l in ml[:-1]) + ' \\\n' + ml[-1] + '\n'
            caller_decls = [(t, v) for t, v, _ in shared] + extra
            tag = ','.join(v for _, v in caller_decls)
            yield f'macro-shared{"+args" if with_args else ""}:{name}:{tag}', mac, caller_decls


def with_caller_decls(fn, decls):
    """fn with `T v;` lines appended to its top declaration block."""
    lines = fn.split('\n')
    blocks = decl_blocks(lines)
    if not blocks:
        return None
    at = blocks[0][-1] + 1
    ind = re.match(r'\s*', lines[blocks[0][0]]).group(0)
    return '\n'.join(lines[:at] + [f'{ind}{t} {v};' for t, v in decls] + lines[at:])


def body_levers(defn):
    """The simple levers inside one helper definition."""
    global SIMPLE_ONLY
    SIMPLE_ONLY = True
    try:
        for name, nd in levers(defn):
            yield name, nd
    finally:
        SIMPLE_ONLY = False


def game_headers(text):
    """The game headers the unit includes, directly or through other game headers."""
    seen, todo = [], re.findall(r'^#include "(game/\w+\.h)"', text, re.M)
    while todo:
        inc = todo.pop(0)
        if inc in seen:
            continue
        seen.append(inc)
        path = os.path.join(ROOT, 'include', inc)
        if os.path.exists(path):
            todo += re.findall(r'^#include "(game/\w+\.h)"', open(path, encoding='utf-8').read(), re.M)
    return seen


def decl_only_levers(defn):
    """declorder alone, for a helper whose body is inline asm: its `register`
    locals' declaration order sets their numbers (CrossVec, 526d37c), and no
    other lever applies to an asm block."""
    for name, nd in body_levers(defn):
        if name.startswith('declorder:'):
            yield name, nd


def called_helpers(fn, defs):
    """Names of the helpers in defs ({name: definition}) that fn calls, directly
    or through other helpers in defs (an inline inside an inline)."""
    called = set(re.findall(r'(?<![\w.>])([A-Za-z_]\w*)\(', fn))
    todo = [n for n in called if n in defs]
    while todo:
        for n in re.findall(r'(?<![\w.>])([A-Za-z_]\w*)\(', defs[todo.pop()]):
            if n in defs and n not in called:
                called.add(n)
                todo.append(n)
    return called


SHARED_NOTE = ('Edits a shared header helper: before landing, score the same edit across every caller '
               '(tools/oracle/helper_global.py HELPER PERM) so no other function regresses.')


def unit_levers(prefix, fn, unit_text):
    """Levers on the helpers `fn` calls: as macros, and inside their bodies, in
    the unit text above the function and in the game headers it includes."""
    headers = []
    first = re.search(r'^#include ', prefix, re.M)
    if first:
        for inc in game_headers(prefix):
            path = os.path.join(ROOT, 'include', inc)
            if os.path.exists(path):
                htext = open(path, encoding='utf-8').read()
                headers.append((inc, htext, list(inline_helpers(htext, HEADER_INLINE_DEF))))
    defs = {name: prefix[s0:e0] for name, s0, e0, _, _ in inline_helpers(prefix)}
    for _, htext, helpers in headers:
        for name, s0, e0, _, _ in helpers:
            defs.setdefault(name, htext[s0:e0])
    called = called_helpers(fn, defs)
    for name, s0, e0, ret, params in inline_helpers(prefix):
        if name not in called:
            continue
        defn = prefix[s0:e0]
        if ret == 'void':
            for form in ('block', 'do'):
                mac = as_macro(defn, name, params, unit_text, form)
                if mac:
                    yield f'macro{"-do" if form == "do" else ""}:{name}', prefix[:s0] + mac + prefix[e0:] + PREFIX_SEP + fn
            for tag, mac, cdecls in macro_shared_variants(defn, name, params, unit_text, defs, fn):
                nf = with_caller_decls(fn, cdecls)
                if nf:
                    yield tag, prefix[:s0] + mac + prefix[e0:] + PREFIX_SEP + nf
        for lname, nd in body_levers(defn):
            yield f'body:{name}:{lname}', prefix[:s0] + nd + prefix[e0:] + PREFIX_SEP + fn
    for inc, htext, helpers in headers:
        for name, s0, e0, ret, params in helpers:
            if name not in called:
                continue
            defn = htext[s0:e0]
            edits = []
            if re.search(r'\basm\b', defn):
                edits += [(f'body:{inc}:{name}:{ln}', nd) for ln, nd in decl_only_levers(defn)]
            else:
                if ret == 'void':
                    for form in ('block', 'do'):
                        mac = as_macro(defn, name, params, unit_text, form)
                        if mac:
                            edits.append((f'macro{"-do" if form == "do" else ""}:{inc}:{name}', mac))
                edits += [(f'body:{inc}:{name}:{ln}', nd) for ln, nd in body_levers(defn)]
            for lname, nd in edits:
                pasted = ('/* lever_sweep: edited copy of %s */\n' % inc + htext[:s0] + nd + htext[e0:]
                          + '/* lever_sweep: end of copy */\n')
                yield lname, prefix[:first.start()] + pasted + prefix[first.start():] + PREFIX_SEP + fn


def all_levers(state):
    """Every lever on a candidate: the function's own, then the unit-level ones."""
    prefix, fn = split_state(state)
    for name, nf in levers(fn):
        yield name, nf if prefix is None else prefix + PREFIX_SEP + nf
    base_prefix = prefix if prefix is not None else UNIT_TEXT[:FUNC_SPAN[0]]
    yield from unit_levers(base_prefix, fn, base_prefix + fn + UNIT_TEXT[FUNC_SPAN[1]:])
    texts = [base_prefix] + [open(os.path.join(ROOT, 'include', inc), encoding='utf-8').read()
                             for inc in game_headers(base_prefix) if os.path.exists(os.path.join(ROOT, 'include', inc))]
    for name, nf in expand_levers(fn, expr_helpers(texts)):
        yield name, nf if prefix is None else prefix + PREFIX_SEP + nf


def _init(unit_name, metric_spec=None, weight=1000):
    global _engine, _unit, _metric, _weight, _scratch
    _engine = Engine(project=ROOT).__enter__()
    _unit = Unit(_engine, unit_name)
    if metric_spec:
        from metrics import Metric
        _metric, _weight = Metric(metric_spec), weight
        fd, _scratch = tempfile.mkstemp(suffix='.c', prefix='metric_')
        os.close(fd)


def _calls(rows, side):
    """The callees of the `bl` instructions on one side of a scored function."""
    out = set()
    for r in rows:
        ins = (r.get(side) or {}).get('instruction') or {}
        if ins.get('mnemonic') == 'bl':
            out.add(ins.get('formatted', '').split(None, 1)[-1].strip())
    return out


def _new_calls(rows, text):
    """Inline helpers defined in the variant's text that our function calls
    out of line and retail's does not call (a name retail's object spells
    differently is no reason to reject a variant)."""
    return {c for c in _calls(rows, 'ours') - _calls(rows, 'target')
            if re.search(r'\binline\b[^;{]*\b' + re.escape(c) + r'\s*\(', text)}


def _score(job):
    """The differing count, or with --metric, metric * weight + differing
    (None when the variant does not compile or loses the metric's anchor)."""
    name, text, src_path, func = job
    try:
        sc = _unit.score({src_path: text}, symbols=[func], rows=True)
        if not sc.get('score'):
            return name, None
        fn = sc['score']['functions'][0]
        differing = fn_differing(fn)
        if _metric is None or differing is None:
            return name, differing
        if _new_calls(fn.get('rows') or [], text):
            # The variant calls something retail's function does not: code
            # moved out of line (a block helper the inliner refused). What
            # is left for the metric to count wrong is not the function,
            # and the weight would rank it first (DrawPulledShapePrimitive:
            # 0 wrong FPR at 1040 differing). Instruction-count changes
            # alone are fine: a multi-round climb may pass through them.
            return name, None
        m = _metric(_engine, _unit.info, src_path, text, func, _scratch)
        return name, None if m is None else m * _weight + differing
    except Exception:  # a variant that does not compile, or an engine hiccup
        return name, None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('func')
    ap.add_argument('--rounds', type=int, default=1, help='beam rounds after the first')
    ap.add_argument('--always', action='store_true',
                    help='run the later rounds even when the first finds nothing below the base')
    ap.add_argument('--keep', type=int, default=8, help='best new candidates carried into each round')
    ap.add_argument('--per-kind', type=int, default=2, help='also carry the best N of each lever kind')
    ap.add_argument('--per-block', type=int, default=6,
                    help='also carry the best block helper of up to N statement runs whose helper changed the score')
    ap.add_argument('--workers', type=int, default=max(1, min(16, (os.cpu_count() or 2) - 2)))
    ap.add_argument('--recycle', type=int, default=50, help='variants a worker scores before a new worker, with a new engine, replaces it (0: never); bounds what each engine holds')
    ap.add_argument('--out')
    ap.add_argument('--source', help='start from this copy of the unit source instead of the file in src/')
    ap.add_argument('--block-max', type=int, default=BLOCK_MAX,
                    help='most statements the block lever moves into one helper (0 turns it off)')
    ap.add_argument('--metric', help='rank by a compiler-internal distance too (tools/oracle/metrics.py), '
                    "e.g. 'cut:before=TEXT|none=TEXT'")
    ap.add_argument('--equiv', action='store_true',
                    help='climb inside the equivalence class: keep only variants that pass tools/asm_equiv.py '
                         '(checked best first, at most --equiv-budget new checks a round, about 1 s each)')
    ap.add_argument('--equiv-budget', type=int, default=120)
    ap.add_argument('--vars', help='comma-separated variable names: keep only levers whose name mentions one '
                    '(declorder:x->k, commaorder:x/y, body:Helper:declorder:x->k, reuse:...), as realize.py does')
    ap.add_argument('--only', help='comma-separated lever kinds to try (e.g. twostep,inplace,earlyret,expand); '
                    'a lever inside a helper body counts by its own kind')
    ap.add_argument('--metric-weight', type=int, default=1000,
                    help='score = metric * weight + differing (default 1000: the metric first, differing breaks ties)')
    args = ap.parse_args()
    globals()['BLOCK_MAX'] = args.block_max
    only = set(args.only.split(',')) if args.only else None
    wanted = set(args.vars.split(',')) if args.vars else None
    unit_name = unit_of(args.func)
    with Engine(project=ROOT) as engine:
        unit = Unit(engine, unit_name)
        src_path = unit.info['source']
    text = open(args.source or os.path.join(ROOT, src_path), encoding='utf-8').read()
    globals()['UNIT_TEXT'] = text
    a, b = function_span(text, args.func)
    globals()['FUNC_SPAN'] = (a, b)
    base_fn = text[a:b]

    def assemble(f):
        prefix, fn_ = split_state(f)
        return (text[:a] if prefix is None else prefix) + fn_ + text[b:]
    out = args.out or os.path.join(ROOT, 'handoffs', 'sweeps', args.func + '.md')
    os.makedirs(os.path.dirname(out), exist_ok=True)

    # a worker's engine keeps every trace it loads (the wrong: metric loads one per variant) and has no unload, so
    # a worker that never exits grows to several GB; a new worker starts a new engine
    pool = mp.Pool(args.workers, initializer=_init, initargs=(unit_name, args.metric, args.metric_weight),
                   maxtasksperchild=args.recycle or None)
    t0 = time.time()

    def score_all(cands):
        jobs = [(n, assemble(f), src_path, args.func) for n, f in cands]
        return dict(pool.map(_score, jobs, chunksize=1))

    checked = {}
    eq_unit = None
    if args.equiv:
        from _env import asm_equivalent
        eq_engine = Engine(project=ROOT).__enter__()
        eq_unit = Unit(eq_engine, unit_name)

    def equiv_filter(ranked_):
        """The candidates that pass asm_equiv, best first; at most --equiv-budget new checks."""
        budget, out_ = args.equiv_budget, []
        for item in ranked_:
            f = item[2]
            if f not in checked:
                if budget == 0:
                    continue
                budget -= 1
                checked[f] = asm_equivalent(eq_unit, src_path, assemble(f), args.func)
            if checked[f]:
                out_.append(item)
        return out_

    base = score_all([('base', base_fn)])['base']
    print(f'{args.func}: base {base}', flush=True)
    seen = {base_fn}
    results = {('base',): (base, base_fn)}
    frontier = [(('base',), base_fn)]
    for rnd in range(args.rounds + 1):
        globals()['ROUND'] = rnd
        cands = []
        for path, fn in frontier:
            for lname, nf in all_levers(fn):
                if only and not any(k in only or k.split('-')[0] in only or k.split('+')[0] in only
                                    for k in re.split(r'[:|]', lname)):
                    continue
                if wanted and not wanted & set(re.split(r'[:|/,>\-]+', lname)):
                    continue
                if nf not in seen:
                    seen.add(nf)
                    cands.append((path + (lname,), nf))
        if not cands:
            break
        scores = score_all([('|'.join(p), f) for p, f in cands])
        for p, f in cands:
            s = scores['|'.join(p)]
            if s is not None:
                results[p] = (s, f)
        ranked = sorted(((s, p, f) for p, (s, f) in results.items() if p != ('base',)), key=lambda x: (x[0], len(x[1])))
        if args.equiv:
            ranked = equiv_filter(ranked)
        best = ranked[0][0] if ranked else None
        print(f'round {rnd}: {len(cands)} variants, best {best} ({time.time() - t0:.0f}s)', flush=True)
        # Save the round's best unit source now, so a gain survives a run that
        # is stopped before the report is written.
        if ranked and ranked[0][0] < base:
            best_path = os.path.splitext(out)[0] + f'.round{rnd}.best.c'
            with open(best_path, 'w', encoding='utf-8', newline='') as fh:
                fh.write(assemble(ranked[0][2]))
            print(f'  saved {best_path} ({" + ".join(ranked[0][1][1:])})', flush=True)
        # Every gain the bots' sweeps found was one lever; later rounds only paid
        # off after a first-round gain, so they run only then (unless --always).
        if rnd == 0 and not args.always and (best is None or best >= base):
            break
        # Keep the best few even when worse than the base: the fixes found by hand
        # took several steps whose middle scored worse (AwardRandomBonus: 20 -> 37 -> 0).
        newest = [(s, p, f) for s, p, f in ranked if len(p) == rnd + 2]
        frontier = [(p, f) for s, p, f in newest[:args.keep]]
        # ...and the best two of each lever kind, so a structural step (pair, load,
        # helper) whose first move scores badly still gets its follow-up moves.
        per_kind = {}
        for s_, p, f in newest:
            kind = p[-1].split(':')[0]
            if per_kind.get(kind, 0) < args.per_kind and (p, f) not in frontier:
                per_kind[kind] = per_kind.get(kind, 0) + 1
                frontier.append((p, f))
        # ...and the best block helper of each statement run among those that
        # changed the score: thousands of helpers tie it and would take the
        # block slots above, while the ones that move the allocator often score
        # worse alone until another step joins them (DrawResultsScreen's rolling
        # digit: 61 alone, 30 after unpair, against 28).
        runs = {}
        for s_, p, f in newest:
            step = p[-1]
            if step.startswith('block:') and s_ != results[p[:-1]][0]:
                runs.setdefault(step.split(':')[2].split('+')[0], (s_, p, f))
        for s_, p, f in sorted(runs.values(), key=lambda x: x[0])[:args.per_block]:
            if (p, f) not in frontier:
                frontier.append((p, f))
        if best == 0 or not frontier:
            break
    pool.close()

    # On a tie, a struct pair ranks ahead of the same pair as an array: the
    # struct names the fields and does not invent an indexable array.
    ranked = sorted(((s, p, f) for p, (s, f) in results.items() if p != ('base',)),
                    key=lambda x: (x[0], len(x[1]), any(step.startswith('pair:') for step in x[1])))
    if args.equiv:
        ranked = equiv_filter(ranked)
    shown_c = [(s, p, f) for s, p, f in ranked if s < base][:8]

    # The whole unit for each reported candidate: a helper or a type change can
    # change other functions (inlining decisions, pool constants).
    rep = json.load(open(os.path.join(ROOT, 'build/GKREB2/report.json'), encoding='utf-8'))
    names = [fn_['name'] for u in rep['units'] if u['name'] == unit_name for fn_ in u.get('functions', [])]
    collateral = {}
    if shown_c and names:
        with Engine(project=ROOT) as engine:
            unit = Unit(engine, unit_name)

            def unit_scores(t):
                sc = unit.score({src_path: t}, symbols=names, rows=True)
                return {x['name']: fn_differing(x) for x in (sc.get('score') or {}).get('functions', [])}
            base_all = unit_scores(text)
            for s, p, f in shown_c:
                cand = unit_scores(assemble(f))
                collateral[p] = [f'{n} {base_all.get(n)} -> {cand.get(n)}' for n in names
                                 if n != args.func and cand.get(n) != base_all.get(n)]
    with open(out, 'w', encoding='utf-8', newline='\n') as fh:
        fh.write(f'# lever_sweep: {args.func}\n\n')
        label = 'score' if args.metric else 'differing'
        fh.write(f'Unit {unit_name}, base {label} {base}, {len(results) - 1} variants scored, '
                 f'{time.time() - t0:.0f}s. Lower is better; 0 is byte-identical. Every candidate needs a '
                 'semantic check before it lands.\n\n')
        if args.equiv:
            fh.write('Only variants that pass tools/asm_equiv.py are kept (--equiv).\n\n')
        if args.metric:
            fh.write(f'Score = metric * {args.metric_weight} + differing, metric `{args.metric}` '
                     '(tools/oracle/metrics.py).\n\n')
        shown = 0
        for s, p, f in ranked:
            if s >= base or shown >= 8:
                break
            shown += 1
            prefix, fn_ = split_state(f)
            if prefix is None:
                diff = ''.join(difflib.unified_diff(base_fn.splitlines(True), fn_.splitlines(True), n=1))
            else:
                diff = ''
                m = re.search(r'/\* lever_sweep: edited copy of (\S+) \*/\n(.*?)/\* lever_sweep: end of copy \*/\n',
                              prefix, re.S)
                if m:  # a pasted header: diff it against the header file, then drop it
                    hdr_old = open(os.path.join(ROOT, 'include', m.group(1)), encoding='utf-8').read()
                    diff += ''.join(difflib.unified_diff(hdr_old.splitlines(True), m.group(2).splitlines(True),
                                                         'include/' + m.group(1), 'include/' + m.group(1), n=1))
                    prefix = prefix[:m.start()] + prefix[m.end():]
                diff += ''.join(difflib.unified_diff((text[:a] + base_fn).splitlines(True),
                                                     (prefix + fn_).splitlines(True), n=1))
            fh.write(f'## {label} {s}: {" + ".join(p[1:])}\n\n')
            if prefix is not None and '/* lever_sweep: edited copy of' in f:
                fh.write(SHARED_NOTE + '\n\n')
            if collateral.get(p):
                fh.write('Other functions in the unit change: ' + '; '.join(collateral[p]) + '\n\n')
            fh.write(f'```diff\n{diff}```\n\n')
        if not shown:
            ties = sum(1 for s, p, f in ranked if s == base)
            fh.write(f'No variant scored below the base ({ties} tied it).\n')
    print(f'wrote {os.path.relpath(out, ROOT)}', flush=True)


if __name__ == '__main__':
    main()
