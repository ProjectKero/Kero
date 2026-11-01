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
    0x01: 'a mesh particle burst (SpawnMeshParticleBurstActor; an unused feature: no course script calls the native that makes one, and its draw callback suppresses the shape without anything drawing the particles)',
    0x02: 'a trampoline, dressed per world: a spiderweb over a hole in green1 (the turf patch under it, shape 116, is its base, the web itself shape 111), fire, space; a stretched skin of a Woolly in ice. Fire, green and space webs can have a spider under them (LoadSpiders); ice has none',
    0x03: 'a fly: hovers in place; a frog falling past within reach is held 1 s, then jumps to it and eats it (EatFly). Kinds 0-2 are its three variants (normal/Gold/Poison)',
    0x06: 'a Slimy: chewing gum the frog can stand on (it dents) or pull (it bends) (Bottle Cap #30; space3)',
    0x08: 'a Smushy: grabs a standing frog, plays a timed particle sequence and throws it (Bottle Cap #33; fire4, 16 of them)',
    0x09: 'a Cloud: a frog that hits it directly is held, then let go; 22 across the planets (Bottle Cap #36)',
    0x0A: 'a hidden copy of a Mammoth template (SpawnActorCopy): when the frog comes within 6 units of its trigger node it runs its event, a 3-2-1 countdown and a timed A press for a good or bad outcome (green1, green2, green4 x2)',
    0x05: 'a Frog Launcher: takes the frog and launches it along its aiming curve to a landing spot (Bottle Cap #23; city3, 9 of them)',
    0x1D: 'a Bomb: holds the frog, swells and flashes for 3 s (the 1-2-3 timing countdown) and blows it away (Bottle Cap #39; city1 16, city4 5, city5 4)',
    0x31: 'a Mystery Space: the red ? balloon; a frog landing on it pops it and is shown a prize model (g_gimmickModelActors)',
    0x0D: 'a Dino-Bird: catches the frog, flies it along a looping spline and lets it go (Bottle Cap #22; green4, 2)',
    0x39: 'a Salamander controller: catches a falling frog, swims it to a target and spits it out (Bottle Cap #24; green3/green4, 2 each)',
    0x26: 'Frozo: swings its club at set frames (an unused feature: it can pop up to ten registered bonus bubbles, but no ice4 script registers any) and scores the frog by timing grade; the script runs the timing countdown around it (Bottle Cap #37; ice4, 2)',
    0x21: 'a Clod: a frog coming to rest by either of its two potholes is crushed unless the script'"'"'s timing countdown is beaten (Bottle Cap #40; fire3, 2)',
    0x07: 'a Tiny Tee: one of a list of them that holds the frog and hands it on to the next (Bottle Cap #26; green2)',
    0x0C: 'the snake: bites a frog that comes near and holds it until the player shakes the C stick (Bottle Cap #21)',
    0x1C: 'the ice stage tornado: holds the frog much like the snake, its script callback counts toward Bottle Cap #25 (ice2)',
    0x1E: 'Chomp: grabs a frog at its lips, holds it, then spits it out (Bottle Cap #27; fire1 awards it)',
    0x20: 'Bubble Ghost (Lavatron, fire1 only): every few seconds the ghost is replaced by its partner, a bonus bubble worth 150, then 100, 70 and 50 as it is popped (kBubbleGhostPointTable; one ghost starts at 200); a frog that lands on the ghost is held for a stick-shaking quick time event (-10 to -30 points), spun round and launched (Bottle Cap #32; wiki)',
    0x22: 'Bubble Tower: the spinning bubble carousel; its hub, ring and top parts are code 0x24 (Bottle Cap #35; city5). The 0x22 actor itself is the tower\'s lower post (city5 shape 7, 3 of them)',
    0x24: 'a part (hub, ring car, top) of a Bubble Tower (0x22); city5 shapes 0 to 5 are the tower\'s six upper landing pads, one shape each, with 3 slots of each shape for the 3 towers (the review shows no hub or ring car under this code yet)',
    0x2E: 'Black Hole: one of a linked pair (InitBlackHolePair); each has a code 0x2F tag (Bottle Cap #28; space2/space3)',
    0x2F: 'the tag actor of a Black Hole (0x2E)',
    0x04: 'Lily Pad: dips and swings under the frog and flings it',
    0x12: 'Frog Teleporter: set up in pairs; the frog spirals in and is flung out',
    0x13: 'a Techtron target web: a trampoline web with a white-and-red target in the middle (city1/3/4/5; InitTargetWeb); it shares the extra data of the trampoline. A landing in the inner two thirds (the target) runs event 1, further out event 2, which the script answers with an ElectricBall on the frog (the shock). The launch then scores 30 points for the target and 10 for the rest (scoring event 5); the script runs the press and launch',
    0x18: 'the ball of electricity that crackles around the frog (visual only: it moves its two actors onto the frog and pulses the shell for a set time; the Techtron target webs start one on a landing off the target)',
    0x1F: 'a bonus bubble: a soap bubble worth points (or a combo multiplier) that pops when the frog hits it; 100-200 per course',
    0x25: 'a Bubble Tower\'s bonus bubble (InitBubbleTower): pops only when the frog hits it from above',
    0x28: 'the hanging UFO (つりさげUFO): grabs, swings and launches the frog; blows up when a frog lands on it (space3)',
    0x29: 'a Flying Whale (Planet Frosticle; ice3 two, ice4 one): a frog that lands on its tour button is picked up and flown to a drop-off (the wiki: the mountain course carries it to the peak, the Frozo course to a higher level); +5 points per second of flight. The actor is a blue flying whale high above the course',
    0x2A: 'the bullseye Target (Hypnotron, Planet Frosticle; 30/50/70/100)',
    0x2C: 'the UFO\'s saucer; hits go to the dome',
    0x2D: 'Meteor Crater (Hypnotron): the eye pad under a meteor, holds the frog for the Super-Whack',
    0x32: 'the robotic bird crane arm that holds a Mystery Space',
    0x33: 'the Meteor Crater\'s explosion: a growing, fading fireball with a smoke shell (space2)',
    0x35: 'Bubble Post (space2, 40): each holds a 100-point bonus bubble on top; hitting any post shows or hides all 40 bubbles in turn',
    0x37: 'Switch (Hypnotron, Techtron): stops the frog that lands on it and rewards it',
    0x38: '64 grass blades thrown up when the Snake pops up out of the terrain',
    0x3A: 'Elevator: a platform with a face that changes when the frog lands on it; carries the frog, spinning, up to its next waypoint and launches it off (space4, 3)',
    0x3B: 'Launch Pad: takes the frog, aims and fires it',
    0x3C: 'Dirt Clod (Ribbetopia): stationary; puffs dirt dust when the frog comes near and awards no points (green2, green3)',
    0x3D: 'the UFO\'s tractor beam',
    0x40: 'the water splash thrown up when the Salamander leaps out of the water: a flipbook of ring models (green3, green4)',
    0x41: 'a square bullseye target: catches the frog landing in its box and raises a bonus bubble through it (space4, 32)',
    0x42: 'a bonus bubble that also runs its event when the frog comes near in some states (city1, city3, green3, green4, fire3, space2)',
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
    lines.append('| 0x%02X | %s | %s | %s | %s | %s |' % (c, identity(c), re.sub(r'sizeof\((\w+)\)', r'\1', sizes.get(c, '')), tick.get(c, ''), touch.get(c, ''), ', '.join(sorted(sites.get(c, [])))))
open('docs/actor_codes.md', 'w', encoding='utf-8').write('\n'.join(lines) + '\n')
print(len(codes), 'codes')
