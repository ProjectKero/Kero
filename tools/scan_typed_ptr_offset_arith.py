#!/usr/bin/env python3
"""Find `*(T *)(ident + 0xNN)` where `ident` is a pointer to a struct type.

Pointer arithmetic on a typed pointer scales the offset by sizeof(*ident), so
`*(f32 *)(actor + 0x6c)` reads sizeof(Actor) * 0x6c bytes away. Ports from
m2c's byte-offset output hit this; the byte-offset form needs a `(u8 *)` cast.
"""
import re
import sys
from pathlib import Path

BYTE_TYPES = {"u8", "s8", "char", "void", "uint8_t", "int8_t", "unsigned"}
use = re.compile(r"\*\)\s*\(\s*(\w+)\s*\+\s*(0x[0-9a-fA-F]+|\d+)\s*\)")
M2C_USE = re.compile(r"M2C_FIELD\(\s*(\w+)\s*,")
decl_tpl = r"\b([A-Za-z_]\w*)\s*(\*+)\s*(?:const\s+)?%s\b\s*[,;=)]"


def scan(path):
    text = path.read_text(encoding="utf-8", errors="replace")
    lines = text.split("\n")
    hits = []
    for i, line in enumerate(lines):
        for m in use.finditer(line):
            ident = m.group(1)
            if ident in ("sizeof",):
                continue
            decl = None
            for j in range(i, max(-1, i - 400), -1):
                dm = re.search(decl_tpl % re.escape(ident), lines[j])
                if dm:
                    decl = dm
                    break
            if decl and decl.group(1) not in BYTE_TYPES and len(decl.group(2)) == 1:
                hits.append((i + 1, ident, decl.group(1), line.strip()))
    return hits


def main():
    roots = [Path(a) for a in sys.argv[1:]] or [Path("src")]
    total = 0
    for root in roots:
        for p in sorted(root.rglob("*.c")):
            for ln, ident, ty, line in scan(p):
                print(f"{p}:{ln}: {ident} is {ty} *: {line}")
                total += 1
    print(f"{total} suspicious sites", file=sys.stderr)


main()
