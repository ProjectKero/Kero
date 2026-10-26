#!/usr/bin/env python3
"""Regenerates the event script dumps: docs/event_scripts/*.txt (kerovm_sim.py
--disasm) and docs/event_scripts_c/*.c (kerovm_decompile.py --all), one per
orig/GKREB2/files/*.db.

Usage:
    python tools/regen_event_scripts.py [--check]

--check: don't write anything, list the dumps that are out of date and exit 1
if there are any. Run it after renaming a native, an opcode or anything else
named in include/game/KeroCodes.h.
"""
import glob
import os
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TOOLS = os.path.join(ROOT, 'tools')
DB_GLOB = os.path.join(ROOT, 'orig', 'GKREB2', 'files', '*.db')
ASM_DIR = os.path.join(ROOT, 'docs', 'event_scripts')
C_DIR = os.path.join(ROOT, 'docs', 'event_scripts_c')


def read(path):
    if not os.path.exists(path):
        return None
    with open(path, 'rb') as fh:
        return fh.read().replace(b'\r\n', b'\n')  # autocrlf checks out CRLF


def main():
    check = '--check' in sys.argv[1:]
    stale = []
    with tempfile.TemporaryDirectory() as tmp:
        subprocess.run([sys.executable, os.path.join(TOOLS, 'kerovm_decompile.py'),
                        '--all', tmp], check=True)
        for db in sorted(glob.glob(DB_GLOB)):
            name = os.path.splitext(os.path.basename(db))[0]
            rel = os.path.relpath(db, ROOT).replace(os.sep, '/')  # goes into the dump header
            asm = subprocess.run([sys.executable, os.path.join(TOOLS, 'kerovm_sim.py'),
                                  '--disasm', rel], check=True, capture_output=True,
                                 cwd=ROOT, text=True).stdout.encode()
            outputs = [(os.path.join(ASM_DIR, name + '.txt'), asm),
                       (os.path.join(C_DIR, name + '.c'), read(os.path.join(tmp, name + '.c')))]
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
    return 1 if check and stale else 0


if __name__ == '__main__':
    sys.exit(main())
