#!/usr/bin/env python3
"""Build docs/retype_list.md: every global whose declarations disagree,
with a proposed correct type and the rule/evidence behind it.

The list is a work queue for mechanical retyping (see docs/retype_list.md
for the procedure). Regenerate after each batch:

    python tools/build_retype_list.py

Columns: name, section, size, dtk_hint, proposed_type, confidence, rule,
current_declarations (type xN @file; ...), matching_files (Object(Matching)
files that declare or use it - these need the flip-to-NonMatching check).
"""
import collections
import os
import re
import sys

sys.path.insert(0, os.path.dirname(__file__))
from scan_mistypes import load_sources, iter_top_level_decls, norm  # noqa: E402

WORD_TYPES = {'s32', 'u32', 'int', 'f32', 'BOOL'}
BYTEISH = {'u8', 's8', 'char', 'void *', 'u8 *', 'const u8', 'const char'}


def load_symbols():
    syms = {}
    for line in open('config/GKREB2/symbols.txt', encoding='utf-8'):
        m = re.match(r'(\S+) = (\.\w+):0x([0-9A-Fa-f]+);', line)
        if m:
            size = re.search(r'size:0x([0-9A-Fa-f]+)', line)
            data = re.search(r'data:(\S+)', line)
            syms[m.group(1)] = (m.group(2), size.group(1) if size else '', data.group(1) if data else '')
    return syms


def matching_files():
    out = set()
    for m in re.finditer(r'Object\(Matching, "([^"]+)"', open('configure.py', encoding='utf-8').read()):
        out.add('src/' + m.group(1))
    return out


PRIMITIVE = {'u8', 's8', 'char', 'u16', 's16', 'u32', 's32', 'int', 'void *', 'u8 *'}
PLACEHOLDER_FILES =re.compile(r'OSInternalStateGap|DolphinRuntimeState|PersistentGameState')


def is_placeholder(path, typ):
    """A byte-array definition in one of the gap-claiming storage files is a
    size-only placeholder, not evidence of the real type."""
    return bool(PLACEHOLDER_FILES.search(path)) and strip_const(typ.replace(' []', '')) in ('u8', 's8', 'char')


def strip_const(t):
    return re.sub(r'\bconst\s+', '', t).strip()


