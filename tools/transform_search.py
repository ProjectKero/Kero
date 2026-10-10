#!/usr/bin/env python3
"""Try `v = E; X = v;` -> `v = (X = E);` at every pair in near-miss functions.

Usage: python tools/chain_search.py [workers] [min_fuzzy] [max_fuzzy]
Writes improvements to transform_results.txt (unit function line before after).
Never edits the real source.
"""
import concurrent.futures as cf, json, os, re, subprocess, sys
BS = chr(92)
workers = int(sys.argv[1]) if len(sys.argv) > 1 else 8
TRANSFORMS = (sys.argv[4] if len(sys.argv) > 4 else 'chain,compound,declsplit,emptytest').split(',')
lo = float(sys.argv[2]) if len(sys.argv) > 2 else 90
hi = float(sys.argv[3]) if len(sys.argv) > 3 else 99.999
rep = json.load(open('build/GKREB2/report.json'))
funcs = []
for u in rep['units']:
    n = u['name'].replace('main/', '')
    if not n.startswith('game/'): continue
    for f in u.get('functions', []):
        p = f.get('fuzzy_match_percent', 100)
        if lo <= p < hi and int(f['size']) >= 60: funcs.append((n, f['name']))
cmd_cache = {}
def cmd_for(unit):
    if unit not in cmd_cache:
        cmd_cache[unit] = subprocess.run(['ninja', '-t', 'commands', 'build/GKREB2/src/%s.o' % unit], capture_output=True, text=True).stdout.strip().splitlines()[-1]
    return cmd_cache[unit]
def score(unit, fn, text, tag):
    d = os.path.dirname(unit)
    tsrc = 'src/%s/_ch%s.c' % (d, tag)
    open(tsrc, 'w', newline='', encoding='latin-1').write(text)
    outdir = os.path.abspath('build/GKREB2/_chain/%s' % tag); os.makedirs(outdir, exist_ok=True)
    cmd = cmd_for(unit).replace('src' + BS + unit.replace('/', BS) + '.c', tsrc.replace('/', BS))
    cmd = re.sub(r'-o build' + BS * 2 + 'GKREB2' + BS * 2 + 'src' + BS * 2 + r'\S+', lambda m: '-o ' + outdir, cmd)
    subprocess.run(cmd, shell=True, capture_output=True, text=True)
    o = os.path.join(outdir, '_ch%s.o' % tag)
    res = None
    if os.path.exists(o):
        import json, tempfile
        jf = tempfile.mktemp(suffix='.json')
        subprocess.run([os.path.abspath('build/tools/objdiff-cli.exe'), 'diff', '-1', 'build/GKREB2/obj/%s.o' % unit, '-2', o, fn, '-o', jf, '--format', 'json'], capture_output=True)
        try:
            dd = json.load(open(jf))
            for sym in dd['right']['symbols']:
                if sym['name'] == fn: res = (-float(sym.get('match_percent', 0)), False)
        except Exception:
            res = None
        try: os.remove(jf)
        except OSError: pass
    for f in (tsrc, o):
        try: os.remove(f)
        except OSError: pass
    return res
