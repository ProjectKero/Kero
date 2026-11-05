#!/usr/bin/env python3
"""Build docs/param_type_list.md: `void *`/`u8 *` function parameters whose
raw byte-offset accesses identify a real struct type.

For every function parameter declared `void *`/`u8 *` that the body reads or
writes through raw offsets (`M2C_FIELD(p, T *, off)`,
`*(T *) ((u8 *) p + off)`, `((u8 *) p)[off]`), this collects the set of
(offset, access type) pairs, fingerprints them against every struct in
include/ (real offsets/sizes/types from the compiler, nested structs and
arrays expanded), and checks what the callers actually pass. A task is
emitted when the evidence picks one struct; every access comes with the
field path it becomes.

    python tools/build_param_type_list.py

Results are cached in build/param_type_layouts.json (struct layouts);
delete it after changing a header's structs.
"""
import collections
import glob
import json
import os
import re
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(__file__))
from scan_mistypes import strip_c, function_bodies, load_sources, iter_top_level_decls  # noqa: E402
from worklist_build_primer import BUILD_PRIMER  # noqa: E402

MWCC = os.path.abspath('build/compilers/GC/2.6/mwcceppc.exe')
NM = os.path.abspath('build/binutils/powerpc-eabi-nm' + ('.exe' if os.name == 'nt' else ''))
# Off Windows the compiler runs under wibo.
MWCC_CMD = [MWCC] if os.name == 'nt' else [os.path.abspath('build/tools/wibo'), MWCC]
CFLAGS = ['-nodefaults', '-nosyspath', '-proc', 'gekko', '-align', 'powerpc', '-enum', 'int', '-lang=c',
          '-i', 'include', '-i', 'build/GKREB2/include']
CACHE = 'build/param_type_layouts.json'
SCALARS = {'u8': 1, 's8': 1, 'char': 1, 'u16': 2, 's16': 2, 'u32': 4, 's32': 4, 'int': 4, 'BOOL': 4,
           'f32': 4, 'f64': 8, 'u64': 8, 's64': 8, 'float': 4, 'double': 8}


def norm(t):
    t = re.sub(r'\b(const|volatile|struct|register)\b', ' ', t)
    return re.sub(r'\s+', ' ', t.replace('*', ' * ')).strip().replace(' *', '*').replace('* *', '**')


# ------------------------------------------------------------------ layouts
def parse_structs(path, text):
    """Top-level field declarators of every `typedef struct ... } Name;`."""
    out = {}
    for end in re.finditer(r'^\}\s*([A-Z]\w*)\s*(?:__attribute__\S*)?\s*;', text, re.M):
        name = end.group(1)
        depth, i = 0, end.start()
        while i >= 0:
            depth += {'}': 1, '{': -1}.get(text[i], 0)
            if depth == 0:
                break
            i -= 1
        head = text[max(0, text.rfind('\n', 0, i)):i]
        if 'struct' not in head:
            continue
        body = re.sub(r'/\*.*?\*/|//[^\n]*', '', text[i + 1:end.start()], flags=re.S)
        if re.search(r'\b(union|struct)\s*\{', body):
            continue  # nested anonymous aggregate - skip rather than guess
        fields = []
        for fm in re.finditer(r'^\s*([A-Za-z_][\w ]*?[\w\*])\s*(\**)\s*(\w+)\s*((?:\[[^\]]*\])*)\s*(?::\s*\d+)?\s*;', body, re.M):
            if ':' in fm.group(0):
                continue  # bitfield
            typ = norm(fm.group(1) + fm.group(2))
            fields.append((fm.group(3), typ, bool(fm.group(4))))
        if fields:
            out[name] = (path, fields)
    return out


