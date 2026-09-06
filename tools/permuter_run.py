"""Hard guardrail against duplicate/stacked decomp-permuter coordinators on
the same target directory.

WHY THIS EXISTS: launching `permuter.py <dir>` directly, especially via a
backgrounded shell command, gives no protection against accidentally
starting a SECOND coordinator on a directory that already has one running -
confirmed real incident (2026-09-06): a nested `timeout N cmd & ` inside an
already-backgrounded Bash call reported "completed" the instant the outer
wrapper script launched its background job, not when the permuter run
itself finished; treating that as a real completion signal and relaunching
on the same target directory twice produced 5 concurrent coordinators
across just 2 targets before being caught (see
kero_nested_background_stacks_coordinators memory) - all silently competing
for CPU and writing to the same output dir.

This wrapper is now the ONLY sanctioned way to start a permuter run in this
project. It takes a lock in the target directory (`.permuter.lock`,
containing the PID) before launching, refuses to start a second coordinator
on the same directory while a live one holds the lock, and always cleans
the lock up on exit (normal completion, crash, or Ctrl+C) via a
try/finally - a stale lock from a coordinator that's actually dead is
detected via a real liveness check (not just presence-of-file) and
reclaimed automatically, no manual cleanup needed.

Usage: same as permuter.py, just call this instead:
    python tools/permuter_run.py tools/permuter_work/<func> -j 10 --best-only --stop-on-zero
Multiple different target directories can still run concurrently - this
only prevents two coordinators on the SAME directory.
"""
import ctypes
import os
import subprocess
import sys
import time

LOCK_NAME = ".permuter.lock"
PROCESS_QUERY_LIMITED_INFORMATION = 0x1000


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


def _target_dirs(argv):
    # permuter.py's own positional "directory [directory ...]" args are
    # everything not starting with "-" and not consumed as an option's own
    # value (--algorithm/--keep-prob/-j/--priority/--only-if-below/--speed
    # all take one following value). Good enough for this project's own
    # call sites (always a single directory, no exotic flag combos).
    value_flags = {"--algorithm", "--keep-prob", "-j", "--priority", "--only-if-below", "--speed"}
    dirs = []
    skip_next = False
    for a in argv:
        if skip_next:
            skip_next = False
            continue
        if a in value_flags:
            skip_next = True
            continue
        if a.startswith("-"):
            continue
        dirs.append(a)
    return dirs


def main():
    argv = sys.argv[1:]
    dirs = _target_dirs(argv)
    if not dirs:
        print("usage: python tools/permuter_run.py <directory> [permuter.py args...]")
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

    try:
        permuter_py = os.path.join(os.path.dirname(__file__), "permuter", "permuter.py")
        result = subprocess.run([sys.executable, permuter_py] + argv)
        sys.exit(result.returncode)
    finally:
        for lock_path in lock_paths:
            try:
                os.remove(lock_path)
            except OSError:
                pass


if __name__ == "__main__":
    main()
