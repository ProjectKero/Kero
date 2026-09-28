"""Check that every actor-event dispatch-table entry has its table's signature.

The two tables are called with different shapes:
    g_actorEventOpcodeTable     (native calls)      void (ActorEventRecord *record, void *stack)
    g_actorEventLowOpcodeTable  (VM instructions)   void (ActorEventRecord *record)

Calling an entry through its table requires (per ISO C, C11 6.3.2.3p8) that
the stored function's own defined type be compatible with the table's.
A narrower or differently-typed definition is harmless on this project's
PowerPC/MWCC target (an unread register argument costs nothing) but is
undefined behavior and not portable. See the
kero_dispatch_table_ub_portability memory. This script scopes the fix; it
doesn't apply it. An entry written with an explicit cast in the table is
a documented, binary-proven outlier and is reported as CAST.

For every entry of both tables, finds the function's own top-level
definition in src/**/*.c and classifies it:

  EXACT_MATCH              - already the table's signature (any param
                              names) - zero work.
  CAST                      - stored with an explicit cast in the table.
  RETYPE_ONLY               - exactly 2 params, both pointer-or-4-byte-
                              scalar, second is a `void *`-compatible
                              pointer - safe to retype the declaration
                              only (no body change expected, params
                              already unused or already cast internally).
  NEEDS_ADDED_PARAMS        - fewer declared params than the table's - the
                              missing trailing one(s) need to be added.
  EXTRA_PARAMS              - more declared params than the table passes.
  SECOND_PARAM_TYPED        - real 2nd param is some OTHER pointer type
                              (not `void *`/incompatible), meaning the
                              body dereferences it directly as that type -
                              needs a local cast inserted instead of
                              retyping the parameter itself.
  NOT_FOUND                 - no top-level definition found in src/ (still
                              an address blob / not yet decompiled) - out
                              of scope for this sweep, only relevant once
                              landed.
  AMBIGUOUS                 - multiple differing top-level definitions
                              found (shouldn't normally happen) or the
                              regex couldn't parse the signature - needs
                              manual review.

Usage:
    python tools/scan_dispatch_table_signatures.py                  # summary + full list
    python tools/scan_dispatch_table_signatures.py --category RETYPE_ONLY
    python tools/scan_dispatch_table_signatures.py --json out.json
"""
import argparse
import glob
import json
import re

# (table name, defining file, parameter count of its signature)
TABLES = [
    ('g_actorEventOpcodeTable', 'src/game/ActorInitValueHandlers.c', 2),
    ('g_actorEventLowOpcodeTable', 'src/game/UpdateActorEventRecordsLowTable.c', 1),
]
TABLE_FILES = {path for _, path, _ in TABLES}

ENTRY_RE = re.compile(
    r'^\s*(\(\s*\w+\s*\)\s*)?([A-Za-z_]\w*)\s*,\s*/\*\s*(0x[0-9A-Fa-f]+|\d+)\s*\*/\s*$', re.MULTILINE)

# Matches a top-level (non-static-local, column-0) function definition:
# RETTYPE NAME(ARGS) {   -- across possibly multiple lines for ARGS.
DEF_RE = re.compile(
    r'^(?!\s)([A-Za-z_][\w \*]*?)\s+([A-Za-z_]\w*)\s*\(([^;{]*?)\)\s*\{',
    re.MULTILINE)


def extract_table_entries(table, path):
    """[(index, name, is_cast), ...] for one table's initializer."""
    with open(path, encoding='utf-8') as f:
        text = f.read()
    start = text.index(table + '[')
    start = text.index('= {', start)
    end = text.index('\n};', start)
    body = text[start:end]
    entries = []
    for m in ENTRY_RE.finditer(body):
        if m.group(2) == 'NULL':
            continue
        entries.append((int(m.group(3), 0), m.group(2), m.group(1) is not None))
    entries.sort()
    return entries


def scan_all_definitions():
    """{name: [(path, ret, params_str), ...]} for every top-level def in src/."""
    defs = {}
    for cpath in glob.glob('src/**/*.c', recursive=True):
        with open(cpath, encoding='utf-8') as f:
            text = f.read()
        text_nc = re.sub(r'/\*.*?\*/', ' ', text, flags=re.DOTALL)
        text_nc = re.sub(r'//[^\n]*', '', text_nc)
        for m in DEF_RE.finditer(text_nc):
            ret, name, params = m.group(1).strip(), m.group(2), m.group(3).strip()
            if ret in ('extern', 'return', 'if', 'while', 'for', 'switch'):
                continue
            defs.setdefault(name, []).append((cpath.replace('\\', '/'), ret, params))
    return defs


def _norm_param(p):
    p = re.sub(r'\bregister\b', '', p).strip()
    p = re.sub(r'\s+', ' ', p)
    return p


def split_params(params_str):
    params_str = params_str.strip()
    if params_str in ('', 'void'):
        return []
    return [_norm_param(p) for p in params_str.split(',')]


def is_ptr(param):
    return '*' in param


def is_void_ptr(param):
    return re.match(r'^(?:const\s+)?void\s*\*\s*\w*$', param) is not None


