#!/usr/bin/env python3
"""
Fully-automated m2c sweep: for every not-yet-decompiled function still living
in one of dtk's "auto" blob objects, run it through `m2c --valid-syntax`,
compile the result, and diff it against the real object. Any function that
comes back a 100% byte-exact match is a "free" win - decompiled without a
human ever reading the disassembly.

This is a SCAN. It never touches src/, splits.txt, or configure.py - it only
writes results to build/m2c_sweep/results.jsonl and (for confirmed 100%
matches) saves the generated C source to build/m2c_sweep/matches/<symbol>.c
for a later, separate integration pass to pick up.

Usage:
    python tools/m2c_sweep.py scan [--workers N] [--limit N] [--force] [--only SYM]
    python tools/m2c_sweep.py status
    python tools/m2c_sweep.py show <symbol>

Safe to Ctrl+C and resume - already-processed symbols (per results.jsonl) are
skipped on the next `scan` unless --force is given. Results are appended one
JSON line at a time as they complete, so no work is lost on interruption.
"""
import sys
import os
import json
import re
import time
import struct
import subprocess
import tempfile
import multiprocessing
from datetime import datetime, timezone

PROJECT_ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(PROJECT_ROOT, "tools"))
import elfutil  # noqa: E402

VERSION = "GKREB2"
OBJ_DIR = os.path.join(PROJECT_ROOT, "build", VERSION, "obj")
ASM_DIR = os.path.join(PROJECT_ROOT, "build", VERSION, "asm")
CTX_PATH = os.path.join(PROJECT_ROOT, "build", "ctx_pp2.c")
M2C_PY = os.path.join(PROJECT_ROOT, "tools", "m2c", "m2c.py")
M2C_MACROS_DIR = os.path.join(PROJECT_ROOT, "tools", "m2c")
OBJDIFF_CLI = os.path.join(PROJECT_ROOT, "build", "tools", "objdiff-cli.exe")


def _mwcceppc(mw_version: str) -> str:
    return os.path.join(PROJECT_ROOT, "build", "compilers", "GC", mw_version, "mwcceppc.exe")

OUT_DIR = os.path.join(PROJECT_ROOT, "build", "m2c_sweep")
RESULTS_PATH = os.path.join(OUT_DIR, "results.jsonl")
MATCHES_DIR = os.path.join(OUT_DIR, "matches")

SPLITS_PATH = os.path.join(PROJECT_ROOT, "config", VERSION, "splits.txt")
CONFIGURE_PATH = os.path.join(PROJECT_ROOT, "configure.py")
CONFIG_JSON_PATH = os.path.join(PROJECT_ROOT, "build", VERSION, "config.json")
# One catch-all "<subsystem>/sweep" lib per CFLAGS_VARIANTS entry, each
# pinned to the SAME mw_version that variant was verified against during
# scan - a run confirmed byte-exact under "dolphin_125n" MUST land in a lib
# whose mw_version is really GC/1.2.5n, or the next real build silently
# recompiles it with the wrong compiler and the match breaks (see
# find_runs()'s docstring / kero_compiler_config_playbook memory). Literal
# mw_version strings here are Python source text embedded into configure.py,
# not the CFLAGS_VARIANTS dict values.
SWEEP_LIB_CONFIGS = {
    "game_27": {
        "lib": "game/sweep",
        "dir": os.path.join(PROJECT_ROOT, "src", "game", "sweep"),
        "mw_version_py": "config.linker_version",
        "progress_category": "game",
    },
    "dolphin_125n": {
        "lib": "dolphin/sweep",
        "dir": os.path.join(PROJECT_ROOT, "src", "dolphin", "sweep"),
        "mw_version_py": '"GC/1.2.5n"',
        "progress_category": "sdk",
    },
    "msl_13": {
        "lib": "MSL/sweep",
        "dir": os.path.join(PROJECT_ROOT, "src", "MSL", "sweep"),
        "mw_version_py": '"GC/1.3"',
        "progress_category": "sdk",
    },
}
DOL_TARGET = f"build/{VERSION}/main.dol"
BUILD_VERIFY_TIMEOUT = 300
CONFIGURE_TIMEOUT = 60

# Marker line integrate() inserts its new lib dict block right before -
# keeps the insertion point a single, easy-to-verify anchor rather than
# guessing indentation/structure of the surrounding Python.
CONFIGURE_INSERT_ANCHOR = '    {\n        "lib": "MSL",'

