"""Map retail's .sdata2 float pools to translation units and say what it
takes to turn each back into literals.

MWCC pools a unit's float/double constants in its own .sdata2, so every
function referencing a pool constant belongs to that constant's unit. This
reads retail's relocations (build/GKREB2/obj, never our source, which can
reuse one named constant across units), joins functions that share a
constant into one unit core, and classifies each core:

  LITERALIZE  all of its functions are in one src unit -
              `python tools/literalize_pool.py <unit>`
  FUSE        its functions span several address-contiguous src units -
              fuse them (`python tools/elfutil.py fuse ...`), then literalize
  DECOMPILE   some of its functions are still auto-split asm - land them first
  OWN         already written as literals; only the pool range is unclaimed
  WIDER       its units also use a constant another src unit uses - the
              real unit is bigger; fuse that one in too
  SPLIT       its functions span different libraries - a bad join to check

A unit's .text is contiguous, so a FUSE list includes src units sitting
between the pool's users even when they use no float constant.

A core whose constants are already literals (the unit owns the pool range)
is reported as DONE and left out unless --all.

Usage:
    python tools/pool_tus.py                 # worklist, biggest pools first
    python tools/pool_tus.py --kind FUSE     # one category
    python tools/pool_tus.py --all
"""
import argparse
import glob
import os
import re
import sys
from collections import defaultdict

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import elfutil  # noqa: E402

OBJ_ROOT = "build/GKREB2/obj"
R_PPC_ADDR16_LO = 4
R_PPC_ADDR16_HA = 6
R_PPC_EMB_SDA21 = 109


def sdata2_symbols():
    out = {}
    for line in open("config/GKREB2/symbols.txt", encoding="utf-8"):
        m = re.match(r"(\S+) = \.sdata2:0x([0-9A-Fa-f]+);", line)
        if m:
            out[m.group(1)] = int(m.group(2), 16)
    return out


def splits():
    """[(unit, section, start, end)] with unit as 'game/Foo' or 'auto_...'"""
    out = []
    unit = None
    for line in open("config/GKREB2/splits.txt", encoding="utf-8"):
        m = re.match(r"^(\S.*):\s*$", line)
        if m:
            unit = m.group(1)[:-2] if m.group(1).endswith(".c") else m.group(1)
            continue
        m = re.match(r"\s+(\.\w+)\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)", line)
        if m and unit and unit != "Sections":
            out.append((unit, m.group(1), int(m.group(2), 16), int(m.group(3), 16)))
    return out


