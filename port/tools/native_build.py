#!/usr/bin/env python3
"""Builds Kero as a desktop program, on Windows, macOS or Linux.

Run through port/build-native.sh (macOS, Linux) or port\\build-native.bat
(Windows). Checks for the tools the build needs and says what to install
when one is missing, fetches the libraries into port/third_party, builds,
and puts the program in port/dist. Running it again rebuilds only what
changed.

    build-native.sh [disc image]

With a disc image (.iso or .rvz of Ribbit King, GKREB2), checks it and
remembers it, so the game starts straight away; otherwise the game asks
for it the first time it runs.
"""
import os
import platform
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

import setup_libs

PORT = setup_libs.PORT
BUILD = PORT / "build" / "native"
DIST = PORT / "dist"
LOG = BUILD / "build.log"
SYSTEM = platform.system()
WINDOWS = SYSTEM == "Windows"
MACOS = SYSTEM == "Darwin"
EXE = "kero.exe" if WINDOWS else "kero"

class Missing(Exception):
    """Something the build needs isn't there; the message says what to do."""


def say(message):
    print(message, flush=True)


def machine():
    m = platform.machine().lower()
    return {"amd64": "x86_64", "x64": "x86_64", "arm64": "arm64", "aarch64": "arm64"}.get(m, m)


# What to install on Linux for each need, by package manager.
LINUX_PACKAGES = {
    "compiler": {"apt-get": "clang lld", "dnf": "clang lld", "pacman": "clang lld"},
    "git": {"apt-get": "git", "dnf": "git", "pacman": "git"},
    "window": {"apt-get": "libx11-dev libxext-dev libxrandr-dev libxcursor-dev libxi-dev libxss-dev "
                          "libwayland-dev libxkbcommon-dev",
               "dnf": "libX11-devel libXext-devel libXrandr-devel libXcursor-devel libXi-devel "
                      "libXScrnSaver-devel wayland-devel libxkbcommon-devel",
               "pacman": "libx11 libxext libxrandr libxcursor libxi libxss wayland libxkbcommon"},
    "sound": {"apt-get": "libasound2-dev libpulse-dev", "dnf": "alsa-lib-devel pulseaudio-libs-devel",
              "pacman": "alsa-lib libpulse"},
}


def linux_install_hint(need):
    """The command that installs what `need` takes on this Linux."""
    for tool, command in (("apt-get", "sudo apt-get install"), ("dnf", "sudo dnf install"),
                          ("pacman", "sudo pacman -S --needed")):
        if shutil.which(tool):
            return f"{command} {LINUX_PACKAGES[need][tool]}"
    return "install these (Debian names) with your package manager: " + LINUX_PACKAGES[need]["apt-get"]


def check_platform():
    arch = machine()
    if WINDOWS:
        if arch != "x86_64":
            raise Missing(f"Kero builds for 64-bit Intel/AMD Windows; this PC is {platform.machine()}.")
    elif MACOS:
        pass  # Intel and Apple silicon alike
    elif SYSTEM == "Linux":
        if arch not in ("x86_64", "arm64"):
            raise Missing(f"Kero builds for 64-bit Intel/AMD or ARM Linux; this machine is {platform.machine()}.")
    else:
        raise Missing(f"Kero builds on Windows, macOS and Linux, not {SYSTEM}.")


# The Visual C++ runtime that kero.exe and Dawn's DLL need. Windows has
# it once any program has installed it, but a fresh PC may not.
VC_RUNTIME = ("vcruntime140.dll", "vcruntime140_1.dll", "msvcp140.dll", "msvcp140_atomic_wait.dll")
VC_RUNTIME_INSTALL = ["winget", "install", "--id", "Microsoft.VCRedist.2015+.x64", "--exact",
                      "--accept-package-agreements", "--accept-source-agreements"]


def check_windows_runtime():
    if not WINDOWS:
        return
    system32 = Path(os.environ.get("SystemRoot", r"C:\Windows")) / "System32"
    if all((system32 / dll).exists() for dll in VC_RUNTIME):
        return
    command = " ".join(VC_RUNTIME_INSTALL)
    say("The Microsoft Visual C++ Redistributable, which the game needs to run, isn't installed.")
    if sys.stdin.isatty() and input("Install it now? [Y/n] ").strip().lower() in ("", "y", "yes"):
        try:
            subprocess.run(VC_RUNTIME_INSTALL)
        except OSError:
            pass  # no winget: fall through to the instructions
        if all((system32 / dll).exists() for dll in VC_RUNTIME):
            say("Installed.")
            return
    raise Missing(f"Install it with:  {command}\nthen run this again.")


def find_tool(*names):
    for name in names:
        path = shutil.which(name)
        if path:
            return path
    return None


