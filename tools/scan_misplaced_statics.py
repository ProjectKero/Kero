#!/usr/bin/env python3
"""Scan NonMatching functions for misplaced file-local static/global data.

A `static` (or plain file-scoped global) local array/struct with real,
byte-correct content can compile to the WRONG linked address: retail's real
binary places it at a specific fixed address (often already claimed
generically as a raw `u8[]` byte blob by src/game/DolphinRuntimeState.c or
src/game/PersistentGameState.c - this project's 2 big "auto .bss blob" claim
files - under a placeholder name like `lbl_XXXXXXXX`), while our own local
definition lands wherever the compiler places this TU's own .data/.bss
section in the current link order instead.

This shows up in `elfutil.py rawdiff` as a `relocation differs` line where
one side names a real symbol and the other side is MWCC's own internal
auto-generated placeholder name for an unclaimed local static -
`...bss.0`/`...data.0` (literally that text, not a stand-in) - on an
otherwise mostly-correct function.

IMPORTANT FALSE-POSITIVE TRAP #1 (offset-0 self-reference, seen repeatedly
2026-09-11 on WaitingQueue/dvdqueue.c, HorVer/vi.c, RunQueue/OSThread.c,
Ecb/EXIBios.c, ResetFunctionInfo x2/OSAlarm.c+OSMemory.c, DSPInitCode/
OSAudioSystem.c, SwitchThreadCallback/OSThread.c - all directly reconfirmed
via `build/tools/objdiff-cli.exe diff` itself, see the OBJDIFF-CLI section
below, not just report.json): a `...bss.0`/`...data.0` hit, OR an
apparent DIFF_ARG_MISMATCH in objdiff-cli between a dtk auto-suffixed
placeholder name (`Ecb_8026FE70`, `DSPInitCode_80257728`,
`SwitchThreadCallback_8029BE30` - literally `<name-or-blank>_<8-hex-digit
address>`) and our own clean symbols.txt name (`Ecb`, `DSPInitCode`,
`SwitchThreadCallback`), does NOT by itself prove a real misplaced-static
bug. BOTH names resolve to the exact same real address once you look up the
trailing hex digits (dtk's own convention) against the clean name's
symbols.txt entry - confirm this by hand (`grep '^<Name> =' symbols.txt`,
compare to the hex suffix) before concluding anything. Root cause: for the
`...bss.0`/`...data.0` form specifically, some local relocations reference
the ELF section symbol (STT_SECTION, e.g. plain ".bss") instead of a named
symbol - this happens for ANY symbol (static or non-static) sitting at
offset 0 of its own TU's .bss/.data section (extremely common - a file's
first-declared global) - and elfutil.py's name resolution doesn't always
walk that back to the real symbol name. For the dtk-auto-suffix form, it's
simply that objdiff-cli's own diff view does a naive name/symbol-index
compare and was never taught about this project's symbols.txt aliasing (the
exact thing elfutil.py's `_resolve_symbol_name_to_addr` exists to fix, on
the src/ side only - it has no equivalent fix for the retail/obj/ side's
auto-suffix names, which is a real, still-open gap in elfutil.py itself).

IMPORTANT FALSE-NEGATIVE TRAP #2 (CONFIRMED REAL AND NOW FIXED -
InterruptPrioTable in OSInterrupt.c, commit 15ef2bd - kept here as the
worked example, since this exact shape will recur elsewhere): a
`DIFF_ARG_MISMATCH` where retail's side is a dtk address-named label
(`lbl_802589E0`) and ours is a real clean identifier (`InterruptPrioTable`)
with NO symbols.txt entry at all (not even an auto-suffixed one) is NOT
automatically trap #1's false-positive shape. `fuzzy_match_percent` and
objdiff-cli's own `match_percent` both read 100.0 here despite the real gap
- neither metric penalizes a same-instruction/different-relocation-target
diff by itself.

Do NOT try to resolve this by linking main.dol and comparing final absolute
addresses / MAP-file addresses - that number drifts for basically EVERY
still-unconverged symbol project-wide (later NonMatching functions shift
every subsequent .data/.bss address), so "the linked address differs from
the real retail address" is true of thousands of symbols right now and
proves nothing about THIS one specifically. That path looks like a
plausible verification and both a coordinator and an agent chased it before
realizing it answers a different, irrelevant question.

The actual resolution: check `config/GKREB2/splits.txt` for which FILE's
byte range currently swallows the target address. If a generic catch-all
(a `game/sweep_data/sweep_data_XXXXXXXX.c` file, or the big
PersistentGameState.c/DolphinRuntimeState.c auto-blobs) claims that address
range instead of the file whose C source already defines the real named
global, that's the bug: the real symbol and the generic blob's raw
`u8[]`/`lbl_XXXXXXXX` byte array are two independent definitions of the
same bytes, and only the blob's is actually linked. Fix is a splits.txt
range split (shrink the catch-all's claim, add a claim for that sub-range
to the real owning file - a straight truncation if the target sits at
either end of the catch-all's range, matching
kero_data_graduation_link_order_constraint's "needs a physical file split
at the cut" rule) plus a matching symbols.txt rename (`lbl_802589E0` ->
`InterruptPrioTable`, splitting off any leftover alignment-pad bytes into
their own small entry so the file's symbols.txt entries keep tiling with
zero gaps - reference decomps like pikmin2 are useful for confirming the
real size/adjacent-symbol layout, e.g. pikmin2's own InterruptPrioTable is
size 0x2C with a 4-byte pad before the next symbol, same as here). No
AT_ADDRESS pinning needed - once symbols.txt names the address correctly,
the object-level diff is naturally 100% because both sides now literally
have the same name.

THE ACTIONABLE RULE, given both traps: neither `report.json`'s
fuzzy_match_percent NOR objdiff-cli's match_percent can be trusted alone in
either direction (100% doesn't prove no bug - trap #2; <100% doesn't prove
a bug - trap #1). The only sound check is: get BOTH sides' relocation
target down to a real numeric address (symbols.txt lookup for a clean name,
trailing-8-hex-digit parse for a dtk/objdiff auto name) and compare the
numbers. If one side has no resolvable address at all (a dtk `lbl_ADDRESS`
name IS resolvable - the address is literally in the name; truly
unresolvable is rare), grep `config/GKREB2/splits.txt` for which file
claims that byte range instead of chasing final link addresses in
main.dol/main.elf.MAP - that number is real but answers a different,
usually irrelevant, project-wide-convergence question.

OBJDIFF-CLI DIRECT CHECK (the authoritative tool report.json itself is
generated from - use this over `elfutil.py rawdiff`'s "IDENTICAL" verdict
when the two disagree, since rawdiff has its own known residual limitation
for unresolvable names - but ALWAYS read the actual instruction diffs, per
trap #1, before trusting a non-100% match_percent as real):
    build/tools/objdiff-cli.exe diff -1 <obj/X.o> -2 <src/X.o> -o - <fn>
`-o -` is required for one-shot JSON to stdout (no `-o` opens an
interactive/blocking mode that hangs a non-interactive shell). Output is
`{"left": {...}, "right": {...}}`, each with a `symbols` list; find the
entry whose `name` equals the function, read its top-level `match_percent`
(NOT the unit-wide one) and its `instructions` list - any entry with
`diff_kind` other than absent/NONE is a real, currently-flagged difference;
`DIFF_ARG_MISMATCH` entries carry the actual mnemonic/operands/relocation
so you can see exactly what differs (or, per trap #1, doesn't really).

A STRUCTURAL heuristic that sounded promising but turned out UNRELIABLE:
checking whether a symbol's real address (from symbols.txt) falls inside its
declaring file's own claimed range in config/GKREB2/splits.txt. This
produced every one of the false positives listed in trap #1 above (e.g.
EXIBios.c's `Ecb` has NO .bss claim at all in splits.txt, yet links
correctly - confirmed IDENTICAL). splits.txt governs the dtk-side object
SPLIT (retail DOL -> per-file comparison .o), not this project's own build's
actual link placement - the two are only loosely correlated, and the
project's real link order/address assignment comes from elsewhere. Don't
use "does splits.txt claim this address for this file" as a substitute for
an actual rawdiff.

Usage:
    python tools/scan_misplaced_statics.py [--max-size N] [--min-fuzzy P] [--max-fuzzy P] [--limit N]

Prints (pct, unit, function, hit_count, total_diff_count) sorted by
hit_count descending, plus the actual matched relocation-differs lines
for the top hits so you can eyeball the two symbol names immediately.
"""
import argparse
import json
import re
import subprocess
import sys