def compile_layouts(structs):
    """{struct: [(field, type, is_array, offset, size, elem_size)]} via offsetof/sizeof probes."""
    by_header = collections.defaultdict(list)
    for s, (path, fields) in structs.items():
        by_header[path].append((s, fields))
    layouts, sizes = {}, {}
    tmp = tempfile.mkdtemp()
    for path, items in sorted(by_header.items()):
        inc = path.replace('include/', '', 1)
        lines = [f'#include <dolphin/types.h>', '#include <stddef.h>', f'#include "{inc}"']
        for s, fields in items:
            lines.append(f'char z__{s}[sizeof({s})];')
            for f, _, arr in fields:
                lines.append(f'char o__{s}__{f}[offsetof({s}, {f}) + 1];')
                lines.append(f'char s__{s}__{f}[sizeof(((({s} *) 0)->{f}))];')
                if arr:
                    lines.append(f'char e__{s}__{f}[sizeof(((({s} *) 0)->{f}[0]))];')
        c, o = os.path.join(tmp, 'p.c'), os.path.join(tmp, 'p.o')
        open(c, 'w').write('\n'.join(lines) + '\n')
        r = subprocess.run(MWCC_CMD + CFLAGS + ['-c', c, '-o', o], capture_output=True, text=True)
        if r.returncode:
            continue  # header doesn't compile standalone; its structs stay unknown
        vals = {}
        for line in subprocess.run([NM, '-S', o], capture_output=True, text=True).stdout.splitlines():
            p = line.split()
            if len(p) == 4:
                vals[p[3]] = int(p[1], 16)
        for s, fields in items:
            if f'z__{s}' not in vals:
                continue
            sizes[s] = vals[f'z__{s}']
            layouts[s] = [(f, t, arr, vals[f'o__{s}__{f}'] - 1, vals[f's__{s}__{f}'], vals.get(f'e__{s}__{f}', 0))
                          for f, t, arr in fields if f'o__{s}__{f}' in vals]
    return layouts, sizes


def flatten(s, layouts, sizes, depth=0):
    """[(offset, type, path)] for every scalar/pointer leaf of struct s."""
    out = []
    for f, t, arr, off, size, esz in layouts.get(s, []):
        if f.startswith('pad'):
            continue
        n = size // esz if arr and esz else 1
        step = esz if arr else size
        for i in range(min(n, 64)):
            path = f'{f}[{i}]' if arr else f
            base = off + i * step
            if t in layouts and depth < 3:
                out += [(base + so, st, f'{path}.{sp}') for so, st, sp in flatten(t, layouts, sizes, depth + 1)]
            else:
                out.append((base, t, path))
    return out


def load_layouts(files):
    if os.path.exists(CACHE):
        d = json.load(open(CACHE))
        return {k: [tuple(x) for x in v] for k, v in d['layouts'].items()}, d['sizes']
    structs = {}
    for p, t in files.items():
        if p.startswith('include/') and not p.startswith('include/musyx'):
            structs.update(parse_structs(p, open(p, encoding='utf-8', errors='replace').read()))
    layouts, sizes = compile_layouts(structs)
    json.dump({'layouts': layouts, 'sizes': sizes}, open(CACHE, 'w'))
    return layouts, sizes


# ----------------------------------------------------------------- accesses
ACC = re.compile(r'M2C_FIELD\(\s*(\w+)\s*,\s*([\w ]+?\s*\*)\s*,\s*(0x[0-9A-Fa-f]+|\d+)\s*\)'
                 r'|\*\(([\w ]+?\s*\*)\)\s*\(\(u8\s*\*\)\s*(\w+)\s*\+\s*(0x[0-9A-Fa-f]+|\d+)\s*\)'
                 r'|\(\(u8\s*\*\)\s*(\w+)\)\[(0x[0-9A-Fa-f]+|\d+)\]')


def accesses(body):
    for m in ACC.finditer(body):
        if m.group(1):
            yield m.group(1), norm(m.group(2))[:-1], int(m.group(3), 0)
        elif m.group(5):
            yield m.group(5), norm(m.group(4))[:-1], int(m.group(6), 0)
        else:
            yield m.group(7), 'u8', int(m.group(8), 0)


def compatible(access, field):
    if access == field:
        return True
    if access.endswith('*') and field.endswith('*'):
        return True  # pointer width; exact pointee settled by the field
    return SCALARS.get(access) and SCALARS.get(access) == SCALARS.get(field) and \
        access not in ('f32', 'f64') and field not in ('f32', 'f64')


