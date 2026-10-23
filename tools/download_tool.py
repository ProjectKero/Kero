#!/usr/bin/env python3

###
# Downloads various tools from GitHub releases.
#
# Usage:
#   python3 tools/download_tool.py wibo build/tools/wibo --tag 1.0.0
#
# If changes are made, please submit a PR to
# https://github.com/encounter/dtk-template
###

import argparse
import io
import os
import platform
import shutil
import stat
import urllib.request
import zipfile
from typing import Callable, Dict
from pathlib import Path


def binutils_url(tag):
    uname = platform.uname()
    system = uname.system.lower()
    arch = uname.machine.lower()
    if system == "darwin":
        system = "macos"
        arch = "universal"
    elif arch == "amd64":
        arch = "x86_64"
    elif system == "windows" and arch == "arm64":
        # No Windows ARM64 build is published; the x86_64 one runs under
        # Windows' x64 emulation.
        arch = "x86_64"

    repo = "https://github.com/encounter/gc-wii-binutils"
    return f"{repo}/releases/download/{tag}/{system}-{arch}.zip"


def compilers_url(tag: str) -> str:
    return f"https://files.decomp.dev/compilers_{tag}.zip"


def dtk_url(tag: str) -> str:
    uname = platform.uname()
    suffix = ""
    system = uname.system.lower()
    if system == "darwin":
        system = "macos"
    elif system == "windows":
        suffix = ".exe"
    arch = uname.machine.lower()
    if arch == "amd64":
        arch = "x86_64"

    repo = "https://github.com/encounter/decomp-toolkit"
    return f"{repo}/releases/download/{tag}/dtk-{system}-{arch}{suffix}"


def objdiff_cli_url(tag: str) -> str:
    uname = platform.uname()
    suffix = ""
    system = uname.system.lower()
    if system == "darwin":
        system = "macos"
    elif system == "windows":
        suffix = ".exe"
    arch = uname.machine.lower()
    if arch == "amd64":
        arch = "x86_64"

    repo = "https://github.com/encounter/objdiff"
    return f"{repo}/releases/download/{tag}/objdiff-cli-{system}-{arch}{suffix}"


def sjiswrap_url(tag: str) -> str:
    repo = "https://github.com/encounter/sjiswrap"
    return f"{repo}/releases/download/{tag}/sjiswrap-windows-x86.exe"


def wibo_url(tag: str) -> str:
    uname = platform.uname()
    arch = uname.machine.lower()
    system = uname.system.lower()
    if system == "darwin":
        arch = "macos"

    repo = "https://github.com/decompals/wibo"
    return f"{repo}/releases/download/{tag}/wibo-{arch}"


TOOLS: Dict[str, Callable[[str], str]] = {
    "binutils": binutils_url,
    "compilers": compilers_url,
    "dtk": dtk_url,
    "objdiff-cli": objdiff_cli_url,
    "sjiswrap": sjiswrap_url,
    "wibo": wibo_url,
}


def download(url, response, output) -> None:
    if url.endswith(".zip"):
        data = io.BytesIO(response.read())
        with zipfile.ZipFile(data) as f:
            f.extractall(output)
        # Make all files executable
        for root, _, files in os.walk(output):
            for name in files:
                os.chmod(os.path.join(root, name), 0o755)
        output.touch(mode=0o755)  # Update dir modtime
    else:
        with open(output, "wb") as f:
            shutil.copyfileobj(response, f)
        st = os.stat(output)
        os.chmod(output, st.st_mode | stat.S_IEXEC)


def _stamp_path(output: Path) -> Path:
    return output.parent / (output.name + ".dtk_tag_stamp")


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("tool", help="Tool name")
    parser.add_argument("output", type=Path, help="output file path")
    parser.add_argument("--tag", help="GitHub tag", required=True)
    args = parser.parse_args()

    url = TOOLS[args.tool](args.tag)
    output = Path(args.output)

    # Multiple worktrees can share this output path via a junction/symlink
    # (see kero_multi_session_shared_checkout memory) and each has its own
    # independent build.ninja/.ninja_log, so one worktree can decide this
    # target is "dirty" (e.g. after its own .ninja_log was wiped) while
    # another worktree is actively using the exact same on-disk files -
    # re-extracting the whole zip on top of files another process has open
    # both fails (PermissionError mid-extract) and is pointless work. A
    # tag stamp lets us skip the network+extract entirely when the already-
    # present content is already the requested tag.
    # A directory output can exist but be empty if something else (a
    # peer worktree/session sharing this junctioned path) wiped its
    # contents without also clearing the stamp - don't trust the stamp
    # alone, confirm there's actually something on disk.
    has_content = output.is_file() or (output.is_dir() and any(output.iterdir()))
    stamp = _stamp_path(output)
    if has_content and stamp.exists() and stamp.read_text().strip() == args.tag:
        # ninja tracks this script as a build-edge input for every tool it
        # downloads - if the skip path here doesn't also bump the output's
        # own mtime, ninja sees "output older than input (this script)"
        # forever after any edit to this file, and re-runs (and re-skips)
        # this rule on every single invocation, which cascades into
        # perpetually re-triggering everything downstream (SPLIT ->
        # RUN configure.py -> regenerate build.ninja -> re-check -> repeat)
        # since the staleness this script's own input triggered is never
        # actually resolved. Bump it to "now" so ninja considers this edge
        # converged again.
        os.utime(output, None)
        print(f"{output} already at tag {args.tag}, skipping download")
        return

    print(f"Downloading {url} to {output}")
    req = urllib.request.Request(url, headers={"User-Agent": "Mozilla/5.0"})
    try:
        with urllib.request.urlopen(req) as response:
            download(url, response, output)
        _stamp_path(output).write_text(args.tag)
    except urllib.error.URLError as e:
        if str(e).find("CERTIFICATE_VERIFY_FAILED") == -1:
            raise e
        try:
            import certifi
            import ssl
        except ImportError:
            print(
                '"certifi" module not found. Please install it using "python -m pip install certifi".'
            )
            return

        with urllib.request.urlopen(
            req, context=ssl.create_default_context(cafile=certifi.where())
        ) as response:
            download(url, response, output)
        _stamp_path(output).write_text(args.tag)


if __name__ == "__main__":
    main()