def compilers():
    """The C and C++ compilers: Clang everywhere (the game's code needs
    Clang's extensions)."""
    if MACOS:
        if subprocess.run(["xcrun", "--find", "clang"], capture_output=True).returncode != 0:
            raise Missing("Apple's command line developer tools are missing.\n"
                          "Install them with:  xcode-select --install")
        return "clang", "clang++"
    cc = find_tool("clang")
    cxx = find_tool("clang++")
    if WINDOWS:
        if cc is None:
            llvm = Path(os.environ.get("ProgramFiles", r"C:\Program Files")) / "LLVM" / "bin"
            if (llvm / "clang.exe").exists():
                cc, cxx = str(llvm / "clang.exe"), str(llvm / "clang++.exe")
        if cc is None:
            raise Missing("Clang (LLVM) is missing.\n"
                          "Install it with:  winget install LLVM.LLVM\n"
                          "or from https://github.com/llvm/llvm-project/releases (LLVM-...-win64.exe),\n"
                          "then open a new terminal and run this again.")
        return cc, cxx
    if cc is None or cxx is None or find_tool("ld.lld") is None:
        raise Missing("Clang and LLD are needed to build Kero.\nInstall them with:  "
                      + linux_install_hint("compiler"))
    return cc, cxx


def check_compiler(cc):
    """Builds a tiny program, so a compiler that can't (no Windows SDK, no
    system headers) is reported now and not halfway through the build."""
    with tempfile.TemporaryDirectory() as tmp:
        source = Path(tmp) / "hello.c"
        source.write_text("#include <stdio.h>\nint main(void) { puts(\"hi\"); return 0; }\n")
        args = [cc, str(source), "-o", str(Path(tmp) / ("hello.exe" if WINDOWS else "hello"))]
        if not MACOS:
            args.append("-fuse-ld=lld")
        result = subprocess.run(args, capture_output=True, text=True)
    if result.returncode == 0:
        return
    detail = (result.stderr or result.stdout).strip().splitlines()[-3:]
    if WINDOWS:
        raise Missing("Clang is installed but can't build programs: it needs Microsoft's C++ build tools.\n"
                      "Install \"Build Tools for Visual Studio\" from\n"
                      "https://visualstudio.microsoft.com/downloads/#build-tools-for-visual-studio\n"
                      "with the \"Desktop development with C++\" workload, then run this again.\n\n"
                      "Clang said:\n  " + "\n  ".join(detail))
    if MACOS:
        raise Missing("The compiler can't build programs. Try:  xcode-select --install\n\n"
                      "Clang said:\n  " + "\n  ".join(detail))
    raise Missing("Clang is installed but can't build programs (are the C library headers installed?).\n"
                  "Try:  " + linux_install_hint("compiler") + "\n\n"
                  "Clang said:\n  " + "\n  ".join(detail))


def has_header(header):
    return any((Path(d) / header).exists() for d in ("/usr/include", "/usr/local/include"))


def check_linux_libraries():
    """SDL builds without a window system or sound it finds no headers for,
    and the game would then fail to open a window: check first."""
    if SYSTEM != "Linux":
        return
    if not (has_header("X11/Xlib.h") or has_header("wayland-client.h")):
        raise Missing("The X11 or Wayland development files are needed for the game's window.\n"
                      "Install them with:  " + linux_install_hint("window"))
    if not (has_header("alsa/asoundlib.h") or has_header("pulse/pulseaudio.h")
            or has_header("pipewire-0.3/pipewire/pipewire.h")):
        raise Missing("Sound development files are needed, or the game would be silent.\n"
                      "Install them with:  " + linux_install_hint("sound"))


def check_basics():
    if sys.version_info < (3, 9):
        raise Missing(f"Python 3.9 or newer is needed; this is {platform.python_version()}.")
    if shutil.which("git") is None:
        hint = ("winget install --id Git.Git --exact" if WINDOWS else
                "xcode-select --install" if MACOS else linux_install_hint("git"))
        raise Missing(f"git is needed to fetch the libraries Kero uses.\nInstall it with:  {hint}")
    try:
        import ensurepip  # noqa: F401 (Debian and Ubuntu split it out of Python)
    except ImportError:
        raise Missing("Python's venv module is missing.\nInstall it with:  sudo apt-get install python3-venv")


def run_logged(args, step, env=None):
    """Runs a build step, its output going to build.log; on failure, shows
    the end of it."""
    with open(LOG, "a", encoding="utf-8", errors="replace") as log:
        log.write(f"\n$ {' '.join(str(a) for a in args)}\n")
        log.flush()
        result = subprocess.run([str(a) for a in args], stdout=log, stderr=subprocess.STDOUT, env=env)
    if result.returncode != 0:
        lines = LOG.read_text(encoding="utf-8", errors="replace").splitlines()
        tail = [line for line in lines if "error" in line.lower()][-15:] or lines[-25:]
        raise Missing(f"{step} failed. The end of what went wrong:\n\n  " + "\n  ".join(tail)
                      + f"\n\nThe whole log is in {LOG}")


