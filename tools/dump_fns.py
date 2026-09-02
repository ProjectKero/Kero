import sys, struct
sys.path.insert(0, "tools")
import elfutil

TEXT_ADDR, TEXT_OFF = 0x800056c0, 0x26c0

def dump(addr, size):
    data = elfutil.read_dol_bytes("build/GKREB2/main.dol", TEXT_ADDR, TEXT_OFF, addr, size)
    print(f"=== {hex(addr)} size {hex(size)} ===")
    elfutil.disasm(data, addr)
    print()

addrs = eval(sys.argv[1])
for a, s in addrs:
    dump(a, s)