# The exact per-lib (mw_version, cflags) combos actually used by the real
# build, read directly out of build.ninja (see kero_compiler_config_playbook
# memory) - NOT hand-guessed. A candidate function's real retail bytes were
# produced by whatever compiler version+flags its own subsystem uses, so
# testing against the wrong one makes a byte-exact match structurally
# impossible while looking like an ordinary residual codegen gap (exactly
# what happened here: a single hardcoded "GC/2.6" - stale, not used ANYWHERE
# in the current build.ninja at all - silently reduced a fresh 1558-candidate
# scan to 0 confirmed matches before this was caught and fixed).
# There are 3 distinct mw_version values project-wide (1.2.5n, 1.3, 2.7);
# within each, one cflags shape covers the large majority of files (a
# handful of individual files override one extra flag, e.g. -sdata 0 - not
# worth chasing per-candidate since sweep candidates don't have a home file
# yet to look an override up for).
CFLAGS_COMMON = [
    "-nodefaults", "-proc", "gekko", "-align", "powerpc", "-enum", "int", "-fp", "hardware",
    "-Cpp_exceptions", "off", "-O4,p", "-inline", "auto",
    "-pragma", "cats off", "-pragma", "warn_notinlined off",
    "-maxerrors", "1", "-nosyspath", "-RTTI", "off", "-fp_contract", "on",
    "-str", "reuse", "-use_lmw_stmw", "on", "-multibyte",
    "-i", "include", "-i", f"build/{VERSION}/include",
    "-i", "tools/m2c",
    "-DBUILD_VERSION=0", f"-DVERSION_{VERSION}", "-DNDEBUG=1",
]
# variant name -> (mw_version, cflags)
CFLAGS_VARIANTS = {
    # "game" lib (config.linker_version = GC/2.7) - the large majority of
    # the project (game/*, game/sweep/*, zlib/*) and where every function
    # this tool integrates actually lands.
    "game_27": ("2.7", CFLAGS_COMMON + ["-lang=c"]),
    # "dolphin/*" libs (OS/pad/gx/dvd/vi/etc.) - identical cflags text to
    # the game lib, but compiled with the older GC/1.2.5n compiler.
    "dolphin_125n": ("1.2.5n", CFLAGS_COMMON + ["-lang=c"]),
    # MSL/TRK_MINNOW_DOLPHIN/Runtime.PPCEABI.H libs - GC/1.3 plus its own
    # extra flag block.
    "msl_13": ("1.3", CFLAGS_COMMON + [
        "-str", "reuse,pool,readonly", "-common", "off",
        "-inline", "deferred,auto", "-char", "signed", "-lang=c",
    ]),
}

M2C_TIMEOUT = 60
COMPILE_TIMEOUT = 30
DIFF_TIMEOUT = 30
# worst realistic single-candidate wall time (both variants, all steps) - used
# only to decide when the progress heartbeat should start shouting "STALLED"
MAX_TASK_SECONDS = M2C_TIMEOUT + 2 * (COMPILE_TIMEOUT + DIFF_TIMEOUT) + 10


def find_candidates(only=None):
    """Returns {symbol: {"asm": path, "obj": path, "size": int}} for every
    STT_FUNC symbol, size>0, in a code section, inside one of dtk's auto_*.o
    blob objects. These are - by construction - every function dtk could not
    attribute to an explicitly wired Object() in splits.txt, i.e. exactly the
    not-yet-decompiled function set."""
    candidates = {}
    dupes = []
    for fname in sorted(os.listdir(OBJ_DIR)):
        if not fname.startswith("auto_") or not fname.endswith(".o"):
            continue
        obj_path = os.path.join(OBJ_DIR, fname)
        asm_path = os.path.join(ASM_DIR, fname[:-2] + ".s")
        if not os.path.exists(asm_path):
            continue
        for name, value, size, info, shndx, secname in elfutil.list_symbols(obj_path):
            if not name or size == 0:
                continue
            if name.startswith("gap_"):
                continue  # dtk's synthetic padding-gap markers, not real functions
            stt = info & 0xF
            if stt != 2:  # STT_FUNC
                continue
            if secname not in (".text", ".init"):
                continue
            if only is not None and name != only:
                continue
            if name in candidates:
                dupes.append(name)
                continue
            candidates[name] = {"asm": asm_path, "obj": obj_path, "size": size}
    if dupes:
        print(f"WARNING: {len(dupes)} duplicate symbol names across auto objects, kept first occurrence: {dupes[:10]}{'...' if len(dupes) > 10 else ''}", file=sys.stderr)
    return candidates


def load_done_symbols():
    done = set()
    if os.path.exists(RESULTS_PATH):
        with open(RESULTS_PATH, "r", encoding="utf-8") as f:
            for line in f:
                line = line.strip()
                if not line:
                    continue
                try:
                    done.add(json.loads(line)["symbol"])
                except (json.JSONDecodeError, KeyError):
                    pass
    return done


_SYMBOL_INDEX = None
_SYM_DEF_RE = re.compile(r"^\.(?:fn|obj)\s+([A-Za-z_.$][A-Za-z0-9_.$]*)")
_SYM_REF_RE = re.compile(r"\b([A-Za-z_.$][A-Za-z0-9_.$]*)@(?:ha|l|sda21|sda2)\b")


def _get_symbol_index():
    """{symbol_name: containing .s file path} for every .fn/.obj definition
    across ALL of build/GKREB2/asm/*.s, built once per worker process and
    cached. Needed because dtk buckets .text and .data/.rodata into
    SEPARATE 'auto' blobs, so a function's own jump table is very often
    defined in a different .s file than the function itself - see
    kero_m2c_jtbl_two_bug_classes in project memory."""
    global _SYMBOL_INDEX
    if _SYMBOL_INDEX is not None:
        return _SYMBOL_INDEX
    index = {}
    for fname in os.listdir(ASM_DIR):
        if not fname.endswith(".s"):
            continue
        path = os.path.join(ASM_DIR, fname)
        try:
            with open(path, encoding="utf-8") as f:
                for line in f:
                    m = _SYM_DEF_RE.match(line)
                    if m:
                        index.setdefault(m.group(1), path)
        except OSError:
            continue
    _SYMBOL_INDEX = index
    return index


