#!/usr/bin/env python3
# STOP: do not derive the permuter workflow from this script.
# To run the permuter, follow handoffs/autorun/README.md: tools/permuter_autorun.py
# builds and checks scaffolds, runs, judges, cleans up and lands results by itself.
# To work a single function by hand, load the kero-permuter-workflow skill.
# This file is one building block; the rules for trusting and landing a result
# are in those two places, not here.
"""Scaffold a new tools/permuter_work/<func> directory: extracts target.s from
the dtk asm dump, assembles target.o, copies base.c (given by caller), and
writes compile.sh/settings.toml with the RIGHT MWCC version for the file's
subsystem - see kero_permuter_setup / kero_pikmin2_port_worklist memory for
why this matters (wrong version makes a byte-match structurally impossible,
already burned two full background sessions on this once).

Usage:
    python tools/permuter_new.py <func_name> <asm_file> <dest_dir> [--base BASE_C]

<asm_file> is the build/GKREB2/asm/... file containing the function's
.fn/.endfn block. If --base is given, that file is copied to base.c;
otherwise a stub base.c (needing manual completion) is written.
"""
import argparse
import os
import re
import shlex
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE = ".exe" if os.name == "nt" else ""

# Fallback subsystem (relative to src/dolphin/ or top-level src/ dir) -> MWCC
# version, used ONLY when the real answer can't be read out of build.ninja
# (see _lookup_ninja_build below - e.g. a brand new file not yet configured
# into the build). Derived from pikmin2's own configure.py lib->mw_version
# table; CONFIRMED STALE for at least "game"/"dsp"/"zlib" (real build.ninja
# says GC/2.7 for all of them, not the 1.2.5n/2.6 this table would guess) -
# don't trust this table over a real build.ninja lookup. Kept only as a
# last-resort guess with a loud warning.
VERSION_125N = {
    "ai", "amcstubs", "ar", "base", "card", "db", "dvd", "exi", "gba",
    "gd", "gx", "mtx", "odenotstub", "os", "OdemuExi2", "pad", "si", "thp", "vi",
}
VERSION_26 = {"Runtime.PPCEABI.H", "MSL", "TRK_MINNOW_DOLPHIN"}


def guess_version(dest_path: str) -> str:
    """dest_path is a src-relative path, e.g. src/dolphin/exi/EXIBios.c or
    src/TRK_MINNOW_DOLPHIN/foo.c. LAST-RESORT fallback only - see
    _lookup_ninja_build, which reads the real answer straight out of
    build.ninja and is used first whenever it can find the file."""
    parts = dest_path.replace("\\", "/").split("/")
    # parts[0] == "src"
    if len(parts) >= 2 and parts[1] == "dolphin" and len(parts) >= 3:
        sub = parts[2]
    elif len(parts) >= 2:
        sub = parts[1]
    else:
        sub = ""
    if sub in VERSION_125N:
        return "1.2.5n"
    if sub in VERSION_26:
        return "2.6"
    print(f"WARNING: unknown subsystem '{sub}' for {dest_path} - defaulting to 2.6. "
          f"Verify against pikmin2's configure.py or Kero's build.ninja before trusting results!",
          file=sys.stderr)
    return "2.6"


