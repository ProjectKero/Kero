#!/usr/bin/env python3
"""Build docs/struct_list.md: unmodeled objects that code reaches only
through raw byte offsets, with every access gathered into a proposed layout.

An "object" is identified by where the pointer comes from:
  - a global declared void*/u8*/u8[] (e.g. g_levelData) - every raw access
    through it, through a parameter its callers pass it into, or through a
    local copied from either;
  - otherwise a `void *` parameter of one function (callers disagree or pass
    nothing identifiable).
For each object the doc lists every (offset, access type) with use counts,
width conflicts, and an example site, plus the allocation size when a
`G = GameHeapAlloc(N)` is visible. Objects already covered by
docs/param_type_list.md (an existing struct fits) are excluded.

    python tools/build_struct_list.py
"""
import collections
import os
import re
import sys

sys.path.insert(0, os.path.dirname(__file__))
from scan_mistypes import function_bodies, load_sources, iter_top_level_decls  # noqa: E402
from build_param_type_list import accesses, norm, SCALARS  # noqa: E402
from worklist_build_primer import BUILD_PRIMER  # noqa: E402

SKIP_DIRS = ('src/musyx', 'src/zlib', 'src/MSL', 'src/TRK', 'src/dolphin', 'src/OdemuExi2')
WIDTH = dict(SCALARS)


def width(t):
    return 4 if t.endswith('*') else WIDTH.get(t, 0)


def split_args(s, i):
    depth, cur, out, j = 1, i, [], i
    while j < len(s) and depth:
        c = s[j]
        if c in '([':
            depth += 1
        elif c in ')]':
            depth -= 1
            if not depth:
                out.append(s[cur:j].strip())
        elif c == ',' and depth == 1:
            out.append(s[cur:j].strip()); cur = j + 1
        j += 1
    return out


def tier(obj, offs):
    """'mechanical' when the table alone determines the struct: a
    single-function parameter (shared globals need design), one width and
    one kind (float vs integer vs pointer) per offset, no overlapping
    accesses, and no arrays hiding in the offsets (fixed-stride runs, or
    runs of consecutive same-type words like a Vec/Mtx)."""
    if '(' not in obj:
        return 'design'
    def kind(t):
        return 'ptr' if t.endswith('*') else 'float' if t in ('f32', 'f64') else 'int'
    spans = sorted((off, width(c.most_common(1)[0][0])) for off, c in offs.items())
    if any(len({width(t) for t in c}) > 1 or len({kind(t) for t in c}) > 1 for c in offs.values()):
        return 'design'
    run, prev = 1, None
    for off in sorted(offs):
        t = offs[off].most_common(1)[0][0]
        cur = (t, width(t))
        run = run + 1 if prev and prev[0] == cur and prev[1] + cur[1] == off else 1
        if run >= 6:
            return 'design'
        prev = (cur, off)
    if any(a + w > b for (a, w), (b, _) in zip(spans, spans[1:])):
        return 'design'
    if len(offs) > 40 or max(o for o in offs) > 0x400:
        return 'design'
    gaps = [b - a for (a, _), (b, _) in zip(spans, spans[1:])]
    if any(gaps[i] == gaps[i + 1] == gaps[i + 2] and gaps[i] > 8 for i in range(len(gaps) - 2)):
        return 'design'
    return 'mechanical'