def _find_extra_files(symbol, asm_path):
    """Extra .s files to hand m2c alongside asm_path: any global symbol
    referenced (via an @ha/@l/@sda21/@sda2 relocation) inside `symbol`'s own
    .fn/.endfn block that is DEFINED in a different auto_*.s file - m2c
    supports multiple positional input files and merges their data sections,
    so this is enough to resolve a cross-object jump table without any
    manual splicing. Returns a sorted, deduped list (possibly empty)."""
    try:
        with open(asm_path, encoding="utf-8") as f:
            lines = f.readlines()
    except OSError:
        return []
    start = end = None
    fn_marker = f".fn {symbol},"
    endfn_marker = f".endfn {symbol}"
    for i, line in enumerate(lines):
        if start is None and line.startswith(fn_marker):
            start = i
        elif start is not None and line.startswith(endfn_marker):
            end = i
            break
    if start is None or end is None:
        return []
    body = "".join(lines[start : end + 1])
    index = _get_symbol_index()
    asm_abs = os.path.abspath(asm_path)
    extra = set()
    for ref in _SYM_REF_RE.findall(body):
        other = index.get(ref)
        if other and os.path.abspath(other) != asm_abs:
            extra.add(other)
    return sorted(extra)


def _run(args, timeout, cwd=None):
    try:
        p = subprocess.run(args, capture_output=True, timeout=timeout, cwd=cwd or PROJECT_ROOT)
        return p.returncode, p.stdout, p.stderr, False
    except subprocess.TimeoutExpired as e:
        return None, e.stdout or b"", e.stderr or b"", True


def _diff_pct(target_obj, base_obj, symbol):
    """Like elfutil.diff_symbol but silent, returns (mismatches, total) or None on failure."""
    with tempfile.NamedTemporaryFile(suffix=".json", delete=False) as f:
        out_path = f.name
    try:
        rc, out, err, timed_out = _run(
            [OBJDIFF_CLI, "diff", "-1", target_obj, "-2", base_obj, symbol,
             "-o", out_path, "--format", "json-pretty"],
            DIFF_TIMEOUT,
        )
        if timed_out or rc != 0:
            return None
        with open(out_path) as jf:
            data = json.load(jf)

        def instrs(side):
            for sym in data[side]["symbols"]:
                if sym["name"] == symbol:
                    return sym.get("instructions", [])
            return []

        left, right = instrs("left"), instrs("right")
        if not left:
            return None
        mismatches = sum(
            1 for a, b in zip(left, right)
            if a.get("instruction", {}).get("formatted", "") != b.get("instruction", {}).get("formatted", "")
        )
        if len(left) != len(right):
            mismatches += abs(len(left) - len(right))
        return mismatches, len(left)
    finally:
        try:
            os.unlink(out_path)
        except OSError:
            pass


def ensure_context():
    """CTX_PATH (build/ctx_pp2.c) is a preprocessed C context file m2c reads
    variable types/struct layouts/function signatures from - see the m2c
    playbook memory for the full pipeline. It lives directly under build/
    (not build/<VERSION>/), so it is NOT produced by `ninja` and is NOT one
    of the 5 canonical junctioned shared dirs (orig, tools/m2c,
    tools/permuter, build/binutils, build/compilers) - a fresh worktree that
    junctions only those 5 has no way to get it and every single candidate
    silently fails with a FileNotFoundError that looks identical to "m2c
    just couldn't decompile this function" (confirmed 2026-09-10: all 1550
    project-wide candidates failed this way in one fresh worktree before
    this function existed). Regenerate it on demand instead of assuming it's
    already there.
    """
    # objdiff-cli.exe is a separate `ninja`-downloaded tool that nothing on
    # the main.dol build path needs, so a fresh worktree that only ever ran
    # `ninja build/GKREB2/main.dol` (the documented bootstrap step) never
    # has it - every _diff_pct() call then either raises FileNotFoundError
    # (caught as a misleading "worker_error", not surfaced as an infra
    # problem) or, worse, is silently never reached because a real compile
    # succeeded but the comparison step itself is what's broken. Confirmed
    # 2026-09-10: a full 1550-candidate scan came back 0 matches / 446
    # worker_error with this binary missing, and 0 matches is exactly the
    # silent-failure signature this whole tool was already fixed once for
    # (see the GC/2.6 compiler-pin fix). Provision it on demand too.
    if not os.path.exists(OBJDIFF_CLI):
        print(f"{OBJDIFF_CLI} missing - fetching via ninja...", flush=True)
        rc, out, err, _ = _run(["ninja", os.path.relpath(OBJDIFF_CLI, PROJECT_ROOT)], timeout=120, cwd=PROJECT_ROOT)
        if rc != 0 or not os.path.exists(OBJDIFF_CLI):
            raise RuntimeError(f"ensure_context: fetching objdiff-cli.exe failed rc={rc}\n{out}\n{err}")

    if os.path.exists(CTX_PATH):
        return
    print(f"{CTX_PATH} missing - regenerating (one-time, ~10s)...", flush=True)
    decompctx_py = os.path.join(PROJECT_ROOT, "tools", "decompctx.py")
    strip_asm_py = os.path.join(PROJECT_ROOT, "tools", "strip_asm_blocks.py")
    # Any .c file with broad enough #includes works - decompctx just follows
    # #include chains to concatenate every reachable header. This one has
    # been confirmed to pull in enough of dolphin/*, MSL, and game headers
    # to serve every subsystem's candidates, not just game/'s own.
    seed_c = os.path.join(PROJECT_ROOT, "src", "game", "LevelStateUpdate.c")
    ctx_c = os.path.join(PROJECT_ROOT, "build", "ctx.c")
    ctx_pp_c = os.path.join(PROJECT_ROOT, "build", "ctx_pp.c")
    include_dir = os.path.join(PROJECT_ROOT, "include")
    gen_include_dir = os.path.join(PROJECT_ROOT, "build", VERSION, "include")

    rc, out, err, _ = _run([sys.executable, decompctx_py, "-I", include_dir, "-I", gen_include_dir,
                             seed_c, "-o", ctx_c], timeout=60)
    if rc != 0:
        raise RuntimeError(f"ensure_context: decompctx.py failed rc={rc}\n{out}\n{err}")

    mwcceppc = _mwcceppc("1.2.5n")
    rc, out, err, _ = _run([mwcceppc, "-EP", "-nodefaults", "-proc", "gekko",
                             "-i", include_dir, "-i", gen_include_dir,
                             "-DBUILD_VERSION=0", "-DVERSION_GKREB2", "-DNDEBUG=1",
                             ctx_c, "-o", ctx_pp_c], timeout=60)
    if rc != 0:
        raise RuntimeError(f"ensure_context: mwcceppc -EP failed rc={rc}\n{out}\n{err}")

    rc, out, err, _ = _run([sys.executable, strip_asm_py, ctx_pp_c, "-o", CTX_PATH], timeout=30)
    if rc != 0:
        raise RuntimeError(f"ensure_context: strip_asm_blocks.py failed rc={rc}\n{out}\n{err}")
    print(f"  wrote {CTX_PATH}", flush=True)