def is_actor_event_record_ptr(param):
    return re.match(r'^ActorEventRecord\s*\*\s*\w*$', param) is not None


_IDENT_SETS_CACHE = None

IDENT_RE = re.compile(r'[A-Za-z_]\w*')


def _load_ident_sets(all_c_files):
    """{file: frozenset(identifiers)} built once - turns "does file X
    mention name Y" into an O(1) set-membership check instead of a fresh
    regex scan per (name, file) pair, which is what made this tool
    O(508 * files) slow on 508 dispatch-table entries."""
    global _IDENT_SETS_CACHE
    if _IDENT_SETS_CACHE is not None:
        return _IDENT_SETS_CACHE
    cache = {}
    for cpath in all_c_files:
        with open(cpath, encoding='utf-8') as f:
            text = f.read()
        text_nc = re.sub(r'/\*.*?\*/', ' ', text, flags=re.DOTALL)
        text_nc = re.sub(r'//[^\n]*', '', text_nc)
        cache[cpath] = frozenset(IDENT_RE.findall(text_nc))
    _IDENT_SETS_CACHE = cache
    return cache


def other_callers(name, own_def_path, all_c_files):
    """.c files other than `own_def_path` that mention `name` as a bare
    identifier (extern decl, direct call, or address-taken) - a cheap
    superset scan, good enough to flag "needs wider review" vs
    "table-only"."""
    cache = _load_ident_sets(all_c_files)
    hits = []
    for cpath, idents in cache.items():
        if cpath == own_def_path or cpath in TABLE_FILES:
            continue
        if name in idents:
            hits.append(cpath)
    return hits


def classify_entry(name, defs, arity, is_cast=False):
    if is_cast:
        return 'CAST', None
    hits = defs.get(name)
    if not hits:
        return 'NOT_FOUND', None
    # Dedup identical signatures across multiple hits (shouldn't normally
    # differ for a real top-level symbol, but be defensive).
    sig_set = set((ret, tuple(split_params(params))) for _, ret, params in hits)
    if len(sig_set) > 1:
        return 'AMBIGUOUS', hits
    ret, params = next(iter(sig_set))
    path = hits[0][0]
    if len(params) < arity:
        return 'NEEDS_ADDED_PARAMS', (path, ret, params)
    if len(params) > arity:
        return 'EXTRA_PARAMS', (path, ret, params)
    if arity == 1:
        if is_actor_event_record_ptr(params[0]):
            return 'EXACT_MATCH', (path, ret, params)
        return 'RETYPE_ONLY', (path, ret, params)
    p0, p1 = params
    if is_actor_event_record_ptr(p0) and is_void_ptr(p1):
        return 'EXACT_MATCH', (path, ret, params)
    if is_void_ptr(p1):
        # first param anything else (s32/void*/whatever 4-byte-ish type)
        return 'RETYPE_ONLY', (path, ret, params)
    if is_ptr(p1):
        return 'SECOND_PARAM_TYPED', (path, ret, params)
    return 'AMBIGUOUS', hits


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--category')
    ap.add_argument('--json')
    args = ap.parse_args()

    defs = scan_all_definitions()
    all_c_files = [p.replace('\\', '/') for p in glob.glob('src/**/*.c', recursive=True)]

    results = []
    for table, path, arity in TABLES:
        for idx, name, is_cast in extract_table_entries(table, path):
            cat, detail = classify_entry(name, defs, arity, is_cast)
            own_path = detail[0] if cat not in ('NOT_FOUND', 'AMBIGUOUS', 'CAST') and detail else None
            others = other_callers(name, own_path, all_c_files) if cat not in ('NOT_FOUND', 'CAST') else []
            results.append({
                'table': table, 'index': idx, 'name': name, 'category': cat, 'detail': detail,
                'table_only': len(others) == 0, 'other_callers': others,
            })

    if args.category:
        results = [r for r in results if r['category'] == args.category]

    if args.json:
        with open(args.json, 'w', encoding='utf-8') as f:
            json.dump(results, f, indent=1)
        print(f'wrote {len(results)} entries to {args.json}')
        return

    from collections import Counter
    for table, _, _ in TABLES:
        rows = [r for r in results if r['table'] == table]
        counts = Counter(r['category'] for r in rows)
        print(f'{table}: {len(rows)} entries')
        for cat in ('EXACT_MATCH', 'CAST', 'RETYPE_ONLY', 'NEEDS_ADDED_PARAMS', 'EXTRA_PARAMS',
                    'SECOND_PARAM_TYPED', 'NOT_FOUND', 'AMBIGUOUS'):
            if counts.get(cat):
                print(f'  {cat}: {counts[cat]}')
    print()

    for r in results:
        if r['category'] == 'EXACT_MATCH' and not args.category:
            continue
        tag = 'TABLE-ONLY' if r['table_only'] else f"ALSO CALLED: {r['other_callers']}"
        print(f"{r['table']}[0x{r['index']:X}] {r['category']:<20} {r['name']:<45} {tag}")
        print(f"        {r['detail']}")


if __name__ == '__main__':
    main()