def propose(name, decls, sym):
    """decls: {type_key: [(file, is_def)]} -> (proposed, confidence, rule)."""
    section, size, hint = sym
    ro = section in ('.sdata2', '.rodata')
    defs = [t for t, w in decls.items() if any(d for _, d in w)]
    types = list(decls)
    # R2: const-only disagreement
    if len({strip_const(t) for t in types}) == 1:
        base = strip_const(types[0])
        return (('const ' + base) if ro else base), 'high', f'const-only difference; {section} is {"read-only" if ro else "writable"}'
    # R1: a real (non-placeholder) definition exists - every extern matches it
    real_defs = [t for t in defs if not all(is_placeholder(f, t) for f, d in decls[t] if d)]
    if len(real_defs) == 1:
        d = real_defs[0]
        prim = strip_const(d.replace(' []', '')) in PRIMITIVE
        string_def = strip_const(d) in ('char []',) and hint == 'string'
        if prim and not string_def:
            # dtk-shaped definition (u32[]/void*[]/u8[]...): if users agree on
            # one richer type, that's the real type and the definition changes
            richer = [t for t in types if t != d and strip_const(t.replace(' []', '')) not in PRIMITIVE]
            if len(richer) == 1:
                return richer[0], 'medium', f'dtk-shaped {d} definition; users agree on {richer[0]}'
            if len(richer) > 1:
                return '?', 'investigate', f'dtk-shaped {d} definition; users disagree ({", ".join(richer)})'
            other_prims = [t for t in types if t != d and strip_const(t.replace(' []', '')) not in ('u8', 's8', 'char', 'void *', 'u8 *')]
            if other_prims:
                return '?', 'investigate', f'dtk-shaped {d} definition vs users {", ".join(other_prims)}: check access widths'
        return d, 'high', 'matches the existing definition'
    # R1b: the definition is a gap-claim byte placeholder - use the most
    # specific type its users declare
    if defs and not real_defs:
        users = collections.Counter()
        for t, w in decls.items():
            if t not in defs:
                users[t] += len(w)
        specific = [t for t in users if strip_const(t.replace(' []', '')) not in BYTEISH]
        # users split between pointers and integers: the object holds a
        # pointer (integer declarations are pointers stored as ints)
        ptr_users = [t for t in users if t.endswith('*')]
        int_users = [t for t in users if strip_const(t) in WORD_TYPES]
        if ptr_users and int_users:
            typed = [t for t in ptr_users if strip_const(t) not in ('void *', 'u8 *')]
            if len(set(typed)) > 1:
                return '?', 'investigate', f'users declare several pointer types ({", ".join(sorted(set(typed)))}) and integers'
            t = typed[0] if typed else ('u8 *' if 'u8 *' in users else 'void *')
            split = '; split the slot (step 3)' if size == '8' else ''
            return t, 'medium', (f'users split: {sum(users[x] for x in ptr_users)} pointer and '
                                 f'{sum(users[x] for x in int_users)} integer ({", ".join(sorted(set(int_users)))}) '
                                 f'declarations; it holds a pointer, so fix the integer users too{split}')
        if len(specific) == 1:
            t = specific[0]
            four = t.endswith('*') or strip_const(t) in WORD_TYPES
            if four and size == '8':
                return t, 'medium', 'placeholder u8[8] gap slot holding one 4-byte value; split the slot (step 3)'
            if four and size not in ('', '4'):
                return '?', 'investigate', \
                    f'gap-filler u8[] definition is 0x{size} bytes ({section}) but users declare a 4-byte {t}'
            return t, 'high' if size == '4' else 'medium', \
                'placeholder u8[] definition; the one specific type its users declare'
        if not specific and set(users) <= {'void *', 'u8 *'}:
            if size == '8':
                return 'void *', 'medium', 'placeholder u8[8] gap slot; users only ever use it as a pointer; split the slot (step 3)'
            return 'void *', 'medium', 'placeholder u8[] definition; users only ever use it as a pointer'
    # R3: void* vs one typed pointer
    ptrs = [t for t in types if t.endswith('*') and strip_const(t) not in ('void *', 'u8 *')]
    if len(ptrs) == 1 and all(strip_const(t) in ('void *', 'u8 *', 'u8 []', 's32', 'u32') or t == ptrs[0] for t in types):
        return ptrs[0], 'medium', 'the one typed pointer among void*/u8*/int declarations'
    # R4: all non-byte extern declarations agree on one real type
    real = collections.Counter()
    for t, w in decls.items():
        if strip_const(t.replace(' []', '')) not in BYTEISH:
            real[t] += len(w)
    if len(real) == 1:
        t = next(iter(real))
        return t, 'medium', 'only non-byte declared type (others are u8[]/void*)'
    # dtk float hint
    if hint in ('float', 'double') and any(strip_const(t) in ('f32', 'f64') for t in types):
        want = 'f32' if hint == 'float' else 'f64'
        return (('const ' + want) if ro else want), 'medium', f'dtk data:{hint}'
    return '?', 'investigate', 'types genuinely conflict; check every access width in disasm'