def process_one(item):
    """Runs the full m2c -> compile -> diff pipeline for one candidate.
    item = (symbol, asm_path, obj_path). Returns a result dict."""
    symbol, asm_path, obj_path = item
    t0 = time.time()
    result = {"symbol": symbol, "timestamp": datetime.now(timezone.utc).isoformat()}
    workdir = tempfile.mkdtemp(prefix=f"m2csweep_{symbol}_")
    try:
        extra_files = _find_extra_files(symbol, asm_path)
        if extra_files:
            result["extra_files"] = [os.path.basename(f) for f in extra_files]
        rc, out, err, timed_out = _run(
            [sys.executable, M2C_PY, "-t", "ppc-mwcc-c", "--context", CTX_PATH,
             "--valid-syntax", "-f", symbol, asm_path, *extra_files],
            M2C_TIMEOUT,
        )
        if timed_out:
            result.update(status="m2c_timeout")
            return result
        m2c_src = out.decode("utf-8", "replace")
        if rc != 0 or not out.strip() or "Decompilation failure" in m2c_src:
            combined = (m2c_src + err.decode("utf-8", "replace")).strip()
            result.update(status="m2c_fail", error=combined[-500:])
            return result
        src_path = os.path.join(workdir, "src.c")
        with open(src_path, "w", encoding="utf-8") as f:
            f.write('#include <dolphin/types.h>\n#include "m2c_macros.h"\n')
            f.write(m2c_src)

        best = None  # (mismatches, total, variant)
        compile_errors = {}
        for variant, (mw_version, cflags) in CFLAGS_VARIANTS.items():
            out_o = os.path.join(workdir, f"out_{variant}.o")
            rc, cout, cerr, timed_out = _run(
                [_mwcceppc(mw_version), "-c", *cflags, "-o", out_o, src_path], COMPILE_TIMEOUT
            )
            if timed_out:
                compile_errors[variant] = "timeout"
                continue
            if rc != 0 or not os.path.exists(out_o):
                # MWCC prints its real diagnostic (e.g. "illegal type") to
                # stdout, not stderr - stderr alone often shows only a
                # generic "User break, cancelled" abort notice from its own
                # -maxerrors 1 handling, which looks like an externally-
                # killed process but isn't (see
                # kero_m2c_sweep_user_break_root_cause memory). Combine both
                # so the real error survives into results.jsonl.
                combined_err = (cout.decode("utf-8", "replace") + cerr.decode("utf-8", "replace")).strip()
                compile_errors[variant] = combined_err[-500:]
                continue
            diff = _diff_pct(obj_path, out_o, symbol)
            if diff is None:
                compile_errors[variant] = "diff_failed"
                continue
            mismatches, total = diff
            if best is None or mismatches < best[0]:
                best = (mismatches, total, variant)
                if mismatches == 0:
                    break  # perfect match, no need to try the other variant

        if best is None:
            result.update(status="compile_fail", error=json.dumps(compile_errors)[-800:])
            return result

        mismatches, total, variant = best
        pct = 100.0 * (total - mismatches) / total if total else 0.0
        if mismatches == 0:
            os.makedirs(MATCHES_DIR, exist_ok=True)
            with open(os.path.join(MATCHES_DIR, f"{symbol}.c"), "w", encoding="utf-8") as f:
                f.write(m2c_src)
            result.update(status="match", pct=100.0, variant=variant, total=total)
        else:
            result.update(status="partial", pct=round(pct, 2), variant=variant,
                           mismatches=mismatches, total=total)
        return result
    except Exception as e:  # never let one bad candidate kill the worker
        result.update(status="worker_error", error=str(e)[-500:])
        return result
    finally:
        result["elapsed"] = round(time.time() - t0, 2)
        for root, dirs, files in os.walk(workdir, topdown=False):
            for fn in files:
                try:
                    os.unlink(os.path.join(root, fn))
                except OSError:
                    pass
            try:
                os.rmdir(root)
            except OSError:
                pass


def fmt_eta(seconds):
    if seconds is None or seconds != seconds or seconds < 0:
        return "?"
    m, s = divmod(int(seconds), 60)
    h, m = divmod(m, 60)
    return f"{h:d}:{m:02d}:{s:02d}"


