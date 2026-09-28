"""List files that contain stray control characters (other than tab, LF, CR).

Scripted edits that hold escape sequences in normal Python string literals
write them out as real control characters (a regex `\\b` becomes 0x08).
Run this after any scripted edit; it prints offending files and lines and
exits 1 if it finds any.

usage: python tools/find_control_chars.py [path ...] [--all]
       (no paths: every file `git diff --name-only HEAD` reports;
       --all: every tracked file under src, include, tools, config, .claude)
"""
import os
import subprocess
import sys

BAD = {c for c in range(32) if c not in (9, 10, 13)}


def main():
    paths = [a for a in sys.argv[1:] if a != '--all']
    if '--all' in sys.argv:
        out = subprocess.run(['git', 'ls-files', '--', 'src', 'include', 'tools', 'config', 'configure.py', '.claude'],
                             capture_output=True, text=True).stdout
        paths = [p for p in out.split('\n') if p and os.path.isfile(p)]
    elif not paths:
        out = subprocess.run(['git', 'diff', '--name-only', 'HEAD'], capture_output=True, text=True).stdout
        paths = [p for p in out.split() if os.path.isfile(p)]
    found = False
    for path in paths:
        try:
            data = open(path, 'rb').read()
        except OSError:
            continue
        if b'\0' in data[:1024] and not path.endswith(('.c', '.h', '.py', '.md', '.txt', '.s')):
            continue  # binary file
        for n, line in enumerate(data.split(b'\n'), 1):
            bad = [c for c in line if c in BAD]
            if bad:
                found = True
                print('%s:%d: control char(s) %s' % (path, n, ', '.join('0x%02X' % c for c in sorted(set(bad)))))
    sys.exit(1 if found else 0)


if __name__ == '__main__':
    main()
