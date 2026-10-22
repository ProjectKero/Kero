# STOP: do not derive the permuter workflow from this script.
# To run the permuter, follow handoffs/autorun/README.md: tools/permuter_autorun.py
# builds and checks scaffolds, runs, judges, cleans up and lands results by itself.
# To work a single function by hand, load the kero-permuter-workflow skill.
# This file is one building block; the rules for trusting and landing a result
# are in those two places, not here.
"""Prepare a permuter_new.py base.c for decomp-permuter:

- Reduce it to one function: every non-inline top-level function definition
  other than the target becomes a prototype. Inline helpers (including the
  PERM_IGNORE-wrapped asm ones) and the same-file functions the target calls
  (directly or through each other) stay, since the target may inline them.
- Rewrite each declaration that uses MWCC-only syntax (`__declspec(...)`,
  `AT_ADDRESS(...)`) as `PERM_IGNORE(real) PERM_PRETEND(plain)`: the
  parser sees the plain declaration, MWCC compiles the real one. Macros in
  the real text are expanded here, because the candidate the permuter
  compiles no longer has the #defines.

Usage: python tools/permuter_reduce.py tools/permuter_work/<Func>
"""
import os
import re
import sys


def top_level_functions(text):
    """(name, head_start, body_start, body_end, head) for every top-level
    function definition in `text`."""
    funcs = []
    depth = 0
    i = 0
    n = len(text)
    while i < n:
        c = text[i]
        if c == "{" and depth == 0:
            k = i - 1
            while k >= 0 and text[k] in " \t\r\n":
                k -= 1
            if text[k] == ")":
                d = 0
                e = i
                while True:
                    if text[e] == "{":
                        d += 1
                    elif text[e] == "}":
                        d -= 1
                        if d == 0:
                            break
                    e += 1
                head_start = max(text.rfind(";", 0, i), text.rfind("}", 0, i), text.rfind("\n#", 0, i)) + 1
                if text[head_start - 1:head_start] == "#":
                    head_start = text.index("\n", head_start) + 1
                head = text[head_start:i]
                bare = re.sub(r"/\*.*?\*/|//[^\n]*", "", head, flags=re.S)
                m = re.search(r"(\w+)\s*\((?:[^()]|\([^()]*\))*\)\s*$", bare)
                funcs.append((m.group(1) if m else "", head_start, i, e, head))
                i = e + 1
                continue
            depth += 1
        elif c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
        i += 1
    return funcs


def reduce(text, target):
    """Turn every function definition into a prototype except the target,
    inline helpers, and the functions the target reaches. MWCC's deferred
    inlining (-inline auto,deferred) inlines any function defined in the
    file, not only static ones."""
    funcs = top_level_functions(text)
    callees = {f[0]: f for f in funcs if f[0]}
    keep = {target}
    work = [f for f in funcs if f[0] == target]
    while work:
        _, _, body_start, body_end, _ = work.pop()
        body = text[body_start:body_end]
        for name, f in callees.items():
            if name not in keep and re.search(r"\b%s\s*\(" % re.escape(name), body):
                keep.add(name)
                work.append(f)
    out = []
    last = 0
    for name, head_start, _, body_end, head in funcs:
        if name and name not in keep and "inline" not in head:
            out.append(text[last:head_start])
            out.append(head.rstrip() + ";\n")
            last = body_end + 1
    out.append(text[last:])
    return "".join(out)


def object_macros(text):
    """Simple object-like #defines (name -> body) in `text`."""
    macros = {}
    for m in re.finditer(r"^#define (\w+)[ \t]+(.+)$", text, re.M):
        if "(" not in m.group(1):
            macros[m.group(1)] = m.group(2).strip()
    return macros


def expand(code, macros):
    for _ in range(8):
        new = re.sub(r"\b(\w+)\b", lambda m: "(" + macros[m.group(1)] + ")"
                     if m.group(1) in macros else m.group(1), code)
        if new == code:
            break
        code = new
    return code