def bytearray_rows(files, decls, syms, mfiles):
    """Globals every declaration agrees are u8[]/char[], but whose uses are
    mostly casts to one other type."""
    from scan_mistypes import CAST_RE, BYTE_TYPES
    cand = {n for n, d in decls.items() if len(d) == 1 and strip_const(next(iter(d))) in ('u8 []', 's8 []', 'char []')}
    if not cand:
        return []
    use_re = re.compile(r'\b(' + '|'.join(map(re.escape, cand)) + r')\b')
    cast_tail = re.compile(CAST_RE + r'\s*\(*\s*(?:\(\s*u8\s*\*\s*\)\s*)?&?\s*$')
    casts = collections.defaultdict(collections.Counter)
    plain = collections.Counter()
    for p, t in files.items():
        if p.startswith(('src/zlib/', 'include/zlib')):
            continue
        for m in use_re.finditer(t):
            cm = cast_tail.search(t, max(0, m.start() - 60), m.start())
            ct = norm(cm.group(1)) if cm else ''
            if cm and ct.rstrip(' *') not in BYTE_TYPES and ct not in ('void *', 'const void *'):
                casts[m.group(1)][ct] += 1
            else:
                plain[m.group(1)] += 1
    rows = []
    for n in cand:
        c = casts[n]
        tot = sum(c.values())
        if tot < 2 or tot * 10 < 6 * (tot + plain[n]):
            continue
        top, k = c.most_common(1)[0]
        if k * 10 < 8 * tot:
            if tot >= 4:
                d = decls[n]
                cur = '; '.join(f'{t} x{len(w)} @{w[0][0]}' for t, w in d.items())
                sym = syms.get(n, ('?', '', ''))
                rows.append((n, sym[0], sym[1], sym[2], '? (struct)', 'investigate',
                             f'declared u8[] but used as a struct: casts {dict(c.most_common(4))}', cur, '', d))
            continue
        elem = top[:-1].strip() if top.endswith('*') else top
        d = decls[n]
        cur = '; '.join(f'{t} x{len(w)} @{w[0][0]}' for t, w in d.items())
        users = {p for w in d.values() for p, _ in w}
        mf = ','.join(sorted(u.replace('src/', '') for u in users if u in mfiles))
        sym = syms.get(n, ('?', '', ''))
        rows.append((n, sym[0], sym[1], sym[2], elem + ' []', 'medium',
                     f'declared u8[] but {k}/{tot + plain[n]} uses cast to {top}', cur, mf, d))
    return rows