def main():
    files = load_sources()
    gtypes = {}
    for p, t in files.items():
        for _, typ, name, is_array, _ in iter_top_level_decls(t):
            gtypes.setdefault(name, norm(typ) + ('[]' if is_array else ''))
    untyped_globals = {g for g, t in gtypes.items() if t in ('void*', 'u8*', 'u8[]')}

    funcs = []  # (path, name, params[(type,name)], body)
    for p, t in files.items():
        if p.endswith('.c') and not p.startswith(SKIP_DIRS):
            for fname, params, body in function_bodies(t):
                plist = []
                for prm in params.split(','):
                    m = re.match(r'\s*(.*?[\s\*])(\w+)\s*$', prm)
                    plist.append((norm(m.group(1)), m.group(2)) if m else ('?', '?'))
                funcs.append((p, fname, plist, body))
    by_name = {f[1]: f for f in funcs}

    # which global does each (function, param index) receive?
    param_src = collections.defaultdict(collections.Counter)
    # a global the object is stored in, seen only through a caller's local copy
    # (`void *ctx = g_x; Update(ctx);`) - reported as a hint, not used as the key
    stored_in = collections.defaultdict(collections.Counter)
    call_re = re.compile(r'\b([A-Za-z_]\w*)\s*\(')
    for p, fname, plist, body in funcs:
        copies = {m.group(1): m.group(2) for m in
                  re.finditer(r'\b(\w+)\s*=\s*(?:\((?:void|u8)\s*\*\)\s*)?(\w+)\s*;', body) if m.group(2) in untyped_globals}
        for m in call_re.finditer(body):
            callee = by_name.get(m.group(1))
            if not callee:
                continue
            for k, a in enumerate(split_args(body, m.end())):
                a = re.sub(r'^\((?:void|u8)\s*\*\)\s*', '', a).strip()
                a = re.sub(r'^&\s*', '', a)
                if k < len(callee[2]) and a in untyped_globals:
                    param_src[(callee[1], k)][a] += 1
                elif k < len(callee[2]) and a in copies:
                    stored_in[f'{callee[1]}({callee[2][k][1]})'][copies[a]] += 1

    objects = collections.defaultdict(lambda: collections.defaultdict(collections.Counter))
    sites = collections.defaultdict(dict)
    alloc = {}
    for p, fname, plist, body in funcs:
        names = {}
        for k, (ty, pn) in enumerate(plist):
            if ty in ('void*', 'u8*'):
                src = param_src.get((fname, k))
                names[pn] = src.most_common(1)[0][0] if src and len(src) == 1 else f'{fname}({pn})'
        for g in {w for w in re.findall(r'[A-Za-z_]\w*', body) if w in untyped_globals}:
            names[g] = g
        # locals copied from a tracked name: `x = name;` / `x = (u8 *) name;`
        for m in re.finditer(r'\b(\w+)\s*=\s*(?:\((?:void|u8)\s*\*\)\s*)?(\w+)\s*;', body):
            if m.group(2) in names and m.group(1) not in names:
                names[m.group(1)] = names[m.group(2)]
        for m in re.finditer(r'\b(\w+)\s*=\s*(?:\([\w ]*\*\)\s*)?GameHeapAlloc\((0x[0-9A-Fa-f]+|\d+)\)', body):
            if m.group(1) in untyped_globals:
                alloc[m.group(1)] = int(m.group(2), 0)
        for b, ty, off in accesses(body):
            obj = names.get(b)
            if obj:
                objects[obj][off][ty] += 1
                sites[obj].setdefault((off, ty), f'{p}:{fname}')

    typed = set()
    if os.path.exists('docs/param_type_list.md'):
        typed = set(re.findall(r'^### Task \d+: (\w+)', open('docs/param_type_list.md', encoding='utf-8').read(), re.M))

    rows = []
    for obj, offs in objects.items():
        if '(' in obj and obj.split('(')[0] in typed:
            continue
        n = sum(sum(c.values()) for c in offs.values())
        if len(offs) < 3:
            continue
        users = {s.split(':')[0] for s in sites[obj].values()}
        rows.append((n, obj, offs, users, tier(obj, offs)))
    rows.sort(key=lambda r: -r[0])
    write_markdown(rows, sites, alloc, gtypes, relations(rows, files), stored_in)