def unit_to_paths(unit_name):
    rel = unit_name.split('/', 1)[1]
    return f'build/GKREB2/obj/{rel}.o', f'build/GKREB2/src/{rel}.o'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--max-size', type=int, default=2000)
    ap.add_argument('--min-fuzzy', type=float, default=50.0)
    ap.add_argument('--max-fuzzy', type=float, default=99.9)
    ap.add_argument('--limit', type=int, default=400, help='max candidates to actually rawdiff (perf)')
    ap.add_argument('--report', default='build/GKREB2/report.json')
    args = ap.parse_args()

    d = json.load(open(args.report))
    candidates = []
    for u in d['units']:
        for f in u.get('functions', []):
            pct = f.get('fuzzy_match_percent')
            size = int(f.get('size', 0) or 0)
            if pct is not None and args.min_fuzzy <= pct < args.max_fuzzy and 0 < size <= args.max_size:
                candidates.append((pct, u['name'], f['name']))
    candidates.sort(key=lambda r: -r[0])
    candidates = candidates[:args.limit]
    print(f'scanning {len(candidates)} candidates', file=sys.stderr)

    hits = []
    for idx, (pct, unit, fn) in enumerate(candidates):
        if idx % 25 == 0:
            print(f'  ...{idx}/{len(candidates)}', file=sys.stderr)
        obj, src = unit_to_paths(unit)
        try:
            out = subprocess.run(
                ['python', 'tools/elfutil.py', 'rawdiff', obj, src, fn],
                capture_output=True, text=True, timeout=15,
            ).stdout
        except Exception:
            continue
        lines = [l for l in out.splitlines() if l.strip().startswith('+0x')]
        if not lines:
            continue
        blob_lines = [l for l in lines if re.search(r"'\.\.\.(bss|data)\.0'", l)]
        if blob_lines:
            hits.append((pct, unit, fn, len(blob_lines), len(lines), blob_lines))

    hits.sort(key=lambda r: -r[3])
    for pct, unit, fn, hit_n, total_n, blob_lines in hits:
        print(f'{pct:.2f}\t{unit}\t{fn}\thits={hit_n}\ttotal={total_n}')
        for l in blob_lines[:3]:
            print(f'    {l.strip()}')


if __name__ == '__main__':
    main()