INSTRUCTIONS = '''# Retype list

Generated by `python tools/build_retype_list.py` - do not edit by hand.
Every entry is a global variable declared with the wrong type somewhere.
Your job is to make each one declared **once**, in a header, with the type
in the **Declare as** column, and to make every file use that declaration.
Finished entries disappear the next time the list is regenerated.

## How the build fits together

Read this once; everything below depends on it.

- `orig/GKREB2/` is the retail game. Never modify it.
- `config/GKREB2/splits.txt` says which address range of the retail DOL
  each source file owns; `config/GKREB2/symbols.txt` names every symbol and
  gives its address and size. When either changes, run
  `rm build/GKREB2/config.json` so the next `ninja` re-splits.
- The split produces `build/GKREB2/obj/<path>.o`: the **retail** code and
  data for each file, cut out of the DOL. These are the targets we compare
  against. Never edit or delete them.
- `ninja all_source` compiles every `src/<path>.c` to
  `build/GKREB2/src/<path>.o`: **our** object. Compiling does not link.
- `configure.py` marks each file `Matching` or `NonMatching`. The linker
  builds `build/GKREB2/main.elf` (then `main.dol`) from our
  `build/GKREB2/src/<path>.o` for Matching files and from the retail
  `build/GKREB2/obj/<path>.o` for NonMatching ones. So an edit to a
  NonMatching file can never change the DOL; an edit to a Matching file
  changes it unless the compiled bytes are identical.
- `ninja build/GKREB2/ok` links and checks `main.dol` against
  `config/GKREB2/build.sha1`. It passes only when it prints
  `main.dol: OK`. "ninja: no work to do" is **not** a pass: the check did
  not run. So always delete the outputs first to force a fresh link and
  check: `rm -f build/GKREB2/main.elf build/GKREB2/main.dol build/GKREB2/ok`.
- `ninja build/GKREB2/report.json` compares each of our objects with its
  retail object and records per-function match percentages;
  `tools/report_diff.py` compares two reports. These percentages are
  about our objects only. For a NonMatching file they can go up or down
  while `main.dol` stays identical (the link uses the retail object) -
  that is expected, not a contradiction.
- Nothing under `build/` is committed. Only `src/`, `include/`,
  `config/`, `configure.py`, `tools/` and `docs/` are.
- **Always pass a timeout** on every shell command (your bash tool has no
  default and will wait forever): 900 seconds for `ninja` builds and
  `python tools/build_retype_list.py`, 60 seconds for anything else. If a
  command times out, it was the wrong command - narrow it, do not retry
  it with a longer timeout.
- **Never search the whole repo.** `orig/`, `build/`, `.git/` and
  `.claude/` hold gigabytes; a recursive grep over them runs for an hour.
  Search only `src/`, `include/`, `tools/`, `config/` and `configure.py`
  (e.g. `grep -rn NAME src include`). To see how a ninja target is built,
  read `build.ninja` (`grep -n "build/GKREB2/ok" build.ninja` style
  lookups), not the tools' source.

## How to do one task

Always take **Task 1** (the first task below). Do exactly one task per commit.

1. **Save a baseline.**
   `ninja build/GKREB2/report.json` then copy `build/GKREB2/report.json` to
   `baseline.json` in your scratch directory.
2. **Add the declaration to the header** named in the task (create the file
   with a normal include guard and `#include <dolphin/types.h>` if it does
   not exist). Paste the **Declare as** line exactly. If the type is a struct
   or typedef, also `#include` the header the task names for it.
3. **Edit every file listed for the global:**
   - Delete its local `extern ...;` line (and any comment that belongs only
     to that line), and add `#include "<the header>"` next to the file's
     other includes if it is not there already.
   - If the file holds the **definition** (marked *definition*), change
     only the type in that line so it matches **Declare as** (drop `extern`,
     keep the size/initializer). If the initializer no longer compiles or
     would need different values, stop and skip the task (see below).
   - **Gap files** (`src/game/OSInternalStateGap*.c`) hold storage only.
     Never create or include a header named after one; each has a poison
     header that fails the build. When the rule says **split the slot**,
     the definition `u8 lbl_X[0x8];` becomes two lines, the higher address
     first (the file is in reverse address order):
     `u8 lbl_<X+4>[0x4];` then `<type> lbl_X;`. In
     `config/GKREB2/symbols.txt`, change `lbl_X`'s `size:0x8` to
     `size:0x4` and add a line under it:
     `lbl_<X+4> = .sbss:0x<X+4>; // type:object size:0x4 data:4byte`.
     Add `#include "<the header>"` to the gap file so the type is visible,
     and `rm build/GKREB2/config.json` before rebuilding.
   - **Text is `char`.** If the global holds strings (pointers to text, or
     the text itself), declare it with `char *` / `char[]` even when the
     task says `u8`; Shift-JIS game text stays `char` too.
   - Remove casts that only existed to undo the old type, e.g.
     `(TexturedRect *) lbl_X` -> `lbl_X`, `(void *) lbl_Y` -> `lbl_Y`.
     Never change what an expression computes. If a use only makes sense
     with a different type, stop and skip the task.
   - **Use real fields, never byte offsets.** If the type is a struct, no
     use may stay as `*(T *) ((u8 *) &G + 0x10)` or `((u8 *) &G)[0x10]`.
     Run `python tools/fieldify_offsets.py <header> <StructType> <G> --apply`
     to convert every access that lands on a named field, then fix the rest
     by hand: indexed arithmetic like `(u8 *) &G + i * 0x40 + 0x6F4` becomes
     `&G.array[i]`, and a local `u8 *base = (u8 *) &G;` becomes
     `StructType *rs = &G;` with `rs->field` uses. If the tool lists an
     offset as "unmapped", the struct is missing a field: stop and skip the
     task, naming the offset, access width and the file that uses it.
   - Local `base` pointers matter for codegen: when a function keeps the
     struct's address in a register, write `StructType *rs = &G;` and use
     `rs->`; otherwise use `G.field` directly. Try both if a Matching
     function stops matching.
4. **Build and check:**
   ```
   ninja all_source
   ninja build/GKREB2/report.json
   python tools/report_diff.py <scratch>/baseline.json build/GKREB2/report.json
   rm -f build/GKREB2/main.elf build/GKREB2/main.dol build/GKREB2/ok
   ninja build/GKREB2/ok
   python tools/sync_match_percentages.py --apply
   ```
   - `ninja all_source` must succeed.
   - Match percentages may go down; that is allowed. Copy the
     `REGRESSED`/`IMPROVED` lines into the commit message.
   - `ninja build/GKREB2/ok` must print `main.dol: OK`. If it fails, a file
     in the task's **Matching files** changed: change that file's line in
     `configure.py` from `Object(Matching, "...")` to
     `Object(NonMatching, "...")` (no comment), rebuild, and say so in the
     commit message. Never add a cast, a second declaration or `volatile`
     to avoid this.
5. **Check your own diff** (`git diff`) before committing. Every line you
   touched must follow these rules:
   - no cast left that only undid the old type;
   - no second declaration, and no block-scope or `M2C_UNK` declaration, of
     anything you declared in the header;
   - every comment next to your change is still true. Delete comments that
     only point at the old placeholder or describe how something was
     found; keep facts about the program. Comments may use UTF-8 (e.g.
     Japanese names); Shift-JIS game data in strings is written as `\\xNN`
     escapes;
   - a float constant you touch in `.sdata2`/`.rodata` is
     `extern const f32 kName;`, named for its role, or for its value
     (`kOnePointFive`) when the role is unknown, via
     `python tools/rename_symbols.py`.
6. **Commit** only the files you touched, by path:
   `git commit -m "Retype <globals>: <old> -> <new>" -- <files>`
   then `python tools/build_retype_list.py` and commit `docs/retype_list.md`.

## Skipping a task

If a step above says stop, undo your edits (`git checkout -- <files>`),
add the global's name to `docs/retype_skip.txt` (one per line) with a short
reason, commit that file, and regenerate the list. Skipped globals move to
the "Needs investigation" section.

## Rules

- Do not reformat code, or fix other things you notice.
- **Name what you can identify - this is required, not optional.** If you
  can write a comment saying what an `lbl_` object is (who allocates and
  frees it, what it holds, which screen or subsystem uses it), you can name
  it: rename it in the same task with
  `python tools/rename_symbols.py lbl_X=g_realName` (globals `g_`, read-only
  tables `k`), then `rm build/GKREB2/config.json` before rebuilding. For
  example, a pointer allocated by MaybeInitBottleCapState and freed by
  ExitBottleCapState is `g_bottleCapState`. Keep `lbl_` only when you
  genuinely cannot say what it is.
- **No partial structs.** Only give a global a struct type when every
  access in every file becomes a field access (`p->field`,
  `p->records[i].field`). If some users would still need
  `(u8 *) global + offset`, either add the missing fields (sized and
  placed from the real access widths) or keep the plain pointer type and
  skip the struct. A struct that forces new `(u8 *)` casts is wrong.
- **A Matching function that drops below 100% is a bug in your change**,
  not an acceptable regression - usually a misplaced struct field or a
  wrong type. Find it before committing with
  `python tools/elfutil.py diff build/GKREB2/obj/<path>.o build/GKREB2/src/<path>.o <function>`. Only NonMatching functions may regress.
- Write commit messages and comments in plain, neutral language.
- Worked example of the expected result: `g_renderState` (commits after
  fd9491d4) - every use is `g_renderState.field` or `rs->array[i].field`,
  with record types like `TevStageRecord` in the header.
- Do not touch globals in the "Needs investigation" section.
- Other sessions may be working in this checkout: never `git stash`, never
  `git add -A`, always commit by explicit path.
'''