INSTRUCTIONS = '''# Struct modeling list

Generated by `python tools/build_struct_list.py` - do not edit by hand.
Each task is one object the code only reaches through raw byte offsets
(`M2C_FIELD(p, T *, 0x10)`, `*(f32 *) ((u8 *) p + 0x10)`). Your job is to
give it a real struct and make every listed access use it. The worked
example is `RenderState`/`g_renderState` (include/game/RenderPipelineState.h
and its git history): a complete, size-checked struct whose every use is a
named field or array element.

''' + BUILD_PRIMER + '''
## How to do one task

Take **Task 1**. One task per commit.

1. **Baseline:** `ninja build/GKREB2/report.json`, copy it to
   `<scratch>/baseline.json`.
2. **Design the struct** from the task's layout table:
   - Every offset in the table becomes a field of the listed type, at that
     exact offset. Fill gaps with `u8 padXXX[n];` named after the offset.
   - When one offset shows two types of the **same width** (e.g. s32 and
     u32), pick by the retail instruction (`lha` vs `lhz`, `lbz` + `extsb`
     vs `lbz`) in `build/GKREB2/asm/game/<file>.s`. Different widths at one
     offset mean a union or a sub-struct: check the disasm and model what
     it shows.
   - Runs of the same type at a fixed stride are arrays (`f32 x, y, z` ->
     `Vec`; N records of the same shape -> `Record items[N]`).
   - Name a field only from evidence (what the code does with it, the GX/SDK
     call it feeds). Otherwise `unkXXX` with the offset. Never guess names.
   - If the task names a **Candidate existing struct**, read that struct's
     header comment. Use or extend it only when it describes the same kind
     of object as this task's function (same subsystem, names that make
     sense together). A layout match with only a handful of offsets is
     often a coincidence - e.g. a vibration-waveform record fitting
     FadeState - and then you make a new struct instead. If you do extend
     it and its existing fields disagree with the table, stop and skip.
   - Put it in the header of the file that owns the object (the global's
     defining .c, or the main user).
3. **Check the layout with the compiler.** Every field must land at the
   offset in the table and the struct must have the allocation size if the
   task gives one:
   `python tools/fieldify_offsets.py <header> <Struct> <anyglobal>` prints
   unmapped offsets; also compile a probe
   `char c[sizeof(Struct) == 0xSIZE ? 1 : -1];` with the project flags
   (`-enum int -align powerpc`).
4. **Type the object:** the global becomes `Struct *` (or the parameter of
   the listed function), locals copied from it become `Struct *`, callers
   drop `(void *)`/`(u8 *)` casts. If the task lists objects that are
   "probably the same", open each one: when its offsets and types agree
   with your struct, type and convert it in the same task (its accesses
   are in its own task section - it will disappear from the list after
   you commit). When they disagree, leave it alone.
   If the task says **Stored in global**, that global holds this object
   too: declare it exactly once, `extern <Struct> *<global>;`, in the
   struct's header, delete every local `extern` of it (including
   function-local ones), and type the locals copied from it. If its
   definition is a byte placeholder in a gap file (e.g.
   `u8 lbl_X[0x8];` in OSInternalStateGap1a.c), replace it with two
   lines, higher address first: `u8 lbl_<X+4>[0x4];` then
   `<Struct> *<global>;`, include the struct's header there, and in
   config/GKREB2/symbols.txt set the global's size to 0x4 and add
   `lbl_<X+4> = .sbss:0x<X+4>; // type:object size:0x4 data:4byte`
   under it. Never create or include a header named after a gap file.
5. **Convert every access** listed in the table to the field path. Run
   `python tools/fieldify_offsets.py` where it applies; convert the rest by
   hand. No raw offset of this object may remain.
6. **Verify:** `ninja all_source`, `ninja build/GKREB2/report.json`,
   `python tools/report_diff.py <scratch>/baseline.json build/GKREB2/report.json`,
   `ninja build/GKREB2/ok`, `python tools/sync_match_percentages.py --apply`.
   Match drops are fine (list them). If main.dol isn't OK, flip the changed
   Matching file to NonMatching (no comment) and say so.
7. **Commit** by explicit path, then `python tools/build_struct_list.py`
   and commit `docs/struct_list.md`.

## When to stop and skip

If the accesses contradict each other in a way the disasm can't settle, or
the object turns out to be two different things sharing a pointer, undo,
append `<object> <reason>` to `docs/struct_skip.txt`, commit, regenerate.
A partially modeled struct is fine to commit if every field in it is
proven and every converted access is correct - say what's left.

## Rules

- Access widths come from retail disasm, never from our C.
- Real fields only; never leave `*(T *) ((u8 *) p + off)` for a field you
  modeled.
- Don't reformat, or fix unrelated things.
- **Name what you can identify.** When your evidence says what an `lbl_`
  object is (who allocates it, what it holds, which screen or subsystem
  uses it), rename it in the same task with
  `python tools/rename_symbols.py lbl_X=g_realName` (globals `g_`, read-only
  tables `k`), then `rm build/GKREB2/config.json` before rebuilding. A name
  must follow from evidence you can point to; when unsure, keep `lbl_`.
'''


