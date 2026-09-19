"""Usage: python tools/musyx_map.py [--version 2.0.3] [--only file.c] [--axio]

Compiles every MusyX runtime source from the ttyd decomp (C:/Dev/ttyd/libs/musyx)
with ttyd's MusyX flags, then finds each compiled function in Kero's retail
code (0x80102C18-0x801202C4) by comparing instruction opcodes with
relocation-dependent fields masked out. Prints, per source file, where each
function sits in Kero and how closely it matches, so real MusyX TUs can be
laid over Kero's splits. Output objects go to build/musyx_map/.
"""
import os, re, struct, subprocess, sys

sys.path.insert(0, 'tools')
from elfutil import read_elf_sections, get_str  # noqa: E402

TTYD = 'C:/Dev/ttyd'
SRC = TTYD + '/libs/musyx/src/musyx/runtime'
MUSYX_INC = TTYD + '/libs/musyx/include'
if '--axio' in sys.argv:  # AxioDL/musyx checkout instead of ttyd's copy
    SRC = 'C:/Dev/musyx/src/musyx/runtime'
    MUSYX_INC = 'C:/Dev/musyx/include'
OUT = 'build/musyx_map'
LO, HI = 0x80102C18, 0x801202C4

version = '2.0.3'
if '--version' in sys.argv:
    version = sys.argv[sys.argv.index('--version') + 1]
major, minor, patch = version.split('.')
only = sys.argv[sys.argv.index('--only') + 1] if '--only' in sys.argv else None

CFLAGS = ['-proc', 'gekko', '-nodefaults', '-nosyspath',
          '-i', TTYD + '/include', '-i', TTYD + '/libs/dolsdk2004/include',
          '-i', TTYD + '/libs/dolsdk2004/include/libc', '-i', MUSYX_INC,
          '-inline', 'auto,depth=4', '-O4,p', '-fp', 'hard', '-enum', 'int', '-sym', 'on',
          '-Cpp_exceptions', 'off', '-str', 'reuse,pool,readonly', '-fp_contract', 'off',
          '-DMUSY_TARGET=MUSY_TARGET_DOLPHIN',
          '-DMUSY_VERSION_MAJOR=%s' % major, '-DMUSY_VERSION_MINOR=%s' % minor, '-DMUSY_VERSION_PATCH=%s' % patch]
CC = os.path.abspath('build/compilers/GC/1.3.2/mwcceppc.exe')


def functions(path):
    d = open(path, 'rb').read()
    secs, sh = read_elf_sections(d)
    names = [get_str(d, s[0], sh) for s in secs]
    st = [s for s in secs if s[1] == 2][0]
    stro = secs[st[4]][2]
    out = []
    for i in range(st[3] // 16):
        no, val, sz, info, oth, shn = struct.unpack('>IIIBBH', d[st[2] + i * 16:st[2] + i * 16 + 16])
        if info & 0xF == 2 and 0 < shn < len(names) and names[shn] == '.text' and sz:
            sec = secs[shn]
            out.append((get_str(d, no, stro), d[sec[2] + val:sec[2] + val + sz]))
    return out


def mask(code):
    """Opcode-level fingerprint: keep primary opcode + register fields, drop immediates/branch targets."""
    words = struct.unpack('>%dI' % (len(code) // 4), code)
    out = []
    for w in words:
        op = w >> 26
        if op in (16, 18):          # branches: opcode only
            out.append(w & 0xFC000003)
        elif op in (14, 15, 32, 34, 36, 38, 40, 44, 48, 50, 52, 54):  # addi/addis/loads/stores: drop displacement
            out.append(w & 0xFFFF0000)
        else:
            out.append(w)
    return tuple(out)


def kero_functions():
    d = open('orig/GKREB2/sys/main.dol', 'rb').read()
    offs = struct.unpack('>18I', d[0:72])
    addrs = struct.unpack('>18I', d[0x48:0x90])
    sizes = struct.unpack('>18I', d[0x90:0xD8])

    def rd(a, n):
        for o, s, z in zip(offs, addrs, sizes):
            if s <= a < s + z:
                return d[o + a - s:o + a - s + n]
    out = []
    for l in open('config/GKREB2/symbols.txt', encoding='utf-8'):
        m = re.match(r'(\S+) = \.text:0x(\w+); // type:function size:0x(\w+)', l)
        if m:
            a, n = int(m.group(2), 16), int(m.group(3), 16)
            if LO <= a < HI:
                out.append((a, m.group(1), rd(a, n)))
    return out


def similarity(a, b):
    import difflib
    return difflib.SequenceMatcher(None, a, b, autojunk=False).ratio()


def main():
    os.makedirs(OUT, exist_ok=True)
    kero = [(a, n, mask(c)) for a, n, c in kero_functions()]
    by_size = {}
    for a, n, m in kero:
        by_size.setdefault(len(m), []).append((a, n, m))
    files = []
    for root, _, fs in os.walk(SRC):
        for f in fs:
            if f.lower().endswith('.c') and f not in ('hw_pc.c', 'profile.c', 'hw_lib_dummy.c'):
                files.append(os.path.join(root, f).replace('\\', '/'))
    for src in sorted(files):
        rel = src[len(SRC) + 1:]
        if only and not rel.endswith(only):
            continue
        obj = os.path.join(OUT, rel.replace('/', '_')[:-2] + '.o')
        r = subprocess.run([CC] + CFLAGS + ['-c', src, '-o', obj], capture_output=True, text=True)
        if r.returncode != 0:
            print('%s: COMPILE FAIL %s' % (rel, (r.stdout + r.stderr).strip().splitlines()[-3:]))
            continue
        print('== %s' % rel)
        for name, code in functions(obj):
            m = mask(code)
            n = len(m)
            best = None
            for cand_len in range(int(n * 0.85), int(n * 1.15) + 2):
                for a, kn, km in by_size.get(cand_len, []):
                    if best and abs(len(km) - n) > abs(best[3] - n) + 8 and best[0] > 0.9:
                        continue
                    s = similarity(m, km) if abs(len(km) - n) < 40 or n > 60 else 0
                    if not best or s > best[0]:
                        best = (s, a, kn, len(km))
            if best and best[0] >= 0.6:
                print('   %-32s %5d ins -> %#x %-34s %5d ins  %.2f' % (name, n, best[1], best[2], best[3], best[0]))
            else:
                print('   %-32s %5d ins -> (no match)' % (name, n))


main()
