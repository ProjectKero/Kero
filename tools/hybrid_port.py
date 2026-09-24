"""Usage: python tools/hybrid_port.py <unit> <function>... [--from <git-rev>] [--ref <dolsdk path>]
   e.g. python tools/hybrid_port.py dolphin/gx/GXTev GXSetTevColor GXSetTevKColor

Builds src/<unit>.c from dolsdk2004's source (C:/Dev/ttyd/libs/dolsdk2004/src/...)
but with each named function's definition taken from Kero's own earlier
source (`git show <rev>:src/<unit>.c`, default rev main) - for functions whose
2003 SDK build differs from dolsdk2004's 2004 source. Kero-era GX register
macros are translated to dolsdk2004's equivalents (same __rlwimi expansion):
  GX_SET_REG(r, x, st, end) -> SET_REG_FIELD(0, r, end-st+1, 31-end, x)
  GX_BP_LOAD_REG(v)         -> GX_WRITE_RAS_REG(v)
The Kero definition's preceding doc comment is dropped (the result is a
verbatim-port file). Then builds and prints per-function rawdiff status.
"""
import re, subprocess, sys

sys.path.insert(0, 'tools')
from elfutil import raw_bytes_match, list_symbols  # noqa: E402

argv = sys.argv[1:]
rev = 'main'
ref = None
if '--from' in argv:
    i = argv.index('--from'); rev = argv[i + 1]; del argv[i:i + 2]
if '--ref' in argv:
    i = argv.index('--ref'); ref = argv[i + 1]; del argv[i:i + 2]
unit, funcs = argv[0].removesuffix('.c'), argv[1:]
ref = ref or unit.split('/', 1)[1] + '.c'
dol = open('C:/Dev/ttyd/libs/dolsdk2004/src/' + ref, encoding='utf-8', errors='replace').read()
kero = subprocess.run(['git', 'show', '%s:src/%s.c' % (rev, unit)], capture_output=True, text=True, encoding='utf-8', errors='replace').stdout


def find_def(src, name):
    """(start, end) of the top-level definition of `name`, start at its line."""
    for m in re.finditer(r'(?m)^[A-Za-z_][^\n;{}()]*\b' + re.escape(name) + r'\s*\(', src):
        j = m.end()
        depth = 1
        while depth and j < len(src):
            depth += {'(': 1, ')': -1}.get(src[j], 0); j += 1
        k = j
        while k < len(src) and src[k] in ' \t\r\n':
            k += 1
        if k >= len(src) or src[k] != '{':
            continue  # a prototype
        depth = 0
        while True:
            c = src[k]
            depth += {'{': 1, '}': -1}.get(c, 0)
            k += 1
            if depth == 0:
                break
        return m.start(), k
    return None


def kero_constants():
    """Numeric #defines from <rev>'s include/dolphin tree that the current tree lacks."""
    files = subprocess.run(['git', 'ls-tree', '-r', '--name-only', rev, 'include/dolphin'],
                           capture_output=True, text=True).stdout.split()
    have = ''
    for top in ('include/dolphin', 'src/dolphin'):
        have += subprocess.run(['git', 'grep', '-h', '#define', '--', top], capture_output=True, text=True).stdout
    have += open('C:/Dev/ttyd/libs/dolsdk2004/src/' + ref, encoding='utf-8', errors='replace').read()
    out = {}
    for f in files:
        txt = subprocess.run(['git', 'show', '%s:%s' % (rev, f)], capture_output=True, text=True, errors='replace').stdout
        for m in re.finditer(r'(?m)^#define\s+(\w+)\s+(\(?-?(?:0x[0-9A-Fa-f]+|\d+)[uUlL]*\)?)\s*(?:/[/*].*)?$', txt):
            if not re.search(r'#define\s+' + m.group(1) + r'\b', have):
                out[m.group(1)] = m.group(2)
    return out


CONSTS = None


def translate(body):
    global CONSTS
    if CONSTS is None:
        CONSTS = kero_constants()
    for n, v in CONSTS.items():
        body = re.sub(r'\b' + n + r'\b', v, body)
    def gx_set_reg(m):
        r, x, st, end = [a.strip() for a in split_args(m.group(1))]
        try:
            st_i, end_i = int(st, 0), int(end, 0)
            return 'SET_REG_FIELD(0, %s, %d, %d, %s)' % (r, end_i - st_i + 1, 31 - end_i, x)
        except ValueError:
            return 'SET_REG_FIELD(0, %s, (%s) - (%s) + 1, 31 - (%s), %s)' % (r, end, st, end, x)
    body = sub_calls(body, 'GX_SET_REG', gx_set_reg)
    body = re.sub(r'\bGX_BP_LOAD_REG\b', 'GX_WRITE_RAS_REG', body)
    return body


def split_args(s):
    out, depth, cur = [], 0, ''
    for c in s:
        if c == ',' and depth == 0:
            out.append(cur); cur = ''
            continue
        depth += {'(': 1, ')': -1}.get(c, 0)
        cur += c
    out.append(cur)
    return out


def sub_calls(s, name, fn):
    res, i = '', 0
    for m in re.finditer(r'\b' + name + r'\s*\(', s):
        if m.start() < i:
            continue
        j, depth = m.end(), 1
        while depth:
            depth += {'(': 1, ')': -1}.get(s[j], 0); j += 1
        res += s[i:m.start()] + fn(re.match(r'(?s)(.*)', s[m.end():j - 1]))
        i = j
    return res + s[i:]


out = dol
for f in funcs:
    d = find_def(out, f)
    k = find_def(kero, f)
    if not k:
        sys.exit('%s not found in Kero source' % f)
    body = translate(kero[k[0]:k[1]])
    if d:
        out = out[:d[0]] + body + out[d[1]:]
    else:
        out = out.rstrip('\n') + '\n\n' + body + '\n'
open('src/%s.c' % unit, 'w', encoding='utf-8').write(out)
r = subprocess.run(['ninja', 'build/GKREB2/src/%s.o' % unit], capture_output=True, text=True)
if r.returncode:
    print('\n'.join(l for l in r.stdout.split('\n') if l.startswith('#'))[:1500])
    sys.exit(1)
o, b = 'build/GKREB2/obj/%s.o' % unit, 'build/GKREB2/src/%s.o' % unit
ok_n = total = naming = 0
real = []
for s in list_symbols(o):
    if s[3] & 0xF != 2 or not s[2]:
        continue
    total += 1
    ok, d = raw_bytes_match(o, b, s[0])
    ok_n += ok
    if not ok:
        if all('relocation differs' in str(x) for x in d):
            naming += 1
        else:
            real.append(s[0])
print('%s: %d/%d identical, %d naming-only, real diffs in: %s' % (unit, ok_n, total, naming, ' '.join(real)))