def type_home(typ, files):
    """Where the element type of `typ` is defined: None for built-ins,
    an include/ path, or ('src', path) when only a .c file defines it."""
    base = re.sub(r'\b(const|volatile|struct)\b|\[\]|\*', ' ', typ).split()
    if not base:
        return None
    name = base[-1]
    if name in ('u8', 's8', 'u16', 's16', 'u32', 's32', 'u64', 's64', 'f32', 'f64', 'char', 'int',
                'void', 'BOOL', 'uInt', 'uLong', 'long', 'short', 'float', 'double', 'unsigned', 'signed'):
        return None
    pat = re.compile(r'(\}\s*%s\s*;|struct\s+%s\s*\{|typedef\s+[^;]*\b%s\s*;)' % ((re.escape(name),) * 3))
    for p, t in files.items():
        if p.startswith('include/') and pat.search(t):
            return p
    for p, t in files.items():
        if p.startswith('src/') and pat.search(t):
            return ('src', p)
    return '?'


AGGREGATE_FILES = re.compile(r'Cluster|/sweep/|/sweep_data/')


def header_for(d, home=None, prop=None):
    """The one header that should own the declaration."""
    for w in d.values():
        for p, _ in w:
            if p.startswith('include/'):
                return p
    # a single pointer to a game struct (a state/manager instance) belongs
    # with its type; data tables stay with the code that uses them
    if (isinstance(home, str) and home.startswith('include/game/') and not AGGREGATE_FILES.search(home)
            and prop is not None and prop.rstrip().endswith('*')):
        return home
    users = collections.Counter()
    for w in d.values():
        for p, is_def in w:
            if is_def and not PLACEHOLDER_FILES.search(p):
                return 'include/' + p[len('src/'):-2] + '.h'
            if not is_def and p.startswith('src/'):
                users[p] += 1
    # Defined only in a gap-filler storage file (or not at all): the header
    # belongs to what the global is for, so use its main user's header -
    # never a header named after a placeholder file.
    # prefer a real subsystem file over a fused handler cluster or sweep file
    if users:
        ranked = sorted(users.items(), key=lambda kv: (bool(AGGREGATE_FILES.search(kv[0])), -kv[1], kv[0]))
        return 'include/' + ranked[0][0][len('src/'):-2] + '.h'
    return 'include/game/SharedConstants.h'


