# STOP: do not derive the permuter workflow from this script.
# To run the permuter, follow handoffs/autorun/README.md: tools/permuter_autorun.py
# builds and checks scaffolds, runs, judges, cleans up and lands results by itself.
# To work a single function by hand, load the kero-permuter-workflow skill.
# This file is one building block; the rules for trusting and landing a result
# are in those two places, not here.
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
`--stall-timeout` seconds (default 1800 = 30 minutes) of the run starting or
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
    python tools/permuter_run.py tools/permuter_work/<func> -j 16 --best-only --stop-on-zero
    python tools/permuter_run.py tools/permuter_work/<func> -j 16 --best-only --stall-timeout 600
    python tools/permuter_run.py tools/permuter_work/<func> -j 16 --best-only --no-stall-timeout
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

# --- Windows Job Object: kill the whole worker tree even if THIS wrapper
# process itself dies abruptly (killed by the harness, taskkill, a crash) ---
#
# The stall-timeout/finally-based cleanup below only runs if this Python
# process is still alive to run it. That's not good enough: an earlier
# incident (2026-09-24) showed the harness's own tool-call abort can tear
# down this wrapper (and its direct child, permuter.py) without ever
# reaching the `finally`/stall-kill code, leaving every multiprocessing
# worker permuter.py had spawned running as orphans indefinitely.
#
# A Windows Job Object with JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE fixes this at
# the KERNEL level: once assigned, permuter.py (and every descendant process
# it spawns - Windows auto-joins a job's children into the same job unless
# the child explicitly opts out with CREATE_BREAKAWAY_FROM_JOB, which
# multiprocessing does not) is forcibly terminated the instant the job's
# last handle closes. That happens automatically when THIS process's handle
# table is torn down for ANY reason, including a hard kill - no cleanup code
# in this script needs to run for it to take effect.
if os.name == "nt":
    import ctypes.wintypes as wintypes

    _JobObjectExtendedLimitInformation = 9
    _JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE = 0x00002000
    _PROCESS_ALL_ACCESS = 0x1F0FFF

    class _IO_COUNTERS(ctypes.Structure):
        _fields_ = [
            ("ReadOperationCount", ctypes.c_ulonglong),
            ("WriteOperationCount", ctypes.c_ulonglong),
            ("OtherOperationCount", ctypes.c_ulonglong),
            ("ReadTransferCount", ctypes.c_ulonglong),
            ("WriteTransferCount", ctypes.c_ulonglong),
            ("OtherTransferCount", ctypes.c_ulonglong),
        ]

    class _JOBOBJECT_BASIC_LIMIT_INFORMATION(ctypes.Structure):
        _fields_ = [
            ("PerProcessUserTimeLimit", ctypes.c_int64),
            ("PerJobUserTimeLimit", ctypes.c_int64),
            ("LimitFlags", wintypes.DWORD),
            ("MinimumWorkingSetSize", ctypes.c_size_t),
            ("MaximumWorkingSetSize", ctypes.c_size_t),
            ("ActiveProcessLimit", wintypes.DWORD),
            ("Affinity", ctypes.c_size_t),
            ("PriorityClass", wintypes.DWORD),
            ("SchedulingClass", wintypes.DWORD),
        ]

    class _JOBOBJECT_EXTENDED_LIMIT_INFORMATION(ctypes.Structure):
        _fields_ = [
            ("BasicLimitInformation", _JOBOBJECT_BASIC_LIMIT_INFORMATION),
            ("IoInfo", _IO_COUNTERS),
            ("ProcessMemoryLimit", ctypes.c_size_t),
            ("JobMemoryLimit", ctypes.c_size_t),
            ("PeakProcessMemoryUsed", ctypes.c_size_t),
            ("PeakJobMemoryUsed", ctypes.c_size_t),
        ]

    def _create_kill_on_close_job():
        h_job = ctypes.windll.kernel32.CreateJobObjectW(None, None)
        if not h_job:
            return None
        info = _JOBOBJECT_EXTENDED_LIMIT_INFORMATION()
        info.BasicLimitInformation.LimitFlags = _JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE
        ok = ctypes.windll.kernel32.SetInformationJobObject(
            h_job, _JobObjectExtendedLimitInformation,
            ctypes.byref(info), ctypes.sizeof(info))
        if not ok:
            ctypes.windll.kernel32.CloseHandle(h_job)
            return None
        return h_job

    def _assign_to_job(h_job, pid):
        h_process = ctypes.windll.kernel32.OpenProcess(_PROCESS_ALL_ACCESS, False, pid)
        if not h_process:
            return False
        ok = ctypes.windll.kernel32.AssignProcessToJobObject(h_job, h_process)
        ctypes.windll.kernel32.CloseHandle(h_process)
        return bool(ok)