def scan(workers, limit, force, only):
    os.makedirs(OUT_DIR, exist_ok=True)
    ensure_context()
    candidates = find_candidates(only=only)
    done = set() if force else load_done_symbols()
    todo = [(sym, v["asm"], v["obj"]) for sym, v in candidates.items() if sym not in done]
    if limit:
        todo = todo[:limit]

    total_all = len(candidates)
    total_todo = len(todo)
    print(f"Candidates: {total_all} total, {len(done)} already processed, {total_todo} to run this pass.")
    if not todo:
        print("Nothing to do.")
        return

    print(f"Workers: {workers}. Per-candidate worst case ~{MAX_TASK_SECONDS}s (bounded by subprocess timeouts).")
    # Every progress line ends with \n (never \r-overwrite) - this needs to stay
    # legible in a piped/redirected/backgrounded log, not just a live TTY.
    counts = {"match": 0, "partial": 0, "m2c_fail": 0, "m2c_timeout": 0, "compile_fail": 0, "worker_error": 0}
    start = time.time()
    last_result_time = start
    last_print_time = 0.0
    PRINT_INTERVAL = 2.0  # throttle routine progress lines to at most once per this many seconds
    n_done = 0

    with open(RESULTS_PATH, "a", encoding="utf-8") as results_f:
        with multiprocessing.Pool(processes=workers) as pool:
            it = pool.imap_unordered(process_one, todo)
            while True:
                try:
                    result = it.next(timeout=15)
                except multiprocessing.TimeoutError:
                    stall = time.time() - last_result_time
                    flag = "  *** STALLED? no result well past a single candidate's worst case ***" if stall > MAX_TASK_SECONDS else ""
                    print(f"  ...no result in {stall:.0f}s (still within a single candidate's worst-case budget){flag}", flush=True)
                    continue
                except StopIteration:
                    break

                last_result_time = time.time()
                n_done += 1
                status = result.get("status", "worker_error")
                counts[status] = counts.get(status, 0) + 1
                results_f.write(json.dumps(result) + "\n")
                results_f.flush()

                if status == "match":
                    print(f"  MATCH: {result['symbol']} (100%, variant={result.get('variant')})", flush=True)

                now = time.time()
                is_last = n_done == total_todo
                if now - last_print_time >= PRINT_INTERVAL or is_last:
                    last_print_time = now
                    elapsed = now - start
                    rate = n_done / elapsed if elapsed > 0 else 0
                    remaining = total_todo - n_done
                    eta = remaining / rate if rate > 0 else None
                    pct_done = 100.0 * n_done / total_todo
                    bar_w = 30
                    filled = int(bar_w * n_done / total_todo)
                    bar = "#" * filled + "-" * (bar_w - filled)
                    print(
                        f"[{bar}] {n_done}/{total_todo} ({pct_done:5.1f}%) "
                        f"match={counts['match']} partial={counts['partial']} fail={counts['m2c_fail']+counts['compile_fail']+counts['worker_error']} "
                        f"rate={rate*60:.1f}/min eta={fmt_eta(eta)}",
                        flush=True,
                    )

    print(f"Done. {n_done} processed in {fmt_eta(time.time() - start)}.")
    print(f"  matches:      {counts['match']}")
    print(f"  partial:      {counts['partial']}")
    print(f"  m2c_fail:     {counts['m2c_fail']}")
    print(f"  m2c_timeout:  {counts['m2c_timeout']}")
    print(f"  compile_fail: {counts['compile_fail']}")
    print(f"  worker_error: {counts['worker_error']}")
    print(f"Results: {RESULTS_PATH}")
    print(f"Matched sources: {MATCHES_DIR}")


def status():
    done = {}
    if os.path.exists(RESULTS_PATH):
        with open(RESULTS_PATH, "r", encoding="utf-8") as f:
            for line in f:
                line = line.strip()
                if not line:
                    continue
                r = json.loads(line)
                done[r["symbol"]] = r  # last result wins (e.g. after --force rerun)
    candidates = find_candidates()
    counts = {}
    for r in done.values():
        counts[r["status"]] = counts.get(r["status"], 0) + 1
    print(f"Total candidates: {len(candidates)}")
    print(f"Processed:        {len(done)} ({100.0*len(done)/len(candidates) if candidates else 0:.1f}%)")
    for k, v in sorted(counts.items(), key=lambda kv: -kv[1]):
        print(f"  {k:14s} {v}")
    matches = [r["symbol"] for r in done.values() if r["status"] == "match"]
    not_integrated = [s for s in matches if s in candidates]  # still living in an auto blob = not yet integrated
    print(f"\n{len(matches)} confirmed 100% matches total, {len(matches) - len(not_integrated)} already integrated, "
          f"{len(not_integrated)} not yet integrated:")
    for s in not_integrated[:50]:
        print(f"  {s}")
    if len(not_integrated) > 50:
        print(f"  ... and {len(not_integrated) - 50} more")


def load_results_dict():
    results = {}
    if os.path.exists(RESULTS_PATH):
        with open(RESULTS_PATH, "r", encoding="utf-8") as f:
            for line in f:
                line = line.strip()
                if not line:
                    continue
                r = json.loads(line)
                results[r["symbol"]] = r  # last result wins
    return results


_AUTO_BASE_RE = None


def _auto_blob_base(fname):
    """auto_NN_ADDRHEX_SECTION.o/.s encodes the blob's absolute DOL start
    address in its filename. Symbol values inside the .o are section-relative
    (standard ELF relocatable-object semantics, offset from THAT object's own
    .text start, not the DOL) - this base must be added back to get a real
    absolute address."""
    global _AUTO_BASE_RE
    if _AUTO_BASE_RE is None:
        import re
        _AUTO_BASE_RE = re.compile(r"^auto_\d+_([0-9A-Fa-f]+)_")
    m = _AUTO_BASE_RE.match(fname)
    if not m:
        raise ValueError(f"can't parse base address out of auto blob filename: {fname}")
    return int(m.group(1), 16)