# -------------------------------------------------------------------- main
def main():
    files = load_sources()
    layouts, sizes = load_layouts(files)
    flat = {s: flatten(s, layouts, sizes) for s in layouts}
    index = {s: {} for s in flat}
    for s, leaves in flat.items():
        for off, t, path in leaves:
            index[s].setdefault(off, (t, path))

    gtypes = {}
    for p, t in files.items():
        for _, typ, name, is_array, _ in iter_top_level_decls(t):
            gtypes[name] = typ + (' []' if is_array else '')

    cands = []  # (file, func, param_index, param_name, declared, accesses)
    for p, t in files.items():
        if not p.endswith('.c') or p.startswith(('src/musyx', 'src/zlib', 'src/MSL', 'src/TRK')):
            continue
        for fname, params, body in function_bodies(t):
            plist = [x.strip() for x in params.split(',')]
            for k, prm in enumerate(plist):
                m = re.match(r'(.*?[\s\*])(\w+)$', prm)
                if not m or norm(m.group(1)) not in ('void*', 'u8*'):
                    continue
                pn = m.group(2)
                acc = [(ty, off) for b, ty, off in accesses(body) if b == pn]
                if len({off for _, off in acc}) >= 2:
                    cands.append((p, fname, k, pn, norm(m.group(1)), acc, len(plist)))

    # caller evidence: arguments passed at the parameter position
    calls = collections.defaultdict(list)
    want = {c[1] for c in cands}
    call_re = re.compile(r'\b(' + '|'.join(map(re.escape, want)) + r')\s*\(') if want else None
    for p, t in files.items():
        if not p.endswith('.c') or not call_re:
            continue
        local_types = {}
        for fname, params, body in function_bodies(t):
            for prm in params.split(','):
                m = re.match(r'\s*(.*?[\s\*])(\w+)\s*$', prm)
                if m:
                    local_types[m.group(2)] = norm(m.group(1))
            for m in re.finditer(r'^\s*((?:const\s+)?[A-Za-z_]\w*(?:\s*\*)+)\s*(\w+)\s*[=;]', body, re.M):
                local_types[m.group(2)] = norm(m.group(1))
            for m in call_re.finditer(body):
                depth, j, cur, args = 1, m.end(), m.end(), []
                while j < len(body) and depth:
                    c = body[j]
                    if c in '([':
                        depth += 1
                    elif c in ')]':
                        depth -= 1
                        if not depth:
                            args.append(body[cur:j].strip())
                    elif c == ',' and depth == 1:
                        args.append(body[cur:j].strip()); cur = j + 1
                    j += 1
                calls[m.group(1)].append((p, args, dict(local_types)))

    def arg_type(a, lt):
        a = re.sub(r'^\((?:void|u8)\s*\*\)\s*', '', a.strip())
        if re.fullmatch(r'&\s*(\w+)', a):
            g = re.fullmatch(r'&\s*(\w+)', a).group(1)
            t = gtypes.get(g, '')
            return norm(t) if t and '[]' not in t else None
        if re.fullmatch(r'\w+', a):
            t = lt.get(a) or gtypes.get(a)
            return norm(t) if t else None
        return None

    rows = []
    for p, fname, k, pn, declared, acc, nparams in cands:
        offs = sorted({(ty, off) for ty, off in acc})
        full = []
        for s in index:
            ok = all(off in index[s] and compatible(ty, index[s][off][0]) for ty, off in offs)
            if ok:
                full.append(s)
        passed = collections.Counter()
        for cp, args, lt in calls.get(fname, []):
            if len(args) == nparams:
                t = arg_type(args[k], lt)
                if t:
                    passed[t] += 1
        caller_structs = {t[:-1] for t in passed if t.endswith('*') and t[:-1] in index}
        chosen, conf, why = None, 'investigate', ''
        agree = [s for s in full if s in caller_structs]
        if len(agree) == 1:
            chosen, conf, why = agree[0], 'high', f'every access matches {agree[0]} and callers pass {agree[0]} *'
        elif len(full) == 1 and len({o for _, o in offs}) >= 3 and not (caller_structs - {full[0]}):
            # Fingerprint alone is not evidence: with a handful of offsets,
            # unrelated structs fit by coincidence (e.g. a vibration waveform
            # "matching" FadeState). Report it as a hint for a senior session.
            why = f'unconfirmed hint: only {full[0]} fits all {len(offs)} accesses, but no caller passes one'
        else:
            best = max(index, key=lambda s: sum(1 for ty, off in offs if off in index[s] and compatible(ty, index[s][off][0]))) if index else None
            miss = [f'0x{off:X} {ty}' for ty, off in offs if not (best and off in index[best] and compatible(ty, index[best][off][0]))]
            why = (f'{len(full)} structs fit ({", ".join(full[:4])})' if full else
                   f'no struct fits; closest {best} lacks {", ".join(miss[:6])}') + \
                  (f'; callers pass {", ".join(sorted(caller_structs))}' if caller_structs else '')
        mapping = [(off, ty, index[chosen][off][1]) for ty, off in offs] if chosen else []
        rows.append(dict(file=p, func=fname, param=pn, k=k, declared=declared, n=len(acc),
                         chosen=chosen, conf=conf, why=why, mapping=mapping,
                         header=layouts and chosen and next((h for h, _ in [(None, None)]), None)))
    write_markdown(rows, layouts)


