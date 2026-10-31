"""Finds every access site of a struct member by compiling with the member replaced by a struct (the compiler type-checks for us).
Usage: python tools/member_sites.py MEMBER OUTDIR HEADER...   (HEADER relative to include/, e.g. game/Actor.h)
Writes OUTDIR/<Header>.json {file: [lines]}; feed it to tools/rename_flag_bits.py.
"""
import sys, os, re, json, glob, subprocess, shutil, concurrent.futures as cf

member = sys.argv[1]
outdir = sys.argv[2]
headers = sys.argv[3:]
os.makedirs(outdir, exist_ok=True)
CC = os.path.abspath('build/compilers/GC/1.3.2/mwcceppc.exe')
BASE = ['-nodefaults', '-proc', 'gekko', '-align', 'powerpc', '-enum', 'int', '-fp', 'hardware', '-Cpp_exceptions', 'off', '-O4,p',
        '-inline', 'auto', '-pragma', 'cats off', '-pragma', 'warn_notinlined off', '-maxerrors', '9999', '-nosyspath', '-cwd', 'source',
        '-RTTI', 'off', '-fp_contract', 'on', '-str', 'reuse', '-use_lmw_stmw', 'on', '-multibyte']
TAIL = ['-i', 'include', '-i', 'build/GKREB2/include', '-DBUILD_VERSION=0', '-DVERSION_GKREB2', '-DNDEBUG=1', '-requireprotos', '-lang=c']
srcs = {f: open(f, encoding='latin-1').read() for f in glob.glob('src/game/*.c')}


def one(header):
    name = os.path.basename(header)
    stem = name[:-2]
    tmp = 'build/tmpinc_' + stem
    shutil.rmtree(tmp, ignore_errors=True)
    dst = os.path.join(tmp, header)
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    text = open(os.path.join('include', header), encoding='latin-1', newline='').read()
    new, n = re.subn(r'\b((?:u8|u16|u32|s8|s16|s32)\s+)%s(\s*;)' % re.escape(member), r'struct { int zz; } %s;' % member, text, count=1)
    if n == 0:
        return stem, None
    open(dst, 'w', encoding='latin-1', newline='').write(new)
    files = [f for f, t in srcs.items() if ('/' + name) in t or stem in t]
    res = {}
    for f in files:
        p = subprocess.run([CC] + BASE + ['-i', tmp] + TAIL + ['-c', f, '-o', tmp + '/x.o'], capture_output=True, text=True,
                           creationflags=0x00000040)
        lines = []
        for b in (p.stdout + p.stderr).split('### mwcceppc.exe Compiler:'):
            m = re.search(r'#\s+(\d+):', b)
            if m and ('Error' in b):
                lines.append(int(m.group(1)))
        if lines:
            res[f.replace(chr(92), '/')] = sorted(set(lines))
    shutil.rmtree(tmp, ignore_errors=True)
    json.dump(res, open(os.path.join(outdir, stem + '.json'), 'w'))
    return stem, sum(len(v) for v in res.values())


with cf.ThreadPoolExecutor(max_workers=int(os.environ.get('JOBS', '4'))) as ex:
    for stem, n in ex.map(one, headers):
        print(stem, n, flush=True)