def build_full_ordering():
    """{obj_path: {"asm": path, "funcs": [(addr, size, name), ...] sorted}}
    for every auto blob - the complete function ordering (matched or not),
    needed to tell whether two matched functions are truly byte-adjacent
    with nothing unclaimed between them. addr is the real absolute DOL
    address (blob base + section-relative symbol value), NOT the raw .symtab
    value alone."""
    by_blob = {}
    for fname in sorted(os.listdir(OBJ_DIR)):
        if not fname.startswith("auto_") or not fname.endswith(".o"):
            continue
        obj_path = os.path.join(OBJ_DIR, fname)
        asm_path = os.path.join(ASM_DIR, fname[:-2] + ".s")
        if not os.path.exists(asm_path):
            continue
        base = _auto_blob_base(fname)
        funcs = []
        for name, value, size, info, shndx, secname in elfutil.list_symbols(obj_path):
            if not name or size == 0 or name.startswith("gap_"):
                continue
            if (info & 0xF) != 2:  # STT_FUNC
                continue
            if secname not in (".text", ".init"):
                continue
            funcs.append((base + value, size, name))
        funcs.sort()
        by_blob[obj_path] = {"asm": asm_path, "funcs": funcs}
    return by_blob


def find_runs(min_count=2, min_size=0):
    """Returns safely-integrable contiguous runs of confirmed 100% matches:
    [{"start", "end", "variant", "symbols": [...]}, ...]. A run only
    qualifies if every function in it is a match, they are byte-contiguous
    (no gap, no un-matched function sitting between them - dtk requires a
    wired Object()'s range to be fully and contiguously accounted for), and
    they all won under the SAME compile-flag variant (mixing variants into
    one translation unit risks silently breaking whichever functions needed
    the other one). Runs below both thresholds are dropped rather than
    integrated as isolated tiny splits - see kero_linker_hang_bug memory.

    Every run's variant must be a key of SWEEP_LIB_CONFIGS - integrate()
    routes each run into that variant's OWN "<subsystem>/sweep" lib block,
    pinned to the exact mw_version that variant was verified against (see
    SWEEP_LIB_CONFIGS's own comment / kero_compiler_config_playbook memory).
    A run is never split across two variants' libs even if adjacent (the
    per-function variant continuity check below already enforces this)."""
    results = load_results_dict()
    blobs = build_full_ordering()
    runs = []
    for obj_path, info in blobs.items():
        funcs = info["funcs"]
        n = len(funcs)
        i = 0
        while i < n:
            addr, size, name = funcs[i]
            r = results.get(name)
            if r is None or r.get("status") != "match" or r.get("variant") not in SWEEP_LIB_CONFIGS:
                i += 1
                continue
            variant = r.get("variant")
            run = [(addr, size, name)]
            cur_end = addr + size
            j = i + 1
            while j < n:
                naddr, nsize, nname = funcs[j]
                if naddr != cur_end:
                    break
                nr = results.get(nname)
                if nr is None or nr.get("status") != "match" or nr.get("variant") != variant:
                    break
                run.append((naddr, nsize, nname))
                cur_end = naddr + nsize
                j += 1
            total_size = cur_end - run[0][0]
            if len(run) >= min_count or total_size >= min_size:
                runs.append({
                    "start": run[0][0], "end": cur_end, "variant": variant,
                    "symbols": [x[2] for x in run], "size": total_size,
                })
            i = j
    runs.sort(key=lambda r: r["start"])
    return runs


def _localize_preamble(src, symbol):
    """m2c emits each function as a few file-scope `extern`/prototype lines
    (its own private, per-function type guesses for globals/callees) followed
    by the function itself. Concatenating many such functions verbatim into
    one file puts all those guesses at file scope, where two functions that
    guessed DIFFERENT types for the SAME symbol (e.g. u8 vs s8 for the same
    global - harmless per-function, since each was independently confirmed
    byte-exact) collide as a hard redeclaration error. Moving each function's
    own preamble lines to block scope (inside its own body) is valid C and
    sidesteps the conflict entirely - each function keeps its own private
    view, and nothing needs to be reconciled across functions."""
    import re
    m = re.search(rf"^[^\n]*\b{re.escape(symbol)}\s*\(", src, re.MULTILINE)
    if not m:
        return src  # unexpected shape - leave untouched rather than mangle it
    preamble = src[: m.start()].strip("\n")
    body = src[m.start():]
    if not preamble:
        return src
    brace_idx = body.find("{")
    if brace_idx == -1:
        return src
    decl_lines = "\n".join("    " + line for line in preamble.splitlines())
    return body[: brace_idx + 1] + "\n" + decl_lines + body[brace_idx + 1 :]


def make_run_source(run):
    parts = [
        "/* Auto-integrated by tools/m2c_sweep.py: every function below is a\n"
        " * byte-exact match confirmed by objdiff against the retail DOL. Names,\n"
        " * types, and locals are m2c's raw guesses, not verified - treat every\n"
        ' * "fn_"/"lbl_" here as an unconfirmed placeholder. */\n'
        "#include <dolphin/types.h>\n"
        '#include "m2c_macros.h"\n\n'
    ]
    for sym in run["symbols"]:
        src_path = os.path.join(MATCHES_DIR, f"{sym}.c")
        content = open(src_path, encoding="utf-8").read().rstrip()
        parts.append(_localize_preamble(content, sym) + "\n\n")
    return "".join(parts)


