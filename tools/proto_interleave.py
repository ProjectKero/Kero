#!/usr/bin/env python3
"""Search the interleavings of a function's integer and float parameters.

Moving a float parameter past an integer one leaves every argument in the
same register (GPRs and FPRs are numbered separately) but changes the order
in which MWCC evaluates the arguments at each call site. For each
interleaving this rewrites the prototype, the definition and every call
site, rebuilds the units that call the function and reports which functions'
scores changed. Integer parameters keep their order among themselves, as do
float ones. The sources are restored afterwards; apply a winner by hand.

usage: python tools/proto_interleave.py <func> <header> <definition .c>
"""

import itertools, re, subprocess, sys, os, json
os.chdir(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

def unit_scores(unit):
    """{symbol: match%} for one unit, built with ninja and scored by objdiff-cli."""
    if subprocess.run(['ninja', 'build/GKREB2/src/%s.o' % unit], capture_output=True).returncode:
        return None
    out = 'build/GKREB2/_proto_interleave.json'
    subprocess.run([os.path.abspath('build/tools/objdiff-cli.exe') if os.path.exists('build/tools/objdiff-cli.exe') else 'build/tools/objdiff-cli', 'diff', '-1', 'build/GKREB2/obj/%s.o' % unit,
                    '-2', 'build/GKREB2/src/%s.o' % unit, '-o', out, '--format', 'json'], capture_output=True)
    d = json.load(open(out))
    return {s['name']: s.get('match_percent') for s in d['right']['symbols']
            if 'match_percent' in s and not s['name'].startswith('@')}

func, header, deffile = sys.argv[1:4]
files = [f.replace('\\','/') for f in subprocess.run(['grep','-rlF','%s('%func,'src','include'],capture_output=True,text=True).stdout.split()]
orig = {f: open(f,newline='',encoding='latin-1').read() for f in files}
def split_args(s):
    out=[];d=0;cur=''
    for ch in s:
        if ch in '([{': d+=1
        if ch in ')]}': d-=1
        if ch==',' and d==0: out.append(cur); cur=''
        else: cur+=ch
    out.append(cur); return [a.strip() for a in out]
def rewrite(text, perm):
    res=''; i=0
    for m in re.finditer(r'\b%s\('%func, text):
        if m.start()<i: continue
        j=m.end(); d=1
        while d: d+=(text[j]=='(')-(text[j]==')'); j+=1
        args=split_args(text[m.end():j-1])
        if len(args)!=len(perm): res+=text[i:j]; i=j; continue
        res+=text[i:m.end()]+', '.join(args[k] for k in perm)+')'; i=j
    return res+text[i:]
proto = re.search(r'\b%s\(([^)]*)\)'%func, orig[header]).group(1)
params = split_args(proto)
isf = [('f32' in p or 'f64' in p) and '*' not in p for p in params]
ints=[k for k,f in enumerate(isf) if not f]; flts=[k for k,f in enumerate(isf) if f]
n=len(params)
units=sorted({'game/'+os.path.basename(f)[:-2] for f in files if f.startswith('src/game/')})
base = {u: unit_scores(u) for u in units}
results=[]
for pos in itertools.combinations(range(n),len(ints)):
    perm=[None]*n; ii=iter(ints); ff=iter(flts)
    for k in range(n): perm[k]= next(ii) if k in pos else next(ff)
    if perm==list(range(n)): continue
    for f in files: open(f,'w',newline='',encoding='latin-1').write(rewrite(orig[f],perm))
    lines=[]
    for u in units:
        cur = unit_scores(u)
        if cur is None: lines.append('%s: COMPILE FAIL' % u); continue
        for k in sorted(set(base[u] or {}) | set(cur)):
            if (base[u] or {}).get(k) != cur.get(k):
                lines.append('%s %s -> %s' % (k, (base[u] or {}).get(k), cur.get(k)))
    print(perm, ' | '.join(lines) or '(no change)', flush=True)
for f in files: open(f,'w',newline='',encoding='latin-1').write(orig[f])
