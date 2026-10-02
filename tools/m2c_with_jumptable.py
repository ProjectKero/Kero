"""Runs m2c on a function that has a `bctr` jump table, building the table's .s
file from the original DOL bytes.

m2c needs the table's contents, which dtk leaves in .data; this reads the table
from build/orig_main.dol (tools/read_dol_bytes.py) and writes
build/scratch/jt_<function>.s with `.4byte <function> + offset` entries, then
runs m2c with it.

usage: python tools/m2c_with_jumptable.py <function> [asm.s]
       asm.s defaults to the auto_01_*.s that defines the function.
"""
import glob
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)


def find_asm(func):
    for path in glob.glob('build/GKREB2/asm/*.s'):
        if re.search(r'^\.fn %s,' % re.escape(func), open(path, errors='replace').read(), re.M):
            return path
    sys.exit('no asm defines %s' % func)


def function_text(path, func):
    text = open(path, errors='replace').read()
    m = re.search(r'^\.fn %s,.*?^\.endfn %s' % (re.escape(func), re.escape(func)), text, re.M | re.S)
    return m.group(0)


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    func = sys.argv[1]
    asm = sys.argv[2] if len(sys.argv) > 2 else find_asm(func)
    body = function_text(asm, func)
    start = int(re.search(r'/\* ([0-9A-F]{8}) ', body).group(1), 16)
    tables = []
    for name in dict.fromkeys(re.findall(r'(jumptable_[0-9A-F]{8})@ha', body)):
        addr = int(name[len('jumptable_'):], 16)
        # the bound check before the table gives the entry count: cmplwi rX, N then bgt
        m = re.search(r'cmplwi r\d+, (0x[0-9a-f]+)\n[^\n]*\bbgt[^\n]*\n[^\n]*' + name, body)
        count = int(m.group(1), 16) + 1 if m else 0
        if not count:
            m = re.search(r'cmplwi r\d+, (0x[0-9a-f]+)', body[:body.index(name)][-600:])
            count = int(m.group(1), 16) + 1 if m else 8
        tables.append((name, addr, count))
    if not tables:
        sys.exit('%s has no jump table' % func)
    lines = ['.section .data', '.balign 4']
    for name, addr, count in tables:
        raw = subprocess.run(['python', 'tools/read_dol_bytes.py', '0x%X' % addr, str(count * 4)], capture_output=True, text=True).stdout.strip()
        lines += ['.global %s' % name, '%s:' % name]
        for i in range(count):
            target = int(raw[i * 8:i * 8 + 8], 16)
            lines.append('\t.4byte %s + 0x%X' % (func, target - start))
    out = 'build/scratch/jt_%s.s' % func
    open(out, 'w').write('\n'.join(lines) + '\n')
    print('; wrote %s (%s)' % (out, ', '.join('%s x%d' % (n, c) for n, _a, c in tables)))
    r = subprocess.run(['python', 'tools/m2c/m2c.py', '-t', 'ppc-mwcc-c', '--context', 'build/ctx_pp2.c', '-f', func, asm, out], capture_output=True, text=True)
    print(r.stdout + r.stderr)


main()