def fetch():
    say("Fetching libraries (the first time takes a few minutes)...")
    os.environ["PIP_DISABLE_PIP_VERSION_CHECK"] = "1"
    try:
        setup_libs.fetch_libraries()
        setup_libs.install_tools()
    except subprocess.CalledProcessError:
        raise Missing("Fetching the libraries failed. Check the internet connection and run this again.")


def configure(cc, cxx):
    args = [setup_libs.venv_bin("cmake"), "-G", "Ninja", "-S", PORT, "-B", BUILD,
            "-DCMAKE_BUILD_TYPE=RelWithDebInfo",
            f"-DCMAKE_MAKE_PROGRAM={setup_libs.venv_bin('ninja')}",
            # CMake reads backslashes in paths as escapes: give it forward slashes.
            f"-DCMAKE_C_COMPILER={Path(cc).as_posix()}", f"-DCMAKE_CXX_COMPILER={Path(cxx).as_posix()}"]
    if WINDOWS:
        # Windows programs also build their resources (icon, version) with
        # a resource compiler: LLVM's own, next to its clang.
        rc = Path(cc).parent / "llvm-rc.exe"
        if not rc.exists():
            rc = find_tool("llvm-rc")
        if rc is None:
            raise Missing("LLVM's resource compiler (llvm-rc.exe) is missing from the LLVM install.\n"
                          "Reinstall LLVM with:  winget install LLVM.LLVM")
        args.append(f"-DCMAKE_RC_COMPILER={Path(rc).as_posix()}")
    # A configure that never finished may have kept a bad setting; start it over.
    (BUILD / "CMakeCache.txt").unlink(missing_ok=True)
    shutil.rmtree(BUILD / "CMakeFiles", ignore_errors=True)
    say("Configuring (downloads Dawn and nod the first time)...")
    run_logged(args, "Configuring")


def build():
    say("Building (the first time takes a while)...")
    run_logged([setup_libs.venv_bin("ninja"), "-C", BUILD, "kero"], "Building")
    DIST.mkdir(exist_ok=True)
    # Clear out DLLs an earlier build needed and this one may not.
    for dll in DIST.glob("*.dll"):
        dll.unlink()
    shutil.copy2(BUILD / EXE, DIST / EXE)
    for dll in BUILD.glob("*.dll"):
        shutil.copy2(dll, DIST / dll.name)
    # The pipelines the game draws with, built at startup instead of
    # stalling the first frame each one is needed in.
    cache = PORT / "data" / "initial_pipeline_cache.db"
    if cache.exists():
        shutil.copy2(cache, DIST / cache.name)


def check_starts():
    # Run the program once, asking it to check a disc that isn't there:
    # it should start and say so. Windows stops a program that's missing a
    # DLL before it can print anything, so check for that here.
    result = subprocess.run([str(DIST / EXE), "--check-disc", str(DIST / "no-such-disc.iso")],
                            capture_output=True, text=True)
    if result.returncode in (0, 1):
        return
    if WINDOWS and result.returncode & 0xFFFFFFFF == 0xC0000135:
        raise Missing("kero.exe was built, but Windows can't find a DLL it needs.\n"
                      "If it isn't one in port\\dist, reinstall the Microsoft Visual C++ Redistributable:\n"
                      f"  {' '.join(VC_RUNTIME_INSTALL)} --force")
    raise Missing(f"kero.exe was built, but it stopped with code {result.returncode:#x} when run.\n"
                  + (result.stderr or result.stdout).strip())


def check_disc(disc):
    path = Path(disc).expanduser()
    if not path.is_file():
        raise Missing(f"There's no file at {path}.")
    command = [DIST / EXE, "--check-disc", path.resolve()]
    result = subprocess.run([str(a) for a in command], capture_output=True, text=True)
    if result.returncode != 0:
        raise Missing((result.stderr or result.stdout).strip() or "That disc image couldn't be read.")
    say(f"Disc checked: {path.name} is Ribbit King. The game will use it.")


def main():
    args = sys.argv[1:]
    if args and args[0] in ("-h", "--help"):
        say(__doc__)
        return 0
    if len(args) > 1:
        say("Give at most one argument: your Ribbit King disc image.")
        return 2
    try:
        check_basics()
        check_platform()
        check_windows_runtime()
        cc, cxx = compilers()
        check_compiler(cc)
        check_linux_libraries()
        BUILD.mkdir(parents=True, exist_ok=True)
        LOG.write_text("")
        fetch()
        if not (BUILD / "build.ninja").exists():
            configure(cc, cxx)
        build()
        check_starts()
        if args:
            check_disc(args[0])
    except Missing as problem:
        say(f"\n{problem}\n")
        return 1
    except KeyboardInterrupt:
        say("\nStopped.")
        return 130
    program = DIST / EXE
    say("\nDone! To play, run:\n")
    say(f"  {program}" if not WINDOWS else f"  {program}   (or double-click it)")
    if not args:
        say("\nThe first time, it asks for your Ribbit King disc image (.iso or .rvz).")
    say("Alt+Enter or F11 switches fullscreen; the keyboard controls are in port/README.md.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
