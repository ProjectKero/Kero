# odis.py obj.o [sym...] : disassemble symbols of a .o in-process
import sys,struct; sys.path.insert(0,'/home/user/Kero/tools')
from elfutil import list_symbols, read_elf_sections, _read_cached, get_str, disasm
p=sys.argv[1]; want=sys.argv[2:]
d=_read_cached(p); secs,sh=read_elf_sections(d)
t=[x for x in secs if get_str(d,x[0],sh)=='.text'][0]
for name,val,size,info,shndx,sname in list_symbols(p):
    if sname!='.text' or (want and name not in want) or size==0: continue
    print('==',name); disasm(d[t[2]+val:t[2]+val+size])