def lookup_ninja_build(root: str, src_rel_path: str):
    """Read the REAL per-object mw_version + cflags for src_rel_path (e.g.
    "src/game/Foo.c") straight out of the generated build.ninja, so
    compile.sh always matches EXACTLY what the real build uses for that
    file. This exists because the alternative (a hand-maintained
    subsystem->version table, plus a separately hand-maintained copy of the
    cflags list) silently drifts from reality - confirmed twice in one
    session: guess_version's table said "game" defaults to 2.6, but
    build.ninja says GC/2.7 for every src/game file, and the old hardcoded
    compile.sh template was also missing "-use_lmw_stmw on" and "-lang=c"
    that the real build passes. A wrong version/flags makes a byte-exact
    match structurally impossible while looking like an ordinary residual
    codegen gap - see kero_compiler_config_playbook memory.

    Returns {"mw_version": "GC\\2.7", "cflags": "-nodefaults ...", ...} (the
    raw ninja variable block for that build edge) or None if src_rel_path
    isn't found (e.g. a brand new file not yet configured into the build,
    or configure.py hasn't been (re)run since it was added)."""
    ninja_path = os.path.join(root, "build.ninja")
    if not os.path.isfile(ninja_path):
        return None
    with open(ninja_path, encoding="utf-8") as f:
        raw = f.read().replace("\r\n", "\n")
    # Ninja line continuation: a line ending in " $" continues on the next
    # line. Join those first so every statement (build edge header, each
    # "  key = value" line) lives on exactly one line, which makes the
    # rest of this trivial to parse without a real ninja parser.
    joined = re.sub(r" \$\n[ \t]*", " ", raw)
    lines = joined.split("\n")
    for i, line in enumerate(lines):
        if line.startswith("build ") and ": mwcc" in line and src_rel_path in line:
            fields = {}
            j = i + 1
            while j < len(lines) and lines[j].startswith("  "):
                key, _, val = lines[j].strip().partition(" = ")
                if key:
                    fields[key] = val
                j += 1
            return fields
    return None


def extract_target_s(func_name: str, asm_file: str) -> str:
    with open(asm_file, encoding="utf-8") as f:
        lines = f.readlines()
    header = []
    for l in lines:
        header.append(l)
        if l.startswith(".balign"):
            break
    start = None
    end = None
    for i, l in enumerate(lines):
        if re.match(rf"\.fn {re.escape(func_name)},", l):
            start = i
        if start is not None and l.startswith(f".endfn {func_name}"):
            end = i
            break
    if start is None or end is None:
        raise SystemExit(f"Could not find .fn {func_name} / .endfn {func_name} in {asm_file}")
    return "".join(header) + "\n" + "".join(lines[start:end + 1]) + "\n"


def _wrap_asm_blocks_in_perm_ignore(base_c_path: str) -> int:
    """decomp-permuter's own vendored pycparser fork (tools/permuter/
    perm_pycparser) only implements GNU-style `asm("...")` syntax - MWCC's
    real `asm { psq_l ..., ... }` bare-mnemonic block syntax is a completely
    different grammar it has no path to parse, so a base.c containing one
    hard-fails with "Syntax error in base.c" before permuter can even start.
    decomp-permuter's README documents the sanctioned fix for exactly this
    ("non-standard C... GCC extensions"): wrap the offending text in
    PERM_IGNORE(...), which base64-encodes it into a `#pragma _permuter
    b64literal` line before pycparser ever sees it, then splices the
    original raw text back in verbatim when generating the real candidate
    to compile (see tools/permuter/src/perm/perm.py's IgnorePerm and
    tools/permuter/src/ast_util.py's b64decode) - so the exact real asm
    survives untouched, permuter just can't restructure code *inside* it
    (never desirable anyway - it's raw retail-matching machine code, not
    something to permute).

    Also matches the project's own `#if defined(__MWERKS__) / #define ASM
    asm / #else / #define ASM / #endif` guard-macro convention (uppercase
    `ASM {...}` invocations, e.g. src/game/ComputeTriangleNormal.c,
    src/game/fn_80092000.c) - confirmed real incident (2026-09-06): the
    lowercase-only regex missed these, and decomp-permuter's own cpp
    preprocessing pass (GNU cpp, never defines __MWERKS__) resolves the
    guard to the empty `#define ASM` branch, silently blanking the asm
    body out of base.c entirely before permuter ever sees it - making any
    run on that target meaningless (no parse error to flag it either).
    PERM_IGNORE's stringize-based capture preserves the literal `ASM`
    token unexpanded, so splicing it back for the REAL MWCC compile still
    works correctly there (MWCC defines __MWERKS__ itself, resolving the
    guard to real `asm`)."""
    with open(base_c_path, encoding="utf-8") as f:
        text = f.read()

    matches = list(re.finditer(r"\b(?:asm|ASM)\s*\{", text))
    for m in reversed(matches):
        depth = 1
        i = m.end()
        while depth > 0:
            if text[i] == "{":
                depth += 1
            elif text[i] == "}":
                depth -= 1
            i += 1
        span = text[m.start():i]
        # Normalize the leading keyword to a literal lowercase `asm` here,
        # rather than preserving whatever the source spelled (`asm` or
        # `ASM`). decomp-permuter's own `preprocess()` (tools/permuter/src/
        # preprocess.py) runs a real `cpp -DPERMUTER ...` pass BEFORE any
        # PERM_IGNORE capture happens - it does NOT define __MWERKS__, so
        # this project's own `#if defined(__MWERKS__) / #define ASM asm /
        # #else / #define ASM /#endif` guard resolves `ASM` to nothing at
        # that point, silently deleting the keyword from the text PERM_IGNORE
        # ends up capturing/base64-encoding (confirmed via a real failing
        # run on game/fn_800CB3FC.c: the reconstructed candidate showed a
        # bare `{ psq_l ... }` block with no `asm` at all, a hard "undefined
        # identifier 'psq_l'" compile error on every single candidate,
        # including the unmutated base one - not merely the previously-
        # documented "phantom baseline" degradation). Hardcoding `asm` here
        # survives regardless of cpp's own macro resolution, since `asm` is
        # never itself a macro name in this project, and real MWCC always
        # understands the literal keyword directly on the real compile.
        span = re.sub(r"^\s*(?:asm|ASM)", "asm", span, count=1)
        # PERM_IGNORE(...) is a value-producing macro, not a statement - the
        # asm{} block it wraps was itself a bare statement (no original
        # trailing `;`), so the wrapped form needs one explicitly added or
        # the result isn't valid C (confirmed via a real failing run on
        # game/fn_80018320.c: every candidate hard-failed to parse without
        # this).
        text = text[: m.start()] + "PERM_IGNORE(" + span + ");" + text[i:]

    if matches:
        with open(base_c_path, "w", encoding="utf-8") as f:
            f.write(text)
    return len(matches)


