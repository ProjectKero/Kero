"""Build a tools/fix_scattered_externs.py --apply-plan JSON plan covering
the two SAFE (non-disagreement) categories that tool's automatic
--duplicates mode doesn't handle, because picking a new header's path is
a judgment call rather than "reuse the header that already exists":

  - MULTI_CALLER_NO_HEADER, no disagreement: 2+ independent callers
    already agree on one signature, no shared header exists yet. Real
    corroborating evidence - safe to promote into a new header.
  - SINGLE_CALLER_NO_HEADER, no disagreement, WITH a real landed
    definition (r['definition'] truthy): the lone caller's extern
    already matches an actual compiled function body - ground truth,
    safe to promote.

Deliberately EXCLUDES SINGLE_CALLER_NO_HEADER entries with no real
definition (the function is still an undecompiled fn_XXXXXXXX
placeholder) - "no disagreement" there only means nothing exists yet to
contradict the one caller's own unverified guess, not that it's been
confirmed. Baking an unverified single-source guess into a permanent
shared header gives it more authority than it's earned - leave those as
local externs until the function actually lands.

New header path convention: mirror the real definition file's own
directory when one exists (matching this project's established
self-file convention, e.g. AccumulateOptionalFloat.c -> .h); otherwise
mirror the first caller's directory. Skips (with a warning) any name
whose computed header path collides with a header that already declares
a DIFFERENT set of names (never overwrites/misclassifies an existing
umbrella header).

Usage:
    python tools/build_extern_header_plan.py --json build/extern_plan.json
    python tools/fix_scattered_externs.py --apply-plan build/extern_plan.json --dry-run
"""
import argparse
import glob
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(__file__))
from scan_scattered_externs import (  # noqa: E402
    scan_headers, scan_definitions, scan_externs, classify,
)

# Base primitive types every header already gets via <dolphin/types.h> -
# never worth an extra #include.
_BASE_TYPES = {
    'void', 'BOOL', 's8', 'u8', 's16', 'u16', 's32', 'u32', 's64', 'u64',
    'f32', 'f64', 'char', 'int', 'short', 'long', 'float', 'double',
    'signed', 'unsigned',
}

_TYPEDEF_STRUCT_RE = re.compile(
    r'\btypedef\s+(?:struct|union|enum)\s*(?:[A-Za-z_]\w*\s*)?\{.*?\}\s*'
    r'([A-Za-z_]\w*)\s*;', re.DOTALL)
_TYPEDEF_PLAIN_RE = re.compile(
    r'\btypedef\s+(?:struct|union|enum)\s+[A-Za-z_]\w*\s+([A-Za-z_]\w*)\s*;')


def build_type_header_map():
    """{TypeName: header_include_path} for every typedef'd struct/union/enum
    declared anywhere under include/ - used to auto-populate a generated
    header's own #include list for any non-primitive parameter/return
    type, so the generated header actually compiles standalone instead of
    silently relying on whatever the FIRST caller happened to already
    include before it."""
    type_map = {}
    for hpath in glob.glob('include/**/*.h', recursive=True):
        if not os.path.isfile(hpath):
            continue
        hpath_norm = hpath.replace('\\', '/')
        with open(hpath_norm, encoding='utf-8') as f:
            text = f.read()
        text_nc = re.sub(r'/\*.*?\*/', ' ', text, flags=re.DOTALL)
        text_nc = re.sub(r'//[^\n]*', '', text_nc)
        rel = hpath_norm[len('include/'):] if hpath_norm.startswith('include/') else hpath_norm
        for m in _TYPEDEF_STRUCT_RE.finditer(text_nc):
            type_map.setdefault(m.group(1), rel)
        for m in _TYPEDEF_PLAIN_RE.finditer(text_nc):
            type_map.setdefault(m.group(1), rel)
    return type_map


_TOKEN_RE = re.compile(r'\b[A-Za-z_]\w*\b')


