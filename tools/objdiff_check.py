#!/usr/bin/env python3
"""Direct, authoritative match check via build/tools/objdiff-cli.exe - the
same tool report.json is generated from, bypassing both report.json's own
fuzzy_match_percent blind spot (can show 100% despite a real gap - see
kero memory / scan_misplaced_statics.py's "trap #2", the InterruptPrioTable
case) and elfutil.py rawdiff's "IDENTICAL" verdict (usually right, but has
its own documented residual limitation for unresolvable local-static
names).

Usage:
    python tools/objdiff_check.py <obj/X.o> <src/X.o> <FunctionName>

Prints each side's real match_percent (NOT the unit-wide one - the specific
function's own) and, for anything less than 100%, every instruction whose
diff_kind isn't NONE - i.e. a real, currently-flagged difference, with full
mnemonic/operand/relocation detail.

IMPORTANT before trusting a non-100% result as a real bug: a DIFF_ARG_MISMATCH
where one side's relocation target is a dtk-auto-suffixed placeholder name
(`<name-or-blank>_<8-hex-digit address>`, e.g. `Ecb_8026FE70`) and the other
is a clean symbols.txt name (`Ecb`) is frequently NOT a real difference -
objdiff-cli does a naive name/symbol-index compare with no idea these two
names denote the identical real address. Resolve both sides to a number
before concluding anything:
  - dtk auto-suffix name: the trailing 8 hex digits ARE the address.
  - clean name: `grep '^<Name> =' config/GKREB2/symbols.txt`.
If the numbers match, it's a false positive (see scan_misplaced_statics.py's
docstring "trap #1" for several confirmed real examples: WaitingQueue,
HorVer, RunQueue, Ecb, ResetFunctionInfo x2, DSPInitCode,
SwitchThreadCallback - ALL confirmed false via this exact tool).
If one side (usually ours) has NO symbols.txt entry and isn't a dtk/objdiff
auto-suffix name, this script cannot resolve it either - that's the
InterruptPrioTable-class case ("trap #2"), and the only way to get real
ground truth is a full link (`configure.py --map`, `ninja ... main.dol`)
followed by reading build/GKREB2/main.elf.MAP and/or disassembling the
built main.dol directly at the address in question.
"""
import json
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def check(obj, src, fn):
    exe = os.path.join(ROOT, 'build', 'tools', 'objdiff-cli.exe')
    out = subprocess.run(
        [exe, 'diff', '-1', obj, '-2', src, '-o', '-', fn],
        capture_output=True, text=True, cwd=ROOT,
    ).stdout
    d = json.loads(out)
    found = False
    for side in ('left', 'right'):
        syms = d.get(side, {}).get('symbols', [])
        for s in syms:
            if s.get('name') != fn:
                continue
            found = True
            insns = s.get('instructions') or []
            mismatches = [
                i for i in insns
                if i.get('diff_kind') not in (None, 'OP_DIFF_NONE', 'INSTRUCTION_DIFF_KIND_NONE')
            ]
            print(f'{fn}: {side} match_percent={s.get("match_percent")} '
                  f'total_instructions={len(insns)} real_diffs={len(mismatches)}')
            for m in mismatches:
                insn = m.get('instruction', {})
                reloc = insn.get('relocation', {})
                print(f'    [{m.get("diff_kind")}] {insn.get("formatted")}'
                      + (f'  (reloc target_symbol={reloc.get("target_symbol")})' if reloc else ''))
    if not found:
        print(f'{fn}: not found in objdiff-cli output (check the symbol name/unit)', file=sys.stderr)


if __name__ == '__main__':
    if len(sys.argv) != 4:
        print(__doc__)
        sys.exit(1)
    check(sys.argv[1], sys.argv[2], sys.argv[3])
