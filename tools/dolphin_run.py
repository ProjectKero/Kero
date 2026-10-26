"""Runs a game executable in Dolphin unattended: boots it with an input
movie on a clean, isolated profile (no debugger, so it runs at full speed),
dumps the video frames, keeps every KEEP-th one, and stops on a frame count,
a wall-clock limit, or the first trap / program exception.

usage: python tools/dolphin_run.py --dol PATH --tag NAME
           (--script "600:,20:a,..." | --movie FILE.dtm)
           [--frames N] [--seconds S] [--keep K] [--card FILE.gci]
           [--speed 1|0] [--game-id GKREB2]

--dol      the main.dol of an extracted disc to boot (never the loose ELF:
           without the apploader no file lookup works). The retail disc is
           orig/GKREB2/sys/main.dol; ours come from tools/trap_dol.py --disc.
--script   a tools/make_dtm.py script (buttons and analog sticks); compiled
           to a movie named after --tag. The movie's game ID must be what
           Dolphin reports for the disc (GKREB2 for an extracted folder).
--card     a .gci copied into the profile's memory card before the run, so
           every run starts from the same save (a run may write to it).
--frames   stop once this many video frames have been dumped (deterministic:
           a movie replays identically, so frame N is the same moment on
           every disc). Default 3600.
--keep     keep one dumped frame in K (the rest are deleted as they appear);
           1 keeps everything. Default 60.
--window   keep W consecutive frames at each of those points instead of one
           (the ID-colour build alternates ID and normal frames, so a pair
           needs at least 2). Default 1.
--speed    1 = real time, 0 = unlimited (default 0).
--watch    real time, visible window, no frame dumping (lasts --seconds)
--no-frames  skip frame dumping and render with the Null backend (log-only runs,
           e.g. counting invalid memory accesses); the run lasts --seconds.

Output goes to build_nm/dolphin/NAME/: Dump/Frames (the kept frames),
Logs/dolphin.log (OSReport and warnings), movie.dtm. The summary printed at
the end says how the run ended and quotes the first exception, if any.
"""
import argparse
import os
import re
import shutil
import subprocess
import sys
import time

sys.path.insert(0, 'tools')
import make_dtm

DOLPHIN = r'C:\Users\user\Downloads\Dolphin-x64\Dolphin.exe'
ROOT = os.path.join('build_nm', 'dolphin')
FRAME = re.compile(r'framedump_(\d+)\.png$')

LOGGER = '''[Options]
Verbosity = 5
WriteToFile = True
WriteToConsole = False
WriteToWindow = False
[Logs]
OSREPORT = True
OSREPORT_HLE = True
BOOT = True
MASTER = True
POWERPC = True
CORE = True
'''


def write_profile(tag, speed, card, frames=True, watch=False, pad=False):
    profile = os.path.abspath(os.path.join(ROOT, tag))
    if os.path.isdir(profile):
        shutil.rmtree(profile)
    os.makedirs(os.path.join(profile, 'Config'))
    os.makedirs(os.path.join(profile, 'Logs'))
    os.makedirs(os.path.join(profile, 'Dump', 'Frames'))
    with open(os.path.join(profile, 'Config', 'Dolphin.ini'), 'w') as f:
        f.write(f'''[Core]
CPUCore = 1
{'' if frames or watch else 'GFXBackend = Null'}
EmulationSpeed = {'0.000000' if speed == 0 else '1.000000'}
[Interface]
ConfirmStop = False
PauseOnFocusLost = False
UsePanicHandlers = False
[Analytics]
Enabled = False
PermissionAsked = True
[DSP]
DSPThread = True
[Movie]
DumpFrames = {frames}
DumpFramesSilent = True
''')
    with open(os.path.join(profile, 'Config', 'GFX.ini'), 'w') as f:
        f.write('[Settings]\nDumpFramesAsImages = True\nDumpFrames = True\n')
    if pad:
        shutil.copy(os.path.join(os.environ['APPDATA'], 'Dolphin Emulator', 'Config', 'GCPadNew.ini'), os.path.join(profile, 'Config', 'GCPadNew.ini'))
    with open(os.path.join(profile, 'Config', 'Logger.ini'), 'w') as f:
        f.write(LOGGER)
    if card:
        cards = os.path.join(profile, 'GC', 'USA', 'Movie', 'Card A')
        os.makedirs(cards)
        shutil.copy(card, cards)
    return profile


def frame_numbers(frames):
    out = []
    for name in os.listdir(frames):
        m = FRAME.match(name)
        if m:
            out.append(int(m.group(1)))
    return out


