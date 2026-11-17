#!/usr/bin/env python3
"""Decompile KeroVM actor-event scripts into readable C-like code.

The scripts are the bytecode run by RunKeroVM
(game/KeroVM.c; container format in include/game/KeroVM.h).
tools/kerovm_sim.py loads and disassembles them; this raises the
same instruction stream into statements and expressions:

  - stack code becomes expressions: `local_2 = ForwardAllocActor(5, arg0, 1 | HI)`
  - native calls (opcodes 0x100+) are named after their handler in
    g_keroNatives (src/game/KeroNativeTable.c), with the
    `Op` prefix dropped; their argument count is the word pushed last
  - script subroutines (OpCall) become `sub_XXXXX(...)` with their
    parameters, locals and return values
  - jumps become if/else and loops where the shape allows, goto otherwise
  - message strings (OpStringEquals, OpShowMessage) are shown from the file's string table
  - every code word is emitted: functions nothing reaches become
    `orphan_XXXXX(...)`, and the few words that are not part of any
    function (dead jumps, module markers) are listed in an
    `/* unreachable ... */` disassembly comment where they sit

Usage:
    python tools/kerovm_decompile.py orig/GKREB2/files/city1.db [-o out.c]
    python tools/kerovm_decompile.py --all docs/event_scripts_c

VM model (from the handlers' C):
  stack is the stack, sp its top, fp the frame pointer.
  OpEnterFrame n pushes the old frame pointer and reserves n locals; a
  frame-relative slot k is local_k (k > 0) or a parameter (k <= -2; -1 is
  the return address). A "ref" below 0x1000 is a stack slot index, and
  0x1000 + n the scene's script global n (KeroVM.globals),
  printed by its SCRIPT_GLOBALS name or as g[n].
"""
import argparse
import glob
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from kerovm_sim import (LOW_OPS, covered_words, format_insn, frame_starts, linear_decode,  # noqa: E402
                        load_blob, load_high_op_names, simulate, uncovered_spans)

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

BINOPS = {1: '+', 2: '*', 3: '-', 4: '/', 5: '%', 6: '|', 7: '&', 10: '||', 11: '&&', 12: '^',
          13: '>', 14: '>=', 15: '<', 16: '<=', 17: '==', 18: '!=', 41: '+', 53: '<<', 54: '>>'}
PREC = {'||': 1, '&&': 2, '|': 3, '^': 4, '&': 5, '==': 6, '!=': 6, '<': 7, '<=': 7, '>': 7, '>=': 7,
        '<<': 8, '>>': 8, '+': 9, '-': 9, '*': 10, '/': 10, '%': 10}
ASSIGN_OPS = {36: '+=', 37: '-=', 38: '&=', 39: '|=', 40: '^='}


def handler_names():
    """Opcode value -> handler name, from the g_keroNatives initializer."""
    src = open(os.path.join(ROOT, 'src/game/KeroNativeTable.c'), encoding='latin-1').read()
    body = src[src.index('g_keroNatives[KERO_NATIVE_COUNT] = {'):]
    body = body[:body.index('};')]
    names = {}
    for m in re.finditer(r'(\w+),\s*/\*\s*0x([0-9A-Fa-f]+)\s*\*/', body):
        n = m.group(1)
        if n.startswith('Op') and len(n) > 2 and n[2].isupper():
            n = n[2:]
        names[int(m.group(2), 16)] = n
    return names


# --- expressions -----------------------------------------------------------

class E:
    """An expression; `p` is its precedence (100 = atomic)."""

    def __init__(self, s, p=100, kind=None, val=None):
        self.s, self.p, self.kind, self.val = s, p, kind, val

    def __str__(self):
        return self.s


def paren(e, p):
    return '(%s)' % e.s if e.p < p else e.s


def const(v):
    return E(str(v), kind='const', val=v)


def word_const(v):
    """A 32-bit immediate: shown as a float when it reads as a sensible one."""
    if -0x10000 < v < 0x10000:
        return const(v)
    f = struct.unpack('>f', struct.pack('>i', v))[0]
    if f == f and 1e-4 <= abs(f) <= 1e6:
        r = ('%.6g' % f)
        if '.' not in r and 'e' not in r:
            r += '.0'
        return E(r + 'f', kind='const', val=v)
    return E('0x%X' % (v & 0xFFFFFFFF), kind='const', val=v)


def slot_name(k, nparams):
    if k > 0:
        return 'local_%d' % k
    if k <= -2:
        i = -k - 2  # 0 = last pushed argument
        if nparams:
            return 'arg%d' % (nparams - 1 - i)
        return 'argm%d' % i
    return 'retaddr'


INVERT = {'==': '!=', '!=': '==', '<': '>=', '>=': '<', '>': '<=', '<=': '>'}


def negate_text(c):
    m = re.match(r'^([^()&|!=<>]+) (==|!=|<=|>=|<|>) ([^()&|!=<>]+)$', c)
    if m:
        return '%s %s %s' % (m.group(1), INVERT[m.group(2)], m.group(3))
    if c.startswith('!') and re.match(r'^!\w+$', c):
        return c[1:]
    return '!(%s)' % c


def tidy(out):
    """Readability passes over the emitted lines: else-if chains, switch
    statements, and negated conditions for empty then-branches."""
    while merge_else_if(out):
        pass
    while make_switch(out):
        pass
    while drop_empty_then(out):
        pass


def name_getter_locals(out):
    """`local_3 = ActiveFrogKind(); .. local_3 == 6 ..` -> the enumerator, when every assignment to
    the local is a call of the same getter (comparisons, and the cases of a switch on it)."""
    assigned = {}
    for it in out:
        if it[0] != 'line':
            continue
        m = re.match(r'^(local_\d+) = (.*);$', it[2])
        if m:
            g = re.match(r'(\w+)\(', m.group(2))
            g = g.group(1) if g and g.group(1) in COMPARE_ENUMS else None
            if m.group(1) in assigned and assigned[m.group(1)] != g:
                assigned[m.group(1)] = None
            else:
                assigned[m.group(1)] = g
    for var, getter in assigned.items():
        if getter is None:
            continue
        names = COMPARE_ENUMS[getter]
        pat1 = re.compile(r'\b%s (==|!=) (-?\d+)\b' % var)
        pat2 = re.compile(r'\b(-?\d+) (==|!=) %s\b' % var)
        switch_indent = None
        for k, it in enumerate(out):
            if it[0] != 'line':
                continue
            text = it[2]
            if text == 'switch (%s) {' % var:
                switch_indent = it[1]
                continue
            if switch_indent is not None:
                if it[1] == switch_indent and text == '}':
                    switch_indent = None
                elif it[1] == switch_indent:
                    cm = re.match(r'^case (-?\d+):$', text)
                    if cm and int(cm.group(1)) in names:
                        out[k] = ('line', it[1], 'case %s:' % names[int(cm.group(1))])
                continue
            new = pat1.sub(lambda m: '%s %s %s' % (var, m.group(1), names.get(int(m.group(2)), m.group(2))), text)
            new = pat2.sub(lambda m: '%s %s %s' % (names.get(int(m.group(1)), m.group(1)), m.group(2), var), new)
            if new != text:
                out[k] = ('line', it[1], new)


def name_course_locals(out):
    """`local_2 = GetSaveSlotValue(1); .. local_2 & 1 << 14 ..` -> the course's enumerator, when every
    assignment to the local in that function reads the cleared-courses bits."""
    a, b = 0, len(out)
    assigned = {}
    for it in out[a:b]:
        if it[0] != 'line':
            continue
        m = re.match(r'^(local_\d+) = (.*);$', it[2])
        if m:
            assigned[m.group(1)] = assigned.get(m.group(1), True) and m.group(2) == CLEARED_COURSES
    for var in [v for v, ok in assigned.items() if ok]:
        pat = re.compile(r'\b%s & 1 << (\d+)\b' % var)
        for k in range(a, b):
            it = out[k]
            if it[0] == 'line':
                new = pat.sub(lambda m: '%s & 1 << %s' % (var, COURSE_BITS.get(int(m.group(1)), m.group(1))), it[2])
                if new != it[2]:
                    out[k] = ('line', it[1], new)


def line_idx(out):
    return [k for k, it in enumerate(out) if it[0] == 'line']


def merge_else_if(out):
    """`} else { if (..) {...} }` -> `} else if (..) {...}`."""
    lines = line_idx(out)
    for n, k in enumerate(lines[:-1]):
        it = out[k]
        if it[2] != '} else {':
            continue
        ind = it[1]
        k2 = lines[n + 1]
        if not (out[k2][1] == ind + 1 and out[k2][2].startswith('if (') and out[k2][2].endswith('{')):
            continue
        close = None
        for k3 in lines[n + 2:]:
            if out[k3][1] == ind:
                close = k3
                break
            if out[k3][1] == ind + 1 and not (out[k3][2] == '}' or out[k3][2].startswith('} else')):
                break
        if close is None or out[close][2] != '}':
            continue
        prev = [k3 for k3 in lines if k2 < k3 < close and out[k3][1] == ind + 1]
        if not prev or out[prev[-1]][2] != '}':
            continue
        out[k] = ('line', ind, '} else ' + out[k2][2])
        del out[close]
        del out[k2]
        for k3 in range(k2, close - 1):
            if out[k3][0] == 'line':
                out[k3] = ('line', out[k3][1] - 1, out[k3][2])
        return True
    return False


CASE = re.compile(r'^(?:\} else )?if \((-?\w+) == (local_\d+)\) \{$')


def make_switch(out):
    """`t = x; if (1 == t) {..} else if (2 == t) {..} else {..}` -> switch."""
    lines = line_idx(out)
    for n, k in enumerate(lines[1:], 1):
        ind, text = out[k][1], out[k][2]
        m = CASE.match(text)
        if not m or text.startswith('}'):
            continue
        var = m.group(2)
        pk = lines[n - 1]
        am = re.match(r'^%s = (.+);$' % var, out[pk][2])
        if not am or out[pk][1] != ind:
            continue
        # walk the chain at this indent
        arms, default, j = [], None, n
        arms.append((m.group(1), k))
        end = None
        for k3 in lines[n + 1:]:
            if out[k3][1] < ind:
                break
            if out[k3][1] != ind:
                continue
            t3 = out[k3][2]
            m3 = CASE.match(t3)
            if m3 and t3.startswith('} else ') and m3.group(2) == var:
                arms.append((m3.group(1), k3))
            elif t3 == '} else {':
                default = k3
            elif t3 == '}':
                end = k3
                break
            else:
                break
        if end is None or len(arms) < 2:
            continue
        # the temporary must not be used anywhere else
        uses = sum(len(re.findall(r'\b%s\b' % var, it[2])) for it in out if it[0] == 'line')
        if uses != len(arms) + 1:
            continue
        new = [('line', ind, 'switch (%s) {' % am.group(1))]
        heads = [a[1] for a in arms] + ([default] if default else []) + [end]
        for a, (val, hk) in enumerate(arms + ([('default', default)] if default else [])):
            nk = heads[a + 1]
            new.append(('line', ind, 'case %s:' % val if val != 'default' else 'default:'))
            body = out[hk + 1:nk]
            new += body
            body_lines = [b for b in body if b[0] == 'line']
            last = body_lines[-1][2] if body_lines else ''
            if not (last.startswith('return') or last == 'end;' or last.startswith('goto')):
                new.append(('line', ind + 1, 'break;'))
        new.append(('line', ind, '}'))
        out[pk:end + 1] = new
        return True
    return False


def drop_empty_then(out):
    """`if (c) {} else {` -> `if (!c) {`."""
    lines = line_idx(out)
    for a, b in zip(lines, lines[1:]):
        ia, ib = out[a], out[b]
        m = re.match(r'^if \((.*)\) \{$', ia[2])
        if m and ib[2] == '} else {' and ib[1] == ia[1]:
            out[a] = ('line', ia[1], 'if (%s) {' % negate_text(m.group(1)))
            del out[b]
            return True
    return False