def extern_line(name, typ):
    arr = typ.endswith('[]')
    t = typ[:-2].strip() if arr else typ
    if t.endswith('*'):
        return f'extern {t}{name}{"[]" if arr else ""};'
    return f'extern {t} {name}{"[]" if arr else ""};'


def load_skips():
    try:
        out = {}
        for line in open('docs/retype_skip.txt', encoding='utf-8'):
            if line.strip() and not line.startswith('#'):
                n, _, why = line.strip().partition(' ')
                out[n] = why.strip() or 'skipped'
        return out
    except FileNotFoundError:
        return {}


def write_markdown(rows, files):
    skips = load_skips()
    tasks, investigate = [], []
    by_header = collections.defaultdict(list)
    for r in rows:
        name, section, size, hint, prop, conf, rule, cur, mf, d = r
        if name in skips:
            investigate.append((name, f'skipped: {skips[name]}', cur))
            continue
        if conf == 'investigate' or prop.startswith('?'):
            investigate.append((name, rule, cur))
            continue
        home = type_home(prop, files)
        if home == '?':
            investigate.append((name, f'type {prop} not found in any header; {rule}', cur))
            continue
        row = dict(name=name, prop=prop, rule=rule, mf=mf, d=d, header=header_for(d, home, prop), home=home)
        if conf == 'high' and not isinstance(home, tuple):
            by_header[row['header']].append(row)
        else:
            tasks.append([row])
    for hdr in sorted(by_header):
        group = sorted(by_header[hdr], key=lambda x: x['name'])
        for i in range(0, len(group), 20):
            tasks.append(group[i:i + 20])
    # batched high-confidence tasks first, then single ones
    tasks.sort(key=lambda t: (len(t) == 1 and t[0]['rule'] != 'matches the existing definition', t[0]['header']))

    out = [INSTRUCTIONS, f'## Tasks ({len(tasks)} remaining)\n']
    for n, task in enumerate(tasks, 1):
        hdr = task[0]['header']
        title = task[0]['name'] if len(task) == 1 else f'{len(task)} globals'
        out.append(f'### Task {n}: {title}\n')
        out.append(f'- **Header:** `{hdr}`')
        homes = sorted({t['home'] for t in task if isinstance(t['home'], str)} - {hdr})
        if homes:
            out.append('- **Also include in the header:** ' + ', '.join(f'`{h}`' for h in homes))
        moves = [t for t in task if isinstance(t['home'], tuple)]
        for t in moves:
            out.append(f'- **First:** move the definition of type `{t["prop"].replace(" []", "")}` out of '
                       f'`{t["home"][1]}` into `{hdr}` (it is currently only defined in that .c file).')
        mfs = sorted({m for t in task for m in t['mf'].split(',') if m})
        if mfs:
            out.append('- **Matching files:** ' + ', '.join(f'`{m}`' for m in mfs))
        if len(task) == 1:
            out.append(f'- **Why:** {task[0]["rule"]}')
        out.append('')
        out.append('| Global | Declare as | Files to edit (current type) |')
        out.append('|---|---|---|')
        for t in task:
            edits = []
            for typ, w in sorted(t['d'].items()):
                for p, is_def in w:
                    if p == t['header']:
                        continue
                    edits.append(f'`{p}` ({typ}{", *definition*" if is_def else ""})')
            out.append(f'| `{t["name"]}` | `{extern_line(t["name"], t["prop"])}` | ' + '<br>'.join(edits) + ' |')
        out.append('')
    out.append(f'## Needs investigation ({len(investigate)}) - do not touch\n')
    out.append('| Global | Why | Current declarations |')
    out.append('|---|---|---|')
    for name, why, cur in sorted(investigate):
        out.append(f'| `{name}` | {why.replace("|", "/")} | {cur.replace("|", "/")} |')
    os.makedirs('docs', exist_ok=True)
    open('docs/retype_list.md', 'w', encoding='utf-8', newline='\n').write('\n'.join(out) + '\n')