def extra_includes_for_signature(norm_signature, type_map, own_rel_path):
    """Scan a normalized 'RET(ARGS)' signature for any token that's a
    known project typedef and return the (deduped, sorted) list of extra
    quoted #include paths needed - excluding the header's own path (a
    self-referential include would be a real bug, and can happen when the
    function's OWN return/param type shares its exact name, e.g. a
    struct returned by pointer from a same-named accessor)."""
    found = set()
    for tok in _TOKEN_RE.findall(norm_signature):
        if tok in _BASE_TYPES:
            continue
        hpath = type_map.get(tok)
        if hpath and hpath != own_rel_path:
            found.add(hpath)
    return sorted(found)


def split_norm_sig(norm_signature):
    """'RET(ARGS)' -> (RET, ARGS)"""
    m = re.match(r'^(.*)\((.*)\)$', norm_signature)
    if not m:
        raise ValueError(f'cannot parse signature: {norm_signature!r}')
    return m.group(1).strip(), m.group(2).strip()


def build_prototype(name, norm_signature):
    ret, args = split_norm_sig(norm_signature)
    sep = '' if ret.endswith('*') else ' '
    return f'{ret}{sep}{name}({args})'


def src_dir_to_header_dir(src_path):
    """'src/game/Foo.c' -> 'game'; 'src/dolphin/os/OSAlarm.c' -> 'dolphin/os'"""
    rel = src_path.replace('\\', '/')
    if rel.startswith('src/'):
        rel = rel[len('src/'):]
    return os.path.dirname(rel)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--json', required=True)
    args = ap.parse_args()

    headers = scan_headers()
    defs = scan_definitions()
    externs, file_texts = scan_externs()
    results = classify(externs, headers, defs, file_texts)
    type_map = build_type_header_map()

    # existing header content, so we can detect a real path collision
    # (a file already exists at the computed path but for something else)
    existing_header_names = {}
    for nm, hits in headers.items():
        for hpath, _hsig in hits:
            existing_header_names.setdefault(hpath, set()).add(nm)

    plan = []
    n_skipped_no_def = 0
    n_skipped_collision = 0
    for r in results:
        if r['disagreement']:
            continue
        if r['category'] not in ('MULTI_CALLER_NO_HEADER', 'SINGLE_CALLER_NO_HEADER'):
            continue
        name = r['name']
        def_hits = r['definition']
        if r['category'] == 'SINGLE_CALLER_NO_HEADER' and not def_hits:
            n_skipped_no_def += 1
            continue

        # Prefer the real definition's own norm signature (ground truth);
        # else every caller already agrees (no disagreement), so any one
        # extern_signatures entry is representative.
        if def_hits:
            def_path, sig = def_hits[0]
            header_dir = src_dir_to_header_dir(def_path)
            self_include_file = def_path
        else:
            sig = r['extern_signatures'][0]
            header_dir = src_dir_to_header_dir(r['callers'][0])
            self_include_file = None

        header_path = f'include/{header_dir}/{name}.h'
        if os.path.isfile(header_path):
            print(f'SKIP {name}: {header_path} already exists on disk '
                  f'(unexpected - not in header scan?) - leaving alone')
            n_skipped_collision += 1
            continue

        prototype = build_prototype(name, sig)
        own_rel = header_path[len('include/'):] if header_path.startswith('include/') else header_path
        extra = extra_includes_for_signature(sig, type_map, own_rel)
        header_includes = ['<dolphin/types.h>'] + extra
        entry = {
            'name': name,
            'header_path': header_path,
            'signature': prototype,
            'callers': r['callers'],
            'header_includes': header_includes,
        }
        if self_include_file:
            entry['self_include_file'] = self_include_file
        plan.append(entry)

    with open(args.json, 'w', encoding='utf-8') as f:
        json.dump(plan, f, indent=2)
    print(f'{len(plan)} plan entries written to {args.json}')
    print(f'({n_skipped_no_def} SINGLE_CALLER entries skipped - no real '
          f'definition landed yet, {n_skipped_collision} skipped as path '
          f'collisions)')


if __name__ == '__main__':
    main()
