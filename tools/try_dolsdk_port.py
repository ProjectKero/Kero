"""Usage: python tools/try_dolsdk_port.py <unit> [<dolsdk2004 src path>] [--keep] [--quiet]
   e.g. python tools/try_dolsdk_port.py dolphin/os/OSAlarm
        python tools/try_dolsdk_port.py dolphin/dvd/dvd dvd/dvd.c --keep

Copies the dolsdk2004 source (C:/Dev/ttyd/libs/dolsdk2004/src/<path>,
default: <unit> minus the leading "dolphin/") over src/<unit>.c, builds it,
and prints each retail function's rawdiff result. Without --keep the
original source is restored afterwards. Summary line: identical/total.
"""
import os, shutil, subprocess, sys, tempfile

sys.path.insert(0, 'tools')
from elfutil import raw_bytes_match, list_symbols  # noqa: E402

DOLSDK = 'C:/Dev/ttyd/libs/dolsdk2004/src/'
args = [a for a in sys.argv[1:] if not a.startswith('--')]
unit = args[0].removesuffix('.c')
ref = args[1] if len(args) > 1 else unit.split('/', 1)[1] + '.c'
keep = '--keep' in sys.argv
quiet = '--quiet' in sys.argv
src = 'src/%s.c' % unit
backup = os.path.join(tempfile.gettempdir(), unit.replace('/', '_') + '.orig.c')
if os.path.exists(src):
    shutil.copy(src, backup)
shutil.copy(DOLSDK + ref, src)
try:
    r = subprocess.run(['ninja', 'build/GKREB2/src/%s.o' % unit], capture_output=True, text=True)
    if r.returncode:
        err = [l for l in r.stdout.split('\n') if l.startswith('#')]
        print('%s: COMPILE FAILED' % unit)
        print('\n'.join(err[:12]))
    else:
        o, b = 'build/GKREB2/obj/%s.o' % unit, 'build/GKREB2/src/%s.o' % unit
        ok_n = total = naming = 0
        real = []
        for s in list_symbols(o):
            if s[3] & 0xF != 2 or not s[2]:
                continue
            total += 1
            try:
                ok, d = raw_bytes_match(o, b, s[0])
            except Exception as e:
                ok, d = False, [str(e)[:60]]
            ok_n += ok
            if not ok:
                if all('relocation differs' in str(x) for x in d):
                    naming += 1
                else:
                    real.append(s[0])
            if not quiet:
                print('  %-36s %s' % (s[0], 'IDENTICAL' if ok else '%d diffs %s' % (len(d), str(d[:1])[:110])))
        print('%s: %d/%d identical, %d naming-only, real diffs in: %s' % (unit, ok_n, total, naming, ' '.join(real)))
finally:
    if not keep and os.path.exists(backup):
        shutil.copy(backup, src)
        subprocess.run(['ninja', 'build/GKREB2/src/%s.o' % unit], capture_output=True)
