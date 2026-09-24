"""Usage: python tools/version_sweep.py <unit> [version ...] [--add FLAG]... [--remove FLAG]... [--summary]
   e.g. python tools/version_sweep.py TRK_MINNOW_DOLPHIN/Portable/dolphin_trk_glue
        python tools/version_sweep.py dolphin/gx/GXLight current --add "-fp_contract off"

Recompiles src/<unit>.c with its exact ninja command line under every
MWCC version in build/compilers/GC (or just the ones given; `current`
means the unit's configured version) and prints, per version, the rawdiff
difference count of each retail function (0 = IDENTICAL). --add/--remove
append or drop compiler flags (exact text) to test a flag change.
--summary prints one line: identical/total per version. For checking which
compiler and flags a unit/library really used.
"""
import os, re, subprocess, sys, tempfile

sys.path.insert(0, 'tools')
from elfutil import raw_bytes_match, list_symbols  # noqa: E402

args = sys.argv[1:]
adds, removes, pos = [], [], []
summary = False
i = 0
while i < len(args):
    if args[i] == '--add':
        adds.append(args[i + 1]); i += 2
    elif args[i] == '--remove':
        removes.append(args[i + 1]); i += 2
    elif args[i] == '--summary':
        summary = True; i += 1
    else:
        pos.append(args[i]); i += 1

unit = pos[0].removesuffix('.c')
obj = 'build/GKREB2/obj/%s.o' % unit
out = 'build/GKREB2/src/%s.o' % unit
cmd = subprocess.run(['ninja', '-t', 'commands', out], capture_output=True, text=True).stdout.strip().split('\n')[-1]
m = re.search(r'GC[\\/]([^\\/]+)[\\/]mwcceppc\.exe', cmd)
versions = [m.group(1) if v == 'current' else v for v in pos[1:]] or sorted(os.listdir('build/compilers/GC'))
funcs = [s[0] for s in list_symbols(obj) if s[3] & 0xF == 2 and s[2]]
if not summary:
    print('functions:', ' '.join(funcs))
for f in removes:
    cmd = cmd.replace(' ' + f + ' ', ' ')
if adds:
    cmd = cmd.replace(' -c ', ' ' + ' '.join(adds) + ' -c ', 1)
for v in versions:
    tdir = os.path.join(tempfile.gettempdir(), 'vsweep_' + v)
    os.makedirs(tdir, exist_ok=True)
    tmp = os.path.join(tdir, os.path.basename(out))
    c = cmd.replace(m.group(0), m.group(0).replace(m.group(1), v))
    c = re.sub(r' -o \S+', lambda _: ' -o ' + tdir, c).replace('-MMD ', '')
    r = subprocess.run(c, shell=True, capture_output=True, text=True)
    if r.returncode or not os.path.exists(tmp):
        print('%-8s %s compile failed' % (v, unit) if summary else '%-8s compile failed' % v)
        continue
    res = []
    for f in funcs:
        try:
            ok, d = raw_bytes_match(obj, tmp, f)
            res.append(0 if ok else len(d))
        except Exception:
            res.append('-')
    if summary:
        print('%-8s %-40s %d/%d identical' % (v, unit, res.count(0), len(res)))
    else:
        print('%-8s %s' % (v, res))
    os.remove(tmp)
