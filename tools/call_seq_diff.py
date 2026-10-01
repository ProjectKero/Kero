"""Compares the ordered `bl` target sequence of one function in retail vs ours.

usage: python tools/call_seq_diff.py UNIT FUNCTION
  UNIT is the object path under build/GKREB2/obj (e.g. game/SwingAndYAxisMovementStates).

Disassembles both objects with dtk, extracts the function body, and prints a
unified diff of the called symbols in order, so a missing or extra call (the
usual sign of dropped logic in a first-pass port) stands out.
"""
import difflib
import os
import re
import subprocess
import sys


def calls(obj, func):
    out = os.path.join('build', 'scratch', 'callseq_%s.s' % os.path.basename(obj).replace('.o', ''))
    subprocess.run([os.path.abspath(os.path.join('build', 'tools', 'dtk.exe')), 'elf', 'disasm', obj, out], check=True,
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    text = open(out, encoding='utf-8', errors='replace').read()
    m = re.search(r'^\.fn %s,.*?^\.endfn %s' % (re.escape(func), re.escape(func)), text, re.S | re.M)
    if not m:
        raise SystemExit('function %s not found in %s' % (func, obj))
    return re.findall(r'\bbl\s+(\S+)', m.group(0))


def main():
    unit, func = sys.argv[1], sys.argv[2]
    retail = calls('build/GKREB2/obj/%s.o' % unit, func)
    ours = calls('build/GKREB2/src/%s.o' % unit, func)
    print('retail %d calls, ours %d calls' % (len(retail), len(ours)))
    for line in difflib.unified_diff(retail, ours, 'retail', 'ours', lineterm='', n=2):
        print(line)


if __name__ == '__main__':
    main()
