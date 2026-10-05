#!/usr/bin/env python3
"""Build docs/actor_codes.md: every actor "code" (subtype of the type-12 actors
InitCtxSubtypeAndAllocExtraData makes) with its extra data size, its tick and
touch handlers and the files that set it up. The tables come from the landed
sources: the size switch (InitCtxSubtypeAndAllocExtraData.c), the tick
dispatch (DispatchActorTick) and the touch dispatch (DispatchActorHit).

    python tools/build_actor_code_list.py
"""
import os, re, glob

def read(p):
    return open(p, encoding='utf-8', errors='ignore').read()

VALUES = {'ACTOR_CODE_' + m.group(1): int(m.group(2), 16) for m in re.finditer(r'ACTOR_CODE_(\w+) = 0x([0-9A-F]{2})', read('include/game/ActorCode.h'))}
TOKEN = r'(0x[0-9A-Fa-f]+|\d+|ACTOR_CODE_\w+)'

def val(tok):
    return VALUES[tok] if tok in VALUES else int(tok, 0)

def cases(src, func):
    """{code: handler} for a `switch (...subtype)` function in `src`."""
    t = read(src)
    i = t.index(func + '(')
    body = t[i:t.index('\n}\n', i)]
    out = {}
    pending = []
    for line in body.split('\n'):
        m = re.match(r'\s*case ' + TOKEN + ':', line)
        if m:
            pending.append(val(m.group(1)))
            continue
        m = re.search(r'(?:return\s+)?(\w+)\(', line)
        if pending and m and m.group(1) not in ('switch',):
            for c in pending:
                out[c] = m.group(1)
            pending = []
    return out

sizes = {}
t = read('src/game/InitCtxSubtypeAndAllocExtraData.c')
pend = []
for line in t.split('\n'):
    m = re.match(r'\s*case ' + TOKEN + ':', line)
    if m:
        pend.append(val(m.group(1))); continue
    m = re.search(r'size = (.+);', line)
    if m and pend:
        for c in pend:
            sizes[c] = m.group(1)
        pend = []

tick = cases('src/game/DispatchActorTick.c' if os.path.exists('src/game/DispatchActorTick.c') else 'src/game/DispatchActorHit.c', 'DispatchActorTick')
touch = cases('src/game/DispatchActorHit.c', 'DispatchActorHit')

sites = {}
for p in glob.glob('src/game/**/*.c', recursive=True):
    t = read(p)
    for m in re.finditer(r'InitCtxSubtypeAndAllocExtraData\([^,]+,\s*' + TOKEN + r'\)', t):
        sites.setdefault(val(m.group(1)), set()).add(os.path.basename(p))

# What each code is: the name in include/game/ActorCode.h (a bare hex name means
# unidentified), plus what the user has seen of it where that adds something.
NAMES = {int(m.group(2), 16): m.group(1) for m in re.finditer(r'ACTOR_CODE_(\w+) = 0x([0-9A-F]{2})', read('include/game/ActorCode.h'))}
NOTES = {
    0x02: 'the spiderweb trampoline; the turf patch under it (shape 116) is its base, the web itself is shape 111',
    0x03: 'a fly: hovers in place; a frog falling past within reach is held 1 s, then jumps to it and eats it (EatFly). Kinds 0-2 are its three variants (normal/Gold/Poison)',
    0x06: 'a Slimy: chewing gum the frog can stand on (it dents) or pull (it bends) (Bottle Cap #30; space3)',
    0x08: 'a Smushy: grabs a standing frog, plays a timed particle sequence and throws it (Bottle Cap #33; fire4, 16 of them)',
    0x09: 'a Cloud: a frog that hits it directly is held, then let go; 22 across the planets (Bottle Cap #36)',
    0x05: 'a Frog Launcher: takes the frog and launches it along its aiming curve to a landing spot (Bottle Cap #23; city3, 9 of them)',
    0x1D: 'a Bomb: holds the frog, swells and flashes for 3 s (the 1-2-3 timing countdown) and blows it away (Bottle Cap #39; city1 16, city4 5, city5 4)',
    0x31: 'a Mystery Space: the red ? balloon; a frog landing on it pops it and is shown a prize model (g_gimmickModelActors)',
    0x0D: 'a Dino-Bird: catches the frog, flies it along a looping spline and lets it go (Bottle Cap #22; green4, 2)',
    0x39: 'a Salamander controller: catches a falling frog, swims it to a target and spits it out (Bottle Cap #24; green3/green4, 2 each)',
    0x26: 'Frozo: swings its club at set frames, hitting its combo targets; the script runs the timing countdown around it (Bottle Cap #37; ice4, 2)',
    0x21: 'a Clod: a frog coming to rest by either of its two potholes is crushed unless the script'"'"'s timing countdown is beaten (Bottle Cap #40; fire3, 2)',
    0x07: 'a Tiny Tee: one of a list of them that holds the frog and hands it on to the next (Bottle Cap #26; green2)',
    0x0C: 'the snake: bites a frog that comes near and holds it until the player shakes the C stick (Bottle Cap #21)',
    0x1C: 'the ice stage tornado: holds the frog much like the snake, its script callback counts toward Bottle Cap #25 (ice2)',
    0x1E: 'Chomp: grabs a frog at its lips, holds it, then spits it out (Bottle Cap #27; fire1 awards it)',
    0x20: 'Bubble Ghost: one of a pair; takes the frog, spins it round and throws it out of its partner (Bottle Cap #32; fire1)',
    0x22: 'Bubble Tower: the spinning bubble carousel; its hub, ring and top parts are code 0x24 (Bottle Cap #35; city5)',
    0x24: 'a part (hub, ring car, top) of a Bubble Tower (0x22)',
    0x2E: 'Black Hole: one of a linked pair (InitBlackHolePair); each has a code 0x2F tag (Bottle Cap #28; space2/space3)',
    0x2F: 'the tag actor of a Black Hole (0x2E)',
}

def identity(c):
    name = NAMES.get(c, '')
    if re.fullmatch(r'[0-9A-F]{2}', name):
        name = ''
    return ' - '.join(x for x in (name, NOTES.get(c, '')) if x)

codes = sorted(set(sizes) | set(tick) | set(touch) | set(sites))
lines = ['# Actor codes', '',
         'Generated by `tools/build_actor_code_list.py`. A code is the subtype (+0x17) of a type 12 actor made by',
         '`InitCtxSubtypeAndAllocExtraData(actor, code)`; the extra data size, tick and touch handler are by code.', '',
         '| Code | Identity | Extra data | Tick | Touch | Set up in |', '|---|---|---|---|---|---|']
for c in codes:
    lines.append('| 0x%02X | %s | %s | %s | %s | %s |' % (c, identity(c), sizes.get(c, ''), tick.get(c, ''), touch.get(c, ''), ', '.join(sorted(sites.get(c, [])))))
open('docs/actor_codes.md', 'w', encoding='utf-8').write('\n'.join(lines) + '\n')
print(len(codes), 'codes')
