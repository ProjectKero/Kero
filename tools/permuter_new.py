#!/usr/bin/env python3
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
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# Subsystem (relative to src/dolphin/ or top-level src/ dir) -> MWCC version.
# Derived from projectPiki/pikmin2's own configure.py lib->mw_version table,
# cross-confirmed against Kero's own build.ninja wherever both exist.
VERSION_125N = {
    "ai", "amcstubs", "ar", "base", "card", "db", "dsp", "dvd", "exi", "gba",
    "gd", "gx", "mtx", "odenotstub", "os", "OdemuExi2", "pad", "si", "thp", "vi",
}
VERSION_26 = {"Runtime.PPCEABI.H", "MSL", "TRK_MINNOW_DOLPHIN"}


def guess_version(dest_path: str) -> str:
    """dest_path is a src-relative path, e.g. src/dolphin/exi/EXIBios.c or
    src/TRK_MINNOW_DOLPHIN/foo.c."""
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
    as_exe = os.path.join(ROOT, "build", "binutils", "powerpc-eabi-as.exe")
    include_dir = os.path.join(ROOT, "build", "GKREB2", "include")
    subprocess.run([as_exe, "-mbroadway", "-I", include_dir, "-o", target_o_path, target_s_path],
                   check=True, cwd=ROOT)
    print(f"assembled {target_o_path}")

    version = guess_version(args.src_path) if args.src_path else "2.6 (NO --src-path GIVEN, UNVERIFIED)"
    real_version = version.split()[0]

    # Use an absolute cd target rather than a relative "../.."-style
    # climb: dest_dir's depth below ROOT varies by caller (a flat
    # permuter_work/<Func> is 1 level deep, but earlier versions of this
    # template assumed a fixed 3-level nesting and silently cd'd outside
    # the repo for shallower dest_dirs, making mwcceppc.exe "not found").
    root_posix = ROOT.replace("\\", "/")
    compile_sh = f"""#!/bin/bash
set -e
cd "{root_posix}"
MWCC="build/compilers/GC/{real_version}/mwcceppc.exe"
IN="$1"
shift
OUT_FLAG="$1"
OUT="$2"
"$MWCC" -nodefaults -proc gekko -align powerpc -enum int -fp hardware \\
    -Cpp_exceptions off -O4,p -inline auto \\
    -pragma "cats off" -pragma "warn_notinlined off" \\
    -maxerrors 1 -nosyspath -RTTI off -fp_contract on \\
    -str reuse -multibyte -DNDEBUG=1 \\
    -i include -i build/GKREB2/include \\
    -DBUILD_VERSION=0 -DVERSION_GKREB2 \\
    -c "$IN" -o "$OUT"
"""
    with open(os.path.join(args.dest_dir, "compile.sh"), "w", encoding="utf-8", newline="\n") as f:
        f.write(compile_sh)

    objdump_abs = os.path.join(ROOT, "build", "binutils", "powerpc-eabi-objdump.exe").replace("\\", "/")
    settings = f"""compiler_type = "mwcc"
func_name = "{args.func_name}"
objdump_command = "{objdump_abs} -dr -EB -mpowerpc -M broadway"
"""
    with open(os.path.join(args.dest_dir, "settings.toml"), "w", encoding="utf-8") as f:
        f.write(settings)

    if args.base:
        shutil.copy(args.base, os.path.join(args.dest_dir, "base.c"))
        print(f"copied {args.base} -> base.c")
    else:
        print("NOTE: no --base given, write base.c by hand before running the permuter")

    print(f"MWCC version used: GC/{real_version}" + ("" if args.src_path else " -- UNVERIFIED, pass --src-path!"))
    print(f"Done. Next: bash {args.dest_dir}/compile.sh {args.dest_dir}/base.c -o /tmp/t.o  (sanity check)")
    print(f"Then: python tools/permuter/permuter.py {args.dest_dir} --debug")


if __name__ == "__main__":
    main()
