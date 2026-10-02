"""Run m2c on one function, feeding it the function's jump tables.

The jump tables of landed data live in C (sweep_data/*.c), not in dtk's asm
dump, and the dump has no labels at the case targets, so a plain m2c run dies
with "jump table is not provided". This reads each `jumptable_XXXXXXXX` table
the function references straight from the DOL, labels the case targets in a
temporary copy of the function's asm, appends the table, and runs m2c.

    python tools/m2c_fn.py SYMBOL [--context build/ctx_pp2.c] [m2c args...]
"""
import glob
import os
import re
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(__file__))
import elfutil  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DOL = os.path.join(ROOT, "orig", "GKREB2", "sys", "main.dol")


def find_function_asm(symbol):
    # Still-unclaimed functions live in dtk's auto blobs; landed ones in the
    # per-unit dumps under asm/game (so a landed function can be re-read too).
    paths = sorted(glob.glob(os.path.join(ROOT, "build", "GKREB2", "asm", "auto_*_text.s")))
    paths += sorted(glob.glob(os.path.join(ROOT, "build", "GKREB2", "asm", "game", "*.s")))
    for path in paths:
        with open(path, encoding="utf-8", errors="ignore") as f:
            lines = f.read().split("\n")
        for i, line in enumerate(lines):
            if line.startswith(".fn %s," % symbol):
                end = i + 1
                while end < len(lines) and not lines[end].startswith(".endfn"):
                    end += 1
                return path, lines, i, end
    raise SystemExit("function %s not found in build/GKREB2/asm (auto blobs or asm/game)" % symbol)


def main():
    args = sys.argv[1:]
    if not args:
        raise SystemExit(__doc__)
    symbol = args[0]
    extra = args[1:]
    if "--context" not in extra:
        extra = ["--context", os.path.join(ROOT, "build", "ctx_pp2.c")] + extra

    path, lines, start, end = find_function_asm(symbol)
    body = lines[start : end + 1]
    addrs = [int(m.group(1), 16) for l in body for m in [re.match(r"/\* ([0-9A-F]{8}) ", l)] if m]
    lo, hi = min(addrs), max(addrs) + 4

    tables = sorted({m.group(1) for l in body for m in re.finditer(r"jumptable_([0-9A-F]{8})", l)})
    table_text = []
    targets = set()
    for t in tables:
        base = int(t, 16)
        entries = []
        while True:
            word = struct.unpack(">I", elfutil.read_dol_value(DOL, base + 4 * len(entries), 4))[0]
            if not (lo <= word < hi) or word % 4:
                break
            entries.append(word)
        targets.update(entries)
        table_text.append(".section .data")
        table_text.append(".obj jumptable_%s, local" % t)
        table_text.extend("\t.4byte .L_%08X" % e for e in entries)
        table_text.append(".endobj jumptable_%s" % t)
        sys.stderr.write("jumptable_%s: %d entries\n" % (t, len(entries)))

    out = [".include \"macros.inc\"", ".text"]
    for l in body:
        m = re.match(r"/\* ([0-9A-F]{8}) ", l)
        if m and int(m.group(1), 16) in targets and (".L_%s:" % m.group(1)) not in body:
            out.append(".L_%s:" % m.group(1))
        out.append(l)
    out.extend(table_text)

    tmp = os.path.join(ROOT, "build", "scratch", "m2c_fn_%s.s" % symbol)
    with open(tmp, "w", encoding="utf-8") as f:
        f.write("\n".join(out) + "\n")

    sdata = glob.glob(os.path.join(ROOT, "build", "GKREB2", "asm", "auto_*_sdata2.s"))
    cmd = [sys.executable, os.path.join(ROOT, "tools", "m2c", "m2c.py"), "-t", "ppc-mwcc-c", "-f", symbol] + extra + [tmp]
    sys.exit(subprocess.call(cmd))


if __name__ == "__main__":
    main()