def regenerate_split(timeout=BUILD_VERIFY_TIMEOUT):
    """Force dtk to fully re-derive build/GKREB2/obj + asm from the CURRENT
    splits.txt/symbols.txt. dtk's split step does not prune orphaned auto
    blob files left over from a differently-shaped previous split (confirmed
    empirically: a rolled-back integrate attempt left 150 auto_*.o files with
    2812 duplicate symbol names, vs. 43 clean ones after a full wipe) - so a
    plain `ninja` rebuild after editing splits.txt is NOT enough to trust the
    resulting obj/asm state. Must be called before find_candidates()/
    build_full_ordering() after ANY splits.txt change, and always as the
    first step of a rollback. Raises RuntimeError on failure/timeout."""
    for d in (OBJ_DIR, ASM_DIR):
        if os.path.exists(d):
            import shutil
            shutil.rmtree(d)
    if os.path.exists(CONFIG_JSON_PATH):
        os.unlink(CONFIG_JSON_PATH)
    rc, out, err, to = _run(["ninja", DOL_TARGET], timeout)
    if to:
        raise RuntimeError(f"ninja (split regen) timed out after {timeout}s")
    if rc != 0:
        raise RuntimeError(f"ninja (split regen) failed: rc={rc}\n{out.decode('utf-8','replace')[-2000:]}\n{err.decode('utf-8','replace')[-2000:]}")


def already_integrated_starts():
    """Start addresses already covered by a previous integrate --commit, so
    reruns don't re-propose (or double-insert) the same runs."""
    starts = set()
    if os.path.exists(SPLITS_PATH):
        text = open(SPLITS_PATH, encoding="utf-8").read()
        for cfg in SWEEP_LIB_CONFIGS.values():
            pattern = re.escape(cfg["lib"]) + r"/sweep_([0-9A-F]{8})\.c:"
            for m in re.finditer(pattern, text):
                starts.add(int(m.group(1), 16))
    return starts


