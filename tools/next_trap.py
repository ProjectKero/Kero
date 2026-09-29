"""Finds the next undecompiled function the game reaches: rebuilds the
all-source game (build_nm.py), writes the trapped disc (trap_dol.py), boots
it in Dolphin with an input movie until the first trap fires, closes
Dolphin, and names the trapped function and its caller.

usage: python tools/next_trap.py --profile DIR --movie FILE [--seconds N]
                                 [--no-build]

--profile is a Dolphin user directory set up for these runs (log file
enabled with OSREPORT; see the kero-dolphin-trap-run memory), passed as
`-u`. It must not be one a person is playing in. Also lists any invalid
reads/writes Dolphin logged (retail makes none, so each is our bug).
"""
import argparse
import os
import re
import subprocess
import sys
import time

DOLPHIN = r'C:\Users\user\Downloads\Dolphin-x64\Dolphin.exe'
DISC = os.path.join('build_nm', 'game')
MAP = os.path.join('build_nm', 'GKREB2', 'main.elf.MAP')
MAP_SYMBOL = re.compile(r'^\s+[0-9a-f]{8} ([0-9a-f]{6,8}) ([0-9a-f]{8})\s+4 (\S+)\s+(\S+\.o)')


def load_map():
    syms = []
    with open(MAP, encoding='utf-8', errors='replace') as f:
        for line in f:
            m = MAP_SYMBOL.match(line)
            if m:
                syms.append((int(m.group(2), 16), int(m.group(1), 16), m.group(3), m.group(4)))
    return syms


def describe(syms, addr):
    for start, size, name, obj in syms:
        if start <= addr < start + size:
            return f'{name}+{addr - start:#x} ({obj}, size {size:#x})'
    return '?'


def run(profile, movie, seconds):
    log = os.path.join(profile, 'Logs', 'dolphin.log')
    if os.path.exists(log):
        os.remove(log)
    args = [DOLPHIN, '-u', profile, '-b', '-e', os.path.abspath(os.path.join(DISC, 'sys', 'main.dol'))]
    if movie:
        args += ['-m', movie]
    proc = subprocess.Popen(args)
    text = ''
    try:
        deadline = time.time() + seconds
        while time.time() < deadline and proc.poll() is None:
            time.sleep(2)
            if os.path.exists(log):
                with open(log, encoding='utf-8', errors='replace') as f:
                    text = f.read()
                if 'Program exception' in text:
                    time.sleep(1)
                    with open(log, encoding='utf-8', errors='replace') as f:
                        text = f.read()
                    break
    finally:
        if proc.poll() is None:
            proc.kill()
    return text


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--profile', required=True)
    ap.add_argument('--movie')
    ap.add_argument('--seconds', type=int, default=600)
    ap.add_argument('--no-build', action='store_true')
    args = ap.parse_args()

    if not args.no_build:
        subprocess.run([sys.executable, 'tools/build_nm.py'], check=True)
        subprocess.run([sys.executable, 'tools/trap_dol.py', '--disc', DISC, '--short-movies', '30'], check=True)

    text = run(args.profile, args.movie, args.seconds)
    syms = load_map()
    if 'recorded game' in text:
        print('warning: the movie was rejected (game ID mismatch)')
    faults = {}
    for m in re.finditer(r'Invalid (read|write) from (0x\w+), PC = (0x\w+)', text):
        faults.setdefault(int(m.group(3), 16), (m.group(1), m.group(2)))
    for pc, (kind, addr) in faults.items():
        print(f'invalid {kind} of {addr} at {describe(syms, pc)}')
    srr0 = re.search(r'SRR0 = 0x([0-9a-f]+)', text)
    if not srr0:
        print(f'no trap within {args.seconds}s')
        return
    lr = re.search(r'LR   = 0x([0-9a-f]+)', text)
    print('trap:  ', describe(syms, int(srr0.group(1), 16)))
    if lr:
        print('caller:', describe(syms, int(lr.group(1), 16)))


if __name__ == '__main__':
    main()