# The scene's script globals (KeroVM.globals) as the
# stage scripts' CPU AI uses them; the same in every stage. Others print g[N].
SCRIPT_GLOBALS = {
    1: 'aimDistance',          # XZ, origin to aim point
    2: 'aimDistanceFromFrog',
    3: 'aimHeight',
    4: 'overshoot',            # landingDistance - aimDistance
    5: 'landingDistance',      # XZ, origin to the simulated landing
    6: 'likedKind1',           # target kinds the AI scores +80/+60/+40/+20
    7: 'likedKind2',
    8: 'likedKind3',
    9: 'likedKind4',
    10: 'dislikedKind1',       # ... and -20/-40
    11: 'dislikedKind2',
    12: 'preferredDistance',   # 0 for none; up to +40 for an aim point near it
    13: 'targetKind',          # the chosen aim point's target kind
    14: 'bestHumanScore',
    15: 'bestHumanPlayer',
    16: 'aimPointTable',       # the StartTableSearch table of course aim points
}


def global_name(ref):
    """The global a ref of 0x1000 and up names (SCRIPT_GLOBAL)."""
    i = ref - 0x1000
    return 'g_' + SCRIPT_GLOBALS[i] if i in SCRIPT_GLOBALS else 'g[%d]' % i


# Selector multiplexers: each code of these handlers is really its own call.
# (name, takes the second argument)
LEVEL_CMDS = {  # OpQueryShot(code, value): the current shot
    0: ('LandingToAimAngle', False), 1: ('ShotAngle', False), 2: ('ShotSpeed', False),
    3: ('TurnAim', True), 4: ('SetShotAngle', True), 5: ('SetShotSpeed', True),
    6: ('TurnAim', True), 7: ('AddShotAngle', True), 8: ('AddShotSpeed', True),
    9: ('AimDistanceXZ', False), 10: ('AimDistanceFromFrog', False), 11: ('AimHeight', False),
    12: ('LandingDistanceXZ', False), 13: ('LandingDistance', False), 14: ('LandingHeight', False),
    15: ('TargetDistanceXZ', False), 16: ('TargetDistance', False), 17: ('TargetHeight', False),
    18: ('ShotRange', False), 19: ('BeginCpuAim', False), 20: ('EndCpuAim', False),
    21: ('SimulateShot', False), 22: ('SetShotSpeedForRange', True), 23: ('AimElevation', False),
    24: ('SetCpuAimPoint', True), 25: ('PlayerCpuAimPoint', True), 26: ('CpuAimPoint', False),
    27: ('TargetToAimDistanceXZ', False), 28: ('TargetToAimDistance', False), 29: ('TargetToAimHeight', False),
    30: ('SetCpuPowerTarget', True), 31: ('RandomFloat', False), 32: ('SetCpuAccuracy', True),
}
INFIX = {'FloatAdd': '+', 'FloatSub': '-', 'FloatMul': '*', 'FloatDiv': '/', 'IntMul': '*', 'IntDiv': '/'}
CASTS = {'IntToFloat': '(float)', 'FloatToIntCast': '(int)'}


def flag_names(header, prefix):
    """The single-bit `#define PREFIX_NAME value` flags of a header, by bit."""
    names = {}
    for m in re.finditer(r'^#define (%s\w+) (0x[0-9A-Fa-f]+|\d+)\b' % prefix,
                         open(os.path.join(ROOT, header), encoding='utf-8').read(), re.M):
        v = int(m.group(2), 0)
        if v and v & (v - 1) == 0:
            names.setdefault(v, m.group(1))
    return names


ACTOR_FLAGS = flag_names('include/game/Actor.h', 'ACTOR_FLAG_')
TASK_FLAGS = flag_names('include/game/ParticleEmitter.h', 'PARTICLE_TASK_')
# handler: (index of its flags argument, flag names)
FLAG_ARGS = {'SetActorFlags': (1, ACTOR_FLAGS), 'ClearActorFlags': (1, ACTOR_FLAGS),
             'SetTaskFlags': (2, TASK_FLAGS), 'ClearTaskFlags': (2, TASK_FLAGS)}


def enum_names(header, prefix):
    """The `PREFIX_NAME = value` enumerators of a header, by value."""
    names = {}
    for m in re.finditer(r'^\s*(%s\w+) = (\d+)' % prefix, open(os.path.join(ROOT, header), encoding='utf-8').read(), re.M):
        names.setdefault(int(m.group(2)), m.group(1))
    return names


def level_values():
    """GetLevelDataValue(kind, player) by kind: the LevelDataValue enumerator as a
    pseudo-call (LEVEL_VALUE_PLAYER_SCORE -> PlayerScore), and whether that kind
    reads `player` (its case in GetLevelDataValue indexes playerStates[player])."""
    src = open(os.path.join(ROOT, 'src/game/ChampionLevel.c'), encoding='utf-8').read()
    body = src[src.index('s32 GetLevelDataValue('):]
    body = body[:body.index('\n}\n')]
    takes = set()
    for m in re.finditer(r'case (LEVEL_VALUE_\w+):\n(.*?)break;', body, re.S):
        if 'playerStates[player]' in m.group(2):
            takes.add(m.group(1))
    return {v: (''.join(w.capitalize() for w in n[len('LEVEL_VALUE_'):].split('_')), n in takes)
            for v, n in enum_names('include/game/ChampionLevel.h', 'LEVEL_VALUE_').items()}


LEVEL_VALUES = level_values()
SELECTORS = {'QueryShot': LEVEL_CMDS, 'GetLevelDataValue': LEVEL_VALUES}


# handler: (index of its enum argument, enumerator names)
ENUM_ARGS = {'SetFrogEnergy': (0, enum_names('include/game/GameState.h', 'FROG_ENERGY_')),
             'InitFly': (1, enum_names('include/game/Fly.h', 'FLY_KIND_')),
             'ScoreComboEvent': (0, enum_names('include/game/ComboScoreTable.h', 'COMBO_SCORE_')),
             'AllocActor': (0, enum_names('include/game/Actor.h', 'ACTOR_TYPE_')),
             'FindNthChildOfType': (1, enum_names('include/game/Actor.h', 'ACTOR_TYPE_')),
             'BuildParticlePool': (2, enum_names('include/game/ParticlePools.h', 'POOL_BUILD_'))}


# --- script resources -----------------------------------------------------------
# Natives that take an index into the file's resource table (GetKeroResource,
# game/KeroVM.c): handler -> [(k, kind)], the index being the handler's
# stack[-k], so argument len(args) - k. A constant index is printed by the
# name the file's resource table (resource_names) gives it.
POOL_KINDS = {'POOL_BUILD_NOISE': 'NOISE_POOL', 'POOL_BUILD_RIBBON': 'RIBBON_POOL',
              'POOL_BUILD_TRAIL': 'TRAIL_POOL', 'POOL_BUILD_WAVE': 'WAVE_POOL'}
RESOURCE_ARGS = {
    'OpenChoicePopup': [(1, 'CHOICES')],
    'GetScriptResourceEntry': [(2, 'TABLE')],
    'SetAnimationTracks': [(2, 'POS_TRACK'), (1, 'ROT_TRACK')],
    'LoadCurveChannel': [(1, 'CURVE')],
    'QueueLateTimedShapeNode': [(1, 'TEX_ANIM')],
    'QueueEarlyTimedShapeNode': [(1, 'TEX_ANIM')],
    'AddSceneLight': [(1, 'LIGHT')],
    'AllocTaskAndApplySpawnTemplateInline1': [(1, 'PARTICLES')],
    'AllocTaskAndApplySpawnTemplateInlineQuantized1': [(2, 'PACKED_PARTICLES')],
    'AllocTaskAndApplySpawnTemplate': [(2, 'PARTICLES')],
    'AllocTaskWithRateBlockAndSpawnTemplate': [(1, 'PARTICLES')],
    'SpawnTaskWithResolvedOffset': [(1, 'PARTICLES')],
    'SpawnQuadParticleTask': [(2, 'QUAD_PARTICLES')],
    'SpawnAnimatedQuadParticleTask': [(2, 'QUAD_PARTICLES')],
    'BuildParticlePool': [(1, None)],  # kind from its pool kind argument
    'SetIntroCurveTable': [(1, 'INTRO_CURVES')],
    'SelectLevelTransitionCandidates': [(1, 'TRANSITION')],
    'StartTableSearch': [(4, 'SEARCH_TABLE')],
    'InitExplosion': [(4, 'EXPLOSION')],
    'InitSlimy': [(2, 'SLIMY')],
    'InitBlizzardMonster': [(2, 'BLIZZARD_MONSTER')],
    'InitSmushy': [(2, 'SMUSHY')],
    'SpawnCloudElectricity': [(1, 'ELECTRICITY')],
    'SpawnCloudLightning': [(1, 'LIGHTNING')],
    'ApplyCustomizationEntry': [(1, 'CUSTOMIZATION')],
}
RESOURCE_TOKEN = re.compile(r'\bRESOURCE(\d+)_([A-Z_]+)\b')


# the unlock-mask bits, and the courses of the cleared-courses bit set (`1 << bit` in scripts)
UNLOCK_BITS = {v.bit_length() - 1: n for v, n in flag_names('include/game/SaveSlotState.h', 'UNLOCK_MASK_').items()}
COURSE_BITS = enum_names('include/game/WorldHubCourse.h', 'HUB_COURSE_')
BIT_ARGS = {'ApplyUnlockMask': (0, UNLOCK_BITS)}
CLEARED_COURSES = 'GetSaveSlotValue(1)'


# getter: the enumerators its result is compared with in scripts
COMPARE_ENUMS = {
    'GetLastUsedItem': enum_names('include/game/ItemId.h', 'ITEM_'),
    'GetActorType': enum_names('include/game/Actor.h', 'ACTOR_TYPE_'),
    'GetActorPose': enum_names('include/game/ModelExtraData.h', 'MOVEMENT_POSE_'),
    'ActiveFrogKind': enum_names('include/game/FrogKind.h', 'FROG_KIND_'),
    'GetFlyKind': enum_names('include/game/Fly.h', 'FLY_KIND_'),
    'PlayerCharacterKind': enum_names('include/game/Character.h', 'CHARACTER_'),
    'LevelMode': enum_names('include/game/LevelTransitionParams.h', 'LEVEL_MODE_'),
}


def enum_expr(e, names):
    """A constant argument by its enumerator name; any other expression is left alone."""
    if e.kind == 'const' and e.val in names:
        return E(names[e.val], 100)
    return e


MODEL_FLAGS = flag_names('include/game/ModelExtraData.h', 'MODEL_')
# getter: the flags its result is masked with in scripts
BUTTON_FLAGS = flag_names('include/game/AssetTables.h', 'SCRIPT_BUTTON_')
GETTER_FLAGS = {'GetActorFlags': ACTOR_FLAGS, 'GetModelFlags': MODEL_FLAGS,
                'GetMappedPressedButtonValue': BUTTON_FLAGS, 'GetMappedHeldButtonValue': BUTTON_FLAGS}


def bonus_points_expr(e):
    """OpInitBonusBubble's points word: bit 0x8000 marks a multiplier bubble whose low bits are the factor."""
    if e.kind == 'const' and isinstance(e.val, int) and e.val & 0x8000:
        return E('BONUS_BUBBLE_MULTIPLIER | %d' % (e.val & 0x7FFF), 3)
    return e


# handler: (index of the packed argument, how to print it)
PACKED_ARGS = {'InitBonusBubble': (1, bonus_points_expr)}


def flags_expr(e, names):
    """A constant flags mask (`64 | 0x20000000`) by flag name, unnamed bits in hex."""
    if not re.fullmatch(r'(0x[0-9A-Fa-f]+|\d+)( \| (0x[0-9A-Fa-f]+|\d+))*', e.s):
        return e
    v = 0
    for t in e.s.split(' | '):
        v |= int(t, 0)
    parts = []
    for bit in range(32):
        b = 1 << bit
        if v & b:
            parts.append(names.get(b, '0x%X' % b))
    if not parts:
        return e
    return E(' | '.join(parts), PREC['|'] if len(parts) > 1 else 100)


