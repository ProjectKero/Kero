#!/usr/bin/env python3
"""Builds Kero for the Wii, on Windows, macOS or Linux.

Run through port/build-wii.sh (macOS, Linux) or port\\build-wii.bat
(Windows). Checks for the tools the build needs (devkitPro's PowerPC
compiler and libogc) and says what to install when one is missing, fetches
the two libraries the Wii build borrows from the desktop port (Aurora's
movie decoder and fmt), builds with port/wii/Makefile, and puts the
Homebrew Channel folder in port/dist/wii/apps/kero. Running it again
rebuilds only what changed.

    build-wii.sh [SD card or folder]

With an SD card (or USB drive, or any folder), also installs the game
there, in apps/kero: boot.dol, meta.xml and icon.png are replaced, and
everything else in that folder (your disc image, saves, options.txt) is
left alone. The game reads your Ribbit King disc image (.iso) from that
folder, or the disc in the drive.
"""
import os
import platform
import shutil
import subprocess
import sys
from pathlib import Path

import setup_libs

PORT = setup_libs.PORT
WII = PORT / "wii"
BUILD = WII / "build"
LOG = BUILD / "build.log"
DIST = PORT / "dist" / "wii"
APP_FILES = ("boot.dol", "meta.xml", "icon.png")
WINDOWS = platform.system() == "Windows"
# The libraries of third_party the Wii build uses: Aurora's THP decoder
# (and its patch) and fmt, which that decoder includes.
LIBRARIES = ("aurora", "fmt")
# What the game links against, all part of devkitPro's wii-dev group.
WII_LIBRARIES = ("libogc.a", "libdi.a", "libfat.a", "libwiiuse.a", "libbte.a")


class Missing(Exception):
    """Something the build needs isn't there; the message says what to do."""


def say(message):
    print(message, flush=True)


def exe(name):
    return name + (".exe" if WINDOWS else "")


def find_devkitpro():
    """The devkitPro install: $DEVKITPRO, else where its installer and
    package manager put it."""
    candidates = []
    env = os.environ.get("DEVKITPRO", "")
    if env:
        candidates.append(Path(env))
        # MSYS2 shells spell it /opt/devkitpro; the installer puts it in C:\devkitPro.
        if WINDOWS and env.startswith("/"):
            candidates.append(Path(os.environ.get("SystemDrive", "C:") + "\\devkitPro"))
    candidates.append(Path(os.environ.get("SystemDrive", "C:") + "\\devkitPro") if WINDOWS
                      else Path("/opt/devkitpro"))
    for path in candidates:
        if (path / "devkitPPC").is_dir():
            return path
    return None


def install_hint():
    if WINDOWS:
        return ("Install devkitPro with its installer from\n"
                "https://github.com/devkitPro/installer/releases (devkitProUpdater-*.exe), leaving\n"
                "\"Wii Development\" ticked. Already installed without it? Open\n"
                "C:\\devkitPro\\msys2\\msys2_shell.bat and run:  pacman -S wii-dev")
    return ("Install devkitPro's package manager (https://devkitpro.org/wiki/devkitPro_pacman),\n"
            "then run:  sudo dkp-pacman -S wii-dev")


def check_basics():
    if sys.version_info < (3, 9):
        raise Missing(f"Python 3.9 or newer is needed; this is {platform.python_version()}.")
    if shutil.which("git") is None:
        hint = ("winget install --id Git.Git --exact" if WINDOWS else
                "xcode-select --install" if platform.system() == "Darwin" else
                "sudo apt-get install git")
        raise Missing(f"git is needed to fetch the libraries Kero uses.\nInstall it with:  {hint}")
    # The Makefile doesn't quote its paths.
    if " " in str(PORT):
        raise Missing(f"Kero is in {PORT}, and the Wii build can't handle spaces in its path.\n"
                      "Move the Kero folder somewhere without any (C:\\Dev\\Kero, say).")