def _pin_mwcc_stdarg(base_c_path: str) -> None:
    """Make include/stdarg.h's MWCC branch unconditional in base.c.

    decomp-permuter's GNU cpp pass never defines __MWERKS__, so it would
    pick stdarg.h's `typedef __builtin_va_list va_list;` fallback, which
    MWCC then rejects ("';' expected") on every candidate, the base one
    included. The MWCC branch is plain C that both pycparser and MWCC accept.
    """
    with open(base_c_path, encoding="utf-8") as f:
        text = f.read()
    pattern = re.compile(
        r"(#define _STDARG_H_\s*\n)#ifdef __MWERKS__\n(.*?)#else\n.*?#endif\n",
        re.S)
    new_text, n = pattern.subn(r"\1\2", text, count=1)
    if n:
        with open(base_c_path, "w", encoding="utf-8") as f:
            f.write(new_text)


def _pin_mwcc_stdc_version(base_c_path: str) -> None:
    """Resolve `#if __STDC_VERSION__ <= 199901L` the way MWCC does (C99).

    MWCC takes these branches (musyx.h's `typedef unsigned long bool;`),
    but decomp-permuter's GNU cpp defines a newer __STDC_VERSION__ and
    drops them, leaving `bool` undeclared and pycparser failing on base.c.
    """
    with open(base_c_path, encoding="utf-8") as f:
        text = f.read()
    new_text = re.sub(r"#if __STDC_VERSION__ <= 199901L\b", "#if 1", text)
    if new_text != text:
        with open(base_c_path, "w", encoding="utf-8") as f:
            f.write(new_text)