def retail_references(pool):
    """{constant: {(unit, function)}} and {(unit, function): text address}."""
    refs = defaultdict(set)
    for path in glob.glob(os.path.join(OBJ_ROOT, "**", "*.o"), recursive=True):
        unit = os.path.relpath(path, OBJ_ROOT)[:-2].replace("\\", "/")
        funcs = defaultdict(list)
        for name, value, size, info, shndx, secname in elfutil.list_symbols(path):
            if (info & 0xF) == 2 and size and secname.startswith(".text"):
                funcs[shndx].append((value, value + size, name))
        for shndx, entries in funcs.items():
            for off, (sym, rtype, addend) in elfutil.read_relocations(path, shndx).items():
                if sym not in pool or rtype not in (R_PPC_EMB_SDA21, R_PPC_ADDR16_LO, R_PPC_ADDR16_HA):
                    continue
                for start, end, fname in entries:
                    if start <= off < end:
                        refs[sym].add((unit, fname))
                        break
    return refs


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--kind", help="only this category")
    ap.add_argument("--all", action="store_true", help="include DONE cores")
    args = ap.parse_args()

    pool = sdata2_symbols()
    refs = retail_references(pool)
    split_list = splits()

    parent = {}

    def find(x):
        while parent.setdefault(x, x) != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x

    for users in refs.values():
        users = list(users)
        for u in users[1:]:
            parent[find(u)] = find(users[0])
        find(users[0])
    # A unit's pool starts 8-aligned, so a constant at a 4-mod-8 address
    # shares its unit with the constant right before it.
    by_addr = {pool[c]: c for c in refs}
    for addr, const in by_addr.items():
        prev = by_addr.get(addr - 4)
        if addr % 8 and prev:
            parent[find(next(iter(refs[const])))] = find(next(iter(refs[prev])))

    cores = defaultdict(lambda: {"funcs": set(), "consts": set()})
    for const, users in refs.items():
        root = find(next(iter(users)))
        cores[root]["consts"].add(const)
        cores[root]["funcs"] |= users

    owned = [(a, b, u) for u, s, a, b in split_list if s == ".sdata2"]
    text_units = sorted((a, b, u) for u, s, a, b in split_list if s == ".text")

    # constants our source still names (as externs); the rest are literals
    named = set()
    for path in glob.glob("src/**/*.[ch]", recursive=True) + glob.glob("include/**/*.h", recursive=True):
        try:
            text = open(path, encoding="latin-1").read()
        except OSError:
            continue
        text = re.sub(r"/\*.*?\*/|//[^\n]*", "", text, flags=re.S)
        named.update(re.findall(r"\b(?:lbl_802[9A][0-9A-F]{4}|k[A-Z]\w*)\b", text))

    unit_consts = defaultdict(set)
    for const, users in refs.items():
        for u, f in users:
            unit_consts[u].add(const)

    rows = []
    for core in cores.values():
        units = sorted({u for u, f in core["funcs"]})
        addrs = sorted(pool[c] for c in core["consts"])
        done = all(any(a <= addr < b and u in units for a, b, u in owned) for addr in addrs)
        if any(u.startswith("auto_") for u in units):
            kind = "DECOMPILE"
        elif len(units) == 1:
            kind = "LITERALIZE"
        else:
            spans = [(a, b, u) for a, b, u in text_units if u in units]
            lo, hi = min(a for a, b, u in spans), max(b for a, b, u in spans)
            inside = sorted((a, b, u) for a, b, u in text_units if lo <= a < hi)
            between = sorted({u for a, b, u in inside if u not in units})
            # auto-split asm isn't listed in splits.txt: find it as uncovered space
            covered = lo
            gaps = False
            for a, b, u in inside:
                gaps |= a > covered
                covered = max(covered, b)
            # a unit's .text is contiguous, so src units between its
            # fragments are part of it too (they just use no float constant)
            units = sorted({u for a, b, u in inside})
            if len({u.split("/")[0] for u in units}) > 1:
                kind = "SPLIT"  # spans libraries: a bad join, not one unit
            else:
                kind = "DECOMPILE" if gaps else "FUSE"
        if kind in ("LITERALIZE", "FUSE"):
            # every constant these units touch must be theirs alone; one also
            # used by asm or by another src unit means the unit is bigger
            outside = {u for c in set().union(*(unit_consts[u] for u in units))
                       for u, f in refs[c] if u not in units}
            if any(u.startswith("auto_") for u in outside):
                kind = "DECOMPILE"
            elif outside:
                kind = "WIDER"
        pending = len([c for c in core["consts"] if c in named])
        if kind in ("LITERALIZE", "FUSE") and not pending:
            kind = "OWN"
        if done:
            kind = "DONE"
        rows.append((kind, pending, units, addrs))

    order = {"LITERALIZE": 0, "FUSE": 1, "WIDER": 2, "DECOMPILE": 3, "SPLIT": 4, "OWN": 5, "DONE": 6}
    rows.sort(key=lambda r: (order[r[0]], -r[1]))
    totals = defaultdict(lambda: [0, 0])
    for kind, n, units, addrs in rows:
        totals[kind][0] += 1
        totals[kind][1] += n
        if (args.kind and kind != args.kind) or (kind == "DONE" and not args.all):
            continue
        print("%-10s %3d named @%08X  %s" % (kind, n, addrs[0], " ".join(units)))
    print()
    for kind in sorted(totals, key=order.get):
        print("%-10s %4d cores %5d named constants" % (kind, totals[kind][0], totals[kind][1]))


if __name__ == "__main__":
    main()