def native_call(name, args):
    """A native call as an expression, with the readability rewrites."""
    if name in INFIX and len(args) == 2:
        o = INFIX[name]
        pr = PREC[o]
        return E('%s %s %s' % (paren(args[0], pr), o, paren(args[1], pr + 1)), pr)
    if name in CASTS and len(args) == 1:
        return E('%s%s' % (CASTS[name], paren(args[0], 11)), 11)
    if name in FLAG_ARGS and len(args) > FLAG_ARGS[name][0]:
        i, names = FLAG_ARGS[name]
        args = args[:i] + [flags_expr(args[i], names)] + args[i + 1:]
    if name in PACKED_ARGS and len(args) > PACKED_ARGS[name][0]:
        i, fn = PACKED_ARGS[name]
        args = args[:i] + [fn(args[i])] + args[i + 1:]
    if name in BIT_ARGS and len(args) > BIT_ARGS[name][0]:
        i, names = BIT_ARGS[name]
        if args[i].kind == 'bit' and args[i].val in names:
            args = args[:i] + [E(names[args[i].val], 100)] + args[i + 1:]
    for k, kind in RESOURCE_ARGS.get(name, ()):
        i = len(args) - k
        if 0 <= i < len(args) and args[i].kind == 'const' and isinstance(args[i].val, int) and args[i].val > 0:
            if kind is None:
                kind = POOL_KINDS.get(ENUM_ARGS[name][1].get(args[2].val), 'POOL') \
                    if args[2].kind == 'const' else 'POOL'
            args = args[:i] + [E('RESOURCE%d_%s' % (args[i].val, kind))] + args[i + 1:]
    if name in ENUM_ARGS and len(args) > ENUM_ARGS[name][0]:
        i, names = ENUM_ARGS[name]
        args = args[:i] + [enum_expr(args[i], names)] + args[i + 1:]
    sel = SELECTORS.get(name)
    if sel and len(args) == 2 and args[0].kind == 'const' and args[0].val in sel:
        n, takes = sel[args[0].val]
        return E('%s(%s)' % (n, args[1] if takes else ''), kind='call')
    return E('%s(%s)' % (name, ', '.join(map(str, args))), kind='call')


# --- animation channel names ------------------------------------------------
# Every .msf model names its animations; include/game/ModelAnim.h has them as
# enums. An actor whose model the script's own code shows (where the local was
# last assigned from) gets its channel numbers printed by name.

ANIM_ENUMS = {
    'frog': enum_names('include/game/ModelAnim.h', 'FROG_ANIM_'),
    'character': enum_names('include/game/ModelAnim.h', 'CHARACTER_ANIM_'),
    'award': enum_names('include/game/ModelAnim.h', 'AWARD_ANIM_'),
    'award_sluggy': enum_names('include/game/ModelAnim.h', 'AWARD_SLUGGY_ANIM_'),
}
ANIM_ENUMS['award_common'] = {k: v for k, v in ANIM_ENUMS['award'].items() if k <= 4}
# native: (position of the actor, position of the channel)
ANIM_CALLS = {'SwitchAnimAndLoop': (0, 1), 'SwitchAnimAndHold': (0, 1), 'SetModelPendingAnim': (0, 1)}
ANIM_GETTERS = ('GetActorAnimIndex',)


def actor_model(expr):
    """Which ANIM_ENUMS set an actor expression's model uses, or None."""
    expr = expr.strip()
    m = re.fullmatch(r'GetResultsCharacterPart\((.*), (\d+)\)', expr)
    if m:
        who = m.group(1)
        if who == '0':
            return 'award_sluggy' if m.group(2) == '0' else None
        if re.fullmatch(r'\d+', who) and int(who) >= 5:  # the item and box props
            return None
        if re.fullmatch(r'\d+', who) or re.search(r'\+ [1-9]\d*$', who):
            return 'award'
        return 'award_common'  # a player or the referee: the channels they share
    if expr == 'ActiveFrog()':
        return 'frog'
    if re.fullmatch(r'ActivePlayerModel\d?\(\)', expr):
        return 'character'
    return None


def anim_value(v, names):
    v = v.strip()
    if not re.fullmatch(r'\d+', v):
        return None
    n = int(v)
    if n & 0x8000:  # a channel of the demo archive's skeleton, not the model's own
        return 'ANIM_INDEX_SECOND_SKELETON | %d' % (n & 0x7FFF)
    return names.get(n)


CHARACTER_MODELS = ('character', 'award', 'award_common', 'award_sluggy')
CHARACTER_NAMES = enum_names('include/game/Character.h', 'CHARACTER_')


def rename_enum_compares(lines, var, names):
    """`var == N`, `var != N` and the cases of `switch (var)` by enumerator name."""
    cmp = re.compile(r'\b%s (==|!=) (\d+)\b' % var)
    switch_indent = None
    for k, l in enumerate(lines):
        if re.match(r'^(\s*)switch \(%s\) \{$' % var, l):
            switch_indent = len(l) - len(l.lstrip())
            continue
        if switch_indent is not None:
            ind = len(l) - len(l.lstrip())
            if ind == switch_indent and l.strip() == '}':
                switch_indent = None
            elif ind == switch_indent:
                cm = re.match(r'^(\s*)case (\d+):$', l)
                if cm and int(cm.group(2)) in names:
                    lines[k] = '%scase %s:' % (cm.group(1), names[int(cm.group(2))])
                continue
        lines[k] = cmp.sub(lambda m: '%s %s %s' % (var, m.group(1), names.get(int(m.group(2)), m.group(2))), l)


def name_anim_channels(texts):
    """Names the channel arguments of the animation natives (and of script
    subroutines that only pass them on) where the actor's model is known."""
    calls = dict(ANIM_CALLS)
    param_model = {}  # (sub, param index) -> model
    for _ in range(3):
        site_models = {}
        new_texts = []
        for text in texts:
            head = text.split('\n', 1)[0]
            fm = re.match(r'(\w+)\((.*)\) \{', head)
            fname = fm.group(1) if fm else None
            params = [p.strip() for p in fm.group(2).split(',')] if fm and fm.group(2) else []
            model = {p: param_model[(fname, i)] for i, p in enumerate(params) if (fname, i) in param_model}
            const_locals = {}  # local -> set of models whose channel it is passed as
            kind_of = {}  # (line, actor) -> its model, for GetModelKind
            kind_locals = set()
            lines = text.split('\n')
            for k, line in enumerate(lines):
                if k == 0:  # the function's own head
                    continue
                for km in re.finditer(r'\bGetModelKind\((\w+)\)', line):
                    kind_of[(k, km.group(1))] = model.get(km.group(1))
                am = re.match(r'^\s*(local_\d+|arg\d+) = (.*);$', line)
                if am:
                    mm = actor_model(am.group(2))
                    if mm:
                        model[am.group(1)] = mm
                    else:
                        model.pop(am.group(1), None)
                    continue

                def sub_call(m):
                    name = m.group(1)
                    args = split_call_args(m.string, m.end())
                    a, c = calls[name]
                    if len(args) <= max(a, c):
                        return None
                    who = args[a].strip()
                    mdl = model.get(who)
                    if name not in ANIM_CALLS:
                        site_models.setdefault((name, a), set()).add(mdl)
                    if mdl is None:
                        return None
                    chan = args[c].strip()
                    if re.fullmatch(r'local_\d+', chan):
                        const_locals.setdefault(chan, set()).add(mdl)
                    return (m.end() + sum(len(x) + 1 for x in args[:c]), args[c], anim_value(chan, ANIM_ENUMS[mdl]))
                edits = []
                for m in re.finditer(r'\b(%s)\(' % '|'.join(map(re.escape, calls)), line):
                    r = sub_call(m)
                    if r and r[2]:
                        edits.append(r)
                for g in ANIM_GETTERS:
                    for m in re.finditer(r'\b%s\((\w+)\) (==|!=) (\d+)\b' % g, line):
                        mdl = model.get(m.group(1))
                        v = anim_value(m.group(3), ANIM_ENUMS[mdl]) if mdl else None
                        if v:
                            edits.append((m.start(3), m.group(3), v))
                for off, old, new in sorted(edits, reverse=True):
                    lead = len(old) - len(old.lstrip())
                    line = line[:off + lead] + new + line[off + lead + len(old.strip()):]
                lines[k] = line
            # GetModelKind of a character (course or results): its Character
            for k, line in enumerate(lines):
                km = re.match(r'^(\s*)(local_\d+) = GetModelKind\((\w+)\);$', line)
                if km and kind_of.get((k, km.group(3))) in CHARACTER_MODELS:
                    kind_locals.add(km.group(2))
            # a local that only carries one model's channel numbers
            for var, mdls in const_locals.items():
                if len(mdls) != 1 or None in mdls:
                    continue
                names = ANIM_ENUMS[next(iter(mdls))]
                uses = [l for l in lines if re.search(r'\b%s\b' % var, l) and not re.match(r'^\s*(%s = |var )' % var, l)]
                cmp = re.compile(r'\b%s (==|!=) (\d+)\b' % var)
                if not all(re.search(r'\b(%s)\([^;]*\b%s\)' % ('|'.join(calls), var), l) or cmp.search(l) for l in uses):
                    continue
                for k, l in enumerate(lines):
                    cm = re.match(r'^(\s*%s = )(\d+);$' % var, l)
                    if cm:
                        v = anim_value(cm.group(2), names)
                        if v:
                            lines[k] = cm.group(1) + v + ';'
                    else:
                        lines[k] = cmp.sub(lambda m: '%s %s %s' % (var, m.group(1), anim_value(m.group(2), names) or m.group(2)), l)
            for var in kind_locals:
                rename_enum_compares(lines, var, CHARACTER_NAMES)
            new_texts.append('\n'.join(lines))
        # subroutines that pass their parameters straight to an animation call
        for text in new_texts:
            head = text.split('\n', 1)[0]
            fm = re.match(r'(sub_\w+)\((.*)\) \{', head)
            if not fm:
                continue
            params = [p.strip() for p in fm.group(2).split(',')] if fm.group(2) else []
            for m in re.finditer(r'\b(%s)\((arg\d+), (arg\d+)\)' % '|'.join(ANIM_CALLS), text):
                if m.group(2) in params and m.group(3) in params:
                    calls[fm.group(1)] = (params.index(m.group(2)), params.index(m.group(3)))
        for (name, a), mdls in site_models.items():
            if len(mdls) == 1 and None not in mdls:
                param_model[(name, a)] = next(iter(mdls))
    return new_texts


# --- per-function decompilation --------------------------------------------

class Func:
    def __init__(self, start, kind, label):
        self.start, self.kind, self.label = start, kind, label
        self.nparams = 0
        self.nlocals = 0


