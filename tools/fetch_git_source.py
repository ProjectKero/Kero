#!/usr/bin/env python3

###
# Fetches a pinned git commit into a local directory, for building a
# dependency (e.g. decomp-toolkit) from source ahead of an upstream release
# that includes a needed fix. Mirrors download_tool.py's stamp-based
# skip-if-current behavior, including the mtime bump on the skip path so
# ninja's dependency graph converges (see download_tool.py's own comment on
# this for the failure mode it avoids).
#
# Usage:
#   python3 tools/fetch_git_source.py <repo_url> <rev> <output_dir>
###

import argparse
import os
import subprocess
from pathlib import Path


def _stamp_path(output: Path) -> Path:
    return output.parent / (output.name + ".git_rev_stamp")


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("repo", help="git remote URL")
    parser.add_argument("rev", help="commit sha (or ref) to pin")
    parser.add_argument("output", type=Path, help="output directory")
    args = parser.parse_args()

    output: Path = args.output
    stamp = _stamp_path(output)
    has_content = output.is_dir() and any(output.iterdir())
    if has_content and stamp.exists() and stamp.read_text().strip() == args.rev:
        os.utime(output, None)
        print(f"{output} already at {args.rev}, skipping fetch")
        return

    output.mkdir(parents=True, exist_ok=True)
    if not (output / ".git").is_dir():
        subprocess.run(["git", "init"], cwd=output, check=True)
        subprocess.run(["git", "remote", "add", "origin", args.repo], cwd=output, check=True)
    subprocess.run(["git", "fetch", "--depth", "1", "origin", args.rev], cwd=output, check=True)
    subprocess.run(["git", "checkout", "--detach", "FETCH_HEAD", "--force"], cwd=output, check=True)
    stamp.write_text(args.rev)
    output.touch()


if __name__ == "__main__":
    main()
