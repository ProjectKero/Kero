import sys, re

def load_splits(path="config/GKREB2/splits.txt"):
    entries = []  # (section, start, end, filename)
    cur_file = None
    with open(path, encoding="utf-8") as f:
        for line in f:
            m = re.match(r'^(\S+\.c):\s*$', line)
            if m:
                cur_file = m.group(1)
                continue
            m = re.match(r'\s*\.(\S+)\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)', line)
            if m:
                entries.append((m.group(1), int(m.group(2), 16), int(m.group(3), 16), cur_file))
    return entries

if __name__ == "__main__":
    entries = load_splits()
    addrs = [int(x, 16) for x in sys.argv[1:]]
    for a in addrs:
        hits = [e for e in entries if e[1] <= a < e[2]]
        print(hex(a), hits if hits else "NOT FOUND IN ANY SPLIT RANGE")