def relations(rows, files):
    """For each object: the existing struct whose leaves cover the most of its
    (offset, type) pairs, and other listed objects with overlapping layouts
    (probably the same object seen from another function)."""
    from build_param_type_list import load_layouts, flatten, compatible
    layouts, sizes = load_layouts(files)
    index = {}
    game_structs = {m for p, t in files.items() if p.startswith('include/game/') for m in re.findall(r'^\}\s*([A-Z]\w*)\s*;', t, re.M)}
    for st in layouts:
        index[st] = {}
        for off, t, path in flatten(st, layouts, sizes):
            index[st].setdefault(off, t)
    out = {}
    sigs = {obj: {(off, c.most_common(1)[0][0]) for off, c in offs.items()} for _, obj, offs, _, _ in rows}
    for _, obj, offs, _, _ in rows:
        sig = sigs[obj]
        best, score = None, 0
        for st, idx in index.items():
            if st not in game_structs:
                continue  # SDK/audio/debugger structs only fit game objects by coincidence
            k = sum(1 for off, t in sig if off in idx and compatible(t, idx[off]))
            if k > score:
                best, score = st, k
        sib = sorted(o for o, sg in sigs.items() if o != obj and len(sig & sg) * 2 >= min(len(sig), len(sg)) and len(sig & sg) >= 3)
        out[obj] = (best if score * 10 >= 7 * len(sig) and score >= 4 else None, score, len(sig), sib)
    return out


def write_markdown(rows, sites, alloc, gtypes, rel, stored_in):
    skips = set()
    if os.path.exists('docs/struct_skip.txt'):
        skips = {l.split()[0] for l in open('docs/struct_skip.txt', encoding='utf-8') if l.strip()}
    tasks = [r for r in rows if r[1] not in skips and r[4] == 'mechanical']
    design = [r for r in rows if r[1] in skips or r[4] == 'design']
    out = [INSTRUCTIONS, f'## Tasks ({len(tasks)} remaining)\n']
    for i, (n, obj, offs, users, _) in enumerate(tasks, 1):
        is_global = '(' not in obj
        out.append(f'### Task {i}: {obj}\n')
        if is_global:
            out.append(f'- **Object:** global `{obj}`, currently declared `{gtypes.get(obj, "?")}`')
        else:
            out.append(f'- **Object:** parameter {obj}')
        if obj in alloc:
            out.append(f'- **Size:** 0x{alloc[obj]:X} (`GameHeapAlloc`)')
        best, score, total, sib = rel.get(obj, (None, 0, 0, []))
        if stored_in.get(obj):
            g = stored_in[obj].most_common(1)[0][0]
            out.append(f'- **Stored in global:** `{g}` (currently `{gtypes.get(g, "?")}`) - type it too (step 4)')
        if best:
            out.append(f'- **Candidate existing struct:** `{best}` fits {score} of these {total} offsets by layout alone - use it only if its header comment describes the same kind of object as this function (see Rules)')
        if sib:
            out.append('- **Probably the same object as:** ' + ', '.join(f'`{x}`' for x in sib[:6]) + ' - check them and model one shared struct')
        out.append(f'- **Accesses:** {n} across {len(users)} file(s): ' + ', '.join(f'`{u}`' for u in sorted(users)[:12]) +
                   (' ...' if len(users) > 12 else ''))
        out.append('')
        out.append('| Offset | Type(s) seen | Uses | Example |')
        out.append('|---|---|---|---|')
        for off in sorted(offs):
            c = offs[off]
            tys = ', '.join(f'{t} x{k}' for t, k in c.most_common())
            widths = {width(t) for t in c}
            flag = ' **CONFLICT**' if len(widths) > 1 else ''
            ex = sites[obj].get((off, c.most_common(1)[0][0]), '')
            out.append(f'| 0x{off:X} | {tys}{flag} | {sum(c.values())} | `{ex}` |')
        out.append('')
    out.append(f'## Needs design by a senior session ({len(design)}) - do not touch\n')
    out.append('| Object | Accesses | Offsets | Why |')
    out.append('|---|---|---|---|')
    for n, obj, offs, users, t in design:
        why = 'skipped' if obj in skips else 'width conflicts, overlaps, record strides or too large to design from the table alone'
        out.append(f'| `{obj}` | {n} | {len(offs)} | {why} |')
    open('docs/struct_list.md', 'w', encoding='utf-8', newline='\n').write('\n'.join(out) + '\n')
    print(f'{len(tasks)} mechanical objects, {len(design)} need design -> docs/struct_list.md; top design: ' + ', '.join(f'{r[1]} ({r[0]})' for r in design[:6]))


if __name__ == '__main__':
    main()