jobs = []
for unit, fn in funcs:
    p = 'src/%s.c' % unit
    try: src = open(p, newline='', encoding='latin-1').read()
    except OSError: continue
    nl = '\r\n' if '\r\n' in src else '\n'
    m = re.search(r'\n[A-Za-z_][\w \*]*\b%s\s*\([^;{]*\)\s*\{\r?\n' % re.escape(fn), src)
    if not m: continue
    i = m.end(); d = 1; j = i
    while d: d += (src[j] == '{') - (src[j] == '}'); j += 1
    lines = src[i:j - 1].split(nl)
    def emit(k, new_lines, tag, desc):
        jobs.append((unit, fn, src[:i] + nl.join(new_lines) + src[j - 1:], k, tag + ' ' + desc))
    ops = r'(\+|-|\*|/|\||&|\^|<<|>>)'
    for k in range(len(lines)):
        l = lines[k]
        if k + 1 < len(lines) and 'chain' in TRANSFORMS:
            a = re.match(r'^(\s+)(\w+) = (.+);$', l)
            b = re.match(r'^\s+([\w\.\->\[\]\(\)\* ]+?) = (\w+);$', lines[k + 1])
            if a and b and b.group(2) == a.group(2):
                emit(k, lines[:k] + ['%s%s = (%s = %s);' % (a.group(1), a.group(2), b.group(1).strip(), a.group(3))] + lines[k + 2:], 'chain', l.strip())
        if 'compound' in TRANSFORMS:
            m1 = re.match(r'^(\s+)([\w\.\->\[\]]+) = \2 ' + ops + r' (.+);$', l)
            if m1:
                emit(k, lines[:k] + ['%s%s %s= %s;' % (m1.group(1), m1.group(2), m1.group(3), m1.group(4))] + lines[k + 1:], 'tocompound', l.strip())
            m2 = re.match(r'^(\s+)([\w\.\->\[\]]+) ' + ops + r'= (.+);$', l)
            if m2:
                emit(k, lines[:k] + ['%s%s = %s %s %s;' % (m2.group(1), m2.group(2), m2.group(2), m2.group(3), m2.group(4))] + lines[k + 1:], 'fromcompound', l.strip())
        if 'declsplit' in TRANSFORMS:
            m3 = re.match(r'^(\s+)((?:[A-Za-z_]\w*[ \*]+)+)(\w+) = (.+);$', l)
            if m3 and not m3.group(2).strip().startswith(('return', 'else')) and not l.strip().startswith('return'):
                emit(k, lines[:k] + ['%s%s%s;' % (m3.group(1), m3.group(2), m3.group(3)), '%s%s = %s;' % (m3.group(1), m3.group(3), m3.group(4))] + lines[k + 1:], 'declsplit', l.strip())
        if 'registerkw' in TRANSFORMS:
            m5 = re.match(r'^(\s+)((?:u8|u16|u32|s8|s16|s32|f32|int|BOOL|[A-Za-z_]\w*\s*\*)\s*\**)\s*(\w+)( = .+)?;$', l)
            if m5 and not l.strip().startswith(('return', 'register', 'else', 'case')):
                emit(k, lines[:k] + ['%sregister %s %s%s;' % (m5.group(1), m5.group(2).strip(), m5.group(3), m5.group(4) or '')] + lines[k + 1:], 'register', l.strip())
        if 'typeflip' in TRANSFORMS:
            m6 = re.match(r'^(\s+)(s32|u32|s16|u16|s8|u8|int)(\s+)(\w+)( = .+)?;$', l)
            if m6 and not l.strip().startswith('return'):
                flips = {'s32': ['u32'], 'u32': ['s32'], 's16': ['u16'], 'u16': ['s16'], 's8': ['u8'], 'u8': ['s8'], 'int': ['u32']}
                for nt in flips[m6.group(2)]:
                    emit(k, lines[:k] + ['%s%s%s%s%s;' % (m6.group(1), nt, m6.group(3), m6.group(4), m6.group(5) or '')] + lines[k + 1:], 'typeflip', l.strip())
        if 'castflip' in TRANSFORMS:
            for cm in re.finditer(r'\((s32|u32|s16|u16|s8|u8)\)', l):
                flipmap = {'s32': 'u32', 'u32': 's32', 's16': 'u16', 'u16': 's16', 's8': 'u8', 'u8': 's8'}
                nl_ = l[:cm.start()] + '(%s)' % flipmap[cm.group(1)] + l[cm.end():]
                emit(k, lines[:k] + [nl_] + lines[k + 1:], 'castflip%d' % cm.start(), l.strip())
        if 'castremove' in TRANSFORMS:
            for cm in re.finditer(r'\((s32|u32|s16|u16|s8|u8|f32|s64|u64)\) ?', l):
                nl_ = l[:cm.start()] + l[cm.end():]
                emit(k, lines[:k] + [nl_] + lines[k + 1:], 'castremove%d' % cm.start(), l.strip())
        if 'cmpswap' in TRANSFORMS:
            opmap = {'<': '>', '>': '<', '<=': '>=', '>=': '<=', '==': '==', '!=': '!='}
            atom = r'[A-Za-z_][\w\.]*(?:->[\w\.]+)*(?:\[[\w\.\+\- ]+\])*|0x[0-9A-Fa-f]+U?|\d+\.?\d*f?U?'
            for cm in re.finditer(r'(?<![\w\)\]\*/\+\-%&\|] )(?<![\w\)\]])(' + atom + r') (<=|>=|<|>|==|!=) (' + atom + r')(?![\w\(\.\[])(?! [\*/\+\-%&\|])', l):
                a1, op, a2 = cm.group(1), cm.group(2), cm.group(3)
                nl_ = l[:cm.start()] + '%s %s %s' % (a2, opmap[op], a1) + l[cm.end():]
                emit(k, lines[:k] + [nl_] + lines[k + 1:], 'cmpswap%d' % cm.start(), l.strip())
        if 'truthy' in TRANSFORMS:
            atom = r'[A-Za-z_][\w\.]*(?:->[\w\.]+)*(?:\[[\w\.\+\- ]+\])*'
            for cm in re.finditer(r'(?<![\w\)\]!])(' + atom + r') (!=|==) (0|NULL|FALSE)(?![\w\.])', l):
                x, op = cm.group(1), cm.group(2)
                rep = x if op == '!=' else '!' + x
                emit(k, lines[:k] + [l[:cm.start()] + rep + l[cm.end():]] + lines[k + 1:], 'truthy%d' % cm.start(), l.strip())
        if 'incform' in TRANSFORMS:
            for cm in re.finditer(r'(?<![\w\.])([A-Za-z_][\w\.\->\[\]]*)\+\+', l):
                emit(k, lines[:k] + [l[:cm.start()] + '++' + cm.group(1) + l[cm.end():]] + lines[k + 1:], 'preinc%d' % cm.start(), l.strip())
            for cm in re.finditer(r'(?<![\w\.\+])\+\+([A-Za-z_][\w\.\->\[\]]*)', l):
                emit(k, lines[:k] + [l[:cm.start()] + cm.group(1) + '++' + l[cm.end():]] + lines[k + 1:], 'postinc%d' % cm.start(), l.strip())
            m7 = re.match(r'^(\s+)([\w\.\->\[\]]+) \+= 1;$', l)
            if m7: emit(k, lines[:k] + ['%s%s++;' % (m7.group(1), m7.group(2))] + lines[k + 1:], 'incstmt', l.strip())
            m8 = re.match(r'^(\s+)([\w\.\->\[\]]+)\+\+;$', l)
            if m8: emit(k, lines[:k] + ['%s%s += 1;' % (m8.group(1), m8.group(2))] + lines[k + 1:], 'incexpand', l.strip())
        if 'assoc' in TRANSFORMS:
            atom = r'[A-Za-z_][\w\.]*(?:->[\w\.]+)*(?:\[[\w\.\+\- ]+\])*|\d+\.?\d*f?'
            for cm in re.finditer(r'(?<![\w\)\]\*])(' + atom + r') ([\*\+]) (' + atom + r') \2 (' + atom + r')(?![\w\(\.\[])', l):
                a1, op, a2, a3 = cm.group(1), cm.group(2), cm.group(3), cm.group(4)
                emit(k, lines[:k] + [l[:cm.start()] + '%s %s (%s %s %s)' % (a1, op, a2, op, a3) + l[cm.end():]] + lines[k + 1:], 'assocR%d' % cm.start(), l.strip())
                emit(k, lines[:k] + [l[:cm.start()] + '(%s %s %s) %s %s' % (a1, op, a2, op, a3) + l[cm.end():]] + lines[k + 1:], 'assocL%d' % cm.start(), l.strip())
        if 'emptytest' in TRANSFORMS and len(lines) <= 120:
            m4 = re.match(r'^(\s+)(\w+) = [^=].*;$', l)
            if m4 and not l.strip().startswith(('return', 'case')):
                v = m4.group(2)
                for terms in (2, 3):
                    emit(k, lines[:k + 1] + ['%sif (%s) {' % (m4.group(1), ' && '.join([v] * terms)), '%s}' % m4.group(1)] + lines[k + 1:], 'emptytest%d' % terms, l.strip())