else:
    def _create_kill_on_close_job():
        return None

    def _assign_to_job(h_job, pid):
        return False

# decomp-permuter's own preprocess() shells out to a bare "cpp" (see
# tools/permuter/src/preprocess.py) - on Windows that's WinLibs' MinGW-w64
# GCC, not on PATH by default.
WINLIBS_BIN = (
    r"C:\Users\user\AppData\Local\Microsoft\WinGet\Packages"
    r"\BrechtSanders.WinLibs.POSIX.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe"
    r"\mingw64\bin"
)

# The permuter's Compiler (tools/permuter/src/compiler.py) shells out to a
# bare "bash". On Windows that can resolve to the WindowsApps WSL shim,
# which is the wrong tool here: the permuter's temp files live in the
# user's Windows TEMP (C:\Users\...\Temp) and its compile.sh cds to a
# Windows path - neither exists inside WSL, and mwcceppc.exe cannot open
# either a /tmp or /mnt/c path (it is a Windows PE). Git Bash is the
# correct interpreter: it runs the native mwcceppc.exe and sees both the
# Windows temp dir and the repo. Pin it ahead of whatever else is on PATH.
GIT_BASH_CANDIDATES = (
    r"C:\Program Files\Git\bin\bash.exe",
    r"C:\Program Files (x86)\Git\bin\bash.exe",
)


def _env_with_cpp_on_path():
    env = os.environ.copy()
    if not shutil.which("cpp") and os.path.isdir(WINLIBS_BIN):
        env["PATH"] = env.get("PATH", "") + os.pathsep + WINLIBS_BIN
    if os.name == "nt":
        for cand in GIT_BASH_CANDIDATES:
            if os.path.isfile(cand):
                git_bin = os.path.dirname(cand)
                env["PATH"] = git_bin + os.pathsep + env.get("PATH", "")
                break
    # decomp-permuter's preprocess() runs `cpp -nostdinc`, which drops every
    # default include path - base.c's own `#include <dolphin/...>` lines then
    # fail unless the project's include dir is on CPATH (verified: with
    # CPATH=include the preprocess step exits 0, without it exits 1).
    cpath = os.path.abspath(os.path.join(os.getcwd(), "include"))
    env["CPATH"] = cpath + os.pathsep + env.get("CPATH", "").strip(os.pathsep)
    return env
DEFAULT_STALL_TIMEOUT = 1800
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


# --- POSIX (macOS/Linux) orphan sweep -----------------------------------------
#
# Windows gets a Job Object (kill-on-close) above, which the kernel enforces.
# POSIX has no equivalent, so the only kernel-level guarantee is: make the
# coordinator its own session+group (start_new_session=True, done in main) so
# os.killpg reaches every worker it forks. That covers a clean stall-kill or
# normal exit, but NOT a hard kill of the wrapper (SIGKILL of this process):
# the workers then reparent to launchd/init and linger - the 2026-10-19
# 96-orphan incident. To close that gap we sweep for orphaned permuter
# multiprocessing workers at STARTUP (before claiming a lock) and, best-effort,
# on every exit path.
_PERMUTER_WORKER_MARKERS = (
    "from multiprocessing.spawn import spawn_main",
    "from multiprocessing.resource_tracker import main",
)


def _posix_proc_tree():
    """Return {pid: (ppid, pgroup, command)} for every process on POSIX."""
    tree = {}
    try:
        out = subprocess.run(
            ["ps", "-axo", "pid=,ppid=,pgid=,command="],
            capture_output=True, text=True, timeout=20,
        ).stdout
    except (OSError, subprocess.TimeoutExpired):
        return tree
    for line in out.splitlines():
        parts = line.split(None, 3)
        if len(parts) < 4:
            continue
        try:
            pid, ppid, pgid = int(parts[0]), int(parts[1]), int(parts[2])
        except ValueError:
            continue
        tree[pid] = (ppid, pgid, parts[3])
    return tree


def _kill_permuter_worker_group(pgid: int):
    import signal
    try:
        os.killpg(pgid, signal.SIGKILL)
    except OSError:
        pass


