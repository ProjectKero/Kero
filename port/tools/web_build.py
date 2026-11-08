#!/usr/bin/env python3
"""Builds the web port into port/build/web, after web_setup.py has run once.

Brings the patched libraries up to date first, so this is all that is needed
after a pull. With --serve, then serves the page on http://localhost:8000/kero.html
(--port to change it).
"""
import argparse
import subprocess
import sys

import web_setup


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--serve", action="store_true", help="serve the page once built")
    parser.add_argument("--port", type=int, default=8000)
    args = parser.parse_args()

    if not web_setup.venv_bin("ninja").exists() or not (web_setup.EMSDK / "emsdk.py").exists():
        sys.exit("Run port/tools/web_setup.py first.")
    web_setup.fetch_libraries()
    if not (web_setup.BUILD / "build.ninja").exists():
        web_setup.configure()
    result = subprocess.run([str(web_setup.venv_bin("ninja")), "-C", str(web_setup.BUILD)], env=web_setup.build_env())
    if result.returncode != 0:
        sys.exit(result.returncode)
    if args.serve:
        print(f"Serving http://localhost:{args.port}/kero.html (Ctrl+C to stop)")
        try:
            subprocess.run([sys.executable, str(web_setup.PORT / "tools" / "serve.py"), str(args.port)],
                           cwd=web_setup.BUILD)
        except KeyboardInterrupt:
            pass


if __name__ == "__main__":
    main()
