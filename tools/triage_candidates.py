import sys, re, struct
sys.path.insert(0, "tools")
import elfutil

TEXT_ADDR, TEXT_OFF = 0x800056c0, 0x26c0

def get_symtab():
    syms = []
    with open("config/GKREB2/symbols.txt", encoding="utf-8") as f:
        for line in f:
            m = re.match(r'^(\w+) = \.text:0x([0-9A-Fa-f]+); // type:function size:0x([0-9A-Fa-f]+)', line)
            if m:
                syms.append((int(m.group(2), 16), int(m.group(3), 16), m.group(1)))
    syms.sort()
    return syms

def find_containing(syms, addr):
    lo, hi = 0, len(syms)
    best = None
    for a, s, n in syms:
        if a <= addr < a + s:
            best = (a, s, n)
    return best

def classify(addr, size, syms):
    data = elfutil.read_dol_bytes("build/GKREB2/main.dol", TEXT_ADDR, TEXT_OFF, addr, size)
    n = len(data) // 4
    words = struct.unpack(f">{n}I", data)
    bl_targets = []
    for i, w in enumerate(words):
        opcode = w >> 26
        if opcode == 18:  # bl/b
            lk = w & 1
            aa = w & 2
            if lk:
                off = w & 0x03FFFFFC
                if off & 0x02000000:
                    off -= 0x04000000
                target = (addr + i * 4 + off) & 0xFFFFFFFF
                bl_targets.append(target)
    info = []
    for t in bl_targets:
        c = find_containing(syms, t)
        if c is None:
            info.append((t, "???", None))
        elif c[2].startswith("fn_"):
            info.append((t, "UNCLAIMED", c))
        else:
            info.append((t, "NAMED:" + c[2], c))
    return bl_targets, info

if __name__ == "__main__":
    syms = get_symtab()
    addrs = eval(sys.argv[1])
    for a, s in addrs:
        targets, info = classify(a, s, syms)
        if not targets:
            print(f"{hex(a)} size={hex(s)}  NO_CALLS")
        else:
            tag = "CLEAN" if all(i[1].startswith("NAMED") for i in info) else "SKIP?"
            print(f"{hex(a)} size={hex(s)}  {tag}  calls={info}")
