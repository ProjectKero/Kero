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

import web_setup

PORT = web_setup.PORT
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
        # The game keeps pointers in 32-bit integers, and an arm64 Mac program
        # can't use memory below 4GB, so Kero builds for Intel and Apple silicon
        # runs it through Rosetta.
        if arch == "arm64" and subprocess.run(["arch", "-x86_64", "/usr/bin/true"],
                                              capture_output=True).returncode != 0:
            raise Missing("On Apple silicon Kero runs through Rosetta, which isn't installed.\n"
                          "Install it with:  softwareupdate --install-rosetta --agree-to-license")
    elif SYSTEM == "Linux":
        if arch not in ("x86_64", "arm64"):
            raise Missing(f"Kero builds for 64-bit Intel/AMD or ARM Linux; this machine is {platform.machine()}.")
    else:
        raise Missing(f"Kero builds on Windows, macOS and Linux, not {SYSTEM}.")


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
        raise Missing("git is needed to fetch the libraries Kero uses.")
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
    web_setup.THIRD_PARTY.mkdir(exist_ok=True)
    try:
        for repo, ref, name, patch in web_setup.LIBRARIES:
            web_setup.fetch_library(repo, ref, name)
            if patch:
                web_setup.apply_patch(name, patch)
        web_setup.install_tools()
    except subprocess.CalledProcessError:
        raise Missing("Fetching the libraries failed. Check the internet connection and run this again.")


def configure(cc, cxx):
    args = [web_setup.venv_bin("cmake"), "-G", "Ninja", "-S", PORT, "-B", BUILD,
            "-DCMAKE_BUILD_TYPE=RelWithDebInfo",
            f"-DCMAKE_MAKE_PROGRAM={web_setup.venv_bin('ninja')}",
            f"-DCMAKE_C_COMPILER={cc}", f"-DCMAKE_CXX_COMPILER={cxx}"]
    if MACOS:
        args.append("-DCMAKE_OSX_ARCHITECTURES=x86_64")
    say("Configuring (downloads Dawn and nod the first time)...")
    run_logged(args, "Configuring")


def build():
    say("Building (the first time takes a while)...")
    run_logged([web_setup.venv_bin("ninja"), "-C", BUILD, "kero"], "Building")
    DIST.mkdir(exist_ok=True)
    shutil.copy2(BUILD / EXE, DIST / EXE)
    for dll in BUILD.glob("*.dll"):
        shutil.copy2(dll, DIST / dll.name)


def check_disc(disc):
    path = Path(disc).expanduser()
    if not path.is_file():
        raise Missing(f"There's no file at {path}.")
    command = [DIST / EXE, "--check-disc", path.resolve()]
    if MACOS and machine() == "arm64":
        command = ["arch", "-x86_64"] + command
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
        cc, cxx = compilers()
        check_compiler(cc)
        check_linux_libraries()
        BUILD.mkdir(parents=True, exist_ok=True)
        LOG.write_text("")
        fetch()
        if not (BUILD / "build.ninja").exists():
            configure(cc, cxx)
        build()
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
    return 0


if __name__ == "__main__":
    sys.exit(main())
