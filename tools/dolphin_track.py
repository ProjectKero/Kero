"""Samples a Dolphin run through the GDB stub: every STEP seconds it halts the
game and prints the game state block and the main thread's call stack (so
"which of our functions is it in" needs no picture; Dolphin's screenshots
and frame dumps come out empty here).

usage: python tools/dolphin_track.py --profile DIR --movie FILE [--dol PATH]
                                     [--seconds N] [--step N]

Boots build_nm/game/sys/main.dol (an all-source disc from tools/build_nm.py
and tools/trap_dol.py) by default. Note the `state=` column reads
g_gameStateIndex at a fixed address that only fits the current build_nm
layout; the call stack is the reliable column.
"""
import os, re, subprocess, socket, sys, time
sys.path.insert(0, 'tools')
import dolphin_coverage as dc
import argparse
ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument('--profile', required=True)
ap.add_argument('--movie', required=True)
ap.add_argument('--dol', default='build_nm/game/sys/main.dol')
ap.add_argument('--seconds', type=int, default=400)
ap.add_argument('--step', type=int, default=25)
args = ap.parse_args()
profile = args.profile; dc.set_gdb_port(profile, 2345)
total, step = args.seconds, args.step
proc = subprocess.Popen([dc.DOLPHIN, '-u', profile, '-d', '-b', '-e', os.path.abspath(args.dol), '-m', args.movie])
syms = dc.load_symbols()
try:
    sock = None
    for _ in range(120):
        try: sock = socket.create_connection(('127.0.0.1', 2345), timeout=2); break
        except OSError: time.sleep(1)
    g = dc.Gdb(sock); g.request('?'); g.send('c'); t0 = time.time()
    while time.time() - t0 < total:
        time.sleep(step)
        sock.sendall(b'\x03'); g.packet(timeout=10)
        while g.packet(timeout=0.5) is not None: pass
        def rd(a, n=4):
            reply = g.request(f'm{a:x},{n:x}')
            try:
                return bytes.fromhex(reply)
            except ValueError:  # the stub answers E.. for an unreadable address
                return bytes(n)
        w = lambda a: int.from_bytes(rd(a), 'big')
        st = int.from_bytes(rd(0x8029C020, 2), 'big'); nx = int.from_bytes(rd(0x8029C028, 2), 'big', signed=True)
        fl = w(0x8029C024); fe = w(0x8029d2d8)
        ph = rd(fe, 4).hex() if fe else '-'
        # main thread = the one whose backtrace has main
        bt = ''
        t = w(0x800000DC)
        while t:
            sp = w(t + 4); names = []; fp = sp
            for _ in range(10):
                if not (0x80000000 <= fp < 0x81800000): break
                names.append(dc.describe(syms, w(fp + 4)))
                b = w(fp)
                if b <= fp: break
                fp = b
            if any(n.startswith('MainLoop') for n in names): bt = ' < '.join(names[:5])
            t = w(t + 0x2FC)
        print(f'{int(time.time()-t0):4d}s state={st} next={nx} flags={fl:#x} fe={ph} main: {bt}', flush=True)
        g.send('c')
finally:
    proc.kill()
