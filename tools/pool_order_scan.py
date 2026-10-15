"""Find units whose .sdata2 literal pool differs from retail's.

For every unit with both a retail object (build/GKREB2/obj) and a built
object (build/GKREB2/src), compares the .sdata2 words. A pool holding the
same literals in a different order means one block's constants are created
out of order, which shifts every later pool relocation in the unit (see the
kero-register-tiebreak skill, "Anonymous pool order is creation order").
Differences confined to the last word (alignment padding) are skipped.

Usage: python tools/pool_order_scan.py [--reordered-only]
  Lists both kinds: "reordered" (same literals, different order) and
  "different" (a literal missing or extra). Check both before calling a
  pool fixed: a change can trade a reordered pool for a different one.
  --reordered-only  list only reordered pools
"""
import glob
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(__file__))
import elfutil  # noqa: E402


def words(data):
    return [data[i:i + 4] for i in range(0, len(data) - 3, 4)]


def fmt(ws):
    return " ".join("%g" % struct.unpack(">f", w)[0] for w in ws)


def main():
    show_all = "--reordered-only" not in sys.argv
    for target in sorted(glob.glob("build/GKREB2/obj/**/*.o", recursive=True)):
        base = target.replace("build/GKREB2/obj/", "build/GKREB2/src/")
        if not os.path.exists(base):
            continue
        dt = open(target, "rb").read()
        db = open(base, "rb").read()
        st = elfutil.section_by_name(dt, ".sdata2")
        sb = elfutil.section_by_name(db, ".sdata2")
        if not st or not sb:
            continue
        wt = words(dt[st[2]:st[2] + st[3]])
        wb = words(db[sb[2]:sb[2] + sb[3]])
        if wt == wb:
            continue
        n = min(len(wt), len(wb))
        first = next((i for i in range(n) if wt[i] != wb[i]), n)
        if first >= n - 1 and abs(len(wt) - len(wb)) <= 1:
            continue
        reordered = sorted(wt) == sorted(wb)
        if not reordered and not show_all:
            continue
        unit = target.split("obj/", 1)[1]
        kind = "reordered" if reordered else "different"
        print("%-9s %-40s +0x%-4x retail: %s | ours: %s"
              % (kind, unit, first * 4, fmt(wt[first:first + 4]), fmt(wb[first:first + 4])))


if __name__ == "__main__":
    main()
