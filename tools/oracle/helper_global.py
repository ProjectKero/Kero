#!/usr/bin/env python3
"""Score another declaration order of a shared inline helper across the whole game.

    python tools/oracle/helper_global.py HELPER PERM [--file include/game/PsVec.h]

PERM names the new order of the helper's declarations by their current
indexes (`02134`: the 1st, 3rd, 2nd, 4th, 5th). When inline_decls.py finds
a per-call-site copy that wins, try its order on the shared helper itself:
526d37c found that CrossVec's own order was wrong and fixed five functions
at once. Kept as a short name for `helper_sweep.py HELPER --order PERM`,
which rewrites the helper, rebuilds every object, prints each function
whose match changed and restores the file. helper_sweep.py without
--order tries every order of every shared helper.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))

if len(sys.argv) < 3 or sys.argv[1].startswith('-'):
    sys.exit(__doc__)
helper, perm, rest = sys.argv[1], sys.argv[2], sys.argv[3:]
os.execv(sys.executable, [sys.executable, os.path.join(HERE, 'helper_sweep.py'), helper, '--order', perm] + rest)