def wrap_mwcc_decls(text):
    macros = object_macros(text)
    out = []
    pos = 0
    for m in re.finditer(r"^[^#\n]*\b(?:__declspec|AT_ADDRESS)\(", text, re.M):
        if m.start() < pos:
            continue
        end = text.index(";", m.start()) + 1
        decl = text[m.start():end]
        # Preprocessor lines inside the span (an #endif after a guarded
        # __declspec) stay outside the wrapper, ahead of it.
        lines = decl.split("\n")
        pp = [ln for ln in lines if ln.lstrip().startswith("#")]
        decl = "\n".join(ln for ln in lines if not ln.lstrip().startswith("#"))
        real = re.sub(r"AT_ADDRESS\(((?:[^()]|\([^()]*\))*)\)",
                      lambda a: ": (%s)" % expand(a.group(1), macros), decl)
        real = real.replace("\n", " ")
        plain = re.sub(r"__declspec\((?:[^()]|\([^()]*\))*\)\s*", "", decl)
        plain = re.sub(r"\s*AT_ADDRESS\((?:[^()]|\([^()]*\))*\)", "", plain)
        out.append(text[pos:m.start()])
        out.append("".join(ln + "\n" for ln in pp))
        out.append("PERM_IGNORE(%s) PERM_PRETEND(%s)" % (real, plain.replace("\n", " ")))
        pos = end
    out.append(text[pos:])
    return "".join(out)


def wrap_attributes(text):
    """Statements carrying `__attribute__((...))`, which the parser accepts
    but drops when it prints the candidate (losing a 16-byte alignment, and
    with it the realigning prologue): same PERM_IGNORE/PERM_PRETEND pair."""
    out = []
    pos = 0
    for m in re.finditer(r"__attribute__\(\((?:[^()]|\([^()]*\))*\)\)", text):
        line_start = text.rfind("\n", 0, m.start()) + 1
        if text[line_start:m.start()].lstrip().startswith("#") or m.start() < pos:
            continue
        # statement start: walk back to depth 0, then to the previous ; } or #-line
        i = m.start() - 1
        depth = 0
        while i >= 0:
            c = text[i]
            if c == "}":
                depth += 1
            elif c == "{":
                depth -= 1
            elif depth == 0 and c in ";}":
                break
            elif depth == 0 and c == "\n" and text[i + 1:i + 2] == "#":
                i = text.index("\n", i + 1)
                break
            i -= 1
        start = i + 1
        end = text.index(";", m.end()) + 1
        stmt = text[start:end]
        lead = stmt[:len(stmt) - len(stmt.lstrip())]
        stmt = stmt.strip()
        plain = stmt.replace(m.group(0), "")
        out.append(text[pos:start] + lead)
        out.append("PERM_IGNORE(%s) PERM_PRETEND(%s)" % (stmt, plain))
        pos = end
    out.append(text[pos:])
    return "".join(out)


def paren_sizeof(text):
    """Wrap each `sizeof(type)` in parentheses. pycparser reads
    `sizeof(T) + (x)` as the sizeof of a cast, `sizeof((T) +x)`, and the
    reprinted candidate then fails to compile; `(sizeof(T)) + (x)` parses
    as written and compiles the same."""
    return re.sub(r"(?<!\()\bsizeof\s*\(\s*((?:struct\s+)?[A-Za-z_]\w*(?:\s*\*)*)\s*\)",
                  r"(sizeof(\1))", text)


def main():
    work = sys.argv[1]
    target = os.path.basename(os.path.normpath(work))
    path = os.path.join(work, "base.c")
    text = open(path, encoding="utf-8").read()
    # Only the unit's own functions are reduced: decompctx marks the end of
    # each inlined header, and the unit's code follows the last marker.
    split = text.rfind('/* end "')
    split = text.index("\n", split) + 1 if split >= 0 else 0
    reduced = wrap_attributes(wrap_mwcc_decls(text[:split] + paren_sizeof(reduce(text[split:], target))))
    open(path, "w", encoding="utf-8").write(reduced)
    print(f"{path}: {text.count(chr(10))} -> {reduced.count(chr(10))} lines")


if __name__ == "__main__":
    main()
