# Lists non-matching game functions whose only differences are register numbers, by rename consistency.
# Classify non-matching functions: same instruction stream with only register renames?
import re, subprocess, json, sys
rep = json.load(open("build/GKREB2/report.json"))
def dis(o, f):
    out = subprocess.run(["python", "tools/odis.py", o, f], capture_output=True, text=True).stdout.splitlines()
    ins = []
    for l in out:
        m = re.match(r"[0-9a-f]+: [0-9a-f]+\s+(\S+)\s*(.*)$", l.strip())
        if m: ins.append((m.group(1), m.group(2)))
    return ins
REG = re.compile(r"\b([rf]\d+|qr\d)\b")
ABI_GPR = {f"r{i}" for i in range(3, 11)} | {"r1", "r2", "r13"}
ABI_FPR = {f"f{i}" for i in range(1, 9)}
tiers = {"consistent_nonabi": [], "consistent_abi": [], "inconsistent": [], "other": []}
for u in rep["units"]:
    if not u["name"].startswith("main/game/"): continue
    un = u["name"][5:]
    for f in u.get("functions", []):
        if f.get("fuzzy_match_percent", 0) >= 100: continue
        name = f["name"]
        a = dis(f"build/GKREB2/obj/{un}.o", name); b = dis(f"build/GKREB2/src/{un}.o", name)
        if len(a) != len(b) or any(x[0] != y[0] for x, y in zip(a, b)):
            tiers["other"].append((un, name)); continue
        # non-register operand text must be identical
        ok = True; fwd = {}; bwd = {}; touched = set()
        for (op, x), (_, y) in zip(a, b):
            if x == y: continue
            if REG.sub("R", x) != REG.sub("R", y): ok = False; break
            rx = REG.findall(x); ry = REG.findall(y)
            for p, q in zip(rx, ry):
                if p == q: continue
                if fwd.setdefault(p, q) != q or bwd.setdefault(q, p) != p: ok = False; break
                touched.add(p); touched.add(q)
            if not ok: break
        if not ok:
            tiers["inconsistent"].append((un, name)); continue
        if touched & (ABI_GPR | ABI_FPR):
            tiers["consistent_abi"].append((un, name, sorted(touched)))
        else:
            tiers["consistent_nonabi"].append((un, name, sorted(touched)))
for k, v in tiers.items(): print(k, len(v))
print()
for t in ("consistent_nonabi", "consistent_abi"):
    print("==", t)
    for row in tiers[t]: print("  ", row[0], row[1], ",".join(row[2]))
print("== inconsistent (register-only, but no single consistent renaming)")
for row in tiers["inconsistent"]: print("  ", row[0], row[1])
