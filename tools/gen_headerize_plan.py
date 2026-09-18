"""One-off plan generator for the "eliminate every scattered extern"
initiative. Builds a plan.json for tools/fix_scattered_externs.py
--apply-plan covering every SINGLE_CALLER_NO_HEADER / MULTI_CALLER_NO_HEADER
entry that is NOT flagged as a signature disagreement (i.e. already
internally consistent - safe to mechanically extract to a header).

Usage:
    python tools/gen_headerize_plan.py [--limit N] [--category CAT] out.json
"""
import argparse
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(__file__))
from scan_scattered_externs import (  # noqa: E402
    scan_headers, scan_definitions, scan_externs, classify,
)

# Types that need their own #include beyond <dolphin/types.h>, keyed by
# the bare type name as it appears in a normalized signature.
KNOWN_TYPE_HEADERS = {
    'ActorEventRecord': 'game/ActorEventRecord.h',
    'Mtx44': 'dolphin/mtx.h',
    'Mtx': 'dolphin/mtx.h',
    'OSThread': 'dolphin/os.h',
    'OSContext': 'dolphin/os.h',
    'GXTexObj': 'dolphin/gx.h',
    'GXVtxFmt': 'dolphin/gx/GXEnum.h',
    'VITVMode': 'dolphin/vi.h',
    'DSError': 'TRK_MINNOW_DOLPHIN/trkenum.h',
    'MessageCommandID': 'TRK_MINNOW_DOLPHIN/trkenum.h',
    'GXColor': 'dolphin/gx/GXTypes.h',
    'PadSlot': 'game/GameSystem.h',
    'CourseSelectState': 'game/CourseSelectState.h',
    'CharacterSelectState': 'game/CharacterSelectState.h',
    'Vec': 'dolphin/vec.h',
}

# Types that are file-local (not exported by any header) - an entry whose
# signature references one of these is NOT safe to mechanically headerize
# (the type itself would need exporting first, a bigger change than this
# pass should make). Skip such entries entirely rather than guess.
LOCAL_ONLY_TYPES = {'print_format', 'VITiming', 'SoundEventExtraParams', 'FoundNodeResult'}


def split_ret_name(ret):
    """'void *' -> ('void *', True) meaning ret ends with a pointer star
    (no space needed before the function name); 'void' -> ('void', False)."""
    ret = ret.strip()
    return ret, ret.endswith('*')


def build_signature(ret, name, args):
    ret, starred = split_ret_name(ret)
    sep = '' if starred else ' '
    return f'{ret}{sep}{name}({args})'


def header_includes_for(sig_text):
    # apply_plan() itself wraps each entry in quotes (or leaves '<...>'
    # forms alone) - pass bare paths here, never pre-quote. De-dupe in
    # case 2+ referenced types share the same real header.
    incs = ['<dolphin/types.h>']
    seen = set()
    for type_name, header in KNOWN_TYPE_HEADERS.items():
        if re.search(r'\b' + re.escape(type_name) + r'\b', sig_text) and header not in seen:
            incs.append(header)
            seen.add(header)
    return incs


def header_path_for(name, def_hits, callers):
    if def_hits:
        cpath = def_hits[0][0]  # 'src/game/Foo.c'
    else:
        cpath = callers[0]
    cpath = cpath.replace('\\', '/')
    assert cpath.startswith('src/')
    rel = cpath[len('src/'):]
    d = os.path.dirname(rel)
    return f'include/{d}/{name}.h'.replace('//', '/')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out')
    ap.add_argument('--limit', type=int, default=None)
    ap.add_argument('--category', choices=['SINGLE_CALLER_NO_HEADER', 'MULTI_CALLER_NO_HEADER'])
    ap.add_argument('--skip-no-definition', action='store_true',
                     help='only include entries that have a confirmed definition file (safest subset)')
    args = ap.parse_args()

    headers = scan_headers()
    defs = scan_definitions()
    externs, file_texts = scan_externs()
    results = classify(externs, headers, defs, file_texts)

    plan = []
    skipped_no_def = 0
    skipped_bad_name = 0
    for r in results:
        if r['disagreement']:
            continue
        if r['category'] not in ('SINGLE_CALLER_NO_HEADER', 'MULTI_CALLER_NO_HEADER'):
            continue
        if args.category and r['category'] != args.category:
            continue
        if not re.match(r'^[A-Za-z_]\w*$', r['name']):
            skipped_bad_name += 1
            continue
        if args.skip_no_definition and not r['definition']:
            skipped_no_def += 1
            continue

        sig = r['extern_signatures'][0]  # already-agreed signature (non-disagreement)
        m = re.match(r'^(.*?)\(([^)]*)\)$', sig)
        if not m:
            continue
        ret, argtext = m.group(1).strip(), m.group(2).strip()
        if any(re.search(r'\b' + re.escape(t) + r'\b', ret + ' ' + argtext) for t in LOCAL_ONLY_TYPES):
            continue
        signature = build_signature(ret, r['name'], argtext)
        header_path = header_path_for(r['name'], r['definition'], r['callers'])

        plan.append({
            'name': r['name'],
            'header_path': header_path,
            'signature': signature,  # apply_plan() appends its own trailing ';'
            'callers': r['callers'],
            'header_includes': header_includes_for(signature),
        })
        if args.limit and len(plan) >= args.limit:
            break

    with open(args.out, 'w', encoding='utf-8') as f:
        json.dump(plan, f, indent=1)
    print(f'{len(plan)} plan entries written to {args.out} '
          f'({skipped_no_def} skipped: no definition, {skipped_bad_name} skipped: odd name)')


if __name__ == '__main__':
    main()
