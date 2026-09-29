"""Logs which undecompiled functions a Dolphin run actually calls, in the
order they are first reached, with their callers - through Dolphin's GDB
stub, so the game runs untouched (no traps, retail code for the parts we
haven't decompiled yet).

usage: python tools/dolphin_coverage.py --profile DIR --dol PATH
                                        [--movie FILE] [--seconds N]
                                        [--port N] [--out FILE]

--dol is the main.dol of an extracted disc built from the all-source
non-matching game (tools/build_nm.py, then tools/trap_dol.py --no-trap
--disc DIR). --profile is a Dolphin user directory (see the
kero-dolphin-trap-run memory); its Dolphin.ini gets `GDBPort` set. The
function list comes from the linker map: every function linked from a
dtk `auto_*` object. A breakpoint goes on each entry; on the first hit the
function and its caller (LR) are logged and the breakpoint is removed, so
only first calls cost a stop.
"""
import argparse
import os
import re
import socket
import subprocess
import sys
import time

sys.path.insert(0, 'tools')
from trap_dol import untouched_functions  # noqa: E402

DOLPHIN = r'C:\Users\user\Downloads\Dolphin-x64\Dolphin.exe'
MAP = os.path.join('build_nm', 'GKREB2', 'main.elf.MAP')
MAP_SYMBOL = re.compile(r'^\s+[0-9a-f]{8} ([0-9a-f]{6,8}) ([0-9a-f]{8})\s+4 (\S+)\s+(\S+\.o)')


class Gdb:
    """Just enough of the GDB remote protocol."""

    def __init__(self, sock):
        self.sock = sock
        self.buf = b''

    def _read(self, n=1, timeout=None):
        self.sock.settimeout(timeout)
        data = self.sock.recv(4096)
        if not data:
            raise ConnectionError('Dolphin closed the GDB connection')
        self.buf += data

    def send(self, payload):
        checksum = sum(payload.encode()) & 0xFF
        self.sock.sendall(b'$' + payload.encode() + b'#' + f'{checksum:02x}'.encode())

    def packet(self, timeout=None):
        """Next packet's payload (acknowledged), or None on timeout."""
        while True:
            start = self.buf.find(b'$')
            end = self.buf.find(b'#', start + 1) if start >= 0 else -1
            if start >= 0 and end >= 0 and len(self.buf) >= end + 3:
                payload = self.buf[start + 1:end].decode(errors='replace')
                self.buf = self.buf[end + 3:]
                self.sock.sendall(b'+')
                return payload
            try:
                self._read(timeout=timeout)
            except socket.timeout:
                return None

    def request(self, payload, timeout=10):
        self.send(payload)
        return self.packet(timeout)


def load_symbols():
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
            return f'{name}+{addr - start:#x}' if addr != start else name
    return f'{addr:08X}'


def set_gdb_port(profile, port):
    path = os.path.join(profile, 'Config', 'Dolphin.ini')
    text = open(path, encoding='utf-8').read()
    text = re.sub(r'^GDBPort *=.*\n', '', text, flags=re.M)
    text = text.replace('[General]\n', f'[General]\nGDBPort = {port}\n', 1)
    open(path, 'w', encoding='utf-8', newline='').write(text)


def read_regs(gdb, stop_reply):
    """(pc, lr): the stop packet carries the PC as register 0x40; LR is 0x43."""
    pc = int(re.search(r'(?:^|;|T..)40:([0-9a-f]{8})', stop_reply).group(1), 16)
    lr = int(gdb.request('p43'), 16)
    return pc, lr


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--profile', required=True)
    ap.add_argument('--dol', required=True)
    ap.add_argument('--movie')
    ap.add_argument('--seconds', type=int, default=300)
    ap.add_argument('--port', type=int, default=2345)
    ap.add_argument('--out')
    ap.add_argument('--also', action='append', default=[], metavar='NAME',
                    help='also break on this decompiled function (a sanity check: MainLoop always runs)')
    ap.add_argument('--only-also', action='store_true', help='break on the --also functions only')
    args = ap.parse_args()

    funcs = [] if args.only_also else untouched_functions(MAP)
    funcs += untouched_functions(MAP, args.also) if args.also and not args.only_also else []
    if args.only_also:
        funcs = [f for f in untouched_functions(MAP, args.also) if f[2] in args.also]
    syms = load_symbols()
    set_gdb_port(args.profile, args.port)
    # -d: Dolphin's JIT only honours breakpoints in debugging mode.
    cmd = [DOLPHIN, '-u', args.profile, '-d', '-b', '-e', os.path.abspath(args.dol)]
    if args.movie:
        cmd += ['-m', args.movie]
    proc = subprocess.Popen(cmd)
    log = []
    try:
        sock = None
        for _ in range(120):
            try:
                sock = socket.create_connection(('127.0.0.1', args.port), timeout=2)
                break
            except OSError:
                time.sleep(1)
        if sock is None:
            raise SystemExit('could not reach the GDB stub (is GDBPort honoured by this Dolphin?)')
        gdb = Gdb(sock)
        print('connected:', gdb.request('?'))
        pending = {}
        for addr, size, name in funcs:
            reply = gdb.request(f'Z0,{addr:x},4')
            if reply != 'OK':
                print(f'  breakpoint at {addr:08X} ({name}) refused: {reply!r}')
            pending[addr] = name
        print(f'{len(pending)} breakpoints set; running for up to {args.seconds}s')
        gdb.send('c')
        deadline = time.time() + args.seconds
        while pending and time.time() < deadline:
            reply = gdb.packet(timeout=1)
            if reply is None:
                continue
            if not reply.startswith(('T', 'S')):
                continue
            pc, lr = read_regs(gdb, reply)
            name = pending.pop(pc, None)
            if name is None:
                print(f'  stopped at {pc:08X}, not one of ours; continuing')
            else:
                line = f'{len(log) + 1:3d}. {describe(syms, pc)}  called from {describe(syms, lr)}'
                print(line, flush=True)
                log.append(line)
                gdb.request(f'z0,{pc:x},4')
            gdb.send('c')
    finally:
        if proc.poll() is None:
            proc.kill()
    if args.out:
        open(args.out, 'w', encoding='utf-8').write('\n'.join(log) + '\n')


if __name__ == '__main__':
    main()
