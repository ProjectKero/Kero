#!/usr/bin/env python3
"""Regenerates the event script dumps: docs/event_scripts/*.txt (kerovm_sim.py
--disasm) and docs/event_scripts_c/*.c (kerovm_decompile.py --all), one per
orig/GKREB2/files/*.db.

Usage:
    python tools/regen_event_scripts.py [--check]

--check: don't write anything, list the dumps that are out of date and exit 1
if there are any. Run it after renaming a native, an opcode or anything else
named in include/game/KeroCodes.h.

Either way it prints, per file, how many of the script container's code words
each dump emits, and exits 1 if a dump leaves any word out. The disassembly
is checked line by line (every instruction line's opcode and operand words
against the container); the C dump by the count its header reports.
"""
import re
import glob
import os
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TOOLS = os.path.join(ROOT, 'tools')
sys.path.insert(0, TOOLS)
from kerovm_sim import covered_words, load_container  # noqa: E402
DB_GLOB = os.path.join(ROOT, 'orig', 'GKREB2', 'files', '*.db')
ASM_DIR = os.path.join(ROOT, 'docs', 'event_scripts')
C_DIR = os.path.join(ROOT, 'docs', 'event_scripts_c')


def read(path):
    if not os.path.exists(path):
        return None
    with open(path, 'rb') as fh:
        return fh.read().replace(b'\r\n', b'\n')  # autocrlf checks out CRLF


def asm_coverage(db, text):
    """(emitted, total) code words of the disassembly `text` of `db`: the words
    of every instruction line, each position emitted once."""
    codes = load_container(db)[1]
    positions = [int(m.group(1), 16) for m in re.finditer(r'^  ([0-9A-F]{5})  ', text, re.M)]
    if len(positions) != len(set(positions)):
        return -1, len(codes)  # an instruction listed twice
    return len(covered_words(codes, positions) & set(range(len(codes)))), len(codes)


def c_coverage(text):
    """(emitted, total) from the C dump's header line."""
    m = re.search(r'; (\d+) code words, (\d+) emitted', text.split('\n', 1)[0]) if text else None
    return (int(m.group(2)), int(m.group(1))) if m else (-1, 0)


def main():
    check = '--check' in sys.argv[1:]
    stale = []
    short = []
    with tempfile.TemporaryDirectory() as tmp:
        subprocess.run([sys.executable, os.path.join(TOOLS, 'kerovm_decompile.py'),
                        '--all', tmp], check=True)
        for db in sorted(glob.glob(DB_GLOB)):
            name = os.path.splitext(os.path.basename(db))[0]
            rel = os.path.relpath(db, ROOT).replace(os.sep, '/')  # goes into the dump header
            asm = subprocess.run([sys.executable, os.path.join(TOOLS, 'kerovm_sim.py'),
                                  '--disasm', rel, '--names', os.path.join(tmp, name + '.c')],
                                 check=True, capture_output=True,
                                 cwd=ROOT, text=True).stdout.encode()
            c = read(os.path.join(tmp, name + '.c'))
            asm_got, total = asm_coverage(db, asm.decode())
            c_got, c_total = c_coverage(c.decode() if c else None)
            print('%-16s %6d code words: disasm %6d, C %6d' % (name, total, asm_got, c_got))
            if asm_got != total or c_got != total or c_total != total:
                short.append(name)
            outputs = [(os.path.join(ASM_DIR, name + '.txt'), asm),
                       (os.path.join(C_DIR, name + '.c'), c)]
            for path, data in outputs:
                if data is None or read(path) == data:
                    continue
                stale.append(os.path.relpath(path, ROOT))
                if not check:
                    with open(path, 'wb') as fh:
                        fh.write(data)
    verb = 'out of date' if check else 'rewrote'
    for p in stale:
        print('%s: %s' % (verb, p))
    print('%d dump(s) %s' % (len(stale), verb))
    for name in short:
        print('incomplete coverage: %s' % name)
    print('%d file(s) with code words left out' % len(short))
    return 1 if (check and stale) or short else 0


if __name__ == '__main__':
    sys.exit(main())