def _define_mwerks(base_c_path: str) -> None:
    """Make decomp-permuter's GNU cpp pass take every `__MWERKS__` branch.

    Its cpp never defines __MWERKS__, so each `#ifdef __MWERKS__ ... #else`
    in base.c (every PsVec.h helper has one) resolved to the portable C
    fallback: the permuter then scored candidates that compiled C_VEC*
    calls and scalar math where MWCC compiles paired-single asm.
    Measured on SimulateProjectileLanding: base score 13240 without the
    define, 1665 with it. Every run before this fix on a function using
    PsVec helpers was scored against the wrong baseline.
    """
    with open(base_c_path, encoding="utf-8") as f:
        text = f.read()
    if not text.startswith("#define __MWERKS__"):
        with open(base_c_path, "w", encoding="utf-8") as f:
            f.write("#define __MWERKS__ 1\n" + text)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("func_name")
    ap.add_argument("asm_file")
    ap.add_argument("dest_dir")
    ap.add_argument("--base", help="path to a .c file to copy as base.c")
    ap.add_argument("--src-path", help="the real src/... path this function will live in, "
                                        "for compiler-version lookup (defaults to guessing 2.6 with a warning)")
    args = ap.parse_args()

    os.makedirs(args.dest_dir, exist_ok=True)

    target_s = extract_target_s(args.func_name, args.asm_file)
    target_s_path = os.path.join(args.dest_dir, "target.s")
    with open(target_s_path, "w", encoding="utf-8") as f:
        f.write(target_s)

    target_o_path = os.path.join(args.dest_dir, "target.o")
    as_exe = os.path.join(ROOT, "build", "binutils", "powerpc-eabi-as" + EXE)
    include_dir = os.path.join(ROOT, "build", "GKREB2", "include")
    subprocess.run([as_exe, "-mbroadway", "-I", include_dir, "-o", target_o_path, target_s_path],
                   check=True, cwd=ROOT)
    print(f"assembled {target_o_path}")

    ninja_fields = lookup_ninja_build(ROOT, args.src_path) if args.src_path else None
    if ninja_fields and "mw_version" in ninja_fields and "cflags" in ninja_fields:
        # GC\2.7 -> 2.7
        real_version = ninja_fields["mw_version"].replace("\\", "/").split("/")[-1]
        cflags = ninja_fields["cflags"]
        version_note = f"GC/{real_version} (read from build.ninja - exact)"
    else:
        version = guess_version(args.src_path) if args.src_path else "2.6 (NO --src-path GIVEN, UNVERIFIED)"
        real_version = version.split()[0]
        cflags = (
            '-nodefaults -proc gekko -align powerpc -enum int -fp hardware '
            '-Cpp_exceptions off -O4,p -inline auto '
            '-pragma "cats off" -pragma "warn_notinlined off" '
            '-maxerrors 1 -nosyspath -RTTI off -fp_contract on '
            '-str reuse -multibyte -DNDEBUG=1 '
            '-i include -i build/GKREB2/include '
            '-DBUILD_VERSION=0 -DVERSION_GKREB2'
        )
        version_note = f"GC/{real_version} -- GUESSED, could not find {args.src_path} in build.ninja, UNVERIFIED"

    # Use an absolute cd target rather than a relative "../.."-style
    # climb: dest_dir's depth below ROOT varies by caller (a flat
    # permuter_work/<Func> is 1 level deep, but earlier versions of this
    # template assumed a fixed 3-level nesting and silently cd'd outside
    # the repo for shallower dest_dirs, making mwcceppc.exe "not found").
    # Forward slashes on purpose: Git Bash (the `bash` the permuter's
    # Compiler spawns on Windows) accepts "C:/..." but not "C:\..." in
    # cd, and it runs the Windows mwcceppc.exe directly - no WSL needed.
    root_posix = ROOT.replace("\\", "/")
    # Off Windows the compiler runs under wibo (build/tools/wibo, which the
    # build downloads), the same way build.ninja invokes it.
    wibo = "" if os.name == "nt" else "build/tools/wibo "
    compile_sh = f"""#!/bin/bash
set -e
cd "{root_posix}"
MWCC="{wibo}build/compilers/GC/{real_version}/mwcceppc.exe"
IN="$1"
shift
OUT_FLAG="$1"
OUT="$2"
$MWCC {cflags} -c "$IN" -o "$OUT"
"""
    with open(os.path.join(args.dest_dir, "compile.sh"), "w", encoding="utf-8", newline="\n") as f:
        f.write(compile_sh)
    print(f"compile.sh cflags/version source: {version_note}")

    objdump_abs = os.path.join(ROOT, "build", "binutils", "powerpc-eabi-objdump" + EXE).replace("\\", "/")
    # Score only the target: a `static` helper the target inlines still gets
    # its own copy in the candidate object, and retail's has none.
    settings = f"""compiler_type = "mwcc"
func_name = "{args.func_name}"
objdump_command = "{shlex.quote(objdump_abs)} -dr -EB -mpowerpc -M broadway --disassemble={args.func_name}"
"""
    with open(os.path.join(args.dest_dir, "settings.toml"), "w", encoding="utf-8") as f:
        f.write(settings)

    n_wrapped = 0
    if args.base:
        # Run through decompctx.py rather than a raw copy: this project's
        # real headers (dolphin/types.h, game/*.h, m2c_macros.h) have live
        # #include lines that a bare `cpp -P -nostdinc` (decomp-permuter's
        # own preprocess() call, on ANY platform) has no search path for.
        # decompctx.py textually inlines every #include's real content in
        # place before permuter ever runs cpp, so nothing is left to
        # resolve - this is the same tool/mechanism project.py's own
        # "decompctx" ninja rule uses to generate each object's ctx.c for
        # decomp.me (see build/GKREB2/src/**/*.ctx), just invoked directly
        # here so it also works on a hand-trimmed single-function --base
        # file that isn't the on-disk src/ file verbatim.
        # No -D BUILD_VERSION/-D VERSION_GKREB2 here: decompctx.py's -D only
        # affects its own include-guard bookkeeping, not #ifdef resolution
        # (a real #ifdef VERSION_GKREB2 block passes through untouched into
        # base.c) - passing them would bake a literal `#define
        # VERSION_GKREB2` into base.c's own text, which then collides with
        # compile.sh's real "-DVERSION_GKREB2" cflag ("macro redefined").
        decompctx_py = os.path.join(ROOT, "tools", "decompctx.py")
        base_c_path = os.path.abspath(os.path.join(args.dest_dir, "base.c"))
        subprocess.run([
            sys.executable, decompctx_py, os.path.abspath(args.base),
            "-I", "include", "-I", os.path.join("build", "GKREB2", "include"),
            "-o", base_c_path,
        ], check=True, cwd=ROOT)
        print(f"generated base.c from {args.base} via decompctx.py (all #includes inlined)")

        _pin_mwcc_stdarg(base_c_path)
        _pin_mwcc_stdc_version(base_c_path)
        n_wrapped = _wrap_asm_blocks_in_perm_ignore(base_c_path)
        _define_mwerks(base_c_path)
        if n_wrapped:
            print(f"wrapped {n_wrapped} MWCC asm{{}}/ASM{{}} block(s) in PERM_IGNORE() "
                  f"(decomp-permuter's own pycparser fork only understands GNU "
                  f"asm(\"...\") syntax, not MWCC's bare-mnemonic asm{{}} blocks, and "
                  f"the bare ASM{{}} form would otherwise get silently blanked by cpp's "
                  f"own __MWERKS__-guarded macro resolution - "
                  f"see tools/permuter/README.md's PERM_IGNORE docs)")
    else:
        print("NOTE: no --base given, write base.c by hand before running the permuter")

    print(f"MWCC version used: GC/{real_version}" + ("" if args.src_path else " -- UNVERIFIED, pass --src-path!"))
    if n_wrapped:
        print("NOTE: base.c contains PERM_IGNORE(...)-wrapped asm{} blocks - "
              "a direct `bash compile.sh base.c` sanity check will now FAIL "
              "(PERM_IGNORE isn't real C, it's only stripped by permuter's own "
              "pipeline before compiling a real candidate) - that's expected, "
              "not a regression. Skip straight to running the permuter itself "
              "to verify: a real `base score = N` line means it worked.")
    else:
        print(f"Done. Next: bash {args.dest_dir}/compile.sh {args.dest_dir}/base.c -o /tmp/t.o  (sanity check)")
    print(f"Then: python tools/permuter/permuter.py {args.dest_dir} --debug")


if __name__ == "__main__":
    main()
