"""Scope the g_actorEventOpcodeTable UB-signature sweep.

g_actorEventOpcodeTable is declared:
    void (*g_actorEventOpcodeTable[508])(ActorEventRecord *record, void *stack)

Calling an entry through this array requires (per ISO C, C11 6.3.2.3p8)
that the STORED function's own real defined type be compatible with
`void (ActorEventRecord *, void *)`. Many entries were decompiled with a
narrower/differently-typed real signature (fewer params, `s32` instead of
`ActorEventRecord *`, etc.) - harmless on this project's real PowerPC/MWCC
target (an unread trailing register argument costs zero instructions
there) but real undefined behavior under the C standard, and not portable
to a future non-PowerPC target. See kero_dispatch_table_ub_portability
memory for the full background - this script scopes the fix, it doesn't
apply it.

For every one of the table's 508 entries, finds the function's own real
top-level definition in src/**/*.c and classifies it:

  EXACT_MATCH              - already `(ActorEventRecord *X, void *Y)`
                              (any param names) - zero work.
  RETYPE_ONLY               - exactly 2 params, both pointer-or-4-byte-
                              scalar, second is a `void *`-compatible
                              pointer - safe to retype the declaration
                              only (no body change expected, params
                              already unused or already cast internally).
  NEEDS_ADDED_PARAMS        - fewer than 2 declared params - the missing
                              trailing one(s) need to be added (unused).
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

TABLE_FILE = 'src/game/ActorInitValueHandlers.c'

ENTRY_RE = re.compile(r'^\s*([A-Za-z_]\w*)\s*,\s*/\*\s*(\d+)\s*\*/\s*$', re.MULTILINE)

# Matches a top-level (non-static-local, column-0) function definition:
# RETTYPE NAME(ARGS) {   -- across possibly multiple lines for ARGS.
DEF_RE = re.compile(
    r'^(?!\s)([A-Za-z_][\w \*]*?)\s+([A-Za-z_]\w*)\s*\(([^;{]*?)\)\s*\{',
    re.MULTILINE)


def extract_table_entries():
    with open(TABLE_FILE, encoding='utf-8') as f:
        text = f.read()
    start = text.index('g_actorEventOpcodeTable[508])')
    start = text.index('{', start)
    end = text.index('\n};', start)
    body = text[start:end]
    entries = []
    for m in ENTRY_RE.finditer(body):
        entries.append((int(m.group(2)), m.group(1)))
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
        if cpath == own_def_path or cpath == TABLE_FILE:
            continue
        if name in idents:
            hits.append(cpath)
    return hits


def classify_entry(name, defs):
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
    if len(params) == 2:
        p0, p1 = params
        # Strip a leading identifier off p0/p1 already done by split; check
        # the TYPE prefix (everything before the trailing identifier).
        if is_actor_event_record_ptr(p0) and is_void_ptr(p1):
            return 'EXACT_MATCH', (path, ret, params)
        if is_void_ptr(p1):
            # first param anything else (s32/void*/whatever 4-byte-ish type)
            return 'RETYPE_ONLY', (path, ret, params)
        if is_ptr(p1):
            return 'SECOND_PARAM_TYPED', (path, ret, params)
        return 'AMBIGUOUS', hits
    if len(params) < 2:
        return 'NEEDS_ADDED_PARAMS', (path, ret, params)
    return 'AMBIGUOUS', hits


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--category')
    ap.add_argument('--json')
    args = ap.parse_args()

    entries = extract_table_entries()
    defs = scan_all_definitions()
    all_c_files = [p.replace('\\', '/') for p in glob.glob('src/**/*.c', recursive=True)]

    results = []
    for idx, name in entries:
        cat, detail = classify_entry(name, defs)
        own_path = detail[0] if cat != 'NOT_FOUND' and cat != 'AMBIGUOUS' and detail else None
        others = other_callers(name, own_path, all_c_files) if cat != 'NOT_FOUND' else []
        results.append({
            'index': idx, 'name': name, 'category': cat, 'detail': detail,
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
    counts = Counter(r['category'] for r in results) if args.category else \
        Counter(classify_entry(n, defs)[0] for _, n in entries)
    print(f'total table entries: {len(entries)}')
    for cat in ('EXACT_MATCH', 'RETYPE_ONLY', 'NEEDS_ADDED_PARAMS',
                'SECOND_PARAM_TYPED', 'NOT_FOUND', 'AMBIGUOUS'):
        print(f'  {cat}: {counts.get(cat, 0)}')
    n_table_only = sum(1 for r in results if r['table_only'] and r['category'] != 'EXACT_MATCH')
    print(f'  (of the non-exact-match entries shown, {n_table_only} are table-only - '
          f'no other caller found, safe to retype in isolation)')
    print()

    for r in results:
        tag = 'TABLE-ONLY' if r['table_only'] else f"ALSO CALLED: {r['other_callers']}"
        print(f"[{r['index']:>3}] {r['category']:<20} {r['name']:<45} {tag}")
        print(f"        {r['detail']}")


if __name__ == '__main__':
    main()