INSTRUCTIONS = '''# Parameter type list

Generated by `python tools/build_param_type_list.py` - do not edit by hand.
Each task is one function with a parameter declared `void *` (or `u8 *`)
whose body reads and writes it through raw byte offsets. The generator
matched every one of those offsets against the real struct layouts in
`include/` (compiled offsets, not guesses) and checked what callers pass.
Your job: give the parameter its real type and turn every raw offset into
the field path listed in the task.

''' + BUILD_PRIMER + '''
## How to do one task

Always take **Task 1**. One task per commit.

1. Save a baseline: `ninja build/GKREB2/report.json`, copy
   `build/GKREB2/report.json` to `<scratch>/baseline.json`.
2. In the function's definition, change the parameter's type from
   `void *`/`u8 *` to `<Struct> *` (the task's **Type**), and change the
   same parameter in its prototype in the header (grep `include/` for the
   function name; if it has no header prototype, add one to the header
   named after its .c file). `#include` the header that defines the struct
   if the file doesn't already.
3. Rewrite every access listed in the task's table: `M2C_FIELD(p, T *, off)`,
   `*(T *) ((u8 *) p + off)` or `((u8 *) p)[off]` becomes `p->field.path`.
   Only the offsets in the table - if you find another raw access of the
   parameter that is not listed, stop and skip the task.
4. Fix call sites: a caller that casts its argument to `(void *)` or
   `(u8 *)` just to pass it drops the cast. A caller passing something of a
   different type needs a cast to `(<Struct> *)` - if that happens at more
   than one call site, stop and skip (the type is probably wrong).
5. Build and check:
   ```
   ninja all_source
   ninja build/GKREB2/report.json
   python tools/report_diff.py <scratch>/baseline.json build/GKREB2/report.json
   ninja build/GKREB2/ok
   python tools/sync_match_percentages.py --apply
   ```
   Match drops are allowed (list them in the commit message). If
   `main.dol` is not OK, a Matching file changed: flip it to
   `Object(NonMatching, ...)` in configure.py (no comment) and say so. Never
   add casts, volatile or a second declaration to avoid this.
6. Commit only the files you touched, by path:
   `git commit -m "Type <Func> <param> as <Struct> *" -- <files>`
   then `python tools/build_param_type_list.py` and commit
   `docs/param_type_list.md`.

## Skipping

If a step says stop, `git checkout -- <files>`, append
`<Func> <reason>` to `docs/param_type_skip.txt`, commit it and the
regenerated list, and move on.

## Rules

- Use the field paths exactly as listed; never write a new raw offset.
- Do not rename functions/parameters, reformat code, or touch
  "Needs a struct" entries.
- If a struct in `include/` changed, delete `build/param_type_layouts.json`
  before regenerating.
'''


def write_markdown(rows, layouts):
    skips = {}
    if os.path.exists('docs/param_type_skip.txt'):
        for line in open('docs/param_type_skip.txt', encoding='utf-8'):
            if line.strip():
                n, _, why = line.strip().partition(' ')
                skips[n] = why
    tasks = [r for r in rows if r['chosen'] and r['func'] not in skips]
    tasks.sort(key=lambda r: ({'high': 0, 'medium': 1}[r['conf']], -r['n'], r['func']))
    rest = [r for r in rows if not r['chosen'] or r['func'] in skips]
    out = [INSTRUCTIONS, f'## Tasks ({len(tasks)} remaining)\n']
    for i, r in enumerate(tasks, 1):
        out.append(f'### Task {i}: {r["func"]}\n')
        out.append(f'- **File:** `{r["file"]}`')
        out.append(f'- **Parameter:** `{r["param"]}` (argument {r["k"] + 1}), now `{r["declared"].replace("*", " *")}`')
        out.append(f'- **Type:** `{r["chosen"]} *`')
        out.append(f'- **Why:** {r["why"]} ({r["conf"]} confidence)')
        out.append('')
        out.append('| Offset | Access | Becomes |')
        out.append('|---|---|---|')
        for off, ty, path in r['mapping']:
            out.append(f'| 0x{off:X} | {ty} | `{r["param"]}->{path}` |')
        out.append('')
    out.append(f'## Needs a struct or a decision ({len(rest)}) - do not touch\n')
    out.append('| Function | File | Param | Accesses | Why |')
    out.append('|---|---|---|---|---|')
    for r in sorted(rest, key=lambda r: -r['n']):
        why = f'skipped: {skips[r["func"]]}' if r['func'] in skips else r['why']
        out.append(f'| `{r["func"]}` | `{r["file"]}` | `{r["param"]}` | {r["n"]} | {why.replace("|", "/")} |')
    open('docs/param_type_list.md', 'w', encoding='utf-8', newline='\n').write('\n'.join(out) + '\n')
    c = collections.Counter(r['conf'] for r in tasks)
    print(f'{len(tasks)} tasks ({dict(c)}), {len(rest)} need a struct/decision -> docs/param_type_list.md')


if __name__ == '__main__':
    main()
