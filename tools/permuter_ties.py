# STOP: do not derive the permuter workflow from this script.
# To run the permuter, follow handoffs/autorun/README.md: tools/permuter_autorun.py
# builds and checks scaffolds, runs, judges, cleans up and lands results by itself.
# To work a single function by hand, load the kero-permuter-workflow skill.
# This file is one building block; the rules for trusting and landing a result
# are in those two places, not here.
"""Two checks for a permuter scaffold, so whoever runs it runs commands
instead of judging:

  python tools/permuter_ties.py check <Func> [--work DIR]   (default DIR: tools/permuter_work/<Func>)
      Compares tools/permuter_work/<Func>/debug_compiled_object.o (written
      by `permuter.py --debug`) against the real build's object for <Func>,
      instruction by instruction, with every `@N` pool label and every
      branch target normalized. Prints FAITHFUL, or the first differing
      instructions. The real build's unit comes from build/GKREB2/report.json.

  python tools/permuter_ties.py ties <Func>
      Rewrites tools/permuter_work/<Func>/base.c so the permuter searches
      the register tie: the target's leading local declarations go in one
      PERM_LINESWAP (one declaration per line; `s32 a, b;` is split), the
      rest of the body goes in PERM_RANDOMIZE so random mutation still
      runs, and the registers that swap in the real build are printed with
      the locals the laptop should watch. Run it after permuter_reduce.py
      and before permuter_run.py; it refuses to run twice on one base.c.
"""
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))


def unit_of(func):
    rep = json.load(open(os.path.join(ROOT, "build/GKREB2/report.json")))
    for u in rep["units"]:
        for f in u.get("functions", []):
            if f["name"] == func:
                return u["name"][len("main/"):]
    raise SystemExit(f"{func} is not in build/GKREB2/report.json (run `ninja build/GKREB2/report.json`)")


def disasm_lines(path, func):
    from elfutil import raw_symbol_bytes
    import capstone

    md = capstone.Cs(
        capstone.CS_ARCH_PPC,
        capstone.CS_MODE_BIG_ENDIAN | capstone.CS_MODE_32 | capstone.CS_MODE_PS | capstone.CS_MODE_BOOKE,
    )
    chunk = raw_symbol_bytes(path, func)[0]
    out = []
    for i in range(0, len(chunk) - 3, 4):
        ins = list(md.disasm(chunk[i:i + 4], i))
        out.append(f"{ins[0].mnemonic} {ins[0].op_str}" if ins else chunk[i:i + 4].hex())
    return out


def normalize(line):
    # Branch targets are absolute offsets in capstone's text; the scaffold's
    # object places the function at another offset, so drop them. Pool
    # labels and relocated immediates are already zero in both objects.
    mn = line.split(" ", 1)[0]
    if mn.startswith("b") and mn not in ("bl",) or mn == "bl":
        return mn
    return line


def check(func, work=None):
    work = work or os.path.join(ROOT, "tools/permuter_work", func)
    debug = os.path.join(work, "debug_compiled_object.o")
    if not os.path.exists(debug):
        raise SystemExit(f"{debug} is missing: run `python tools/permuter/permuter.py {work} --debug` first")
    unit = unit_of(func)
    real = os.path.join(ROOT, f"build/GKREB2/src/{unit}.o")
    a = disasm_lines(real, func)
    b = disasm_lines(debug, func)
    diffs = []
    if len(a) != len(b):
        diffs.append(f"instruction count: real {len(a)}, scaffold {len(b)}")
    for i, (x, y) in enumerate(zip(a, b)):
        if normalize(x) != normalize(y):
            diffs.append(f"  +0x{i * 4:x}: real `{x}`  scaffold `{y}`")
    if not diffs:
        print(f"FAITHFUL: {func} compiles the same in the scaffold as in build/GKREB2/src/{unit}.o")
        return 0
    print(f"NOT FAITHFUL: {func} differs between the scaffold and build/GKREB2/src/{unit}.o:")
    for d in diffs[:20]:
        print(d)
    if len(diffs) > 20:
        print(f"  ... {len(diffs) - 20} more")
    print("Fix the scaffold (a dropped helper, pragma or asm block) before running.")
    return 1


DECL_RE = re.compile(
    r"^\s*(?:(?:static|const|volatile|register|unsigned|signed|struct|union|enum)\s+)*"
    r"[A-Za-z_]\w*(?:\s+(?:const|unsigned|signed|long|short|int|char))*"
    r"(?:\s+\**\s*|\s*\*+\s*)(?:const\s+)?[A-Za-z_]\w*(?:\s*\[[^\]]*\])*(?:\s*=\s*[^;]+)?"
    r"(?:\s*,\s*\**\s*[A-Za-z_]\w*(?:\s*\[[^\]]*\])*(?:\s*=\s*[^;]+)?)*\s*;\s*$"
)
KEYWORDS = {"return", "if", "for", "while", "do", "switch", "case", "goto", "break", "continue", "else"}


def is_decl(line):
    s = line.strip()
    if not s or s.startswith("#") or s.split("(")[0].split()[0] in KEYWORDS:
        return False
    if "(" in s.split("=")[0]:
        return False
    return bool(DECL_RE.match(s))