def prune(frames, keep, newest, window=1):
    """Delete dumped frames that are not in the first `window` of every
    keep-th run, except the newest few (still being written)."""
    if keep <= 1:
        return
    for n in frame_numbers(frames):
        if n % keep >= window and n < newest - 3:
            try:
                os.remove(os.path.join(frames, f'framedump_{n}.png'))
            except OSError:
                pass


def run(dol, tag, movie, frames=3600, seconds=600, keep=60, card=None, speed=0, dump=True, watch=False, pad=False, window=1):
    profile = write_profile(tag, speed, card, dump, watch, pad)
    frames_dir = os.path.join(profile, 'Dump', 'Frames')
    log = os.path.join(profile, 'Logs', 'dolphin.log')
    args = [DOLPHIN, '-u', profile, '-b', '-e', os.path.abspath(dol)]
    if movie:
        args += ['-m', os.path.abspath(movie)]
    proc = subprocess.Popen(args)
    ended = 'time limit'
    newest = 0
    start = time.time()
    try:
        while time.time() - start < seconds:
            time.sleep(0.5)
            if proc.poll() is not None:
                ended = 'Dolphin exited'
                break
            nums = frame_numbers(frames_dir)
            newest = max(nums) if nums else newest
            prune(frames_dir, keep, newest, window)
            if newest >= frames:
                ended = f'reached frame {newest}'
                break
            if os.path.exists(log):
                with open(log, encoding='utf-8', errors='replace') as f:
                    if 'Program exception' in f.read():
                        time.sleep(1)
                        ended = 'program exception'
                        break
    finally:
        if proc.poll() is None:
            # Ask Dolphin to close (WM_CLOSE) so it flushes its log file; a
            # killed process loses everything it buffered, OSReport lines included.
            subprocess.run(['taskkill', '/PID', str(proc.pid)], capture_output=True)
            try:
                proc.wait(timeout=20)
            except subprocess.TimeoutExpired:
                proc.kill()
                proc.wait()
    nums = frame_numbers(frames_dir)
    newest = max(nums) if nums else newest
    prune(frames_dir, keep, newest + 10, window)
    text = ''
    if os.path.exists(log):
        with open(log, encoding='utf-8', errors='replace') as f:
            text = f.read()
    return {'profile': profile, 'frames': frames_dir, 'ended': ended, 'newest': newest,
            'seconds': round(time.time() - start, 1), 'log': text}


def exception_summary(text):
    """The first Program exception line and its SRR0, or None."""
    m = re.search(r'Program exception[^\n]*around (0x[0-9a-f]+)', text)
    return m.group(1) if m else None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--dol', required=True)
    ap.add_argument('--tag', required=True)
    ap.add_argument('--script')
    ap.add_argument('--movie')
    ap.add_argument('--frames', type=int, default=3600)
    ap.add_argument('--seconds', type=int, default=600)
    ap.add_argument('--keep', type=int, default=60)
    ap.add_argument('--window', type=int, default=1)
    ap.add_argument('--card')
    ap.add_argument('--speed', type=int, default=0)
    ap.add_argument('--pad', action='store_true', help='use your own GCPadNew.ini so a person can play (with --watch)')
    ap.add_argument('--watch', action='store_true', help='for a person watching: real-time speed, the real video backend, no frame dumping; lasts --seconds')
    ap.add_argument('--game-id', default='GKREB2')
    ap.add_argument('--no-frames', action='store_true', help='no frame dumping and the Null video backend: much faster; stops on --seconds, not --frames')
    args = ap.parse_args()
    movie = args.movie
    if args.script:
        os.makedirs(os.path.join(ROOT, args.tag + '_in'), exist_ok=True)
        movie = os.path.join(ROOT, args.tag + '_in', 'movie.dtm')
        polls = make_dtm.write_movie(movie, args.script, args.game_id)
        print(f'{polls} polls -> {movie}')
    result = run(args.dol, args.tag, movie, args.frames, args.seconds, args.keep, args.card, 1 if args.watch else args.speed, not (args.no_frames or args.watch), args.watch, args.pad, args.window)
    exc = exception_summary(result['log'])
    kept = sorted(frame_numbers(result['frames']))
    print(f"{args.tag}: ended by {result['ended']} after {result['seconds']} s, "
          f"{result['newest']} frames dumped, {len(kept)} kept in {result['frames']}")
    inv = len(re.findall(r'Invalid (?:read|write)', result['log']))
    print(f'invalid reads/writes in the log: {inv}')
    if exc:
        print(f'program exception at {exc}')


if __name__ == '__main__':
    main()
