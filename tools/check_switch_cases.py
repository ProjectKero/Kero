#!/usr/bin/env python3
"""Finds switch cases our C dropped or added on a call's result.

For every call in a NonMatching unit whose r3 result feeds a compare tree,
runs the tree for results -2..40 in retail's object (build/GKREB2/obj/) and
ours (build/GKREB2/src/), and reports call sites where the results are split
into different groups (e.g. retail lands on 0, 1 and 3, ours only on 3).
Equivalent code compiled to a different shape (a ternary, a reordered tree)
can show up too; read the reported site before changing anything.

    python tools/check_switch_cases.py [unit ...]   (default: every NonMatching unit)

Run after a normal `ninja` so both objects exist.
"""
import re, subprocess, sys, glob, os
OBJ='build/binutils/powerpc-eabi-objdump'
def parse(o):
    txt=subprocess.run([OBJ,'-dr','--no-show-raw-insn',o],capture_output=True,text=True).stdout
    funcs={}; cur=None
    for line in txt.splitlines():
        g=re.match(r'^([0-9a-f]+) <([^>]+)>:',line)
        if g: cur=g.group(2); funcs[cur]=[]; continue
        if cur is None: continue
        g=re.match(r'\s+([0-9a-f]+):\s+(R_PPC_\w+)\s+(\S+)',line)
        if g and funcs[cur]:
            funcs[cur][-1][2]=re.sub(r'@\d+','@N',g.group(3)); continue
        g=re.match(r'\s+([0-9a-f]+):\s+(\S+)\s*(.*)$',line)
        if g: funcs[cur].append([int(g.group(1),16),g.group(2)+' '+g.group(3),None])
    return funcs
def landing(ins, idx, n=4):
    """signature of the code at idx: next n non-branch ops, registers normalised, with call targets"""
    out=[]
    i=idx
    while i<len(ins) and len(out)<n:
        a,t,rel=ins[i]
        op=t.split()[0]
        if op=='b':
            m=re.search(r'([0-9a-f]+) <',t)
            tgt=int(t.split()[1],16)
            j=next((k for k,x in enumerate(ins) if x[0]==tgt),None)
            if j is None: out.append('b?'); break
            i=j; continue
        s=re.sub(r'\br\d+\b','r',t); s=re.sub(r'\bf\d+\b','f',s); s=re.sub(r'\bcr\d\b','cr',s)
        s=re.sub(r'\s+<[^>]*>','',s)
        if op.startswith('b'): s=op
        if rel: s+=' ['+rel+']'
        out.append(s)
        i+=1
    return tuple(out)
def tree(ins, start, v):
    """simulate compare/branch on r3 starting at index start; return index where it leaves the tree"""
    i=start; cr=None; steps=0
    while i<len(ins) and steps<60:
        steps+=1
        a,t,rel=ins[i]; p=t.split()
        op=p[0]
        if op in ('cmpwi','cmplwi') and re.match(r'(cr0,)?r3,',p[1] if len(p)>1 else ''):
            imm=int(p[1].split(',')[-1],0); x=v
            if op=='cmplwi': x&=0xffffffff; imm&=0xffffffff
            cr=(x>imm)-(x<imm); i+=1; continue
        if op in ('beq','bne','blt','bgt','ble','bge','b') and cr is not None:
            tgt=int(p[1].split(',')[-1],16)
            take={'beq':cr==0,'bne':cr!=0,'blt':cr<0,'bgt':cr>0,'ble':cr<=0,'bge':cr>=0,'b':True}[op]
            if take:
                j=next((k for k,x in enumerate(ins) if x[0]==tgt),None)
                if j is None: return None
                i=j
            else: i+=1
            continue
        return i
    return i
def sites(ins):
    out=[]
    for k,(a,t,rel) in enumerate(ins):
        if t.startswith('bl ') and rel and k+1<len(ins):
            n=ins[k+1][1].split()
            if n[0] in ('cmpwi','cmplwi') and n[1].startswith('r3,'):
                out.append((rel,k+1))
    return out
VALS=list(range(-2,41))
def check(unit):
    ro='build/GKREB2/obj/'+unit+'.o'; so='build/GKREB2/src/'+unit+'.o'
    if not (os.path.exists(ro) and os.path.exists(so)): return
    R=parse(ro); S=parse(so)
    for fn in R:
        if fn not in S: continue
        rs=sites(R[fn]); ss=sites(S[fn])
        # pair by callee occurrence
        from collections import defaultdict
        rq=defaultdict(list); sq=defaultdict(list)
        for c,k in rs: rq[c].append(k)
        for c,k in ss: sq[c].append(k)
        for c in rq:
            for n,(rk,sk) in enumerate(zip(rq[c],sq.get(c,[]))):
                rmap={}; smap={}
                for v in VALS:
                    ri=tree(R[fn],rk,v); si=tree(S[fn],sk,v)
                    rmap[v]=landing(R[fn],ri) if ri is not None else None
                    smap[v]=landing(S[fn],si) if si is not None else None
                # group values by retail landing; ours must partition the same way with same signatures
                bad=[v for v in VALS if rmap[v]!=smap[v]]
                if bad:
                    # only report if partition differs (signature differences due to regs could be noise)
                    rp={}; sp={}
                    for v in VALS: rp.setdefault(rmap[v],[]).append(v); sp.setdefault(smap[v],[]).append(v)
                    rparts=sorted(tuple(x) for x in rp.values()); sparts=sorted(tuple(x) for x in sp.values())
                    if rparts!=sparts:
                        print(f'{unit} {fn} call {c} #{n}: retail groups {rparts} ours {sparts}')
units=sys.argv[1:] or [l.split('"')[1][:-2] for l in open('configure.py') if 'Object(NonMatching' in l]
for u in units: check(u)
