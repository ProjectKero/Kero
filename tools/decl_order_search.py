"""Greedy search over the order of a function's local declarations.

MWCC numbers registers partly by declaration order, so a register-only
residual often closes by reordering locals. This moves each declaration
line of the function's leading block to every other position, keeps any
move that lowers `elfutil.py diff`'s mismatch count, and repeats until no
move helps. With --split, comma lists (`f32 a, b;`) become one line per
name first.

usage: python tools/decl_order_search.py src/game/Foo.c FunctionName [--split] [--apply]

The object is taken from the source path (src/game/Foo.c ->
build/GKREB2/src/game/Foo.o vs build/GKREB2/obj/game/Foo.o). Without
--apply the file is restored afterwards and the best order is printed.
"""
import argparse
import os
import re
import subprocess
import sys

DECL = re.compile(r"^    (?!return\b)[A-Za-z_][\w\s\*]*[\s\*]\**\w+(\[[^\]]*\])*(\s*,\s*\**\w+(\[[^\]]*\])*)*;\n$")


def find_decl_block(text, func):
    m = re.search(r"^[^\n;]*\b%s\([^;{]*\)\s*\{\n" % re.escape(func), text, re.M)
    if not m:
        sys.exit("function %s not found" % func)
    start = m.end()
    lines = []
    pos = start
    while True:
        end = text.index("\n", pos) + 1
        line = text[pos:end]
        if not DECL.match(line) or "=" in line:
            break
        lines.append(line)
        pos = end
    if not lines:
        sys.exit("no leading declaration block in %s" % func)
    return start, pos, lines


def split_lines(lines):
    out = []
    for line in lines:
        m = re.match(r"^    ([A-Za-z_][\w\s]*?)\s*((?:\**\w+(?:\[[^\]]*\])*\s*,\s*)+\**\w+(?:\[[^\]]*\])*);\n$", line)
        if not m:
            out.append(line)
            continue
        base = m.group(1)
        for name in m.group(2).split(","):
            name = name.strip()
            stars = len(name) - len(name.lstrip("*"))
            out.append("    %s %s%s;\n" % (base, "*" * stars, name.lstrip("*")))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("src")
    ap.add_argument("func")
    ap.add_argument("--split", action="store_true")
    ap.add_argument("--apply", action="store_true")
    args = ap.parse_args()

    rel = os.path.splitext(os.path.relpath(args.src, "src"))[0].replace("\\", "/")
    base_obj = "build/GKREB2/src/%s.o" % rel
    target_obj = "build/GKREB2/obj/%s.o" % rel
    env = dict(os.environ, PYTHONIOENCODING="utf-8")

    original = open(args.src, encoding="utf-8").read()
    start, end, lines = find_decl_block(original, args.func)
    if args.split:
        lines = split_lines(lines)

    def score(order):
        open(args.src, "w", encoding="utf-8").write(original[:start] + "".join(order) + original[end:])
        r = subprocess.run(["ninja", base_obj], capture_output=True, text=True)
        if r.returncode:
            return None
        out = subprocess.run([sys.executable, "tools/elfutil.py", "diff", target_obj, base_obj, args.func],
                             capture_output=True, text=True, env=env).stdout
        m = re.search(r"(\d+) mismatches of \d+ instructions", out)
        return int(m.group(1)) if m else 0

    try:
        best = score(lines)
        if best is None:
            sys.exit("the starting order does not compile")
        print("start: %d mismatches" % best)
        order = list(lines)
        improved = True
        while improved and best:
            improved = False
            for line in list(order):
                others = [l for l in order if l is not line]
                for i in range(len(order)):
                    cand = others[:i] + [line] + others[i:]
                    if cand == order:
                        continue
                    n = score(cand)
                    if n is not None and n < best:
                        best, order, improved = n, cand, True
                        print("%d mismatches: %s" % (best, " ".join(l.strip() for l in order)))
        print("best: %d mismatches" % best)
        print("".join(order), end="")
    finally:
        if args.apply:
            open(args.src, "w", encoding="utf-8").write(original[:start] + "".join(order) + original[end:])
        else:
            open(args.src, "w", encoding="utf-8").write(original)
        subprocess.run(["ninja", base_obj], capture_output=True)


if __name__ == "__main__":
    main()
