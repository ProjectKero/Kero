"""Hard guardrail against duplicate/stacked and orphaned/stalled
decomp-permuter coordinators.

WHY THIS EXISTS - duplicate coordinators: launching `permuter.py <dir>`
directly, especially via a backgrounded shell command, gives no protection
against accidentally starting a SECOND coordinator on a directory that
already has one running - confirmed real incident (2026-09-06): a nested
`timeout N cmd & ` inside an already-backgrounded Bash call reported
"completed" the instant the outer wrapper script launched its background
job, not when the permuter run itself finished; treating that as a real
completion signal and relaunching on the same target directory twice
produced 5 concurrent coordinators across just 2 targets before being
caught (see kero_nested_background_stacks_coordinators memory) - all
silently competing for CPU and writing to the same output dir.

WHY THIS EXISTS - stalled/orphaned runs: a permuter run left running
unattended for hours with zero progress is easy to lose track of (confirmed
same session: 2 coordinators found still running 2-3 hours after being
launched, having found precisely nothing the whole time). This wrapper
tracks real progress the same way a human would verify it - a NEW
`output-N-M/` directory appearing under the target (written whenever
`--best-only` records a tie-or-better candidate) - and automatically kills
the whole process tree (coordinator + its multiprocessing workers, which
surviving-orphan incidents have shown do NOT die on their own when just the
coordinator is killed) if no such directory has appeared within
`--stall-timeout` seconds (default 900 = 15 minutes) of the run starting or
of the last one appearing, whichever is later.

This wrapper is now the ONLY sanctioned way to start a permuter run in this
project. It also takes a lock in the target directory (`.permuter.lock`,
containing the PID) before launching, refuses to start a second coordinator
on the same directory while a live one holds the lock, and always cleans
the lock up on exit (normal completion, crash, stall-kill, or Ctrl+C) via a
try/finally - a stale lock from a coordinator that's actually dead is
detected via a real liveness check (not just presence-of-file) and
reclaimed automatically, no manual cleanup needed.

Usage: same as permuter.py, just call this instead:
    python tools/permuter_run.py tools/permuter_work/<func> -j 10 --best-only --stop-on-zero
    python tools/permuter_run.py tools/permuter_work/<func> -j 10 --best-only --stall-timeout 600
    python tools/permuter_run.py tools/permuter_work/<func> -j 10 --best-only --no-stall-timeout
Multiple different target directories can still run concurrently - the
duplicate-coordinator guardrail only prevents two coordinators on the SAME
directory. `--stall-timeout`/`--no-stall-timeout` are consumed by this
wrapper, not forwarded to permuter.py.

GENETIC MODE IS NOW THE DEFAULT (2026-09-06): this wrapper auto-adds
`--genetic` unless the caller already passed `--genetic` or an explicit
`--population-size`, or passed `--no-genetic` (consumed by this wrapper,
not forwarded) to opt back into plain mode - e.g. for a future controlled
A/B comparison. One clean A/B trial found genetic matched plain mode's best
score using ~6x fewer iterations on its target; not conclusive on its own,
but with CPU time free there's no cost to defaulting it on.
"""
import ctypes
import os
import shutil
import subprocess
import sys
import time

LOCK_NAME = ".permuter.lock"
PROCESS_QUERY_LIMITED_INFORMATION = 0x1000

# decomp-permuter's own preprocess() shells out to a bare "cpp" (see
# tools/permuter/src/preprocess.py) - on Windows that's WinLibs' MinGW-w64
# GCC, not on PATH by default.
WINLIBS_BIN = (
    r"C:\Users\user\AppData\Local\Microsoft\WinGet\Packages"
    r"\BrechtSanders.WinLibs.POSIX.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe"
    r"\mingw64\bin"
)


def _env_with_cpp_on_path():
    env = os.environ.copy()
    if not shutil.which("cpp") and os.path.isdir(WINLIBS_BIN):
        env["PATH"] = env.get("PATH", "") + os.pathsep + WINLIBS_BIN
    # decomp-permuter's preprocess() runs `cpp -nostdinc`, which drops every
    # default include path - base.c's own `#include <dolphin/...>` lines then
    # fail unless the project's include dir is on CPATH (verified: with
    # CPATH=include the preprocess step exits 0, without it exits 1).
    cpath = os.path.abspath(os.path.join(os.getcwd(), "include"))
    env["CPATH"] = cpath + os.pathsep + env.get("CPATH", "").strip(os.pathsep)
    return env
DEFAULT_STALL_TIMEOUT = 900
POLL_INTERVAL = 10


def _pid_alive(pid: int) -> bool:
    if os.name != "nt":
        try:
            os.kill(pid, 0)
            return True
        except OSError:
            return False
    handle = ctypes.windll.kernel32.OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, False, pid)
    if not handle:
        return False
    ctypes.windll.kernel32.CloseHandle(handle)
    return True


def _kill_tree(pid: int):
    if os.name == "nt":
        subprocess.run(["taskkill", "/T", "/F", "/PID", str(pid)],
                        capture_output=True)
    else:
        import signal
        try:
            os.killpg(pid, signal.SIGKILL)
        except OSError:
            try:
                os.kill(pid, signal.SIGKILL)
            except OSError:
                pass