print(len(funcs), 'functions,', len(jobs), 'candidates', flush=True)
base = {}
def basescore(uf):
    unit, fn = uf
    return uf, score(unit, fn, open('src/%s.c' % unit, newline='', encoding='latin-1').read(), 'b%s' % abs(hash(uf)))
out = open('transform_results.txt', 'w')
with cf.ThreadPoolExecutor(workers) as ex:
    for uf, r in ex.map(basescore, sorted({(u, f) for u, f, *_ in jobs})): base[uf] = r
    futs = []
    for idx, (unit, fn, text, k, desc) in enumerate(jobs):
        futs.append((unit, fn, k, desc, ex.submit(score, unit, fn, text, str(idx))))
    best_by_unit = {}
    for ji, (unit, fn, k, desc, fu) in enumerate(futs):
        r = fu.result(); b = base.get((unit, fn))
        if r and b and r[0] < b[0] - 0.0005:
            gain = b[0] - r[0]
            if unit not in best_by_unit or gain > best_by_unit[unit][0]:
                best_by_unit[unit] = (gain, ji, fn, desc)
            out.write('%s %s line%d %s -> %s | %s\n' % (unit, fn, k, b, r, desc)); out.flush()
if os.environ.get('APPLY'):
    for unit, (gain, ji, fn, desc) in best_by_unit.items():
        open('src/%s.c' % unit, 'w', newline='', encoding='latin-1').write(jobs[ji][2])
        print('applied', unit, fn, '+%.3f' % gain, desc, flush=True)
print('done')