def split_declarators(line):
    """`s32 a, b;` -> [`s32 a;`, `s32 b;`], keeping the indentation."""
    s = line.strip()
    m = re.match(r"^((?:[A-Za-z_]\w*\s+)+\**)(.*);$", s)
    if not m or "," not in m.group(2) or "=" in m.group(2):
        return [line]
    base = m.group(1)
    indent = line[:len(line) - len(line.lstrip())]
    out = []
    for d in m.group(2).split(","):
        d = d.strip()
        stars = ""
        while d.startswith("*"):
            stars += "*"
            d = d[1:].strip()
        out.append(f"{indent}{base.rstrip('*').rstrip()}{' ' if not base.endswith('*') else ''}{base[len(base.rstrip('*')):]}{stars}{d};")
    return out


def strip_comments(text):
    return re.sub(r"/\*.*?\*/|//[^\n]*", "", text, flags=re.S)


def find_function(text, func):
    # A definition line starts with the return type (a comment line starts
    # with `*` or `/`, a call with whitespace then the name) and its
    # parameter list ends with `) {`.
    m = re.search(r"^[A-Za-z_][^\n#;{}/]*\b%s\s*\([^;{]*\)\s*\{" % re.escape(func), text, re.M)
    if not m:
        raise SystemExit(f"{func} not found as a definition in base.c")
    start = m.end()  # just after '{'
    depth = 1
    i = start
    while depth:
        c = text[i]
        if c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
        i += 1
    return start, i - 1  # body is text[start:end], end at the closing brace


def ties(func):
    work = os.path.join(ROOT, "tools/permuter_work", func)
    path = os.path.join(work, "base.c")
    text = open(path, encoding="utf-8").read()
    if "PERM_LINESWAP" in text or "PERM_RANDOMIZE" in text:
        raise SystemExit(f"{path} already carries PERM_LINESWAP/PERM_RANDOMIZE; rebuild the scaffold to start over")
    start, end = find_function(text, func)
    body = text[start:end]
    lines = body.split("\n")
    # leading declarations: skip blank and comment-only lines, stop at the
    # first statement
    decls = []
    rest_from = None
    i = 0
    while i < len(lines):
        ln = lines[i]
        bare = strip_comments(ln).strip()
        if not bare:
            i += 1
            continue
        if is_decl(strip_comments(ln)):
            decls.extend(split_declarators(strip_comments(ln).rstrip()))
            i += 1
            continue
        rest_from = i
        break
    if len(decls) < 2:
        raise SystemExit(f"{func} has {len(decls)} leading local declaration(s); nothing to swap")
    rest = "\n".join(lines[rest_from:]) if rest_from is not None else ""
    rest_bare = strip_comments(rest)
    if rest_bare.count("(") != rest_bare.count(")"):
        raise SystemExit("unbalanced parentheses in the body after stripping comments; edit base.c by hand")
    new_body = (
        "\n    PERM_LINESWAP(\n" + "\n".join(decls) + "\n    )\n"
        "    PERM_RANDOMIZE(\n" + rest_bare.rstrip() + "\n    )\n"
    )
    out = text[:start] + new_body + text[end:]
    open(path, "w", encoding="utf-8").write(out)
    print(f"{path}: {len(decls)} declarations in PERM_LINESWAP, body in PERM_RANDOMIZE")
    for d in decls:
        print("   ", d.strip())
    # which registers swap in the real build, with the instruction that
    # first writes each one on both sides
    try:
        unit = unit_of(func)
        a = disasm_lines(os.path.join(ROOT, f"build/GKREB2/obj/{unit}.o"), func)
        b = disasm_lines(os.path.join(ROOT, f"build/GKREB2/src/{unit}.o"), func)
        if len(a) != len(b):
            print(f"real build: instruction counts differ ({len(a)} vs {len(b)}); not a register-only row")
        else:
            pairs = {}
            for i, (x, y) in enumerate(zip(a, b)):
                if x == y:
                    continue
                for rx, ry in zip(re.findall(r"\b[rf]\d+\b", x), re.findall(r"\b[rf]\d+\b", y)):
                    if rx != ry and (rx, ry) not in pairs:
                        pairs[(rx, ry)] = (i * 4, x, y)
            if not pairs:
                print("real build: no register differences (the residual is elsewhere)")
            for (rx, ry), (off, x, y) in sorted(pairs.items(), key=lambda kv: kv[1][0]):
                print(f"retail {rx} is ours {ry}: first at +0x{off:x}: retail `{x}`, ours `{y}`")
    except Exception as e:  # the comparison is advisory
        print(f"(register comparison skipped: {e})")
    print("Now run permuter_run.py WITHOUT --stop-on-zero; rawdiff every score-0 output in the real build.")
    return 0


def main(argv):
    work = None
    if len(argv) == 5 and argv[3] == "--work":
        work, argv = argv[4], argv[:3]
    if len(argv) != 3 or argv[1] not in ("check", "ties"):
        print(__doc__)
        return 2
    return check(argv[2], work) if argv[1] == "check" else ties(argv[2])


if __name__ == "__main__":
    sys.exit(main(sys.argv))
