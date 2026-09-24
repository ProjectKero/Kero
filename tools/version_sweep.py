"""Usage: python tools/version_sweep.py <unit> [version ...]
   e.g. python tools/version_sweep.py TRK_MINNOW_DOLPHIN/Portable/dolphin_trk_glue

Recompiles src/<unit>.c with its exact ninja command line under every
MWCC version in build/compilers/GC (or just the ones given) and prints,
per version, the rawdiff difference count of each retail function
(0 = IDENTICAL). For checking which compiler a unit/library really used.
"""
import os, re, subprocess, sys, tempfile

sys.path.insert(0, 'tools')
from elfutil import raw_bytes_match, list_symbols  # noqa: E402

unit = sys.argv[1].removesuffix('.c')
obj = 'build/GKREB2/obj/%s.o' % unit
out = 'build/GKREB2/src/%s.o' % unit
cmd = subprocess.run(['ninja', '-t', 'commands', out], capture_output=True, text=True).stdout.strip().split('\n')[-1]
versions = sys.argv[2:] or sorted(os.listdir('build/compilers/GC'))
funcs = [s[0] for s in list_symbols(obj) if s[3] & 0xF == 2 and s[2]]
print('functions:', ' '.join(funcs))
BS = chr(92)
m = re.search(r'GC[\\/]([^\\/]+)[\\/]mwcceppc\.exe', cmd)
for v in versions:
    tdir = os.path.join(tempfile.gettempdir(), 'vsweep_' + v)
    os.makedirs(tdir, exist_ok=True)
    tmp = os.path.join(tdir, os.path.basename(out))
    c = cmd.replace(m.group(0), m.group(0).replace(m.group(1), v))
    c = re.sub(r' -o \S+', lambda _: ' -o ' + tdir, c).replace('-MMD ', '')
    r = subprocess.run(c, shell=True, capture_output=True, text=True)
    if r.returncode or not os.path.exists(tmp):
        print('%-8s compile failed' % v)
        continue
    res = []
    for f in funcs:
        try:
            ok, d = raw_bytes_match(obj, tmp, f)
            res.append(0 if ok else len(d))
        except Exception:
            res.append('-')
    print('%-8s %s' % (v, res))
    os.remove(tmp)
