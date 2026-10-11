#!/usr/bin/env python3
"""Per-function comparison of the VALUES of the .sdata2 constants each function loads.

`pool_value_diff.py` compares whole-unit pools; this compares, function by function,
the order in which retail and our build load pooled constants (resolved to their
4-byte values, or to the global's name for named constants). It finds wrong
literals (a 0.3f where retail uses 0.4f), named externs where retail used a
literal, and extra or missing constant loads, none of which the fuzzy percent
sees because the `@N` labels differ anyway.

Units whose retail object has two symbols with the same `@N` name in .sdata2 are
skipped (dtk gave both the same name, so a name lookup is ambiguous).

    python tools/const_sequence_diff.py [substring-of-unit ...]
"""
import glob
import os
import re
import struct
import subprocess
import sys
import collections

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import elfutil  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OBJDUMP = os.path.join(ROOT, "build", "binutils", "powerpc-eabi-objdump.exe")


def sdata2_bytes(path):
    out = subprocess.run([OBJDUMP, "-s", "-j", ".sdata2", path], capture_output=True, text=True).stdout
    data = bytearray()
    for line in out.split("\n"):
        m = re.match(r"^ ([0-9a-f]{4}) ([0-9a-f ]{35})", line)
        if m:
            raw = bytes.fromhex(m.group(2).replace(" ", "")[: len(m.group(2).replace(" ", "")) // 2 * 2])
            off = int(m.group(1), 16)
            if len(data) < off:
                data.extend(b"\0" * (off - len(data)))
            data[off:off + len(raw)] = raw
    return bytes(data)


def sdata2_symbols(path):
    return {t[0]: t[1] for t in elfutil.list_symbols(path) if t[5] == ".sdata2" and t[0]}


def has_duplicate_names(path):
    counts = collections.Counter(t[0] for t in elfutil.list_symbols(path) if t[5] == ".sdata2" and t[0])
    return any(v > 1 for v in counts.values())


def sequences(path):
    data = sdata2_bytes(path)
    symbols = sdata2_symbols(path)
    result, current = {}, None
    out = subprocess.run([OBJDUMP, "-dr", "--no-show-raw-insn", path], capture_output=True, text=True).stdout
    for line in out.split("\n"):
        m = re.match(r"^[0-9a-f]+ <(.+)>:", line)
        if m:
            current = m.group(1)
            result[current] = []
            continue
        m = re.search(r"R_PPC_EMB_SDA21\s+(\S+)", line)
        if m and current is not None:
            name = m.group(1).split("+")[0]
            off = symbols.get(name)
            if off is not None and off + 4 <= len(data):
                result[current].append(data[off:off + 4].hex())
            else:
                result[current].append("N:" + m.group(1))
    return result


def show(value):
    if value.startswith("N:") or len(value) != 8:
        return value
    return "%g" % struct.unpack(">f", bytes.fromhex(value))[0]


def main():
    filters = sys.argv[1:]
    for obj in sorted(f.replace("\\", "/") for f in glob.glob(os.path.join(ROOT, "build/GKREB2/obj/**/*.o"), recursive=True)):
        rel = obj.split("build/GKREB2/obj/")[1]
        if filters and not any(f in rel for f in filters):
            continue
        if not os.path.exists(os.path.join(ROOT, "src", rel[:-2] + ".c")):
            continue
        ours = obj.replace("build/GKREB2/obj/", "build/GKREB2/src/")
        if not os.path.exists(ours):
            continue
        if has_duplicate_names(obj) or has_duplicate_names(ours):
            print("skip (duplicate @N names):", rel)
            continue
        a, b = sequences(obj), sequences(ours)
        for fn, sa in a.items():
            sb = b.get(fn)
            if not sa or sb is None or sa == sb or sorted(sa) == sorted(sb):
                continue
            if len(sa) != len(sb):
                print("%s %s: %d constant loads in retail, %d ours" % (rel, fn, len(sa), len(sb)))
            else:
                diffs = [(i, show(x), show(y)) for i, (x, y) in enumerate(zip(sa, sb)) if x != y]
                print("%s %s: %s" % (rel, fn, ", ".join("#%d retail %s ours %s" % d for d in diffs[:6])))


if __name__ == "__main__":
    main()