def check_devkitpro():
    """Returns (devkitPro folder, directory holding make)."""
    dkp = find_devkitpro()
    if dkp is None:
        raise Missing("devkitPro, which provides the Wii compiler and libraries, isn't installed.\n"
                      + install_hint() + "\nthen run this again.")
    if " " in str(dkp):
        raise Missing(f"devkitPro is in {dkp}, and the Wii build can't handle spaces in its path.\n"
                      "Reinstall it somewhere without any (the default is C:\\devkitPro).")
    gcc = dkp / "devkitPPC" / "bin" / exe("powerpc-eabi-gcc")
    if not gcc.exists():
        raise Missing(f"devkitPro is in {dkp}, but its PowerPC compiler (devkitPPC) is missing.\n"
                      + install_hint())
    missing = [name for name in WII_LIBRARIES if not (dkp / "libogc" / "lib" / "wii" / name).exists()]
    if missing:
        raise Missing(f"devkitPro is missing the Wii libraries ({', '.join(missing)}).\n" + install_hint())
    if not (dkp / "tools" / "bin" / exe("elf2dol")).exists():
        raise Missing("devkitPro is missing elf2dol, which makes the Wii program.\n" + install_hint())
    if WINDOWS:
        # devkitPro's MSYS2 has the make, grep and find the Makefile needs.
        unix = dkp / "msys2" / "usr" / "bin"
        if not (unix / "make.exe").exists():
            raise Missing(f"devkitPro's MSYS2 (with make) is missing from {dkp}.\n" + install_hint())
        return dkp, unix
    make = shutil.which("make")
    if make is None:
        raise Missing("make is needed.\nInstall it with:  "
                      + ("xcode-select --install" if platform.system() == "Darwin"
                         else "sudo apt-get install make"))
    return dkp, Path(make).parent


def make_environment(dkp, unix):
    env = dict(os.environ)
    path = [str(dkp / "devkitPPC" / "bin"), str(dkp / "tools" / "bin")]
    if WINDOWS:
        # MSYS2's find and sort, not Windows's, ahead of everything else.
        path.insert(0, str(unix))
    env["PATH"] = os.pathsep.join(path + [env.get("PATH", "")])
    env["DEVKITPRO"] = dkp.as_posix()
    env["DEVKITPPC"] = (dkp / "devkitPPC").as_posix()
    return env


def run_logged(args, step, env=None, cwd=None):
    """Runs a build step, its output going to build.log; on failure, shows
    the end of it."""
    with open(LOG, "a", encoding="utf-8", errors="replace") as log:
        log.write(f"\n$ {' '.join(str(a) for a in args)}\n")
        log.flush()
        result = subprocess.run([str(a) for a in args], stdout=log, stderr=subprocess.STDOUT, env=env, cwd=cwd)
    if result.returncode != 0:
        lines = LOG.read_text(encoding="utf-8", errors="replace").splitlines()
        tail = [line for line in lines if "error" in line.lower()][-15:] or lines[-25:]
        raise Missing(f"{step} failed. The end of what went wrong:\n\n  " + "\n  ".join(tail)
                      + f"\n\nThe whole log is in {LOG}")


def fetch():
    say("Fetching libraries (the first time takes a minute)...")
    setup_libs.THIRD_PARTY.mkdir(exist_ok=True)
    try:
        for repo, ref, name, patch in setup_libs.LIBRARIES:
            if name in LIBRARIES:
                setup_libs.fetch_library(repo, ref, name)
                if patch:
                    setup_libs.apply_patch(name, patch)
    except subprocess.CalledProcessError:
        raise Missing("Fetching the libraries failed. Check the internet connection and run this again.")


def build(dkp, unix):
    say("Building (the first time takes a few minutes)...")
    make = unix / exe("make")
    run_logged([make, f"-j{os.cpu_count() or 4}", "package", f"PYTHON={Path(sys.executable).as_posix()}"],
               "Building", env=make_environment(dkp, unix), cwd=WII)
    app = BUILD / "apps" / "kero"
    if not (app / "boot.dol").exists():
        raise Missing(f"The build finished without making {app / 'boot.dol'}; see {LOG}")
    return app


def copy_app(app, destination):
    destination.mkdir(parents=True, exist_ok=True)
    for name in APP_FILES:
        shutil.copy2(app / name, destination / name)


def install(app, target):
    root = Path(target).expanduser()
    if not root.is_dir():
        raise Missing(f"There's no folder or drive at {root}.\n"
                      "Give the SD card's drive (E:\\, say), or a folder to install into.")
    copy_app(app, root / "apps" / "kero")
    say(f"Installed in {root / 'apps' / 'kero'}")


def main():
    args = sys.argv[1:]
    if args and args[0] in ("-h", "--help"):
        say(__doc__)
        return 0
    if len(args) > 1:
        say("Give at most one argument: the SD card (or folder) to install on.")
        return 2
    try:
        check_basics()
        dkp, unix = check_devkitpro()
        BUILD.mkdir(parents=True, exist_ok=True)
        LOG.write_text("")
        fetch()
        app = build(dkp, unix)
        copy_app(app, DIST / "apps" / "kero")
        if args:
            install(app, args[0])
    except Missing as problem:
        say(f"\n{problem}\n")
        return 1
    except KeyboardInterrupt:
        say("\nStopped.")
        return 130
    say("\nDone! The Homebrew Channel folder is:\n")
    say(f"  {DIST / 'apps' / 'kero'}")
    if not args:
        say("\nCopy it to the apps folder on your Wii's SD card (or run this again with the card's drive).")
    say("Put your Ribbit King disc image (.iso) in that folder, or the disc in the drive.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
