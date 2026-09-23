"""Usage: python tools/sdk_parked_globals.py [--blobs PREFIX,...]

Lists globals that SDK/runtime source files (src/dolphin, src/MSL,
src/Runtime.PPCEABI.H, src/TRK_MINNOW_DOLPHIN, src/OdemuExi2) reference
through `extern`, whose storage currently sits in a placeholder data unit
(game/OSInternalState*, game/DolphinRuntimeState, game/PersistentGameState
by default). The SDK defines such globals in their own TU, and code
compiled against an extern can differ (see the define-globals-in-owning-TU
memory), so each hit is a candidate to move into its real file.
"""
import os, re, sys

blobs = (sys.argv[sys.argv.index('--blobs') + 1].split(',') if '--blobs' in sys.argv
         else ['game/OSInternalState', 'game/DolphinRuntimeState', 'game/PersistentGameState'])
syms = {}
for l in open('config/GKREB2/symbols.txt', encoding='utf-8'):
    m = re.match(r'(\S+) = (\.\w+):0x([0-9A-Fa-f]+);', l)
    if m:
        syms[m.group(1)] = (m.group(2), int(m.group(3), 16))
splits, unit = [], None
for l in open('config/GKREB2/splits.txt', encoding='utf-8'):
    m = re.match(r'^(\S.*):\s*$', l)
    if m:
        unit = m.group(1)
        continue
    m = re.match(r'\s+(\.\w+)\s+start:0x(\w+) end:0x(\w+)', l)
    if m and unit:
        splits.append((m.group(1), int(m.group(2), 16), int(m.group(3), 16), unit))


def owner(sec, a):
    for s, x, y, u in splits:
        if s == sec and x <= a < y:
            return u
    return None


roots = ['src/dolphin', 'src/MSL', 'src/Runtime.PPCEABI.H', 'src/TRK_MINNOW_DOLPHIN', 'src/OdemuExi2']
hits = {}
for r in roots:
    for root, _, fs in os.walk(r):
        for f in fs:
            if not f.endswith('.c'):
                continue
            p = os.path.join(root, f).replace(os.sep, '/')
            for n in re.findall(r'^extern[^;(]*?\b(\w+)\s*(?:\[[^\]]*\])*\s*(?:AT_ADDRESS\([^)]*\))?;', open(p, encoding='latin-1').read(), re.M):
                if n in syms:
                    sec, a = syms[n]
                    o = owner(sec, a)
                    if o and o.startswith(tuple(blobs)):
                        hits.setdefault(n, (sec, a, o, set()))[3].add(p[4:])
for n, (sec, a, o, users) in sorted(hits.items(), key=lambda x: x[1][1]):
    print('%-28s %-6s %#010x %-36s %s' % (n, sec, a, o, ', '.join(sorted(users))))