def integrate(min_count, min_size, commit, limit=None):
    for cfg in SWEEP_LIB_CONFIGS.values():
        os.makedirs(cfg["dir"], exist_ok=True)
    print("Regenerating obj/asm from the current splits.txt to guarantee a clean baseline (dtk doesn't prune orphaned auto blobs on its own)...")
    regenerate_split()
    all_runs = find_runs(min_count, min_size)
    already = already_integrated_starts()
    runs = [r for r in all_runs if r["start"] not in already]
    skipped_small = [r for r in find_runs(1, 0) if r["start"] not in already and r not in runs]

    print(f"{len(all_runs)} runs meet the safety threshold (min_count={min_count}, min_size={min_size:#x}); "
          f"{len(runs)} not yet integrated.")
    if limit is not None and len(runs) > limit:
        print(f"--limit {limit} given - committing only the first {limit} of those {len(runs)} this pass.")
        runs = runs[:limit]
    total_funcs = sum(len(r["symbols"]) for r in runs)
    print(f"That covers {total_funcs} functions, {sum(r['size'] for r in runs):#x} bytes total.\n")

    for r in runs:
        print(f"  sweep_{r['start']:08X}.c  [{r['start']:#010x}-{r['end']:#010x})  "
              f"variant={r['variant']}  {len(r['symbols'])} funcs: {', '.join(r['symbols'][:6])}"
              + (", ..." if len(r["symbols"]) > 6 else ""))

    too_small = [r for r in skipped_small]
    if too_small:
        print(f"\n{len(too_small)} isolated/small matched runs withheld (below the safety threshold - "
              f"integrating them as one-off tiny splits is the known dtk/mwldeppc linker-hang trigger, "
              f"see kero_linker_hang_bug memory). Rerun with --min-count 1 --min-size 0 to force them in.")
        for r in too_small[:15]:
            print(f"    (withheld) {', '.join(r['symbols'])}  {r['size']:#x} bytes")
        if len(too_small) > 15:
            print(f"    ... and {len(too_small) - 15} more")

    if not runs:
        print("\nNothing new to integrate.")
        return

    if not commit:
        print("\nDry run (no --commit). No files were changed.")
        return

    print("\n--commit given - writing files, regenerating, and building to verify...")
    orig_splits = open(SPLITS_PATH, encoding="utf-8").read()
    orig_configure = open(CONFIGURE_PATH, encoding="utf-8").read()
    new_c_files = []

    try:
        # 1. write the new .c files (each into its variant's own sweep dir)
        for r in runs:
            cfg = SWEEP_LIB_CONFIGS[r["variant"]]
            path = os.path.join(cfg["dir"], f"sweep_{r['start']:08X}.c")
            with open(path, "w", encoding="utf-8") as f:
                f.write(make_run_source(r))
            new_c_files.append(path)

        # 2. append to splits.txt (each under its variant's own lib name)
        splits_addition = "\n"
        for r in runs:
            lib = SWEEP_LIB_CONFIGS[r["variant"]]["lib"]
            splits_addition += f"{lib}/sweep_{r['start']:08X}.c:\n"
            splits_addition += f"\t.text       start:{r['start']:#010x} end:{r['end']:#010x}\n\n"
        with open(SPLITS_PATH, "w", encoding="utf-8") as f:
            f.write(orig_splits.rstrip("\n") + "\n" + splits_addition)

        # 3. insert one new lib dict block per variant actually present in
        # this batch, right before MSL - each pinned to that variant's own
        # real mw_version (see SWEEP_LIB_CONFIGS), never a single shared one.
        if CONFIGURE_INSERT_ANCHOR not in orig_configure:
            raise RuntimeError("configure.py insertion anchor not found - configure.py structure changed, aborting without writing it")
        runs_by_variant = {}
        for r in runs:
            runs_by_variant.setdefault(r["variant"], []).append(r)
        new_blocks = ""
        for variant, vruns in runs_by_variant.items():
            cfg = SWEEP_LIB_CONFIGS[variant]
            obj_lines = []
            for r in vruns:
                obj_lines.append(
                    f'            Object(Matching, "{cfg["lib"]}/sweep_{r["start"]:08X}.c"),  '
                    f'# auto-integrated: {", ".join(r["symbols"])}\n'
                )
            new_blocks += (
                "    {\n"
                f'        "lib": "{cfg["lib"]}",\n'
                f'        "mw_version": {cfg["mw_version_py"]},\n'
                '        "cflags": cflags_base,\n'
                f'        "progress_category": "{cfg["progress_category"]}",\n'
                '        "objects": [\n'
                + "".join(obj_lines) +
                "        ],\n"
                "    },\n"
            )
        new_configure = orig_configure.replace(CONFIGURE_INSERT_ANCHOR, new_blocks + CONFIGURE_INSERT_ANCHOR, 1)
        with open(CONFIGURE_PATH, "w", encoding="utf-8") as f:
            f.write(new_configure)

        # 4. clear dtk's stale-state trap, regenerate build.ninja
        if os.path.exists(CONFIG_JSON_PATH):
            os.unlink(CONFIG_JSON_PATH)
        rc, out, err, to = _run([sys.executable, "configure.py"], CONFIGURE_TIMEOUT)
        if to or rc != 0:
            raise RuntimeError(f"configure.py failed: rc={rc} timeout={to}\n{out.decode('utf-8','replace')}\n{err.decode('utf-8','replace')}")

        # 5. bounded-timeout real build - the actual safety gate
        rc, out, err, to = _run(["ninja", DOL_TARGET], BUILD_VERIFY_TIMEOUT)
        if to:
            raise RuntimeError(f"ninja build timed out after {BUILD_VERIFY_TIMEOUT}s (possible linker hang) - rolling back")
        if rc != 0:
            raise RuntimeError(f"ninja build failed: rc={rc}\n{out.decode('utf-8','replace')[-2000:]}\n{err.decode('utf-8','replace')[-2000:]}")

        print(f"\nBuild verified OK. Integrated {len(runs)} runs / {total_funcs} functions:")
        for r in runs:
            for sym in r["symbols"]:
                print(f"  {sym}")

    except Exception as e:
        print(f"\nROLLING BACK: {e}")
        with open(SPLITS_PATH, "w", encoding="utf-8") as f:
            f.write(orig_splits)
        with open(CONFIGURE_PATH, "w", encoding="utf-8") as f:
            f.write(orig_configure)
        for path in new_c_files:
            try:
                os.unlink(path)
            except OSError:
                pass
        try:
            rc, out, err, to = _run([sys.executable, "configure.py"], CONFIGURE_TIMEOUT)
            if to or rc != 0:
                raise RuntimeError(f"configure.py failed: rc={rc} timeout={to}")
            regenerate_split()
            print("Rollback complete: splits.txt, configure.py, and build/GKREB2 obj+asm restored to pre-integrate state.")
        except Exception as e2:
            print(f"WARNING: rollback's own regeneration step failed ({e2}) - "
                  "repo may be left with a stale build.ninja/obj/asm even though splits.txt/configure.py "
                  "text was restored. Re-run `ninja build/GKREB2/main.dol` by hand to resync before trusting the state.")
        raise


def show(symbol):
    if os.path.exists(RESULTS_PATH):
        with open(RESULTS_PATH, "r", encoding="utf-8") as f:
            for line in f:
                r = json.loads(line)
                if r["symbol"] == symbol:
                    print(json.dumps(r, indent=2))
    src = os.path.join(MATCHES_DIR, f"{symbol}.c")
    if os.path.exists(src):
        print(f"\n--- {src} ---")
        print(open(src, encoding="utf-8").read())


if __name__ == "__main__":
    import argparse

    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)

    sp = sub.add_parser("scan")
    sp.add_argument("--workers", type=int, default=max(1, multiprocessing.cpu_count() - 1))
    sp.add_argument("--limit", type=int, default=None)
    sp.add_argument("--force", action="store_true")
    sp.add_argument("--only", default=None)

    sub.add_parser("status")

    sp = sub.add_parser("show")
    sp.add_argument("symbol")

    sp = sub.add_parser("integrate")
    sp.add_argument("--min-count", type=int, default=2, help="minimum functions in a contiguous run to qualify (default 2)")
    sp.add_argument("--min-size", type=lambda s: int(s, 0), default=0x40, help="minimum total bytes in a contiguous run to qualify (default 0x40)")
    sp.add_argument("--commit", action="store_true", help="actually write files and verify with a real build (default is a dry-run report)")
    sp.add_argument("--limit", type=int, default=None, help="commit at most this many qualifying runs this invocation (for controlled small batches)")

    args = ap.parse_args()
    if args.cmd == "scan":
        scan(args.workers, args.limit, args.force, args.only)
    elif args.cmd == "status":
        status()
    elif args.cmd == "show":
        show(args.symbol)
    elif args.cmd == "integrate":
        integrate(args.min_count, args.min_size, args.commit, args.limit)
