#!/usr/bin/env python3
"""One-time setup for the web port, on Windows, macOS or Linux.

Fetches everything the build needs into port/third_party: Emscripten (emsdk),
CMake and Ninja (in a Python virtual environment), and the pinned libraries,
with port/patches applied. Then configures port/build/web.

Needs only git and Python 3.9+. Running it again is safe: it fetches what is
missing and brings each patched library up to its patch. Build with
web_build.py afterwards.
"""
import os
import shutil
import subprocess
import sys
import urllib.request
import zipfile
from pathlib import Path

PORT = Path(__file__).resolve().parent.parent
THIRD_PARTY = PORT / "third_party"
PATCHES = PORT / "patches"
BUILD = PORT / "build" / "web"
EMSDK = THIRD_PARTY / "emsdk"
VENV = THIRD_PARTY / "venv"
WINDOWS = os.name == "nt"

EMSCRIPTEN_VERSION = "7.0.0"
EMDAWNWEBGPU_VERSION = "v20260423.175430"

# (GitHub repo, tag or commit, directory under third_party, patch)
LIBRARIES = [
    ("encounter/aurora", "f77492f74b0a81895511220bafa6bdc7e8bb9734", "aurora", "aurora-web.patch"),
    ("libsdl-org/SDL", "release-3.4.2", "sdl3", None),
    ("abseil/abseil-cpp", "20240722.0", "abseil", "abseil-web.patch"),
    ("Cyan4973/xxHash", "v0.8.3", "xxhash", None),
    ("fmtlib/fmt", "12.1.0", "fmt", None),
    ("ocornut/imgui", "v1.91.9b-docking", "imgui", "imgui-web.patch"),
    ("wolfpld/tracy", "v0.14.1", "tracy", None),
    ("pnggroup/libpng", "v1.6.58", "libpng", None),
    ("madler/zlib", "v1.3.1", "zlib", None),
    ("nlohmann/json", "v3.12.0", "json", None),
]


def run(*args, cwd=None, check=True, quiet=False, env=None, input=None):
    out = subprocess.DEVNULL if quiet else None
    return subprocess.run([str(a) for a in args], cwd=cwd, check=check, stdout=out, stderr=out, env=env, input=input)


def git(repo, *args, check=True, quiet=False, input=None):
    # Patches apply byte for byte, so never let git convert line endings.
    return run("git", "-c", "core.autocrlf=false", "-C", repo, *args, check=check, quiet=quiet, input=input)


def fetch_library(repo, ref, name):
    """Puts `repo` at `ref` in third_party/`name`."""
    path = THIRD_PARTY / name
    marker = path / ".git" / "kero-ref"
    if marker.exists() and marker.read_text() == ref:
        return
    print(f"Fetching {repo} {ref}")
    if not (path / ".git").is_dir():
        path.mkdir(parents=True, exist_ok=True)
        git(path, "init", "-q")
    git(path, "fetch", "-q", "--depth", "1", f"https://github.com/{repo}", ref)
    git(path, "reset", "-q", "--hard", "FETCH_HEAD")
    git(path, "clean", "-qfdx")
    marker.write_text(ref)


def apply_patch(name, patch):
    """Applies port/patches/`patch` to third_party/`name`. A tree holding an
    older version of the patch is reset first; changes of your own there are
    lost."""
    path = THIRD_PARTY / name
    # A Windows checkout may have given the patch CRLF line endings.
    diff = (PATCHES / patch).read_bytes().replace(b"\r\n", b"\n")
    if git(path, "apply", "--reverse", "--check", "-", check=False, quiet=True, input=diff).returncode == 0:
        return
    print(f"Applying {patch}")
    git(path, "reset", "-q", "--hard")
    git(path, "clean", "-qfdx")
    git(path, "apply", "-", input=diff)
    # Mark the files the patch adds, so that `git diff` there shows the whole
    # patch. (git apply --intent-to-add would do this, but empties the index
    # in some git versions.)
    lines = diff.decode().splitlines()
    added = [lines[i + 1][len("+++ b/"):] for i, line in enumerate(lines[:-1]) if line == "--- /dev/null"]
    if added:
        git(path, "add", "--intent-to-add", *added)


def fetch_libraries():
    for repo, ref, name, patch in LIBRARIES:
        fetch_library(repo, ref, name)
        if patch:
            apply_patch(name, patch)
    dawn = THIRD_PARTY / "emdawnwebgpu"
    if not dawn.is_dir():
        print(f"Fetching emdawnwebgpu {EMDAWNWEBGPU_VERSION}")
        url = (f"https://github.com/google/dawn/releases/download/{EMDAWNWEBGPU_VERSION}/"
               f"emdawnwebgpu_pkg-{EMDAWNWEBGPU_VERSION}.zip")
        archive = THIRD_PARTY / "emdawnwebgpu.zip"
        urllib.request.urlretrieve(url, archive)
        with zipfile.ZipFile(archive) as z:
            z.extractall(dawn)
        archive.unlink()


def venv_bin(tool):
    return VENV / ("Scripts" if WINDOWS else "bin") / (tool + (".exe" if WINDOWS else ""))


def install_tools():
    if not venv_bin("python").exists():
        print("Creating a Python environment for CMake and Ninja")
        run(sys.executable, "-m", "venv", VENV)
    if not venv_bin("cmake").exists() or not venv_bin("ninja").exists():
        run(venv_bin("python"), "-m", "pip", "install", "-q", "--upgrade", "cmake", "ninja")


def install_emscripten():
    if not (EMSDK / "emsdk.py").exists():
        print("Fetching emsdk")
        run("git", "clone", "-q", "https://github.com/emscripten-core/emsdk", EMSDK)
    version_file = EMSDK / "upstream" / "emscripten" / "emscripten-version.txt"
    if version_file.exists() and EMSCRIPTEN_VERSION in version_file.read_text():
        return
    print(f"Installing Emscripten {EMSCRIPTEN_VERSION} (a few minutes)")
    emsdk = EMSDK / ("emsdk.bat" if WINDOWS else "emsdk")
    run(emsdk, "install", EMSCRIPTEN_VERSION, cwd=EMSDK)
    run(emsdk, "activate", EMSCRIPTEN_VERSION, cwd=EMSDK, quiet=True)


def build_env():
    """The environment to build in: Emscripten, CMake and Ninja on the PATH."""
    env = dict(os.environ)
    paths = [EMSDK, EMSDK / "upstream" / "emscripten", venv_bin("cmake").parent]
    env["PATH"] = os.pathsep.join([str(p) for p in paths] + [env.get("PATH", "")])
    env["EMSDK"] = str(EMSDK)
    env["EMSDK_PYTHON"] = sys.executable  # what Emscripten's .exe launchers run on Windows
    return env


def configure():
    emcmake = EMSDK / "upstream" / "emscripten" / ("emcmake.exe" if WINDOWS else "emcmake")
    run(emcmake, venv_bin("cmake"), "-G", "Ninja", "-S", PORT, "-B", BUILD, "-DCMAKE_BUILD_TYPE=RelWithDebInfo",
        f"-DCMAKE_MAKE_PROGRAM={venv_bin('ninja')}", env=build_env())


def main():
    if shutil.which("git") is None:
        sys.exit("git is needed: install it and run this again.")
    THIRD_PARTY.mkdir(exist_ok=True)
    install_tools()
    install_emscripten()
    fetch_libraries()
    if not (BUILD / "build.ninja").exists():
        configure()
    print("Ready. Build with: python port/tools/web_build.py")


if __name__ == "__main__":
    main()
