"""Lists functions whose compiled size differs from retail's, largest first.

usage: python tools/size_gaps.py     (after `ninja build/GKREB2/report.json`)

For every game unit with a function below 100% it reads the symbol size from
the retail object (build/GKREB2/obj) and ours (build/GKREB2/src) and prints
(retail - ours, name, retail size, our size, fuzzy %, unit). A large positive
gap usually means logic was dropped from a first-pass port; a negative one
means extra code. tools/call_seq_diff.py then shows which calls are missing.
"""
import json
import struct
r=json.load(open('build/GKREB2/report.json'))
def syms(path):
    d=open(path,'rb').read()
    # ELF32 BE
    shoff=struct.unpack('>I',d[0x20:0x24])[0]; shentsize,shnum,shstrndx=struct.unpack('>HHH',d[0x2e:0x34])
    secs=[]
    for i in range(shnum):
        o=shoff+i*shentsize
        name,typ,flags,addr,off,size,link,info,align,entsize=struct.unpack('>IIIIIIIIII',d[o:o+40])
        secs.append((name,typ,off,size,link,entsize))
    out={}
    for s in secs:
        if s[1]==2:
            stroff=secs[s[4]][2]
            for k in range(s[3]//16):
                o=s[2]+k*16
                nm,val,sz,info,other,shndx=struct.unpack('>IIIBBH',d[o:o+16])
                if info&0xf==2:
                    e=d.index(b'\0',stroff+nm)
                    out[d[stroff+nm:e].decode()]=sz
    return out
rows=[]
for u in r['units']:
    n=u['name']
    if not n.startswith('main/game/'): continue
    base=n[len('main/'):]
    fn=[f for f in u.get('functions',[]) if f.get('fuzzy_match_percent',100)<100]
    if not fn: continue
    try:
        t=syms(f'build/GKREB2/obj/{base}.o'); o=syms(f'build/GKREB2/src/{base[5:]}.o' if False else f'build/GKREB2/src/{base}.o')
    except Exception as e:
        continue
    for f in fn:
        nm=f['name']
        if nm in t and nm in o and t[nm]!=o[nm]:
            rows.append((t[nm]-o[nm],nm,t[nm],o[nm],f['fuzzy_match_percent'],base))
rows.sort(key=lambda x:-abs(x[0]))
for x in rows[:60]: print(x)
