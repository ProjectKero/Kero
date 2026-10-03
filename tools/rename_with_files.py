#!/usr/bin/env python3
"""Rename symbols and the files named after them.

    python tools/rename_with_files.py OLD=NEW [OLD=NEW ...]

Runs tools/rename_symbols.py (symbols.txt, the actor opcode table and every
whole-word use in src/ and include/), then for each pair:
- include/game/OLD.h -> include/game/NEW.h (git mv), its include guard and
  every `#include "game/OLD.h"` (likewise under include/game/sweep_data/);
- src/game/OLD.c -> src/game/NEW.c, its configure.py Object() and its
  splits.txt section header.
Refuses a NEW name already in symbols.txt or already used in src/include.
Delete build/GKREB2/config.json and rerun configure.py afterwards.
"""
import os
import re
import subprocess
import sys


def sub_file(path, old, new):
    s = open(path, encoding='latin-1', newline='').read()
    t = s.replace(old, new)
    if t != s:
        open(path, 'w', encoding='latin-1', newline='').write(t)


def main():
    pairs = [a.split('=', 1) for a in sys.argv[1:]]
    if not pairs:
        sys.exit(__doc__)
    syms = open('config/GKREB2/symbols.txt').read()
    for old, new in pairs:
        if re.search(r'^%s = ' % re.escape(new), syms, re.M):
            sys.exit('%s already in symbols.txt' % new)
        r = subprocess.run(['git', 'grep', '-qw', new, '--', 'src', 'include'])
        if r.returncode == 0:
            sys.exit('%s already used in src/include' % new)
    subprocess.run([sys.executable, 'tools/rename_symbols.py'] + ['%s=%s' % tuple(p) for p in pairs], check=True)
    for old, new in pairs:
        # Re-list each time: an earlier pair may have moved a file.
        files = subprocess.run(['git', 'ls-files', 'src', 'include'], capture_output=True, text=True).stdout.split()
        for d in ('game', 'game/sweep_data'):
            h_old, h_new = 'include/%s/%s.h' % (d, old), 'include/%s/%s.h' % (d, new)
            if not os.path.exists(h_old):
                continue
            subprocess.run(['git', 'mv', h_old, h_new], check=True)
            s = open(h_new, encoding='latin-1', newline='').read()
            s = re.sub(r'\b(_?GAME_(?:SWEEP_DATA_)?)%s\b' % re.escape(old.upper()), lambda m: m.group(1) + new.upper(), s)
            open(h_new, 'w', encoding='latin-1', newline='').write(s)
            for f in files:
                if f.endswith(('.c', '.h')) and os.path.exists(f):
                    sub_file(f, '"%s/%s.h"' % (d, old), '"%s/%s.h"' % (d, new))
        c_old, c_new = 'src/game/%s.c' % old, 'src/game/%s.c' % new
        if os.path.exists(c_old):
            subprocess.run(['git', 'mv', c_old, c_new], check=True)
            sub_file('configure.py', '"game/%s.c"' % old, '"game/%s.c"' % new)
            sub_file('config/GKREB2/splits.txt', 'game/%s.c:' % old, 'game/%s.c:' % new)
        print('renamed', old, '->', new)


if __name__ == '__main__':
    main()
