#!/usr/bin/env python3
"""Lists likely translation-unit boundaries hidden inside split ranges.

    python tools/find_tu_boundaries.py [--section .data] [--all]

MWCC pads the end of each translation unit's data sections to 8 bytes, so a
small all-zero dtk `gap_` object that starts 4-aligned (more padding than
the usual 4-byte object alignment) and ends on an 8-byte boundary usually
marks where one retail unit's section ends and the next one's starts. A gap
like that at the very end of a unit's range only confirms a boundary
splits.txt already has; one in the MIDDLE of a range says the range holds
two or more retail units (a sweep_data catch-all, or code units fused too
eagerly). Those are printed, with the objects on either side.

Not every such gap is a boundary: an object that needs 8-byte alignment
(a double, an explicitly aligned array) is preceded by the same padding
inside one unit. Check the next object's type and, for the unit's own code,
whether it reaches the objects on both sides through one pooled .data base
(same unit) or by separate symbols (see the kero data-graduation memory).

Reads dtk's per-unit asm under build/GKREB2/asm and config/GKREB2/splits.txt.
--all also lists the end-of-range gaps.
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ASM_DIR = os.path.join(ROOT, "build", "GKREB2", "asm")
SPLITS = os.path.join(ROOT, "config", "GKREB2", "splits.txt")

HEADER_RE = re.compile(r"^# (\.\w+):0x[0-9A-Fa-f]+ \| 0x([0-9A-Fa-f]+) \| size: 0x([0-9A-Fa-f]+)")
OBJ_RE = re.compile(r"^\.obj (\S+?),")
VALUE_RE = re.compile(r"^\s*\.(4byte|2byte|byte|skip|float|double)\s+(.*)$")


def read_splits():
    """{unit path without .c: {section: [(start, end), ...]}}"""
    units = {}
    unit = None
    for line in open(SPLITS, encoding="utf-8"):
        line = line.rstrip()
        if line and not line[0].isspace() and line.endswith(":"):
            unit = re.sub(r"\.(c|cpp|s)$", "", line[:-1])
            units.setdefault(unit, {})
            continue
        m = re.match(r"\s+(\.\w+)\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)", line)
        if m and unit:
            units[unit].setdefault(m.group(1), []).append((int(m.group(2), 16), int(m.group(3), 16)))
    return units


def is_zero(values):
    for kind, arg in values:
        if kind == "skip":
            continue
        for v in arg.split(","):
            v = v.strip()
            if not v:
                continue
            try:
                if float(v) if kind in ("float", "double") else int(v, 0):
                    return False
            except ValueError:
                return False
    return True


def scan_asm(path):
    """Yields (section, addr, size, name, values) for every object, in order."""
    section = addr = size = None
    name = None
    values = []
    for line in open(path, encoding="utf-8", errors="replace"):
        m = HEADER_RE.match(line)
        if m:
            section, addr, size = m.group(1), int(m.group(2), 16), int(m.group(3), 16)
            continue
        m = OBJ_RE.match(line)
        if m:
            name, values = m.group(1).strip('"'), []
            continue
        if name is not None:
            if line.startswith(".endobj"):
                yield section, addr, size, name, values
                name = None
                continue
            m = VALUE_RE.match(line)
            if m:
                values.append((m.group(1), m.group(2)))


def main():
    want = None
    if "--section" in sys.argv:
        want = sys.argv[sys.argv.index("--section") + 1]
    show_all = "--all" in sys.argv
    units = read_splits()
    found = 0
    for unit, sections in sorted(units.items(), key=lambda kv: kv[0]):
        path = os.path.join(ASM_DIR, unit + ".s")
        if not os.path.exists(path):
            continue
        objs = list(scan_asm(path))
        for i, (sec, addr, size, name, values) in enumerate(objs):
            if sec == ".text" or (want and sec != want):
                continue
            if not name.startswith("gap_") or size >= 8 or not is_zero(values):
                continue
            end = addr + size
            # A gap that starts 4-aligned is more padding than MWCC's usual
            # 4-byte object alignment explains.
            if end % 8 or addr % 4:
                continue
            at_end = any(e == end for s, e in sections.get(sec, []))
            if at_end and not show_all:
                continue
            prev = objs[i - 1][3] if i > 0 and objs[i - 1][0] == sec else "-"
            nxt = objs[i + 1][3] if i + 1 < len(objs) and objs[i + 1][0] == sec else "-"
            print("%-48s %-7s 0x%08X +%d %s  %s | %s" % (
                unit, sec, addr, size, "end" if at_end else "MID", prev, nxt))
            found += 1
    print("%d gap(s)" % found)


if __name__ == "__main__":
    main()
