#!/usr/bin/env python3
"""List units whose compiled functions come out in a different order from
retail's.

    python tools/function_order_scan.py

Compares the function symbols of build/GKREB2/src/<unit>.o with
build/GKREB2/obj/<unit>.o by name, ignoring functions only one side has
(static helpers retail inlined, or ones our source inlines). A NonMatching
unit links retail bytes, so a wrong order never shows in the DOL; it does
change the unit's literal pool order (pools follow emission order) and can
change what gets inlined. Fix with tools/reorder_functions.py, or by hand
for a `#pragma defer_codegen` unit (emitted in reverse definition order).
Objects of units that no longer exist are reported too; ignore them.
"""
import glob
import os
import subprocess

NM = os.path.abspath('build/binutils/powerpc-eabi-nm.exe')


def functions(path):
    out = subprocess.run([NM, '-n', path], capture_output=True, text=True).stdout
    names = []
    for line in out.splitlines():
        f = line.split()
        if len(f) == 3 and f[1] in ('T', 't'):
            names.append(f[2])
    return names


def main():
    for src in sorted(glob.glob('build/GKREB2/src/**/*.o', recursive=True)):
        src = src.replace(os.sep, '/')
        obj = src.replace('build/GKREB2/src/', 'build/GKREB2/obj/')
        if not os.path.exists(obj):
            continue
        ours, retail = functions(src), functions(obj)
        common = set(ours) & set(retail)
        ours = [f for f in ours if f in common]
        retail = [f for f in retail if f in common]
        for a, b in zip(ours, retail):
            if a != b:
                print('%s: ours has %s where retail has %s' % (src[len('build/GKREB2/src/'):-2], a, b))
                break


if __name__ == '__main__':
    main()
