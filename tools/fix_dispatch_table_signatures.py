"""Apply the g_actorEventOpcodeTable UB-signature fix for the NEEDS_ADDED_PARAMS
and RETYPE_ONLY buckets from tools/scan_dispatch_table_signatures.py.

See that script's own docstring and kero_dispatch_table_ub_portability
memory for the full background: every one of these functions is
TABLE-ONLY (scan-confirmed - no other .c file references the name), so
retyping its own definition in isolation cannot affect any other real
call site. This script only ever touches the ONE line containing the
function's own definition signature in its own defining file - never a
function body - which is why it's safe to apply mechanically across many
entries at once (each is still independently rawdiff/report.json
verified afterward by the caller of this script, not by this script
itself).

- NEEDS_ADDED_PARAMS (0 or 1 declared params): pads out to the canonical
  `(ActorEventRecord *record, void *stack)`, reusing whatever name(s) the
  function already declared, retyping a wrongly-typed existing first
  param to `ActorEventRecord *` if needed.
- RETYPE_ONLY (exactly 2 params, 2nd already void*-compatible, 1st is
  something else): retypes ONLY the first param's TYPE to
  `ActorEventRecord *`, keeping its existing name unchanged. The 1st
  param is untouched inside the body in every case checked so far (dead/
  unused) - if a function actually reads it as a scalar, verification
  will show a real regression and that entry needs to be reverted/handled
  by hand instead (this script does not attempt a body-level fix for
  that class).

Usage:
    python tools/fix_dispatch_table_signatures.py --category NEEDS_ADDED_PARAMS --apply
    python tools/fix_dispatch_table_signatures.py --category RETYPE_ONLY --apply
    (omit --apply for a dry run that just prints the diffs)
"""
import argparse
import re
import sys

sys.path.insert(0, 'tools')
from scan_dispatch_table_signatures import (
    extract_table_entries, scan_all_definitions, classify_entry,
    other_callers, split_params,
)


def build_new_params(category, params):
    """-> (new_params_str, changed) given the function's current param list."""
    if category == 'RETYPE_ONLY':
        assert len(params) == 2
        p0, p1 = params
        # keep p1 exactly; retype p0's type, keep its trailing name if any
        m = re.match(r'^(.*?)([A-Za-z_]\w*)$', p0)
        name0 = m.group(2) if m and m.group(1).strip() else None
        # bare unnamed param (e.g. just "s32") has no separate name token
        if m and m.group(1).strip():
            new_p0 = f'ActorEventRecord *{name0}'
        else:
            new_p0 = 'ActorEventRecord *record'
        return f'{new_p0}, {p1}', True

    if category == 'NEEDS_ADDED_PARAMS':
        if len(params) == 0:
            return 'ActorEventRecord *record, void *stack', True
        if len(params) == 1:
            p0 = params[0]
            m = re.match(r'^(.*?)([A-Za-z_]\w*)$', p0)
            name0 = m.group(2) if m and m.group(1).strip() else 'record'
            type0 = m.group(1).strip() if m and m.group(1).strip() else p0
            if type0 == 'ActorEventRecord *':
                new_p0 = p0
            else:
                new_p0 = f'ActorEventRecord *{name0}'
            return f'{new_p0}, void *stack', True
    raise ValueError(f'unexpected category/params: {category} {params}')


def ensure_actor_event_record_include(text):
    """Any function newly widened to take `ActorEventRecord *` needs the
    real type visible - this project's own dtk-toolkit-generated files
    consistently put a `#include <dolphin/types.h>` first; insert right
    after that (or at file top if absent) when not already present."""
    if 'ActorEventRecord.h' in text:
        return text, False
    marker = '#include <dolphin/types.h>\n'
    if marker in text:
        idx = text.index(marker) + len(marker)
    else:
        idx = 0
    return text[:idx] + '#include "game/ActorEventRecord.h"\n' + text[idx:], True


def apply_fix(path, name, ret, old_params_str, new_params_str):
    with open(path, encoding='utf-8') as f:
        text = f.read()
    if 'ActorEventRecord' in new_params_str:
        text, _ = ensure_actor_event_record_include(text)
    # Match the exact definition line for this specific function name,
    # tolerant of the params spanning the exact text scan_all_definitions
    # already found (old_params_str is the RAW (uncleaned) text between
    # the parens is not preserved by split_params, so re-locate via a
    # fresh regex anchored on the name + a `{` after the closing paren).
    pat = re.compile(
        r'^(?P<pre>[A-Za-z_][\w \*]*?\s+' + re.escape(name) + r'\s*\()'
        r'(?P<params>[^;{]*?)'
        r'(?P<post>\)\s*\{)',
        re.MULTILINE)
    matches = list(pat.finditer(text))
    if len(matches) != 1:
        return False, f'expected exactly 1 definition match, found {len(matches)}'
    m = matches[0]
    new_text = text[:m.start('params')] + new_params_str + text[m.end('params'):]
    with open(path, 'w', encoding='utf-8') as f:
        f.write(new_text)
    return True, None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--category', required=True,
                     choices=['NEEDS_ADDED_PARAMS', 'RETYPE_ONLY'])
    ap.add_argument('--apply', action='store_true')
    ap.add_argument('--limit', type=int, default=None)
    args = ap.parse_args()

    entries = extract_table_entries()
    defs = scan_all_definitions()

    todo = []
    for idx, name in entries:
        cat, detail = classify_entry(name, defs)
        if cat != args.category:
            continue
        path, ret, params = detail
        todo.append((idx, name, path, ret, list(params)))

    if args.limit:
        todo = todo[:args.limit]

    print(f'{len(todo)} entries in category {args.category}')
    ok, fail = 0, 0
    for idx, name, path, ret, params in todo:
        try:
            new_params, changed = build_new_params(args.category, params)
        except Exception as e:
            print(f'[{idx}] {name}: SKIP (build_new_params error: {e})')
            fail += 1
            continue
        old_params_display = ', '.join(params) if params else '(none)'
        print(f'[{idx}] {name} ({path}): ({old_params_display}) -> ({new_params})')
        if args.apply:
            success, err = apply_fix(path, name, ret, old_params_display, new_params)
            if not success:
                print(f'    FAILED: {err}')
                fail += 1
                continue
        ok += 1
    print(f'\n{ok} {"applied" if args.apply else "would be applied"}, {fail} failed/skipped')


if __name__ == '__main__':
    main()
