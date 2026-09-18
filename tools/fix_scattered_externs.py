"""Apply fixes for the "scattered extern" anti-pattern found by
tools/scan_scattered_externs.py.

Two modes:

  --duplicates   Fully automatic: for every DUPLICATE_OF_HEADER finding (a
                 real include/**/*.h already declares the name), delete the
                 caller's local extern(s) and add a #include of the real
                 header instead. The header's own declared signature is
                 always authoritative - never re-derived from the extern.

  --apply-plan   Apply a hand-built plan (JSON list of {name, header_path,
                 signature, includes_needed}) for the MULTI_CALLER_NO_HEADER/
                 SINGLE_CALLER_NO_HEADER cases, where picking the right
                 target header (a new per-function file vs. an existing
                 subsystem umbrella header like TRK_MINNOW_DOLPHIN/trk.h)
                 needs a human/agent judgment call per entry - see
                 tools/scan_scattered_externs.py's own docstring for the
                 3-way classification this is completing.

Both modes only ever touch caller .c files' extern declarations/#includes
and (for --apply-plan, when creating a brand new header) the new header
file itself - never a function body.

Usage:
    python tools/fix_scattered_externs.py --duplicates [--dry-run]
    python tools/fix_scattered_externs.py --apply-plan plan.json [--dry-run]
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
    is_at_address_pseudo_call, type_sig,
)


def extern_match_re(name):
    """A regex that finds only local extern declarations of exactly `name`
    (top-level or function-local), matching scan_scattered_externs.EXTERN_RE
    but anchored to one specific function name and operating on RAW file
    text (comments intact) so deletion never touches surrounding comments.

    Includes a trailing same-line `/* ... */` comment (if any) in the
    match, so the whole declaration-plus-its-own-comment is removed as one
    unit. FIXED 2026-09-13: the previous version stopped at the `;` and
    only consumed trailing whitespace/one newline, so a trailing comment on
    the SAME line survived deletion and got glued onto whatever text
    followed (the next surviving line, once its own leading newline was
    also eaten) - a real, silent text-corruption bug found by inspecting
    --duplicates output by hand (game/EndingState.c and 3 other files each
    got a mangled fused comment / a comment spliced into the middle of a
    following declaration). Comments are single-line here project-wide, so
    non-DOTALL `.` is intentional - this must never match across a real
    newline.

    FIXED 2026-09-13 (second bug, same day): `extern` was matched
    anywhere in the text, including as a plain English word inside an
    UNRELATED comment's own prose (this project's comments routinely say
    things like "own local extern comment") - the non-greedy
    `[^;{}()]+?` gap between `extern` and the target name has no
    parens/braces/semicolons to stop it, so it can bridge straight
    through a comment's closing `*/` and a following newline into the
    START of the NEXT REAL declaration, deleting from mid-comment through
    that entire next line and splicing the two together (found via
    game/MaybeInitSlideshowState.c: removing fn_8013FC14's own extern
    fused the END of the PRECEDING line's comment - which happened to
    contain the words "own local extern comment" - directly onto the
    START of the FOLLOWING extern declaration, deleting a real,
    still-needed declaration along with it). Anchoring `extern` to real
    line-start (MULTILINE `^`, only leading spaces/tabs allowed before
    it) prevents this, since no real declaration in this project's style
    ever starts mid-line and no comment's own prose is ever indented
    consistently that way as the FIRST thing on its line."""
    return re.compile(
        r'^[ \t]*extern\s+(?:[^;{}()]+?)\b' + re.escape(name) +
        r'\s*\([^;{}]*\)\s*;[ \t]*(?:/\*.*?\*/[ \t]*)?\n?', re.MULTILINE)


def existing_includes(text):
    """Both quote and angle-bracket forms count - a file that already has
    `#include <TRK_MINNOW_DOLPHIN/trk.h>` must not also get a redundant
    `#include "TRK_MINNOW_DOLPHIN/trk.h"` appended."""
    return (set(re.findall(r'#include\s*"([^"]+)"', text)) |
            set(re.findall(r'#include\s*<([^>]+)>', text)))


# dolphin/__start.h mirrors __start.c's own local declarations (including
# actual variable *definitions*, not just prototypes) but is never itself
# #include-d by any file - it's a dead/orphaned header, not a live shared
# one. Including it into __start.c produces duplicate-definition errors
# (found the hard way: an earlier automated pass here tried it). Excluded
# so it's never picked as "the real header" to consolidate onto.
DEAD_HEADERS = {'include/dolphin/__start.h'}


def header_include_path(header_path):
    """'include/game/AllocActor.h' -> 'game/AllocActor.h'"""
    p = header_path.replace('\\', '/')
    if p.startswith('include/'):
        p = p[len('include/'):]
    return p


def insert_include(text, include_rel_path, angle=False):
    """Insert `#include "include_rel_path"` (or `#include <include_rel_path>`
    if angle=True) right after the last existing
    #include (or at the very top if there are none).

    FIXED 2026-09-13: an #include line commonly carries a trailing
    `/* ... */` comment that CONTINUES on following lines (this project's
    own convention for documenting why a header is needed) - the old
    version inserted immediately after the #include's own line, landing
    the new #include INSIDE that still-open block comment, where it's
    just comment text - not a real preprocessor directive, and the
    caller-side code that used to have a working local extern silently
    lost its declaration entirely (found via game/fn_8009E96C.c: the new
    #include for fn_800A1200.h landed inside CardWorkerJobs.h's own
    trailing comment, and the file compiled anyway only by luck of
    another still-permissive path - not something to rely on). Now scans
    forward from the #include line for an unterminated block comment and
    inserts after it actually closes."""
    lines = text.split('\n')
    last_include_idx = -1
    for i, line in enumerate(lines):
        if re.match(r'\s*#include\b', line):
            last_include_idx = i
    new_line = f'#include <{include_rel_path}>' if angle else f'#include "{include_rel_path}"'
    if last_include_idx == -1:
        lines.insert(0, new_line)
        return '\n'.join(lines)
    insert_idx = last_include_idx + 1
    open_comment = lines[last_include_idx].count('/*') > lines[last_include_idx].count('*/')
    while open_comment and insert_idx < len(lines):
        if '*/' in lines[insert_idx]:
            open_comment = lines[insert_idx].count('/*') > lines[insert_idx].count('*/')
            insert_idx += 1
            break
        insert_idx += 1
    lines.insert(insert_idx, new_line)
    return '\n'.join(lines)


def fix_duplicates(dry_run):
    headers = scan_headers()
    defs = scan_definitions()
    externs, file_texts = scan_externs()
    results = classify(externs, headers, defs, file_texts)

    # {header_path: {name: type_sig}} - every name that header declares,
    # not just the one currently being considered. Needed for the
    # wholesale-include-conflict check below: a header can carry several
    # unrelated functions, and a caller may already have a local extern
    # for one of THOSE siblings whose real header type would regress that
    # caller (this project has several hand-documented cases of exactly
    # this - e.g. game/ActorEventHandlerCluster_8002D9D4.c's own comment
    # on MaybeSetActorExtraDataFlag0x2At0x21/MaybeSetActorExtraDataFields
    # 0x22And0x60 sharing SetActorExtraDataFlag0x2At0x21.h). #include-ing
    # the header to consolidate ONE name would silently pull in the
    # OTHER name's real (and here, wrong-for-this-caller) prototype too,
    # producing a hard MWCC redeclaration error - or worse, a silent
    # regression if the two signatures happen to both compile.
    header_all_decls = {}
    for nm, hits in headers.items():
        for hpath, hsig in hits:
            header_all_decls.setdefault(hpath, {})[nm] = type_sig(hsig)

    # {(cpath, name): type_sig} - every local extern's type signature, so
    # the conflict check above can tell "no local extern for this sibling"
    # apart from "local extern for this sibling, and it agrees anyway".
    caller_extern_sig = {}
    for nm, occs in externs.items():
        for cpath, sig in occs:
            caller_extern_sig.setdefault((cpath, nm), set()).add(type_sig(sig))

    changed_files = {}
    n_fixed = 0
    n_skipped = 0
    n_disagreement_skipped = 0
    n_wholesale_conflict_skipped = 0
    for r in results:
        if r['category'] != 'DUPLICATE_OF_HEADER':
            continue
        if len(r['header']) != 1:
            print(f"SKIP {r['name']}: {len(r['header'])} headers declare "
                  f"this name (ambiguous) - {[h[0] for h in r['header']]}")
            n_skipped += 1
            continue
        header_path, _hsig = r['header'][0]
        if header_path in DEAD_HEADERS:
            print(f"SKIP {r['name']}: header {header_path} is a known-dead "
                  f"(never #include-d) header, not a real consolidation "
                  f"target")
            n_skipped += 1
            continue
        if r['disagreement']:
            # Real type-level disagreement between this extern and the
            # header - NOT safe to auto-apply. This project has multiple
            # documented cases (the ActorEventHandlerCluster dispatch-table
            # files' deliberately-loose s32 argument types being the big
            # one) where the "wrong" local extern is intentional and
            # switching to the header's real types would regress an
            # already-matched function's register allocation. These need
            # individual disasm-backed review - see tools/scan_scattered_
            # externs.py's own --category DUPLICATE_OF_HEADER --disagreements-only.
            n_disagreement_skipped += 1
            continue
        rel_include = header_include_path(header_path)
        name = r['name']
        sibling_sigs = header_all_decls.get(header_path, {})
        pat = extern_match_re(name)
        for cpath in r['callers']:
            # Wholesale-conflict guard: does this header declare any OTHER
            # name for which THIS caller already has a local extern whose
            # type signature disagrees with that other name's real header
            # type? If so, #include-ing the header here would either hard
            # error (MWCC redeclaration) or silently swap in a real
            # signature this caller was deliberately avoiding. Skip this
            # caller entirely rather than guess.
            conflict = None
            for other_name, other_hsig in sibling_sigs.items():
                if other_name == name:
                    continue
                local_sigs = caller_extern_sig.get((cpath, other_name))
                if local_sigs and other_hsig not in local_sigs:
                    conflict = other_name
                    break
            if conflict:
                print(f"SKIP {name} in {cpath}: including {header_path} "
                      f"would also pull in sibling {conflict}'s real "
                      f"signature, which this caller's own local extern "
                      f"deliberately disagrees with")
                n_wholesale_conflict_skipped += 1
                continue
            text = changed_files.get(cpath)
            if text is None:
                with open(cpath, encoding='utf-8') as f:
                    text = f.read()
            if rel_include in existing_includes(text):
                new_text = pat.sub('', text)
            else:
                new_text = pat.sub('', text)
                new_text = insert_include(new_text, rel_include)
            if new_text != text:
                changed_files[cpath] = new_text
                n_fixed += 1
            else:
                print(f"WARN {name}: pattern did not match in {cpath} "
                      f"(no text change)")

    print(f'\n{n_fixed} extern-instance fixes across '
          f'{len(changed_files)} files ({n_skipped} names skipped as '
          f'ambiguous/dead-header, {n_disagreement_skipped} names skipped '
          f'as real disagreements needing individual review, '
          f'{n_wholesale_conflict_skipped} caller-instances skipped as '
          f'wholesale-header sibling conflicts)')

    if not dry_run:
        for cpath, text in changed_files.items():
            with open(cpath, 'w', encoding='utf-8') as f:
                f.write(text)
        print('applied.')
    else:
        print('dry run - no files written.')


def apply_plan(plan_path, dry_run):
    with open(plan_path, encoding='utf-8') as f:
        plan = json.load(f)

    changed_files = {}
    for entry in plan:
        name = entry['name']
        header_path = entry['header_path']
        signature = entry['signature']  # e.g. "void Foo(s32 a, void *b)"
        callers = entry['callers']
        header_includes = entry.get('header_includes', ['<dolphin/types.h>'])
        umbrella = entry.get('umbrella', False)
        self_include_file = entry.get('self_include_file')

        rel_include = header_include_path(header_path)
        pat = extern_match_re(name)

        # FIXED 2026-09-13: must check changed_files (this plan run's own
        # in-progress edits) before falling back to disk - two plan entries
        # sharing one header_path (a real, common case: a header covering
        # several sibling functions from the same .c file) used to check
        # os.path.isfile() only, which is still False for a header this
        # SAME run just staged in memory but hasn't written yet, so the
        # 2nd entry silently overwrote the 1st entry's declaration instead
        # of appending to it - found the hard way (CardFileRecordScan.h
        # ended up missing MaybeScanCardFileRecords, only keeping
        # MaybeWriteCardFileByName, the 2nd of 2 plan entries for that path).
        # FIXED 2026-09-13 (third bug found this session, appending to an
        # EXISTING header): header_includes was silently ignored whenever
        # the target header already existed - only the brand-new-header
        # branch below ever added them. A plan entry appending a
        # declaration whose types need an include the existing header
        # doesn't already have (found via __DVDLowTestAlarm's `OSAlarm
        # *alarm` param, appended to the real include/dolphin/dvd/dvdlow.h
        # which never needed OSAlarm.h before) produces a real compile
        # error - `OSAlarm` an unknown type - not caught until the actual
        # build. Now adds any requested header_includes not already
        # present, right after the header's existing #include block.
        if header_path in changed_files:
            htext = changed_files[header_path]
            for inc in header_includes:
                is_angle = inc.startswith('<')
                inc_rel = inc[1:-1] if is_angle else inc
                if inc_rel not in existing_includes(htext):
                    htext = insert_include(htext, inc_rel, angle=is_angle)
            if re.search(r'\b' + re.escape(name) + r'\s*\(', htext):
                pass
            else:
                idx = htext.rfind('#endif')
                if idx == -1:
                    raise RuntimeError(f'{header_path}: no #endif found')
                htext = htext[:idx] + f'{signature};\n\n' + htext[idx:]
        elif os.path.isfile(header_path):
            with open(header_path, encoding='utf-8') as f:
                htext = f.read()
            for inc in header_includes:
                is_angle = inc.startswith('<')
                inc_rel = inc[1:-1] if is_angle else inc
                if inc_rel not in existing_includes(htext):
                    htext = insert_include(htext, inc_rel, angle=is_angle)
            if re.search(r'\b' + re.escape(name) + r'\s*\(', htext):
                pass  # already declared (umbrella header already has it)
            else:
                # insert before the final #endif
                idx = htext.rfind('#endif')
                if idx == -1:
                    raise RuntimeError(f'{header_path}: no #endif found')
                htext = htext[:idx] + f'{signature};\n\n' + htext[idx:]
        else:
            guard = re.sub(r'[^A-Za-z0-9]', '_', header_path[len('include/'):-2]).upper()
            lines = [f'#ifndef {guard}', f'#define {guard}', '']
            for inc in header_includes:
                if inc.startswith('<'):
                    lines.append(f'#include {inc}')
                else:
                    lines.append(f'#include "{inc}"')
            lines.append('')
            lines.append(f'{signature};')
            lines.append('')
            lines.append('#endif')
            htext = '\n'.join(lines) + '\n'
        changed_files[header_path] = htext

        for cpath in callers:
            text = changed_files.get(cpath)
            if text is None:
                with open(cpath, encoding='utf-8') as f:
                    text = f.read()
            new_text = pat.sub('', text)
            if rel_include not in existing_includes(new_text):
                new_text = insert_include(new_text, rel_include)
            changed_files[cpath] = new_text

        if self_include_file and self_include_file not in callers:
            text = changed_files.get(self_include_file)
            if text is None:
                with open(self_include_file, encoding='utf-8') as f:
                    text = f.read()
            if rel_include not in existing_includes(text):
                changed_files[self_include_file] = insert_include(text, rel_include)

    print(f'{len(plan)} plan entries -> {len(changed_files)} files touched')
    if not dry_run:
        for path, text in changed_files.items():
            os.makedirs(os.path.dirname(path), exist_ok=True)
            with open(path, 'w', encoding='utf-8') as f:
                f.write(text)
        print('applied.')
    else:
        for path in changed_files:
            print(f'  would write: {path}')
        print('dry run - no files written.')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--duplicates', action='store_true')
    ap.add_argument('--apply-plan')
    ap.add_argument('--dry-run', action='store_true')
    args = ap.parse_args()

    if args.duplicates:
        fix_duplicates(args.dry_run)
    elif args.apply_plan:
        apply_plan(args.apply_plan, args.dry_run)
    else:
        print('specify --duplicates or --apply-plan <plan.json>')


if __name__ == '__main__':
    main()
