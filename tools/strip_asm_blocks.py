#!/usr/bin/env python3
"""
Strip MWCC inline `asm { ... }`/`asm volatile { ... }` blocks out of a
preprocessed C context file so m2c's context parser (which cannot handle
inline asm syntax) can consume it.

m2c's `--context` flag requires an already-preprocessed file (see
tools/m2c_sweep.py / the m2c playbook memory for the full pipeline). MWCC
headers like os.h define register-intrinsic functions (e.g.
`OSInitFastCast`) with a real `asm { ... }` body; m2c throws
"Syntax error ... before: { ... asm {" on these. This does a brace-matching
pass to blank out just the `{ ... }` body of each `asm` block (keeping the
function signature intact so callers elsewhere in the context still see a
valid prototype), replacing the body with `{ }`.

Usage:
    python tools/strip_asm_blocks.py <in.c> [-o <out.c>]

With no -o, overwrites the input file in place.
"""
import argparse
import re
import sys


ASM_RE = re.compile(r"\basm\s+(?:volatile\s+)?\{")


def strip_asm_blocks(src: str) -> str:
    out = []
    i = 0
    n = len(src)
    while True:
        m = ASM_RE.search(src, i)
        if not m:
            out.append(src[i:])
            break
        out.append(src[i:m.start()])
        # brace-match starting at the '{' the regex ended on
        brace_start = m.end() - 1
        depth = 1
        j = brace_start + 1
        while j < n and depth > 0:
            c = src[j]
            if c == "{":
                depth += 1
            elif c == "}":
                depth -= 1
            j += 1
        # replace the whole "asm { ... }" region with an empty compound
        # statement so the enclosing function body still parses
        out.append("{ }")
        i = j
    return "".join(out)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("infile")
    ap.add_argument("-o", "--out", default=None)
    args = ap.parse_args()

    with open(args.infile, encoding="utf-8") as f:
        src = f.read()

    result = strip_asm_blocks(src)

    out_path = args.out or args.infile
    with open(out_path, "w", encoding="utf-8") as f:
        f.write(result)

    n_stripped = len(ASM_RE.findall(src))
    print(f"Stripped {n_stripped} asm block(s) -> {out_path}", file=sys.stderr)


if __name__ == "__main__":
    main()