def main():
    files = load_sources()
    syms = load_symbols()
    mfiles = matching_files()
    decls = collections.defaultdict(lambda: collections.defaultdict(list))
    for p, t in files.items():
        if p.startswith(('src/zlib/', 'include/zlib')):
            continue  # verbatim upstream source; `local` file-statics aren't globals
        for is_extern, typ, name, is_array, is_def in iter_top_level_decls(t):
            decls[name][typ + (' []' if is_array else '')].append((p, is_def))
    rows = []
    for name, d in decls.items():
        if len(d) < 2:
            continue
        sym = syms.get(name, ('?', '', ''))
        prop, conf, rule = propose(name, d, sym)
        ndefs = sum(1 for w in d.values() for _, is_def in w if is_def)
        if ndefs > 1:
            conf, rule = 'investigate', f'DEFINED {ndefs}x - decide which file owns it first; proposed {prop} ({rule})'
        cur = '; '.join(f'{t} x{len(w)} @{w[0][0]}{" (def)" if any(x for _, x in w) else ""}'
                        for t, w in sorted(d.items(), key=lambda kv: -len(kv[1])))
        users = {p for w in d.values() for p, _ in w}
        mf = ','.join(sorted(u.replace('src/', '') for u in users if u in mfiles))
        rows.append((name, sym[0], sym[1], sym[2], prop, conf, rule, cur, mf, d))
    rows += bytearray_rows(files, decls, syms, mfiles)
    order = {'high': 0, 'medium': 1, 'investigate': 2}
    rows.sort(key=lambda r: (order[r[5]], r[0]))
    write_markdown(rows, files)
    c = collections.Counter(r[5] for r in rows)
    print(f'{len(rows)} globals -> docs/retype_list.md  ({dict(c)})')

if __name__ == '__main__':
    main()