class Decompiler:
    def __init__(self, path):
        self.path = path
        dec = load_blob(path)
        off, size = struct.unpack_from('>II', dec, 0x30)
        blob = dec[off:off + size]
        count = struct.unpack_from('>I', blob, 0)[0]
        self.table = list(struct.unpack_from('>%dI' % count, blob, 4))
        n_off = 4 + count * 4
        total = struct.unpack_from('>I', blob, n_off)[0]
        codes_off = n_off + 4
        n_use = min(total, (len(blob) - codes_off) // 2)
        self.codes = list(struct.unpack_from('>%dh' % n_use, blob, codes_off))
        # LoadKeroScripts: the codes padded to 4 bytes, one u32, then
        # the string table (u32 offsets from its own start, then the text)
        self.str_base = codes_off + ((total + 1) >> 1 << 2) + 4
        self.blob = blob
        self.names = handler_names()

    def string(self, idx):
        try:
            off = struct.unpack_from('>I', self.blob, self.str_base + idx * 4)[0]
            raw = self.blob[self.str_base + off:]
            raw = raw[:raw.index(b'\0')]
            t = raw.decode('cp932')  # the resource table also holds binary records
            if not t or any(ord(c) < 0x20 and c not in '\n\t' for c in t):
                return None
            return t.replace('\\', '\\\\').replace('"', '\\"').replace('\n', '\\n')
        except (struct.error, ValueError, IndexError, UnicodeDecodeError):
            return None

    # instruction helpers
    def size(self, pos):
        op = self.codes[pos]
        if op >= 0x100 or op < 0:
            return 1
        return 1 + LOW_OPS.get(op, ('lin', 0, None))[1]

    def jump_target(self, pos):
        op = self.codes[pos]
        if op in (20, 21, 22):
            return pos + self.codes[pos + 1] + 1
        if op == 19:
            return pos + self.codes[pos + 1]
        return None

    def call_target(self, pos):
        return (self.codes[pos + 1] & 0xFFFF) | ((self.codes[pos + 2] & 0xFFFF) << 16)

    def body(self, start):
        """Positions belonging to a function: reachable from start without
        entering called subroutines (a call falls through)."""
        seen, work = set(), [start]
        n = len(self.codes)
        while work:
            p = work.pop()
            if p in seen or not 0 <= p < n:
                continue
            op = self.codes[p]
            if op < 0 or (op < 0x100 and LOW_OPS.get(op, ('lin',))[0] == 'dead'):
                continue
            seen.add(p)
            if op in (20, 21):
                work += [p + 2, self.jump_target(p)]
            elif op in (19, 22):
                work.append(self.jump_target(p))
            elif op == 24:
                pass  # return / end
            else:
                work.append(p + self.size(p))
        return seen

    def functions(self):
        funcs = {}
        for i, e in enumerate(self.table):
            f = funcs.setdefault(e, Func(e, 'event', 'event_%d' % i))
            f.nparams = 2  # StartKeroEvent's two arguments
        # entry points a script starts as a fiber of its own (StartScript's first argument)
        for r in sorted(getattr(self, 'script_roots', ())):
            if r not in funcs:
                f = funcs[r] = Func(r, 'sub', 'script_%05X' % r)
                f.nparams = 2  # StartScript's two arguments
        # functions nothing reaches; their parameter count is the deepest
        # parameter slot the body reads
        for r in sorted(getattr(self, 'orphan_roots', ())):
            if r not in funcs:
                f = funcs[r] = Func(r, 'sub', 'orphan_%05X' % r)
                slots = [self.codes[p + 1] for p in self.body(r)
                         if self.codes[p] in (27, 50) and p + 1 < len(self.codes)]
                f.nparams = max([-k - 1 for k in slots if k <= -2] + [0])
        # subroutines: every call target in the body of an event or of a subroutine found so far
        argc = {}
        todo = list(funcs)
        seen = set()
        while todo:
            start = todo.pop()
            if start in seen:
                continue
            seen.add(start)
            for p in self.body(start):
                if self.codes[p] == 23 and p + 2 < len(self.codes):
                    t = self.call_target(p)
                    if t not in funcs:
                        funcs[t] = Func(t, 'sub', 'sub_%05X' % t)
                    todo.append(t)
                    # caller drops the arguments after the call
                    q = p + 3
                    if q < len(self.codes) and self.codes[q] == 29:
                        argc[t] = max(argc.get(t, 0), self.codes[q + 1])
                    elif q < len(self.codes) and self.codes[q] == 28:
                        argc[t] = max(argc.get(t, 0), 1)
        for t, n in argc.items():
            funcs[t].nparams = n
        return [funcs[k] for k in sorted(funcs)]

    # --- lifting ----------------------------------------------------------

    def lift(self, f):
        """Symbolically execute each basic block; returns {pos: [stmt]} where
        a stmt is ('s', text) | ('if', cond_expr, target) meaning
        `if (!cond) goto target` | ('goto', target) | ('ret', expr|None)."""
        body = self.body(f.start)
        leaders = {f.start}
        for p in body:
            t = self.jump_target(p)
            if t is not None:
                leaders.add(t)
                leaders.add(p + self.size(p))
        blocks = {}
        for b in sorted(leaders & body):
            stmts, stack = [], []
            pending = None  # last native/script call statement, for OpPushResult
            result = None
            p = b
            while True:
                op = self.codes[p]
                nxt = p + self.size(p)

                def pop():
                    return stack.pop() if stack else E('pop()')

                def emit(s):
                    stmts.append(('s', s))

                if op >= 0x100:
                    name = self.names.get(op, 'op_%03X' % op)
                    top = stack[-1] if stack else None
                    if top is not None and top.kind == 'const' and 0 <= top.val <= len(stack) - 1:
                        n = top.val
                        args = stack[len(stack) - 1 - n:len(stack) - 1]
                        if name in ('ShowMessageNoWait',) and args and args[-1].kind == 'const':
                            s = self.string(args[-1].val)
                            if s is not None:
                                args = args[:-1] + [E('"%s"' % s)]
                        call = native_call(name, args)
                        # the args and the count stay on the stack until the
                        # caller drops them; mark them consumed
                        for i in range(len(stack) - 1 - n, len(stack)):
                            stack[i] = E('_', kind='spent')
                    else:
                        call = E('%s(/* stack: %s */)' % (name, ', '.join(map(str, stack))), kind='call')
                    emit(str(call))
                    pending = (len(stmts) - 1, call)
                elif op == 23:  # script call
                    t = self.call_target(p)
                    q = nxt
                    n = 0
                    if self.codes[q] == 29:
                        n = self.codes[q + 1]
                    elif self.codes[q] == 28:
                        n = 1
                    args = stack[len(stack) - n:] if n <= len(stack) else []
                    call = E('sub_%05X(%s)' % (t, ', '.join(map(str, args))), kind='call')
                    for i in range(len(stack) - n, len(stack)):
                        stack[i] = E('_', kind='spent')
                    emit(str(call))
                    pending = (len(stmts) - 1, call)
                elif op in (0, 42):
                    pass
                elif op == 3 and len(stack) >= 2 and stack[-2].kind == 'const' and stack[-2].val == 0:
                    r = pop()
                    pop()
                    if r.kind == 'const' and not r.s.startswith('-'):
                        stack.append(E('-' + r.s, kind='const', val=-r.val if isinstance(r.val, int) else r.val))
                    else:
                        stack.append(E('-%s' % paren(r, 11), 11))
                elif op == 7 and stack and stack[-1].kind == 'const' and stack[-1].val == 0x7FFFFFFF:
                    pop()
                    stack.append(E('fabsf(%s)' % pop()))  # clearing a float's sign bit
                elif op in BINOPS:
                    r, l = pop(), pop()
                    o = BINOPS[op]
                    if o in ('==', '!=') and r.kind == 'const':
                        for getter, names in COMPARE_ENUMS.items():
                            if l.s.startswith(getter + '(') and r.val in names:
                                r = E(names[r.val], 100)
                    if o == '&':
                        for getter, names in GETTER_FLAGS.items():
                            if l.s.startswith(getter + '('):
                                r = flags_expr(r, names)
                    if o == '&' and r.kind == 'bit':
                        if l.s.startswith('OpGetUnlockMask(') and r.val in UNLOCK_BITS:
                            r = E(UNLOCK_BITS[r.val], 100)
                        elif l.s == CLEARED_COURSES and r.val in COURSE_BITS:
                            r = E('1 << ' + COURSE_BITS[r.val], 8)
                    pr = PREC[o]
                    e = E('%s %s %s' % (paren(l, pr), o, paren(r, pr + 1)), pr)
                    if o == '<<' and l.kind == 'const' and l.val == 1 and r.kind == 'const' and isinstance(r.val, int):
                        e.kind, e.val = 'bit', r.val
                    stack.append(e)
                elif op == 8:
                    stack.append(E('!%s' % paren(pop(), 11), 11))
                elif op == 52:
                    stack.append(E('~%s' % paren(pop(), 11), 11))
                elif op == 9:
                    v = pop()
                    if v.kind == 'const' and v.s.endswith('f'):
                        # the sign bit of a float constant: a negative literal
                        stack.append(E('-' + v.s, kind='const', val=v.val | -0x80000000))
                    else:
                        stack.append(E('%s | HI' % paren(v, 3), 3))
                elif op == 25:
                    stack.append(const(self.codes[p + 1]))
                elif op in (26, 48):
                    v = (self.codes[p + 1] & 0xFFFF) | (self.codes[p + 2] << 16)
                    stack.append(word_const(v))
                elif op == 27:
                    stack.append(E('&' + slot_name(self.codes[p + 1], f.nparams), 11, kind='ref',
                                   val=slot_name(self.codes[p + 1], f.nparams)))
                elif op == 50:
                    stack.append(E(slot_name(self.codes[p + 1], f.nparams)))
                elif op == 49:
                    stack.append(E(global_name(self.codes[p + 1])))
                elif op == 51:
                    stack.append(E('*' + slot_name(self.codes[p + 1], f.nparams), 11))
                elif op == 34:
                    r = pop()
                    stack.append(E(r.val if r.kind == 'ref' else '*' + paren(r, 11)))
                elif op in (35, 33) or op in ASSIGN_OPS:
                    top, below = pop(), pop()
                    ref, val = (below, top) if op != 33 else (top, below)
                    lhs = ref.val if ref.kind == 'ref' else (
                        global_name(ref.val) if ref.kind == 'const' and ref.val >= 0x1000 else '*' + paren(ref, 11))
                    if val.kind == 'call' and pending and stmts and stmts[-1][1] == str(val):
                        stmts.pop()
                    emit('%s %s %s' % (lhs, ASSIGN_OPS.get(op, '='), val))
                elif op == 44:  # push result
                    if pending and pending[0] == len(stmts) - 1:
                        stmts.pop()
                        stack.append(pending[1])
                    else:
                        stack.append(E('result'))
                    pending = None
                elif op == 43:  # result = top
                    result = stack[-1] if stack else E('pop()')
                    if stack:
                        stack[-1] = E(result.s, result.p, kind='spent')
                elif op == 28:
                    v = pop()
                    if v.kind not in ('spent', 'const', 'ref') and v.s != 'result':
                        emit(str(v))
                elif op == 29:
                    for _ in range(self.codes[p + 1]):
                        v = pop()
                        if v.kind not in ('spent', 'const', 'ref'):
                            emit(str(v))
                elif op == 30:
                    a, b2 = pop(), pop()
                    stack += [a, b2]
                elif op == 31:
                    f.nlocals = max(f.nlocals, self.codes[p + 1])
                elif op == 32:
                    stack.clear()
                elif op == 45:
                    r, l = pop(), pop()
                    def s_of(x):
                        s = self.string(x.val) if x.kind == 'const' else None
                        return '"%s"' % s if s is not None else str(x)
                    stack.append(E('streq(%s, %s)' % (s_of(l), s_of(r))))
                elif op == 46:
                    emit('end_event()')
                elif op == 47:
                    v = pop()
                    s = self.string(v.val) if v.kind == 'const' else None
                    emit('ShowMessage(%s)' % ('"%s"' % s if s is not None else v))
                elif op in (20, 21):
                    c = pop()
                    for v in stack:
                        if v.kind not in ('spent',):
                            stmts.append(('s', 'push(%s)' % v))
                    stack.clear()
                    if op == 21:
                        c = E('!%s' % paren(c, 11), 11)
                    stmts.append(('if', c, self.jump_target(p)))
                    blocks[b] = (stmts, p + 2)
                    break
                elif op in (19, 22):
                    for v in stack:
                        if v.kind not in ('spent',):
                            stmts.append(('s', 'push(%s)' % v))
                    stmts.append(('goto', self.jump_target(p)))
                    blocks[b] = (stmts, None)
                    break
                elif op == 24:
                    stmts.append(('ret', result if f.kind == 'sub' else None))
                    blocks[b] = (stmts, None)
                    break
                else:
                    emit('/* low op %d */' % op)
                if nxt in leaders or nxt not in body:
                    for v in stack:
                        if v.kind not in ('spent',):
                            stmts.append(('s', 'push(%s)' % v))
                    blocks[b] = (stmts, nxt if nxt in body else None)
                    break
                p = nxt
        return blocks

    # --- structuring ------------------------------------------------------

    @staticmethod
    def loop_far_exit(blocks, b, j, exit_at, hi):
        """For a do-while over blocks b..j exiting at exit_at: the one block
        past exit_at that the body's early exits jump to, if the code between
        is a fallback only the normal exit runs (nothing else enters it)."""
        if exit_at is None:
            return None
        far = set()
        for x in blocks:
            last = blocks[x][0][-1] if blocks[x][0] else None
            if not last or last[0] not in ('if', 'goto'):
                continue
            t = last[2] if last[0] == 'if' else last[1]
            inside = b <= x <= j
            if inside and t == exit_at:
                return None  # a plain break would have to run the fallback
            if inside and t > exit_at:
                far.add(t)
            elif not inside and exit_at <= t and (not far or t < max(far)) and not exit_at <= x:
                return None  # the fallback is entered from elsewhere
        if len(far) != 1:
            return None
        f = far.pop()
        if f > hi or f not in blocks:
            return None
        fs = blocks[f][0]
        if len(fs) == 1 and fs[0][0] == 'ret':
            return None  # the early exits already print as returns
        for x in blocks:  # nothing outside the loop may jump into the fallback
            last = blocks[x][0][-1] if blocks[x][0] else None
            if last and last[0] in ('if', 'goto') and not b <= x < f:
                t = last[2] if last[0] == 'if' else last[1]
                if exit_at <= t < f:
                    return None
        return f

    def render(self, f):
        blocks = self.lift(f)
        order = sorted(blocks)
        out = []
        labels_needed = set()
        done = set()

        def cond_text(c, negate):
            if negate:
                if c.s.startswith('!') and c.p == 11:
                    inner = c.s[1:]
                    return inner[1:-1] if inner.startswith('(') and inner.endswith(')') else inner
                return '!%s' % paren(c, 11)
            return c.s

        def emit_range(lo, hi, ind, loop=None):
            """Emit blocks with lo <= addr < hi (fallthrough order)."""
            i = 0
            idx = [b for b in order if lo <= b < hi]
            while i < len(idx):
                b = idx[i]
                back = [j for j in idx[i:] if blocks[j][0] and blocks[j][0][-1][0] == 'if'
                        and blocks[j][0][-1][2] == b and j < hi]
                if back and ('dowhile', b) not in done:
                    j = back[-1]
                    c = blocks[j][0][-1][1]
                    exit_at = blocks[j][1]
                    blocks[j][0][-1] = ('cont',)
                    done.add(('dowhile', b))
                    out.append(('label', b))
                    far = self.loop_far_exit(blocks, b, j, exit_at, hi)
                    if far is not None:
                        # Early exits jump past a fallback that only the
                        # normal exit runs: for (;;) with the fallback inside
                        # the loop turns every such exit into a break.
                        out.append(('line', ind, 'for (;;) {'))
                        emit_range(b, exit_at, ind + 1, loop=(b, far))
                        out.append(('line', ind + 1, 'if (%s) {' % cond_text(c, True)))
                        out.append(('line', ind + 2, 'continue;'))
                        out.append(('line', ind + 1, '}'))
                        emit_range(exit_at, far, ind + 1, loop=(b, far))
                        prevl = out[-1] if out and out[-1][0] == 'line' else None
                        if not (prevl and re.match(r'(return\b|end;|goto |break;|continue;)', prevl[2])):
                            out.append(('line', ind + 1, 'break;'))
                        out.append(('line', ind, '}'))
                        rest = [x for x in idx if x >= far]
                        i = idx.index(rest[0]) if rest else len(idx)
                        continue
                    out.append(('line', ind, 'do {'))
                    emit_range(b, exit_at if exit_at is not None else j + 1, ind + 1, loop=(None, exit_at))
                    out.append(('line', ind, '} while (%s);' % cond_text(c, True)))
                    rest = [x for x in idx if exit_at is not None and x >= exit_at]
                    i = idx.index(rest[0]) if rest else len(idx)
                    continue
                stmts, fall = blocks[b]
                out.append(('label', b))
                for st in stmts[:-1] if stmts and stmts[-1][0] in ('if', 'goto', 'ret', 'cont') else stmts:
                    out.append(('line', ind, st[1] + ';'))
                last = stmts[-1] if stmts else None
                if last and last[0] == 'if':
                    c, t = last[1], last[2]
                    then_lo = fall
                    if loop and t == loop[1]:
                        out.append(('line', ind, 'if (%s) break;' % cond_text(c, True)))
                        i += 1
                        continue
                    if t > b and t <= hi and then_lo is not None:
                        then_blocks = [x for x in idx if then_lo <= x < t]
                        tail = blocks[then_blocks[-1]][0][-1] if then_blocks and blocks[then_blocks[-1]][0] else None
                        # while loop: then-part jumps back to this block
                        if tail and tail[0] == 'goto' and tail[1] == b and not [s for s in stmts[:-1]]:
                            out.append(('line', ind, 'while (%s) {' % cond_text(c, False)))
                            blocks[then_blocks[-1]][0][-1] = ('cont',)
                            emit_range(then_lo, t, ind + 1, loop=(b, t))
                            out.append(('line', ind, '}'))
                            i = idx.index(next((x for x in idx if x >= t), idx[-1])) if any(x >= t for x in idx) else len(idx)
                            continue
                        if tail and tail[0] == 'goto' and t < tail[1] <= hi and (loop is None or tail[1] != loop[1]):
                            end = tail[1]
                            blocks[then_blocks[-1]][0][-1] = ('cont',)
                            out.append(('line', ind, 'if (%s) {' % cond_text(c, False)))
                            emit_range(then_lo, t, ind + 1, loop)
                            out.append(('line', ind, '} else {'))
                            emit_range(t, end, ind + 1, loop)
                            out.append(('line', ind, '}'))
                            rest = [x for x in idx if x >= end]
                            i = idx.index(rest[0]) if rest else len(idx)
                            continue
                        out.append(('line', ind, 'if (%s) {' % cond_text(c, False)))
                        emit_range(then_lo, t, ind + 1, loop)
                        out.append(('line', ind, '}'))
                        rest = [x for x in idx if x >= t]
                        i = idx.index(rest[0]) if rest else len(idx)
                        continue
                    labels_needed.add(t)
                    out.append(('line', ind, 'if (%s) goto L%05X;' % (cond_text(c, True), t)))
                elif last and last[0] == 'goto':
                    t = last[1]
                    nxt_b = idx[i + 1] if i + 1 < len(idx) else hi
                    tb = blocks.get(t, ([], None))[0]
                    rv = tb[0][1] if len(tb) == 1 and tb[0][0] == 'ret' and tb[0][1] is not None else None
                    prevl = out[-1] if out and out[-1][0] == 'line' else None
                    if t == nxt_b:
                        pass  # falls through to the next block anyway
                    elif rv is not None and prevl and prevl[2].startswith('%s = ' % rv.s):
                        out[-1] = ('line', prevl[1], 'return ' + prevl[2][len(rv.s) + 3:])
                    elif loop and loop[0] is not None and t == loop[0]:
                        out.append(('line', ind, 'continue;'))
                    elif loop and t == loop[1]:
                        out.append(('line', ind, 'break;'))
                    else:
                        labels_needed.add(t)
                        out.append(('line', ind, 'goto L%05X;' % t))
                elif last and last[0] == 'ret':
                    prevl = out[-1] if out and out[-1][0] == 'line' else None
                    if last[1] is not None and prevl and prevl[2].startswith('%s = ' % last[1].s):
                        out[-1] = ('line', prevl[1], 'return ' + prevl[2][len(last[1].s) + 3:])
                    elif last[1] is not None:
                        out.append(('line', ind, 'return %s;' % last[1]))
                    else:
                        out.append(('line', ind, 'return;' if f.kind == 'sub' else 'end;'))
                i += 1

        emit_range(f.start, 1 << 30, 1)
        missing = set(blocks) - {it[1] for it in out if it[0] == 'label'}
        if missing:
            out.append(('line', 1, '/* not structured: blocks %s */' % ', '.join('L%05X' % m for m in sorted(missing))))
        tidy(out)
        name_getter_locals(out)
        name_course_locals(out)
        params = ', '.join('arg%d' % i for i in range(f.nparams))
        head = '%s(%s) {' % (f.label, params)
        lines = [head]
        text = '\n'.join(it[2] for it in out if it[0] == 'line')
        used = [k for k in range(1, f.nlocals + 1) if re.search(r'\blocal_%d\b' % k, text)]
        if used:
            lines.append('    var %s;' % ', '.join('local_%d' % k for k in used))
        for item in out:
            if item[0] == 'label':
                if item[1] in labels_needed:
                    lines.append('L%05X:' % item[1])
            else:
                lines.append('    ' * item[1] + item[2])
        lines.append('}')
        return '\n'.join(lines)

    def discover(self):
        """Finds every function root: the entry table, then (to a fixed point)
        script starts named by StartScript and the gadget inits' code-index
        arguments, and functions nothing reaches (frame_starts in the spans
        no function covers). An unreached function called from another one
        is that one's subroutine, not a root of its own. Sets script_roots,
        orphan_roots and dead (instruction positions outside every
        function), and returns (funcs, texts)."""
        self.script_roots = set()
        self.orphan_roots = set()
        for _ in range(100):
            funcs = self.functions()
            texts = [self.render(f) for f in funcs]
            found = {int(m) for t in texts for m in re.findall(r'StartScript\((\d+),', t)}
            # Gadget inits whose code-index argument the game later starts with
            # StartKeroFiberAt (the gadget's event messages land there).
            for t in texts:
                for name, pos in CODE_INDEX_ARGS.items():
                    for m in re.finditer(r'\b%s\(' % name, t):
                        args = split_call_args(t, m.end())
                        if len(args) > pos and re.fullmatch(r'\d+', args[pos].strip()):
                            found.add(int(args[pos]))
            starts = {f.start for f in funcs}
            new = {r for r in found if 0 < r < len(self.codes) and r not in starts and r not in self.script_roots}
            if new:
                self.script_roots |= new
                continue
            spans = uncovered_spans(len(self.codes), self.covered(funcs))
            cands = {q for lo, hi in spans for q in frame_starts(self.codes, lo, hi)}
            if not cands:
                break
            called = {self.call_target(p) for c in cands for p in self.body(c)
                      if self.codes[p] == 23 and p + 2 < len(self.codes) and self.call_target(p) != c}
            self.orphan_roots |= (cands - called) or {min(cands)}
        else:
            raise RuntimeError('%s: root discovery did not settle' % self.path)
        self.dead = [q for lo, hi in spans for q in linear_decode(self.codes, lo, hi)]
        return funcs, texts

    def covered(self, funcs):
        """Every code word of the functions' bodies."""
        words = set()
        for f in funcs:
            words |= covered_words(self.codes, self.body(f.start))
        return words

    def decompile(self, out, names=None):
        """Writes the dump; `names` (from name_library) names further
        functions by start address."""
        header, pieces = self.render_all()
        texts = []
        for start, text in pieces:
            if start is not None and names and start in names:
                text = re.sub(r'\b(?:orphan|sub)_%05X\b' % start, names[start], text)
                head, _, rest = text[1:].partition('\n')
                if not head.endswith('// %05X' % start):
                    text = '\n%s  // %05X\n%s' % (head, start, rest)
            if names:
                text = re.sub(r'\b(?:orphan|sub)_([0-9A-F]{5})\b',
                              lambda m: names.get(int(m.group(1), 16), m.group(0)), text)
            texts.append(name_locals(text))
        table, res_names = self.resource_names(texts)
        out.write(header)
        out.write(table)
        for text in texts:
            out.write(RESOURCE_TOKEN.sub(lambda m: res_names[int(m.group(1))], text))

    def resource(self, idx):
        """Resource idx's body words (past its word-count header), or None."""
        try:
            off = struct.unpack_from('>I', self.blob, self.str_base + idx * 4)[0]
            n = struct.unpack_from('>I', self.blob, self.str_base + off)[0]
            if not 0 < n < 0x10000:
                return None
            return self.blob[self.str_base + off + 4:self.str_base + off + 4 + n * 4]
        except struct.error:
            return None

    def resource_names(self, texts):
        """(table comment, {index: name}) for the resources the code passes as
        constants (RESOURCE_ARGS). A resource is named after the function that
        uses it, past a leading verb, and its kind: play_mystery_space_beam's
        wave pool is MYSTERY_SPACE_BEAM_WAVE_POOL. Several of one function's
        resources of one kind get their wave-pool radius (_1M) or a count (_2).
        One no named function uses keeps its kind and index (PARTICLES_57)."""
        uses = {}
        for text in texts:
            m = re.match(r'\n(\w+)\(', text)
            for t in RESOURCE_TOKEN.finditer(text):
                users, kinds = uses.setdefault(int(t.group(1)), ([], []))
                if m and m.group(1) not in users:
                    users.append(m.group(1))
                if t.group(2) not in kinds:
                    kinds.append(t.group(2))
        if not uses:
            return '', {}
        base, detail = {}, {}
        for n, (users, kinds) in sorted(uses.items()):
            kind = kinds[0] if len(kinds) == 1 else 'RESOURCE'
            named = [u for u in users if not re.match(r'(orphan|sub|event|script)_[0-9A-F]+$|event_\d+$', u)]
            detail[n] = ''
            body = self.resource(n)
            if kind == 'WAVE_POOL' and body and len(body) >= 8:
                radius = struct.unpack_from('>f', body, 4)[0]
                detail[n] = '%gM' % round(radius)
            if named:
                user = re.sub(r'^(play|spawn|init|start|show|run|do|attach|make)_', '', named[0]).upper()
                # no repeated kind word: WATER_SPLASH_PARTICLES, not ..._PARTICLES_PARTICLES
                base[n] = user if user.endswith('_' + kind.split('_')[-1]) else '%s_%s' % (user, kind)
            else:
                base[n] = '%s_%d' % (kind, n)
        res_names = {}
        for n in sorted(uses):
            same = [m for m in sorted(uses) if base[m] == base[n]]
            if len(same) == 1:
                res_names[n] = base[n]
            elif len(set(detail[m] for m in same)) == len(same) and detail[n]:
                res_names[n] = '%s_%s' % (base[n], detail[n])
            else:
                res_names[n] = '%s_%d' % (base[n], same.index(n) + 1)
        lines = ['/* script resources the code names (GetKeroResource index: name; users)']
        for n in sorted(uses):
            users = uses[n][0]
            lines.append(' *   %3d  %s%s' % (n, res_names[n], ('; ' + ', '.join(users[:4]) + (', ...' if len(users) > 4 else '')) if users else ''))
        return '\n'.join(lines) + '\n */\n', res_names

    def render_all(self):
        """(header line, [(function start or None, text)]) in address order,
        with the script starts named (name_scripts)."""
        funcs, texts = self.discover()
        texts = name_anim_channels(texts)
        n = len(self.codes)
        emitted = self.covered(funcs) | covered_words(self.codes, self.dead)
        header = ('// %s: %d events, %d subroutines (%d script starts, %d orphan functions);'
                  ' %d code words, %d emitted (%d unreachable) (tools/kerovm_decompile.py)\n'
                  % (os.path.basename(self.path), sum(f.kind == 'event' for f in funcs),
                     sum(f.kind == 'sub' for f in funcs), len(self.script_roots),
                     len(self.orphan_roots), n, len(emitted & set(range(n))),
                     len(covered_words(self.codes, self.dead))))
        # the unreachable words, as disassembly runs placed by address
        high = load_high_op_names(os.path.join(ROOT, 'src/game/KeroNativeTable.c'))
        runs = []
        for q in self.dead:
            if runs and runs[-1][-1] + len(covered_words(self.codes, [runs[-1][-1]])) == q:
                runs[-1].append(q)
            else:
                runs.append([q])
        script_names = name_scripts(texts, self.script_roots, self.path)
        labels = {f.start: f.label for f in funcs}
        ai_users = cpu_ai_users([name_code_refs(t, labels) for t in texts])
        # the CPU players' AI scripts, named for it: cpu_ai_N for event N
        ai_names = {l: re.sub(r'^event_', 'cpu_ai_', l) if l.startswith('event_') else 'cpu_ai_' + l for l in ai_users}
        items = [(f.start, 1, f, t) for f, t in zip(funcs, texts)]
        items += [(r[0], 0, None, r) for r in runs]
        pieces = []
        for _, _, f, text in sorted(items, key=lambda it: it[:2]):
            if f is None:
                pieces.append((None, '\n/* unreachable:\n%s\n*/\n' % '\n'.join(format_insn(self.codes, q, high) for q in text)))
                continue
            text = re.sub(r'StartScript\((\d+),', lambda m: ('StartScript(script_%05X,' % int(m.group(1))) if int(m.group(1)) in self.script_roots else m.group(0), text)
            for name, pos in CODE_INDEX_ARGS.items():
                text = rename_code_index_args(text, name, pos, self.script_roots)
            text = name_code_refs(text, labels)
            if ai_names:
                text = re.sub(r'\b(%s)\b' % '|'.join(map(re.escape, ai_names)), lambda m: ai_names[m.group(1)], text)
            text = re.sub(r'\bscript_([0-9A-F]{5})\b', lambda m: script_names.get(int(m.group(1), 16), m.group(0)), text)
            if f.start in script_names:
                head, _, rest = text.partition('\n')
                text = '%s  // %05X\n%s' % (head, f.start, rest)
            pieces.append((f.start, '\n' + text + '\n'))
        return header, pieces


# --- script names -------------------------------------------------------------
# A script start (StartScript, or a gimmick init's code-index argument) has
# no name of its own; name_scripts() names it after what starts it:
#   - a character's reaction (voice line + face textures), started from a
#     `case CHARACTER_X:` for one reaction animation:
#     `goal_<character>_<animation>_reaction` (a course's, when the frog
#     reaches the goal) or `results_...` (an award file's), with
#     `_models_2_3` when it runs on the second and third models of a
#     multi-model character;
#   - a gimmick's event handler (the code index given to Init<Gimmick>):
#     `<gimmick>_events`, or `<gimmick>_<actor>_events` (the actor ids its
#     init calls name) when a stage has several, `<gimmick>_<N>_events`
#     (address order) when those ids are not constants.
# SCRIPT_NAMES names the few starts no rule covers, per file.
SCRIPT_NAMES = {
    # the post-match cutscenes after a Champion rival is beaten: the
    # winner (always Scooter) blinks while the scene plays
    ('award', 'ct_award', 'fr_award', 'ic_award', 'sp_award'): {0x1581: 'scooter_blink_loop'},
}
REACTION_ANIM = r'((?:CHARACTER|AWARD)_ANIM_\w+)'


# Verbs dropped from a native's name when a local is named after it.
LOCAL_NAME_VERBS = ('Get', 'Alloc', 'Find', 'Init', 'Spawn', 'Read')
# Natives whose result is better named for what it holds.
LOCAL_NAMES = {'ScoreComboEvent': 'Points', 'FindNthChildOfType': 'Child'}
LOCAL_NAME_WORDS = {'if', 'else', 'while', 'for', 'do', 'switch', 'case', 'return', 'var', 'end', 'break', 'continue'}


def whole_call(expr):
    """True when expr is one call and nothing after it."""
    depth = 0
    for i, ch in enumerate(expr):
        if ch == '(':
            depth += 1
        elif ch == ')':
            depth -= 1
            if depth == 0:
                return i == len(expr) - 1
    return False


def name_locals(text):
    """Presentation pass over one rendered function: a local whose every
    assignment is a plain `local_N = Native(...)` of one native (and that
    nothing else modifies) is named after that native (`LevelMode()` ->
    `level_mode`), and a local first set by a statement at the top level of
    the body is declared there (`var level_mode = LevelMode();`)."""
    lines = text.split('\n')
    vk = next((k for k, l in enumerate(lines) if re.match(r'^    var local_\d+(, local_\d+)*;$', l)), None)
    if vk is None:
        return text
    locals_ = lines[vk].strip()[4:-1].split(', ')
    body = '\n'.join(lines[vk + 1:])
    taken = set(re.findall(r'\b[A-Za-z_]\w*\b', text))
    rename = {}
    for v in locals_:
        calls = set()
        ok = True
        for m in re.finditer(r'^\s*%s (\S*)= (.*);$' % v, body, re.M):
            if not m.group(1) and m.group(2) == '0':
                continue  # cleared (a failed allocation, a reset handle)
            cm = re.match(r'^([A-Z]\w*)\(', m.group(2))
            if m.group(1) or not cm or not whole_call(m.group(2)):
                ok = False
                break
            calls.add(cm.group(1))
        if not ok or len(calls) != 1 or re.search(r'\b%s (?:\+\+|--)|(?:\+\+|--)%s\b' % (v, v), body):
            continue
        call = calls.pop()
        if call in LOCAL_NAMES:
            call = LOCAL_NAMES[call]
        for verb in LOCAL_NAME_VERBS:
            if call.startswith(verb) and call[len(verb):][:1].isupper():
                call = call[len(verb):]
                break
        base = snake_case(call)
        name, n = base, 1
        while name in taken or name in LOCAL_NAME_WORDS:
            n += 1
            name = '%s_%d' % (base, n)
        taken.add(name)
        rename[v] = name
    out = lines[:vk + 1] + [re.sub(r'\blocal_\d+\b', lambda m: rename.get(m.group(0), m.group(0)), l)
                        for l in lines[vk + 1:]]
    names = [rename.get(v, v) for v in locals_]
    # declare at the first assignment when that is a top-level statement
    keep = []
    first = {}
    for k in range(vk + 1, len(out)):
        if re.match(r'^L[0-9A-F]{5}:$', out[k]):
            break
        for v in names:
            if v not in first and re.search(r'\b%s\b' % re.escape(v), out[k]):
                first[v] = k
    for v in names:
        k = first.get(v)
        m = re.match(r'^    %s = (.*);$' % re.escape(v), out[k]) if k is not None else None
        if m and not re.search(r'\b%s\b' % re.escape(v), m.group(1)):
            out[k] = '    var %s = %s;' % (v, m.group(1))
        else:
            keep.append(v)
    if keep:
        out[vk] = '    var %s;' % ', '.join(keep)
    else:
        del out[vk]
    return '\n'.join(out)


def snake_case(name):
    return re.sub(r'(?<=[a-z0-9])(?=[A-Z])', '_', name).lower()


def block_context(lines, k):
    """The (index, stripped text) of each line that opens a block around
    line k, innermost first: `if`/`else`/`case`/`switch` lines."""
    out = []
    cur = len(lines[k]) - len(lines[k].lstrip())
    for j in range(k - 1, -1, -1):
        l = lines[j]
        if not l.strip():
            continue
        ind = len(l) - len(l.lstrip())
        if ind == 0:
            break
        if ind < cur:
            out.append((j, l.strip()))
            cur = ind
    return out


def chain_anim(lines, j, func_text):
    """The reaction animation of the if/else-if branch opened at line j:
    the one it tests, or for the final `else` the one animation the
    function assigns that no branch tests."""
    t = lines[j].strip()
    m = re.match(r'^(?:\} else )?if \((\w+) == %s\) \{$' % REACTION_ANIM, t)
    if m:
        return m.group(2)
    if t != '} else {':
        return None
    ind = len(lines[j]) - len(lines[j].lstrip())
    tested, var = set(), None
    for q in range(j - 1, -1, -1):
        l = lines[q]
        if len(l) - len(l.lstrip()) != ind:
            continue
        m = re.match(r'^(?:\} else )?if \((\w+) == %s\) \{$' % REACTION_ANIM, l.strip())
        if not m:
            return None
        if var not in (None, m.group(1)):
            return None
        var = m.group(1)
        tested.add(m.group(2))
        if not l.strip().startswith('}'):
            break
    left = set(re.findall(r'\b%s = %s;' % (var, REACTION_ANIM), func_text)) - tested
    return left.pop() if len(left) == 1 else None


def reaction_name(lines, k, func_text):
    """`{goal,results}_<character>_<animation>_reaction` for the StartScript
    at line k, or None."""
    ctx = block_context(lines, k)
    case = next(((j, t) for j, t in ctx if re.match(r'^case CHARACTER_\w+:$', t)), None)
    if case is None:
        return None
    char = re.match(r'^case CHARACTER_(\w+):$', case[1]).group(1).lower()
    anim = None
    for j, t in ctx:
        if j < case[0]:
            anim = chain_anim(lines, j, func_text)
            if anim:
                break
    if anim is None:
        # the animation the case (or the code before its switch) starts
        cind = len(lines[case[0]]) - len(lines[case[0]].lstrip())
        pat = re.compile(r'\bSwitchAnimAndLoop\(\w+, %s\);' % REACTION_ANIM)
        for q in range(k - 1, case[0], -1):
            m = pat.search(lines[q])
            if m:
                anim = m.group(1)
                break
        else:
            q = case[0] - 1
            while q >= 0 and not (len(lines[q]) - len(lines[q].lstrip()) == cind and lines[q].strip().startswith('switch (')):
                q -= 1
            for q in range(q - 1, -1, -1):
                l = lines[q]
                if l.strip() and len(l) - len(l.lstrip()) < cind:
                    break
                m = pat.search(l) if len(l) - len(l.lstrip()) == cind else None
                if m:
                    anim = m.group(1)
                    break
    if anim is None:
        return None
    # a course's reactions play when the frog reaches the goal; the award
    # files' on the results screen
    where = 'goal' if anim.startswith('CHARACTER_') else 'results'
    anim = re.sub(r'^(?:CHARACTER|AWARD)_ANIM_', '', anim).lower()
    name = '%s_%s_%s_reaction' % (where, char, anim)
    model = split_call_args(lines[k], lines[k].index('StartScript(') + len('StartScript('))[1].strip()
    if re.search(r'\b%s = ActivePlayerModel[23]\(\);' % re.escape(model), func_text):
        name += '_models_2_3'
    return name


def name_scripts(texts, roots, path):
    """Script start address -> name (see SCRIPT_NAMES), for the roots the
    rules name."""
    votes = {}
    for text in texts:
        lines = text.split('\n')
        for k, l in enumerate(lines):
            m = re.search(r'\bStartScript\((\d+),', l)
            if m and int(m.group(1)) in roots:
                n = reaction_name(lines, k, text)
                if n:
                    votes.setdefault(int(m.group(1)), []).append(n)
    names = {r: max(set(v), key=v.count) for r, v in votes.items()}
    # gimmick event handlers
    gimmicks = {}
    for text in texts:
        for name, pos in CODE_INDEX_ARGS.items():
            for m in re.finditer(r'\b%s\(' % name, text):
                args = split_call_args(text, m.end())
                if len(args) > pos and re.fullmatch(r'\s*\d+\s*', args[pos]) and int(args[pos]) in roots:
                    am = re.fullmatch(r'\s*GetActor\((\d+)\)\s*', args[0])
                    by = gimmicks.setdefault(CODE_INDEX_GIMMICK.get(name) or snake_case(name[len('Init'):]), {})
                    ids = by.setdefault(int(args[pos]), [])
                    ids.append(int(am.group(1)) if am else None)
    for g, by in gimmicks.items():
        if len(by) == 1:
            names[next(iter(by))] = '%s_events' % g
            continue
        literal = all(None not in ids for ids in by.values())
        for n, r in enumerate(sorted(by), 1):
            if literal:
                ids = list(dict.fromkeys(by[r]))
                names[r] = '%s_%s_events' % (g, '_'.join(map(str, ids)))
            else:
                names[r] = '%s_%d_events' % (g, n)
    base = os.path.splitext(os.path.basename(path))[0]
    for files, table in SCRIPT_NAMES.items():
        if base in files:
            names.update({r: n for r, n in table.items() if r in roots})
    # two starts with one name keep it apart by address order
    seen = {}
    for r in sorted(names):
        seen.setdefault(names[r], []).append(r)
    for n, rs in seen.items():
        if len(rs) > 1:
            for i, r in enumerate(rs, 1):
                names[r] = '%s_%d' % (n, i)
    return names



# --- library function names ---------------------------------------------------
# Every stage file carries the same libraries of script functions, most of
# them unused in any one file (the orphan_ functions). name_library() names
# a function after what it is:
#   - a library copy of a function another file names (a reaction script):
#     the stage files' function lists are aligned (difflib) and an orphan
#     takes the name of the function it lines up with; one that lines up
#     with no named one but has the body of a named reaction takes that
#     reaction's name, with the character and the goal_/results_ set of the
#     named reaction just before it;
#   - a course library helper named in LIBRARY_NAMES (read by hand);
#   - a gimmick's "seen" helper (in solo and Champion play, ORs one placed
#     instance's bit into SaveSlotData.gimmickSeen[index] and unlocks the
#     gimmick's Bottle Cap once all are set): `mark_<gimmick>_seen`, by
#     index (docs/bottle_caps.md).
GIMMICK_SEEN = ['slimy', 'tiny_tee', 'salamander', 'black_hole', 'frog_launcher',
                'blizzard_monster', 'chomp', 'woolly', 'frozo', 'bomb', 'dino_bird',
                'flying_whale', 'smushy', 'clod', 'bubble_ghost', 'bubble_tower', 'cloud']
GENERIC = re.compile(r'^(?:orphan|sub|event|cpu_ai|script)_')
# Course library helpers named by reading them, by their address in city1.db
# (alignment carries the names to every other file's copy).
# Each name comes from the helper's body and its call sites in the courses
# that use it.
LIBRARY_NAMES = {
    0x00001: 'attach_blizzard_monster_effect',  # after each InitBlizzardMonster (ice2)
    0x00114: 'play_smushy_burst_effect',        # smushy_events (fire4)
    0x00292: 'attach_cloud_effect',             # after InitCloud: hum + particles
    # Woolly (SpawnMammothEvent) and Frozo, the press-A timing gimmicks: the
    # effect, then their timing events start, pulse and stop it
    0x0035F: 'attach_timing_gimmick_effect',
    0x004ED: 'pulse_timing_gimmick_effect',
    0x00524: 'start_timing_gimmick_effect',
    0x00568: 'stop_timing_gimmick_effect',
    0x00670: 'attach_clod_effect',              # on the Clods (fire3)
    0x006F7: 'burst_clod_effect',               # the Clods' events (fire3)
    0x0073E: 'init_mystery_space_effect',       # after the InitMysterySpace calls
    0x007C5: 'play_mystery_space_beam',         # (space, GetMysterySpaceRadius(space)): the light cylinder
    0x00848: 'play_mystery_space_effect',       # a Mystery Space's event, step 2
    0x009BD: 'attach_gold_fly_effect',          # particle tasks 26-28 on a gold fly
    0x00A85: 'attach_poison_fly_effect',        # particle tasks 29-30 on a poison fly
    0x00B29: 'make_ufo_front_effect',           # InitUfo -> SetUfoFrontEffect (space3)
    0x00DD3: 'attach_launch_pad_effect',        # after each InitLaunchPad (city5)
    0x00E48: 'play_meteor_crater_explosion',    # InitExplosion on GetMeteorCraterMeteor
    0x00F79: 'play_meteor_crater_trail',        # by GetMeteorCraterSize
    0x01009: 'play_water_splash_particles',     # after StartWaterSplash (green3/4)
    0x011D4: 'init_random_fly',                 # InitFly(FLY_KIND_RANDOM) + the kind's effect
    0x0121C: 'hide_child_effects',              # every particle child of an actor (an eaten fly's)
    0x01261: 'set_frog_launcher_aim_arcs',      # before InitFrogLauncher (city3)
    0x013A5: 'set_frog_launcher_aim_arc_actors',
    0x0140F: 'init_spin_switch_config',
    0x01429: 'set_chomp_timed_phases',          # before InitChomp (fire1)
    0x0154D: 'set_bubble_ghost_timed_logs',     # ends in SetBubbleGhostTimes (fire1)
    0x0163F: 'set_black_hole_idle_frames',      # before InitBlackHolePair (space2/3)
    0x079DA: 'find_leading_human',              # sets g_bestHumanScore/Player (CPU AI)
    # CPU aiming: g_aimPointTable search, shot tuning by simulation
    0x07A40: 'finish_cpu_aim',                  # aim at a table point (or the aim target), EndCpuAim
    0x07AAB: 'aim_point_actor_usable',
    0x07AFE: 'target_kind_score',               # liked/disliked kinds; sets g_targetKind
    0x07BC8: 'preferred_distance_score',
    0x07C12: 'pick_best_aim_point',
    0x07D0A: 'pick_farthest_aim_point',
    0x07DCC: 'pick_nearest_aim_point',
    0x07E89: 'pick_aim_point_nearest_target',
    0x07F55: 'try_direct_shot',
    0x07FDB: 'can_reach_aim_point',             # tunes, then restores angle and speed
    0x080AB: 'tune_shot_to_aim',
    0x08142: 'refine_shot_speed',
    0x082C7: 'refine_shot_speed_quick',
    0x083F4: 'turn_aim_toward_landing',
    0x0841C: 'lower_angle_for_distance',
    0x084DD: 'lower_angle_to_fit',
    0x0856D: 'lower_angle_until_short',
    0x085E3: 'lower_angle_while_improving',
}
# A score helper (ScoreComboEvent(e, ...) + number popup + AddToScore) is
# `score_<event>` for the ComboScoreEvent enumerators (ComboScoreTable.h),
# `score_combo_<n>` for the other entries.
LIBRARY_SEED = 'city1'


def function_key(text):
    """A function's body with its own addresses taken out, for comparing
    copies across files."""
    body = text.strip('\n').split('\n', 1)[1] if '\n' in text.strip('\n') else ''
    body = re.sub(r'\b(?:sub|orphan|script)_[0-9A-F]{5}\b', 'F', body)
    return re.sub(r'\bL[0-9A-F]{5}\b', 'L', body)


def rule_name(text):
    """The name a function's body alone gives it, or None."""
    m = re.search(r'\bScoreComboEvent\((\d+|COMBO_SCORE_\w+), (?:arg\d|\d+)\);', text)
    if m:
        e = m.group(1)
        event = 'combo_' + e if e.isdigit() else e[len('COMBO_SCORE_'):].lower()
    if m and 'AddToScore(' in text and 'SpawnNumberPopup(' in text and text.count('\n') < 16:
        return 'score_%s' % event
    if m and 'AddToScore(' in text and text.count('\n') < 8:
        return 'score_%s_without_popup' % event
    m = re.search(r'\bLevelMode\(\);\n(?:.*\n){0,2}?\s*(?:if \(arg0 < 15\) \{\n\s*)?SetGimmickSeenBits\((\d+), 1 << arg0\);', text)
    if m and int(m.group(1)) < len(GIMMICK_SEEN):
        return 'mark_%s_seen' % GIMMICK_SEEN[int(m.group(1))]
    if ('while (!IsScreenMessageFinished())' in text and 'GetMappedPressedButtonValue()' in text
            and 'return 0;' in text and text.count('\n') < 26):
        return 'wait_for_message_and_confirm'       # 1 on A, 0 when arg0 frames pass
    m = re.match(r'\s*orphan_\w+\(arg0, arg1\) \{\n(?:\s*var .*\n)?(?:.*\n){0,2}?\s*Pause(\w+)\(arg0\);\n', text)
    if m and 'Resume%s(arg0);' % m.group(1) in text:
        return 'unused_%s_events' % snake_case(m.group(1))
    m = re.fullmatch(r'\s*\w+\([^)]*\) \{\n\s*(\w+)\((.*)\);\n\s*return;\n\}\s*', text)
    if m and m.group(1) == 'StartSceneViewDuel':
        return DUEL_VIEW_WRAPPERS.get(m.group(2))
    if m and m.group(1) == 'SetMysterySpaceBobMode':
        # both modes bob the balloon; mode 1 also draws its string
        return {'arg0, 1': 'bob_mystery_space_on_string', 'arg0, 2': 'bob_mystery_space'}.get(m.group(2))
    return None


# Wrappers whose whole body is one StartSceneViewDuel call. A keep-view flag
# of 0 cuts the camera to the new framing, 1 eases it there; "reverse"
# swaps the target and partner.
DUEL_VIEW_WRAPPERS = {
    'arg0, arg1, arg2, arg3, arg4, arg5, arg6, 0': 'cut_to_duel_view',
    'arg0, arg1, arg2, arg3, arg4, arg5, arg6, 1': 'ease_to_duel_view',
    'arg0, arg1, arg2, arg3, arg4, 0, arg5, 1': 'ease_to_duel_view_no_lift',
    'arg1, arg0, arg2, arg3, arg4, arg5, arg6, 0': 'cut_to_reverse_duel_view',
    'arg1, arg0, arg2, arg3, arg4 + 0.5f, arg5, arg6, 0': 'cut_to_raised_reverse_duel_view',
}


def reaction_parts(name):
    """(set, character, rest) of a reaction name, or None."""
    m = re.match(r'^(goal|results)_(.+?)_((?:very_)?(?:happy|good|bad)_reaction(?:_models_2_3)?)$', name)
    return m.groups() if m else None


REACTION_ANIMS = ['very_happy', 'happy', 'good', 'bad', 'very_bad']


def reaction_voice(text):
    """The voice id offset a reaction plays, or None."""
    m = re.search(r'\b(?:PlayUISound|StartSfx)\(arg\d \+ (\d+)', text)
    return int(m.group(1)) if m else None


def name_library(files):
    """files: {file: [(start, text)]} (render_all's functions). Returns
    {file: {start: name}} for the generic functions this names."""
    import difflib
    from collections import Counter
    seqs = {}
    for f, pieces in files.items():
        seqs[f] = [(st, t.strip('\n').split('(', 1)[0], function_key(t), t) for st, t in pieces if st is not None]
    out = {f: {} for f in files}
    for f, seq in seqs.items():
        for st, label, key, text in seq:
            n = rule_name(text) if label.startswith(('orphan_', 'sub_')) else None
            if n:
                out[f][st] = n
        if os.path.splitext(os.path.basename(f))[0] == LIBRARY_SEED:
            for st, label, _, _ in seq:
                if st in LIBRARY_NAMES and GENERIC.match(label):
                    out[f][st] = LIBRARY_NAMES[st]
    # alignment votes: orphans take the names of named functions they line
    # up with, and so do subroutines of the named library helpers
    keyid = {}
    ids = {f: [keyid.setdefault(k, len(keyid)) for _, _, k, _ in seq] for f, seq in seqs.items()}
    eff = {f: [out[f].get(st, l) for st, l, _, _ in seq] for f, seq in seqs.items()}
    helpers = set(LIBRARY_NAMES.values())
    named_files = [f for f in seqs if any(not GENERIC.match(l) for l in eff[f])]
    for f, seq in seqs.items():
        votes = {}
        for g in named_files:
            if g == f:
                continue
            sm = difflib.SequenceMatcher(None, ids[f], ids[g], autojunk=False)
            for a, b, size in sm.get_matching_blocks():
                for i in range(size):
                    st, label = seq[a + i][:2]
                    other = eff[g][b + i]
                    if st in out[f] or GENERIC.match(other):
                        continue
                    if label.startswith('orphan_') or (label.startswith('sub_') and other in helpers):
                        votes.setdefault(st, Counter())[other] += 1
        for st, c in votes.items():
            out[f][st] = c.most_common(1)[0][0]
    # body twins of named reactions, placed by the reaction before them
    twins = {}
    for f, seq in seqs.items():
        for st, label, key, _ in seq:
            if reaction_parts(label):
                twins.setdefault(key, set()).add(label)
    for f, seq in seqs.items():
        prev = None
        for st, label, key, _ in seq:
            name = out[f].get(st, label)
            parts = reaction_parts(name)
            if parts:
                prev = parts
                continue
            if not label.startswith('orphan_') or key not in twins or prev is None:
                continue
            cands = {reaction_parts(n)[1:] for n in twins[key]}
            pick = [c for c in cands if c[0] == prev[1]] or (list(cands) if len(cands) == 1 else [])
            if len(pick) == 1:
                out[f][st] = '%s_%s_%s' % (prev[0], pick[0][0], pick[0][1])
                prev = (prev[0],) + pick[0]
    # the rest, by voice line: a reaction's voice is its character's first
    # voice id plus the animation's place in REACTION_ANIMS, so a reaction
    # next to one of the same character's is the animation beside it
    for f, seq in seqs.items():
        voices = {}
        for st, label, _, text in seq:
            parts = reaction_parts(out[f].get(st, label))
            v = reaction_voice(text)
            if parts and v is not None:
                voices.setdefault(parts[1], set()).add(v)
        used = {out[f].get(st, label) for st, label, _, _ in seq}
        names = [out[f].get(st, label) for st, label, _, _ in seq]
        changed = True
        while changed:
            changed = False
            for k, (st, label, _, text) in enumerate(seq):
                v = reaction_voice(text)
                if not label.startswith('orphan_') or st in out[f] or v is None or 'end_event();' not in text:
                    continue
                for j, step in ((k - 1, 1), (k + 1, -1)):
                    parts = reaction_parts(names[j]) if 0 <= j < len(seq) else None
                    if not parts or parts[2].endswith('_models_2_3'):
                        continue
                    vs = voices.get(parts[1], ())
                    anim = parts[2][:-len('_reaction')]
                    i = REACTION_ANIMS.index(anim) + step
                    if not vs or not min(vs) - 1 <= v <= max(vs) + 1 or not 0 <= i < len(REACTION_ANIMS):
                        continue
                    n = '%s_%s_%s_reaction' % (parts[0], parts[1], REACTION_ANIMS[i])
                    if n not in used:
                        out[f][st] = names[k] = n
                        used.add(n)
                        changed = True
                        break
    # a name used twice in one file keeps its copies apart by address order
    for f, seq in seqs.items():
        seen = {}
        for st, label, _, _ in seq:
            seen.setdefault(out[f].get(st, label), []).append(st)
        for n, sts in seen.items():
            if len(sts) > 1 and not GENERIC.match(n):
                for i, st in enumerate(sts, 1):
                    if st in out[f]:
                        out[f][st] = '%s_%d' % (n, i)
    return out


# Natives that store a code index the game starts later, by the 0-based
# position of that argument: printed as the function there.
CODE_REF_ARGS = {'SetCpuAiScript': 1}


def name_code_refs(text, labels):
    """A code index passed to a CODE_REF_ARGS native, directly or through a
    local that only carries code indices, by the label of the function at it."""
    out = []
    for func in re.split(r'(?m)^(?=\S.*\) \{$)', text):
        lines = func.split('\n')
        carriers = set()
        for k, line in enumerate(lines):
            for name, pos in CODE_REF_ARGS.items():
                for m in re.finditer(r'\b%s\(' % name, line):
                    args = split_call_args(line, m.end())
                    if len(args) <= pos:
                        continue
                    a = args[pos].strip()
                    if re.fullmatch(r'\d+', a) and int(a) in labels:
                        off = m.end() + sum(len(x) + 1 for x in args[:pos])
                        lead = len(args[pos]) - len(args[pos].lstrip())
                        line = line[:off + lead] + labels[int(a)] + line[off + lead + len(a):]
                    elif re.fullmatch(r'local_\d+', a):
                        carriers.add(a)
            lines[k] = line
        for var in carriers:
            uses = [l for l in lines if re.search(r'\b%s\b' % var, l) and not re.match(r'^\s*(%s = |var )' % var, l)]
            if not all(re.search(r'\b(%s)\([^;]*\b%s\)' % ('|'.join(CODE_REF_ARGS), var), l) for l in uses):
                continue
            for k, l in enumerate(lines):
                cm = re.match(r'^(\s*%s = )(\d+);$' % var, l)
                if cm and int(cm.group(2)) in labels:
                    lines[k] = cm.group(1) + labels[int(cm.group(2))] + ';'
        out.append('\n'.join(lines))
    return ''.join(out)


def cpu_ai_users(texts):
    """label -> the characters (or 'any') whose CPU AI script it is, from the
    code indices given to SetCpuAiScript: a local set in a `case CHARACTER_X:`
    of a switch counts for those characters."""
    users = {}
    for text in texts:
        lines = text.split('\n')
        carriers = set(re.findall(r'\bSetCpuAiScript\([^;]*?, (local_\d+)\)', text))
        for m in re.finditer(r'\bSetCpuAiScript\([^;]*?, ((?:event|sub|script|orphan)_\w+)\)', text):
            users.setdefault(m.group(1), set()).add('any character')
        for k, l in enumerate(lines):
            am = re.match(r'^(\s*)(local_\d+) = ((?:event|sub|script|orphan)_\w+);$', l)
            if not am or am.group(2) not in carriers:
                continue
            ind = len(am.group(1))
            chars = []
            j = k - 1
            while j >= 0 and (len(lines[j]) - len(lines[j].lstrip()) >= ind or not lines[j].strip()):
                j -= 1
            while j >= 0 and re.match(r'^\s*case (CHARACTER_\w+):$', lines[j]):
                chars.append(re.match(r'^\s*case (CHARACTER_\w+):$', lines[j]).group(1))
                j -= 1
            users.setdefault(am.group(3), set()).update(chars or ['any character'])
    order = enum_names('include/game/Character.h', 'CHARACTER_')
    rank = {v: k for k, v in order.items()}
    return {k: sorted(v, key=lambda c: rank.get(c, 99)) for k, v in users.items()}


# Natives that take a code index (a script entry the game starts later with
# StartKeroFiberAt), by the 0-based position of that argument.
CODE_INDEX_ARGS = {
    'InitCloud': 1,
    'InitBlizzardMonster': 2,
    'InitFrogTeleporter': 2,
    'InitSlimy': 2,
    'InitSmushy': 2,
    'InitSnake': 2,
    'InitTinyTee': 2,
    'SpawnMammothEvent': 2,
    'AppendTimedEventLogEntry': 2,
    'AppendTimedEventPhaseLogEntry': 2,
}

# The gimmick a code-index call that is not Init<Gimmick> belongs to.
CODE_INDEX_GIMMICK = {
    'SpawnMammothEvent': 'mammoth',
    'AppendTimedEventLogEntry': 'bubble_ghost',      # g_timedEventLog (BubbleGhost.c)
    'AppendTimedEventPhaseLogEntry': 'chomp',        # g_timedEventPhaseLog (Chomp.c)
}


def split_call_args(text, start):
    """The top-level arguments of the call whose '(' ends just before `start`."""
    args, depth, cur = [], 0, ''
    for ch in text[start:]:
        if ch == '(':
            depth += 1
        elif ch == ')':
            if depth == 0:
                args.append(cur)
                return args
            depth -= 1
        elif ch == ',' and depth == 0:
            args.append(cur)
            cur = ''
            continue
        cur += ch
    return args


def rename_code_index_args(text, name, pos, roots):
    """Writes a known script root passed to `name` as script_XXXXX."""
    out, i = [], 0
    for m in re.finditer(r'\b%s\(' % name, text):
        args = split_call_args(text, m.end())
        if len(args) <= pos or not re.fullmatch(r'\s*\d+\s*', args[pos]) or int(args[pos]) not in roots:
            continue
        off = m.end() + sum(len(a) + 1 for a in args[:pos])
        a = args[pos]
        lead = len(a) - len(a.lstrip())
        out.append(text[i:off + lead])
        out.append('script_%05X' % int(a))
        i = off + lead + len(a.strip())
    out.append(text[i:])
    return ''.join(out)


def library_names(paths):
    """{path: {start: name}} from name_library over the files at `paths`."""
    rendered = {}
    for p in paths:
        try:
            rendered[p] = Decompiler(p).render_all()[1]
        except Exception as ex:  # keep going over the whole disc
            print('%s: %s' % (os.path.basename(p), ex), file=sys.stderr)
    return name_library(rendered)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('path', nargs='?')
    ap.add_argument('-o')
    ap.add_argument('--all', metavar='OUTDIR')
    a = ap.parse_args()
    if a.all:
        os.makedirs(a.all, exist_ok=True)
        paths = sorted(glob.glob(os.path.join(ROOT, 'orig/GKREB2/files/*.db')))
        names = library_names(paths)
        for p in paths:
            name = os.path.splitext(os.path.basename(p))[0]
            try:
                d = Decompiler(p)
                with open(os.path.join(a.all, name + '.c'), 'w', encoding='utf-8') as fh:
                    d.decompile(fh, names.get(p))
            except Exception as ex:  # keep going over the whole disc
                print('%s: %s' % (name, ex), file=sys.stderr)
        return
    # the library names need every stage file next to this one
    paths = sorted(set(glob.glob(os.path.join(os.path.dirname(os.path.abspath(a.path)), '*.db'))) | {os.path.abspath(a.path)})
    names = library_names(paths).get(os.path.abspath(a.path))
    d = Decompiler(a.path)
    if a.o:
        with open(a.o, 'w', encoding='utf-8') as fh:
            d.decompile(fh, names)
    else:
        d.decompile(sys.stdout, names)


if __name__ == '__main__':
    main()
