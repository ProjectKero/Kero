"""Hashes the allocated section bytes of every build/GKREB2/src/**/*.o: python tools/object_hashes.py OUT.json.
Run before and after a rename-only change and diff the two files.
"""
import sys,hashlib,glob,json,struct
out={}
for p in sorted(glob.glob('build/GKREB2/src/**/*.o',recursive=True)):
    d=open(p,'rb').read()
    # ELF32 big-endian: hash only allocatable section contents + symbols names excluded
    shoff=struct.unpack('>I',d[32:36])[0]; shentsize,shnum,shstrndx=struct.unpack('>HHH',d[46:52])
    h=hashlib.md5()
    for i in range(shnum):
        o=shoff+i*shentsize
        name,typ,flags,addr,off,size=struct.unpack('>IIIIII',d[o:o+24])
        if flags&2 and typ==1: h.update(d[off:off+size])
    out[p]=h.hexdigest()
json.dump(out,open(sys.argv[1],'w'))
print(len(out))
