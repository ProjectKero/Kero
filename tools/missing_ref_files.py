#!/usr/bin/env python3
"""List library source files that other decomps have and Kero does not.

For each library (MSL, Runtime, MetroTRK, the Dolphin SDK, MusyX, zlib),
collects the .c/.s/.cpp file names in each reference decomp and prints the
ones with no same-named file anywhere under Kero's src/ (fdlibm's e_/s_/k_/w_
prefixes and case are ignored, since Kero's older math ports dropped them).
A missing file is a candidate, not a conclusion: check whether its code is
in the DOL with tools/find_ref_functions.py (C) or its byte comments (asm).

    python tools/missing_ref_files.py
"""
import glob
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DEV = os.path.dirname(ROOT)

# library -> reference directories (relative to C:/Dev)
LIBS = {
    'MSL': ['ac-decomp/src/static/MSL_C.PPCEABI.bare.H', 'pikmin2/src/Dolphin/MSL_C',
            'tww/src/PowerPC_EABI_Support/MSL/MSL_C', 'smstrikers-decomp/src/PowerPC_EABI_Support/MSL/MSL_C'],
    'Runtime': ['ac-decomp/src/static/Runtime.PPCEABI.H', 'pikmin2/src/Dolphin/Runtime',
                'tww/src/PowerPC_EABI_Support/Runtime'],
    'TRK': ['ac-decomp/src/static/TRK_MINNOW_DOLPHIN', 'pikmin2/src/Dolphin/TRK_MINNOW_DOLPHIN',
            'tww/src/TRK_MINNOW_DOLPHIN'],
    'SDK': ['ttyd/libs/dolsdk2004/src', 'pikmin2/src/Dolphin', 'dolsdk2004/src'],
    'MusyX': ['ttyd/libs/musyx/src', 'musyx/src'],
}


def norm(name):
    n = os.path.splitext(os.path.basename(name))[0].lower()
    return re.sub(r'^[eswk]_', '', n)


def main():
    have = {norm(p) for p in glob.glob(os.path.join(ROOT, 'src', '**', '*.*'), recursive=True)
            if p.lower().endswith(('.c', '.s', '.cpp'))}
    for lib, dirs in LIBS.items():
        missing = {}
        for d in dirs:
            base = os.path.join(DEV, d)
            for p in glob.glob(os.path.join(base, '**', '*.*'), recursive=True):
                if not p.lower().endswith(('.c', '.s', '.cpp')):
                    continue
                if norm(p) not in have:
                    missing.setdefault(norm(p), os.path.relpath(p, DEV).replace('\\', '/'))
        print(f'== {lib}: {len(missing)} missing')
        for n, p in sorted(missing.items()):
            print(f'   {n:28} {p}')


if __name__ == '__main__':
    main()
