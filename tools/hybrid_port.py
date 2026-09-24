"""Usage: python tools/hybrid_port.py <unit> <function>... [--from <git-rev>] [--ref <dolsdk path>]
   e.g. python tools/hybrid_port.py dolphin/gx/GXTev GXSetTevColor GXSetTevKColor
        python tools/hybrid_port.py dolphin/vi/vi --whole-file   (keep src/<unit>.c, expand Kero macros)
        (a function given as new=old takes Kero's body of `old` under dolsdk2004's name `new`)

Builds src/<unit>.c from dolsdk2004's source (C:/Dev/ttyd/libs/dolsdk2004/src/...)
but with each named function's definition taken from Kero's own earlier
source (`git show <rev>:src/<unit>.c`, default rev main; add
--kero-unit <other unit> when Kero had the function in a different file;
--rename old=new renames Kero identifiers inside transplanted bodies) - for functions whose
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
kunits = []
renames = []
while '--rename' in argv:
    i = argv.index('--rename'); renames.append(argv[i + 1].rsplit('=', 1)); del argv[i:i + 2]
while '--kero-unit' in argv:
    i = argv.index('--kero-unit'); kunits.append(argv[i + 1]); del argv[i:i + 2]
if '--ref' in argv:
    i = argv.index('--ref'); ref = argv[i + 1]; del argv[i:i + 2]
unit, funcs = argv[0].removesuffix('.c'), argv[1:]
ref = ref or unit.split('/', 1)[1] + '.c'
dol = open('C:/Dev/ttyd/libs/dolsdk2004/src/' + ref, encoding='utf-8', errors='replace').read()
kero = ''.join(subprocess.run(['git', 'show', '%s:src/%s.c' % (rev, u)], capture_output=True, text=True, encoding='utf-8', errors='replace').stdout
               for u in [unit] + kunits)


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


def kero_macros():
    """#defines from <rev>'s include/dolphin tree (and the unit's own old source)
    that the current tree lacks: {name: (params or None, body)}."""
    files = subprocess.run(['git', 'ls-tree', '-r', '--name-only', rev, 'include/dolphin'],
                           capture_output=True, text=True).stdout.split()
    have = ''
    for top in ('include/dolphin', 'src/dolphin/*.h', 'src/dolphin/*/*.h'):
        have += subprocess.run(['git', 'grep', '-h', '#define', '--', top], capture_output=True, text=True).stdout
    have += open('C:/Dev/ttyd/libs/dolsdk2004/src/' + ref, encoding='utf-8', errors='replace').read()
    texts = [subprocess.run(['git', 'show', '%s:%s' % (rev, f)], capture_output=True, text=True, errors='replace').stdout
             for f in files] + [kero]
    out = {}
    for txt in texts:
        txt = re.sub(r'/\*.*?\*/', ' ', txt, flags=re.S).replace('\\\n', ' ')
        for m in re.finditer(r'(?m)^[ \t]*#define[ \t]+(\w+)(\([^)]*\))?[ \t]*(.*)$', txt):
            name, params, body = m.group(1), m.group(2), re.sub(r'//.*', '', m.group(3)).strip()
            if not body or re.search(r'#define\s+' + name + r'\b', have):
                continue
            out[name] = ([p.strip() for p in params[1:-1].split(',')] if params else None, body)
        for e in re.finditer(r'enum\s*\w*\s*\{([^}]*)\}', txt):
            for m in re.finditer(r'\b([A-Z_][A-Z0-9_]+)\s*=\s*(-?(?:0x[0-9A-Fa-f]+|\d+))', e.group(1)):
                if not re.search(r'\b' + m.group(1) + r'\b', have) and m.group(1) not in out:
                    out[m.group(1)] = (None, m.group(2))
    return out


MACROS = None

# struct members Kero's pre-dolsdk2004 headers named differently (applied to
# `.member` / `->member` only)
FIELD_RENAMES = {
    'disk_info': 'DVDDiskID', 'boot_code': 'magic', 'memory_size': 'memorySize',
    'console_type': 'consoleType', 'arena_lo': 'arenaLo', 'arena_hi': 'arenaHi',
    'fst_location': 'FSTLocation', 'fst_max_length': 'FSTMaxLength',
    'game_name': 'gameName', 'is_streaming': 'streaming',
}
import json as _json, os as _os
if _os.path.exists('tools/field_renames_kero_to_dolsdk.json'):
    FIELD_RENAMES = dict(_json.load(open('tools/field_renames_kero_to_dolsdk.json')), **FIELD_RENAMES)


def expand(body, depth=0):
    changed = False
    for name, (params, mbody) in MACROS.items():
        if name in ('GX_SET_REG',) or not re.search(r'\b' + name + r'\b', body):
            continue
        if params is None:
            body, n = re.subn(r'\b' + name + r'\b', lambda _: '(' + mbody + ')' if re.search(r'[+\-*/|&<> ]', mbody) else mbody, body)
            changed |= n > 0
        else:
            def call(m, params=params, mbody=mbody):
                args = [a.strip() for a in split_args(m.group(1))]
                t = mbody
                for p, a in zip(params, args):
                    t = re.sub(r'\b' + re.escape(p) + r'\b', lambda _: '(' + a + ')', t)
                return t
            new = sub_calls(body, name, call)
            changed |= new != body
            body = new
    return expand(body, depth + 1) if changed and depth < 8 else body


def translate(body):
    global MACROS
    if MACROS is None:
        MACROS = kero_macros()
    def gx_set_reg(m):
        r, x, st, end = [a.strip() for a in split_args(m.group(1))]
        try:
            st_i, end_i = int(st, 0), int(end, 0)
            return 'SET_REG_FIELD(0, %s, %d, %d, %s)' % (r, end_i - st_i + 1, 31 - end_i, x)
        except ValueError:
            return 'SET_REG_FIELD(0, %s, (%s) - (%s) + 1, 31 - (%s), %s)' % (r, end, st, end, x)
    for a, b in FIELD_RENAMES.items():
        body = re.sub(r'(\.|->)' + a + r'\b', lambda m: m.group(1) + b, body)
    for a, b in renames:
        pat = (r'\b' if re.match(r'\w', a) else '') + re.escape(a) + (r'\b' if re.search(r'\w$', a) else '')
        body = re.sub(pat, lambda _: b, body)
    body = sub_calls(body, 'GX_SET_REG', gx_set_reg)
    body = re.sub(r'\bGX_BP_LOAD_REG\b', 'GX_WRITE_RAS_REG', body)
    return expand(body)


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
if '--whole-file' in funcs:
    # keep Kero's own source for the whole unit, only expanding the Kero-era
    # SDK macros/constants its old headers provided (src/<unit>.c as it is now)
    funcs = []
    src_text = open('src/%s.c' % unit, encoding='utf-8').read()
    MACROS = kero_macros()
    for own in re.findall(r'(?m)^[ \t]*#define[ \t]+(\w+)', src_text):
        MACROS.pop(own, None)
    out = translate(src_text)
for f in funcs:
    f, _, kname = f.partition('=')
    kname = kname or f
    d = find_def(out, f)
    k = find_def(kero, kname)
    if not k:
        sys.exit('%s not found in Kero source' % kname)
    body = translate(kero[k[0]:k[1]])
    if kname != f:
        body = re.sub(r'\b' + re.escape(kname) + r'\b', f, body, count=1)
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
implicit = sorted({s[0] for s in list_symbols(b) if s[4] == 0 and re.fullmatch(r'[A-Z][A-Z0-9_]{2,}', s[0])})
if implicit:
    sys.exit('%s: calls to undefined ALL_CAPS names (missing macros?): %s' % (unit, ' '.join(implicit)))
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
