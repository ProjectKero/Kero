#!/usr/bin/env python3
"""Find code a not-yet-equivalent function shares with other functions: for
each function in handoffs/sweeps/queue.txt, the other functions (and inline
helper bodies, headers included) that contain the same run of K consecutive
statements. Locals and parameters are renamed away; fields, calls, globals,
macros and (with `nums`) constants are kept. Shared code is a sign of a
shared helper in retail's source; the matching side shows its exact form.

    python tools/find_shared_code.py [K=3] [nums]

Each hit prints how many K-statement windows the two share and where in the
queue function (statement indices) they start.
"""
import re, glob, os, sys, collections
K = int(sys.argv[1]) if len(sys.argv) > 1 else 3
NUMS = len(sys.argv) > 2 and sys.argv[2] == 'nums'
KW = set('if else for while do switch case default break continue return goto sizeof struct union enum typedef static inline const volatile register extern void char short int long float double signed unsigned u8 u16 u32 s8 s16 s32 f32 f64 BOOL Vec Mtx Mtx44'.split())
TOK = re.compile(r'0x[0-9A-Fa-f]+|\d+\.\d*f?|\d+[uUlL]*|[A-Za-z_]\w*|->|\+\+|--|<<=|>>=|<<|>>|[-+*/%&|^!=<>]=|&&|\|\||\S')
def strip(src):
    src = re.sub(r'/\*.*?\*/', ' ', src, flags=re.S)
    src = re.sub(r'//[^\n]*', ' ', src)
    return re.sub(r'^\s*#.*$', ' ', src, flags=re.M)
def functions(path):
    src = strip(open(path, encoding='utf-8', errors='replace').read())
    for m in re.finditer(r'^[A-Za-z_][\w \*]*?\b(\w+)\s*\(([^;{]*?)\)\s*\{', src, re.M):
        name = m.group(1)
        if name in KW: continue
        i = m.end(); depth = 1
        while depth and i < len(src):
            depth += {'{': 1, '}': -1}.get(src[i], 0); i += 1
        yield name, src[m.end():i - 1], src[:m.start()].count('\n') + 1
def statements(body):
    toks = TOK.findall(body)
    out = []; cur = []
    for j, t in enumerate(toks):
        prev = toks[j - 1] if j else ''
        nxt = toks[j + 1] if j + 1 < len(toks) else ''
        if re.match(r'[A-Za-z_]\w*$', t) and t not in KW and prev not in ('.', '->') and nxt != '(' and not t.isupper() and not t.startswith(('g_', 'k')) and not re.match(r'[A-Z]', t):
            t = 'V'
        elif not NUMS and re.match(r'\d|0x', t):
            t = 'N'
        cur.append(t)
        if t in (';', '{', '}'):
            s = ' '.join(cur).strip()
            if s not in ('{', '}', ';') and len(cur) > 2: out.append(s)
            cur = []
    return out
queue = [l.strip() for l in open('handoffs/sweeps/queue.txt', encoding='utf-8') if l.strip() and not l.startswith('#')]
allf = []
for p in [p for p in glob.glob('src/**/*.c', recursive=True) + glob.glob('include/**/*.h', recursive=True) if os.path.isfile(p)]:
    for name, body, line in functions(p):
        allf.append((name, p, line, statements(body)))
index = collections.defaultdict(set)
for name, p, line, st in allf:
    for i in range(len(st) - K + 1):
        index[tuple(st[i:i + K])].add((name, p))
for q in queue:
    hits = collections.defaultdict(list)
    for name, p, line, st in allf:
        if name != q: continue
        for i in range(len(st) - K + 1):
            w = tuple(st[i:i + K])
            others = [o for o in index[w] if o[0] != q]
            for o in others: hits[o].append(i)
    print('==', q)
    for o, idx in sorted(hits.items(), key=lambda kv: -len(kv[1]))[:8]:
        print('   %3d windows  %s (%s)  at stmts %s' % (len(idx), o[0], o[1], idx[:6]))
