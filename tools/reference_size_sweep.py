#!/usr/bin/env python3
"""Cross-check every real-named Kero function's compiled size against the
project's 3 local reference decomps (pikmin2, ac-decomp, tww) to find
subsystems where the wrong reference is being used.

Background: this project defaults to pikmin2 as its #1 SDK reference (see
kero_pikmin2_sdk_match memory), which holds for the general Dolphin SDK
(GX/OS/VI/PAD/DVD/etc). But 2 whole clusters were found (2026-09-04) where
Kero actually matches ac-decomp/tww instead: TRK_MINNOW_DOLPHIN (the
MetroTRK debug monitor - pikmin2 shipped an older/minimal build) and the
MSL C runtime (printf/float-string conversion/file I/O - same situation).
A real compiled-size mismatch against the assumed reference is a strong,
cheap signal of this failure mode - re-run this after landing any new
"logic-correct but register-tiebreak, ported from pikmin2, not chased
further"-style residual comment to check whether the reference itself is
wrong before spending more effort on codegen tricks.

Usage: python tools/reference_size_sweep.py [--path-filter SUBSTRING]
    --path-filter: only report Kero functions whose *.c file path (looked
    up via configure.py's Object() comments is NOT tracked here - this
    tool only knows function names/sizes from symbols.txt, not which
    file each belongs to) - in practice just eyeball the printed names,
    they're usually self-explanatory by prefix (GX*, OS*, TRK*, etc).
"""
import re
import os
import sys

KERO_SYMBOLS = "config/GKREB2/symbols.txt"
REFERENCES = {
    "pikmin2": "C:/Dev/pikmin2/config/GPVE01/symbols.txt",
    "ac-decomp": "C:/Dev/ac-decomp/config/GAFE01_00/symbols.txt",
    "tww": "C:/Dev/tww/config/GZLE01/symbols.txt",
}

SYM_RE = re.compile(r'^(\S+)\s*=\s*\.text:0x[0-9A-Fa-f]+;\s*//\s*type:function\s+size:0x([0-9A-Fa-f]+)')
PLACEHOLDER_RE = re.compile(r'^(fn_|lbl_|jumptable_|@\d|Nop_[0-9A-Fa-f]{8}$)')


def parse_symbols(path):
    out = {}
    if not os.path.isfile(path):
        return out
    for line in open(path, encoding="utf-8", errors="replace"):
        m = SYM_RE.match(line.strip())
        if m:
            out[m.group(1)] = int(m.group(2), 16)
    return out


def main():
    kero = parse_symbols(KERO_SYMBOLS)
    refs = {name: parse_symbols(path) for name, path in REFERENCES.items()}

    print(f"Kero function symbols: {len(kero)}")
    for name, table in refs.items():
        print(f"  {name}: {len(table)} function symbols" if table else f"  {name}: NOT FOUND at {REFERENCES[name]}")

    real_kero = {n: s for n, s in kero.items() if not PLACEHOLDER_RE.match(n)}
    print(f"\nKero real (non-placeholder) named functions: {len(real_kero)}")

    matches = 0
    mismatches = []
    for name, ksize in real_kero.items():
        hit = {ref_name: table[name] for ref_name, table in refs.items() if name in table}
        if not hit:
            continue
        if all(v == ksize for v in hit.values()):
            matches += 1
        else:
            mismatches.append((name, ksize, hit))

    print(f"Functions with a same-name hit in >=1 reference: {matches + len(mismatches)}")
    print(f"  all-agreeing: {matches}")
    print(f"  MISMATCHED: {len(mismatches)}")

    wrong_ref_signal = []  # matches some non-pikmin2 ref but not pikmin2 (or pikmin2 absent)
    matches_none = []
    other = []
    for name, ksize, hit in mismatches:
        agree = {k for k, v in hit.items() if v == ksize}
        if not agree:
            matches_none.append((name, ksize, hit))
        elif "pikmin2" not in agree and agree:
            wrong_ref_signal.append((name, ksize, hit))
        else:
            other.append((name, ksize, hit))

    def dump(title, rows):
        print(f"\n=== {title} ({len(rows)}) ===")
        for name, ksize, hit in sorted(rows, key=lambda x: -x[1]):
            refstr = ", ".join(f"{k}=0x{v:x}" for k, v in hit.items())
            print(f"  {name}: kero=0x{ksize:x}  {refstr}")

    dump("Matches a non-pikmin2 reference but NOT pikmin2 - wrong-reference signal", wrong_ref_signal)
    dump("Matches NEITHER reference that has this name - worth scrutiny", matches_none)
    dump("Other/mixed (matches pikmin2, differs from others - expected/healthy)", other)


if __name__ == "__main__":
    main()