def _sweep_orphaned_permuter_workers(quiet: bool = False):
    """Kill permuter multiprocessing workers whose coordinator session is gone.

    A worker is an orphan when its command line is a multiprocessing
    spawn/resource_tracker child AND its process group contains no live
    permuter.py coordinator (the session leader we created with
    start_new_session). If the coordinator is still alive we leave the group
    alone - it is a run in flight, not a straggler.

    Returns the number of groups killed. Safe to call repeatedly.
    """
    if os.name == "nt":
        return 0
    tree = _posix_proc_tree()
    if not tree:
        return 0
    # Group pids by process group; track whether each group has a live
    # coordinator (permuter.py) and whether it holds any worker.
    has_coordinator = {}
    has_worker = {}
    for pid, (ppid, pgid, cmd) in tree.items():
        if "permuter" in cmd and "permuter.py" in cmd:
            has_coordinator[pgid] = True
        if any(m in cmd for m in _PERMUTER_WORKER_MARKERS):
            has_worker[pgid] = True
    killed = 0
    for pgid in has_worker:
        if has_coordinator.get(pgid):
            continue  # run in flight - do not touch
        _kill_permuter_worker_group(pgid)
        killed += 1
    if killed and not quiet:
        print(f"note: swept {killed} orphaned permuter worker group(s) from a "
              f"dead run (no live permuter.py coordinator in their process group)")
    return killed


def _parse_args(argv):
    # permuter.py's own positional "directory [directory ...]" args are
    # everything not starting with "-" and not consumed as an option's own
    # value (--algorithm/--keep-prob/-j/--priority/--only-if-below/--speed
    # all take one following value). Good enough for this project's own
    # call sites (always a single directory, no exotic flag combos).
    value_flags = {
        "--algorithm", "--keep-prob", "-j", "--priority", "--only-if-below", "--speed",
        "--max-iterations",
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

    # Sweep orphaned workers from any EARLIER dead run before we start. This is
    # the belt for the suspenders: start_new_session + killpg handles THIS run's
    # clean exits; the sweep reaps what a hard-killed wrapper (SIGKILL) left
    # behind - the 2026-10-19 96-orphan incident. Runs before lock claiming so
    # the machine is not loaded down by stragglers while we do real work.
    _sweep_orphaned_permuter_workers()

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
    job_handle = None
    try:
        permuter_py = os.path.join(os.path.dirname(__file__), "permuter", "permuter.py")
        # start_new_session=True makes permuter.py a new session AND process-group
        # leader, so os.killpg(proc.pid, ...) in _kill_tree reaches permuter.py and
        # every multiprocessing worker it forks (they inherit the new group). Without
        # this the child shares THIS wrapper's group and killpg either misses the
        # workers or kills the wrong tree - the root cause of the 96-orphan incident
        # (2026-10-19): a killed wrapper left the whole -j 7 worker pool reparented
        # to launchd, spinning CPU for 3+ hours.
        proc = subprocess.Popen(
            [sys.executable, permuter_py] + passthrough_argv,
            env=_env_with_cpp_on_path(),
            start_new_session=True,
        )

        job_handle = _create_kill_on_close_job()
        if job_handle:
            if not _assign_to_job(job_handle, proc.pid):
                print("warning: could not assign permuter coordinator to its "
                      "kill-on-close job object - orphan-worker protection "
                      "unavailable for this run (stall-timeout/normal-exit "
                      "cleanup below still applies)")
                ctypes.windll.kernel32.CloseHandle(job_handle)
                job_handle = None
        elif os.name == "nt":
            print("warning: could not create kill-on-close job object - "
                  "orphan-worker protection unavailable for this run")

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
        # Closing the job handle here is a belt-and-suspenders extra: it
        # forcibly kills anything still left in the job (should be nothing,
        # since the loop above already waited for a clean exit or explicitly
        # killed the tree on stall) on every NORMAL exit path through this
        # function. It does nothing to help an ABNORMAL exit (this process
        # itself being killed) - that case is handled by the OS closing the
        # handle table automatically, with no Python code needing to run at
        # all, which is the entire point of using a job object here.
        if job_handle:
            ctypes.windll.kernel32.CloseHandle(job_handle)
        # POSIX: on every exit path through this function (normal, stall-kill,
        # exception) reap any workers the coordinator left behind. With
        # start_new_session + _kill_tree this is usually a no-op (the tree is
        # already dead); it is a safety net in case a worker outlived the
        # killpg (e.g. a mid-spawn race). On Windows the Job Object above
        # already handled this at the kernel level, so skip the sweep there.
        if os.name != "nt":
            _sweep_orphaned_permuter_workers(quiet=True)
        for lock_path in lock_paths:
            try:
                os.remove(lock_path)
            except OSError:
                pass


if __name__ == "__main__":
    main()