def _parse_args(argv):
    # permuter.py's own positional "directory [directory ...]" args are
    # everything not starting with "-" and not consumed as an option's own
    # value (--algorithm/--keep-prob/-j/--priority/--only-if-below/--speed
    # all take one following value). Good enough for this project's own
    # call sites (always a single directory, no exotic flag combos).
    value_flags = {
        "--algorithm", "--keep-prob", "-j", "--priority", "--only-if-below", "--speed",
        # Population/evolutionary mode (tools/patches/permuter/0002-*.patch)
        "--population-size", "--generation-interval", "--population-fresh-fraction",
    }
    dirs = []
    passthrough = []
    stall_timeout = DEFAULT_STALL_TIMEOUT
    no_genetic = False
    i = 0
    while i < len(argv):
        a = argv[i]
        if a == "--stall-timeout":
            if i + 1 >= len(argv):
                print("error: --stall-timeout needs a SECONDS value")
                sys.exit(1)
            stall_timeout = int(argv[i + 1])
            i += 2
            continue
        if a.startswith("--stall-timeout="):
            stall_timeout = int(a.split("=", 1)[1])
            i += 1
            continue
        if a == "--no-stall-timeout":
            stall_timeout = None
            i += 1
            continue
        if a == "--no-genetic":
            no_genetic = True
            i += 1
            continue
        if a in value_flags:
            passthrough.append(a)
            if i + 1 < len(argv):
                passthrough.append(argv[i + 1])
            i += 2
            continue
        if not a.startswith("-"):
            dirs.append(a)
        passthrough.append(a)
        i += 1
    if not no_genetic and "--genetic" not in passthrough and "--population-size" not in passthrough:
        passthrough.append("--genetic")
        print("note: defaulting to --genetic (population/evolutionary mode) - pass --no-genetic to opt out")
    return dirs, passthrough, stall_timeout


def _latest_output_mtime(target_dir: str):
    latest = None
    try:
        entries = os.listdir(target_dir)
    except OSError:
        return None
    for name in entries:
        if not name.startswith("output-"):
            continue
        path = os.path.join(target_dir, name)
        try:
            mtime = os.path.getmtime(path)
        except OSError:
            continue
        if latest is None or mtime > latest:
            latest = mtime
    return latest


def main():
    argv = sys.argv[1:]
    dirs, passthrough_argv, stall_timeout = _parse_args(argv)
    if not dirs:
        print("usage: python tools/permuter_run.py <directory> [permuter.py args...] "
              "[--stall-timeout SECONDS | --no-stall-timeout] [--no-genetic]")
        sys.exit(1)

    lock_paths = []
    for d in dirs:
        if not os.path.isdir(d):
            print(f"error: {d} is not a directory")
            sys.exit(1)
        lock_path = os.path.join(d, LOCK_NAME)
        if os.path.isfile(lock_path):
            with open(lock_path, encoding="utf-8") as f:
                try:
                    held_pid = int(f.read().strip())
                except ValueError:
                    held_pid = None
            if held_pid is not None and _pid_alive(held_pid):
                print(f"error: {d} already has a live permuter coordinator (pid {held_pid}) - "
                      f"refusing to start a second one. If you're SURE it's stale (verify "
                      f"independently first, e.g. Get-CimInstance Win32_Process), remove "
                      f"{lock_path} by hand.")
                sys.exit(1)
            print(f"note: {d} had a stale lock (pid {held_pid} is dead) - reclaiming it")
        lock_paths.append(lock_path)

    my_pid = os.getpid()
    for lock_path in lock_paths:
        with open(lock_path, "w", encoding="utf-8") as f:
            f.write(str(my_pid))

    proc = None
    try:
        permuter_py = os.path.join(os.path.dirname(__file__), "permuter", "permuter.py")
        proc = subprocess.Popen(
            [sys.executable, permuter_py] + passthrough_argv,
            env=_env_with_cpp_on_path(),
        )

        last_progress = time.time()
        stalled = False
        while True:
            try:
                proc.wait(timeout=POLL_INTERVAL)
                break  # process exited on its own
            except subprocess.TimeoutExpired:
                pass

            if stall_timeout is not None:
                newest = max((m for m in (_latest_output_mtime(d) for d in dirs) if m is not None),
                             default=None)
                if newest is not None and newest > last_progress:
                    last_progress = newest
                idle = time.time() - last_progress
                if idle > stall_timeout:
                    print(f"\nno new output-*/ candidate in {int(idle)}s (limit {stall_timeout}s) - "
                          f"stalled, stopping this run (pid {proc.pid} and its worker tree)")
                    _kill_tree(proc.pid)
                    stalled = True
                    break

        if stalled:
            sys.exit(124)  # same convention as the shell `timeout` command
        sys.exit(proc.returncode if proc.returncode is not None else 1)
    finally:
        for lock_path in lock_paths:
            try:
                os.remove(lock_path)
            except OSError:
                pass


if __name__ == "__main__":
    main()
