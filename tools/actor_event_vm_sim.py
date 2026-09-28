#!/usr/bin/env python3
"""
Actor-event bytecode VM simulator - reachability checker for the game's
scripted actor-init/event system (see include/game/ActorEventRecord.h for
the full real mechanism this models).

Built 2026-09-11 while investigating whether the Sound Test debug menu's
own trigger opcode (543 / 0x21F, g_actorEventOpcodeTable[287]) is ever
actually reached by any real placed actor/trigger in retail game data -
see memory kero_sound_test_unreachable.md for the conclusion (it is not:
both raw occurrences of that opcode value in the retail .db files are
operand data of a preceding instruction, not real opcode fetches).

Kept as a general-purpose tool: this same technique (BFS reachability
over the low-opcode table's real control-flow semantics) applies to ANY
question of the form "is opcode/instruction X ever actually reached in
a given course/menu's compiled bytecode stream", not just this one case.

Usage as a library:
    from actor_event_vm_sim import load_blob, analyze
    analyze(r"orig/GKREB2/files/city1.db", off30, off34, target_opcode=0x21F)

Usage from the command line:
    python tools/actor_event_vm_sim.py <path.db> <off30> <off34> [target_opcode_hex]
    python tools/actor_event_vm_sim.py --disasm <path.db> [off30 off34]
        (disassembles every reachable instruction with ACTOR_OP_* names;
        the container offsets default to the u32s at +0x30/+0x34)

`off30`/`off34` are the decompressed blob's own byte offset/length for
the actor-script container (found by tracing owner+4/owner+0xC's real
writer, fn_80134BC4 - see ActorEventRecord.h's top comment for the full
container format: `u32 entryCount; u32 offsetTable[entryCount]; u32
codeWordCount; s16 codes[codeWordCount]`). These are NOT yet derived
generically from the .db file alone - the caller must know the right
sub-range for whichever file is being analyzed.
"""
import re
import struct
import sys
import zlib
from collections import deque

# Low-opcode extra-inline-word counts (beyond the opcode word itself),
# and control-flow behavior, derived directly from the already-landed
# real C source (game/ActorEventLowOpCluster_*.c and siblings).
#
# For each low opcode (0-55):
#  - 'lin', extra: linear, consumes `extra` inline words, falls through to codeIndex+1+extra
#  - 'jmp_rel': unconditional relative jump. target = codeIndex + offset (offset = codes[codeIndex+1]),
#         after accounting for the dispatcher's own +1.
#  - 'jmp_rel2': same as OpJumpRelative2 (codeIndex + offset, via a -1 internal trick, net = codeIndex+offset)
#  - 'jmp_cond': conditional; explore both fallthrough (codeIndex+2) and taken (codeIndex+offset)
#  - 'call': unconditional; push return addr codeIndex+3 onto call-stack, jump to absolute target (2 words)
#  - 'ret': pop call-stack if non-empty and continue there; else dead-end (flags1|=0x80, stream ends)

# REAL indices, read directly from the raw table bytes at .data:0x8025EDD8
# (56 x 4-byte function pointers), cross-referenced against every handler's
# own already-landed C source body (see game/ActorEventLowOpCluster_*.c,
# game/OpDecrementActorEventArgSlotIndex.c, game/OpSetActorEventFlag0x80.c,
# game/MaybeCopyIndexedField0x2C.c, game/OpStringEquals's own file, etc).
LOW_OPS = {
    0: ('lin', 0, 'Nop_8013615C'),
    1: ('lin', 0, 'OpAddAlt'),
    2: ('lin', 0, 'OpMultiply'),
    3: ('lin', 0, 'OpSubtract'),
    4: ('lin', 0, 'OpDivide'),
    5: ('lin', 0, 'OpModulo'),
    6: ('lin', 0, 'OpBitwiseOr'),
    7: ('lin', 0, 'OpBitwiseAnd'),
    8: ('lin', 0, 'OpLogicalNot'),
    9: ('lin', 0, 'OpSetHighBit'),
    10: ('lin', 0, 'OpLogicalOr'),
    11: ('lin', 0, 'OpLogicalAnd'),
    12: ('lin', 0, 'OpXor'),
    13: ('lin', 0, 'OpGreaterThan'),
    14: ('lin', 0, 'OpCompareWiden2'),
    15: ('lin', 0, 'OpLessThan'),
    16: ('lin', 0, 'OpCompareWiden1'),
    17: ('lin', 0, 'OpEqual'),
    18: ('lin', 0, 'OpNotEqual'),
    19: ('jmp_rel2', 1, 'OpJumpRelative2'),
    20: ('jmp_cond', 1, 'OpJumpRelativeIfZero'),
    21: ('jmp_cond', 1, 'OpJumpRelativeIfNonZero'),
    22: ('jmp_rel', 1, 'OpJumpRelative'),
    23: ('call', 2, 'OpCall'),
    24: ('ret', 0, 'OpJumpOrTerminate'),
    25: ('lin', 1, 'OpPushImmediate16'),
    26: ('lin', 2, 'OpPushImmediateWord'),
    27: ('lin', 1, 'OpPushLocalRef'),
    28: ('lin', 0, 'OpDecrementActorEventArgSlotIndex'),
    29: ('lin', 1, 'OpDeallocateArgSlots'),
    30: ('lin', 0, 'OpSwapTop2'),
    31: ('lin', 1, 'OpEnterFrame'),
    32: ('lin', 0, 'OpRestoreFrame'),
    33: ('lin', 0, 'OpStoreBelowToIndirect'),
    34: ('lin', 0, 'OpDereferenceTop'),
    35: ('lin', 0, 'OpStoreTopToIndirect'),
    36: ('lin', 0, 'OpAddAssignIndirect'),
    37: ('lin', 0, 'OpSubAssignIndirect'),
    38: ('lin', 0, 'OpAndAssignIndirect'),
    39: ('lin', 0, 'OpOrAssignIndirect'),
    40: ('lin', 0, 'OpXorAssignIndirect'),
    41: ('lin', 0, 'OpAdd'),
    42: ('lin', 0, 'Nop_8013615C'),
    43: ('lin', 0, 'MaybeCopyIndexedField0x2C'),
    44: ('lin', 0, 'OpPushResult'),
    45: ('lin', 0, 'OpStringEquals'),
    46: ('lin', 0, 'OpSetActorEventFlag0x80'),
    47: ('lin', 0, 'OpInitOwnerHandleClearFlagAndForwardResolvedOffset'),
    48: ('lin', 2, 'OpPushImmediate32'),
    49: ('lin', 1, 'OpPushGlobal'),
    50: ('lin', 1, 'OpPushLocal'),
    51: ('lin', 1, 'OpPushIndirect'),
    52: ('lin', 0, 'OpBitwiseNot'),
    53: ('lin', 0, 'OpShiftLeft'),
    54: ('lin', 0, 'OpShiftRightArithmetic'),
    55: ('dead', 0, 'NULL'),
}
# Real index<->name mapping for the low table isn't independently cross-checked
# here beyond what's cited above - reachability only needs whether a given
# numeric opcode value is a KNOWN linear/branching low-op, or an unknown one
# to treat conservatively. Anything not classified above (0-55) falls back to
# UNKNOWN_LOW_DEFAULT, since the vast majority of low ops are simple ALU ops
# (no inline operand).
UNKNOWN_LOW_DEFAULT = ('lin', 0, None)


def classify(op):
    if op < 0:
        return None  # codes are s16; a negative value here is garbage/data, not a real opcode - dead end
    if op < 0x100:
        return LOW_OPS.get(op, UNKNOWN_LOW_DEFAULT)[:2]
    return ('syscall', 0)  # code>=0x100: g_actorEventOpcodeTable[code-0x100], always falls through +1


def simulate(codes, entry_points, target_pos, max_steps=2_000_000):
    """BFS reachability over a codes[] stream.

    codes: list of s16 (the real event/opcode stream).
    entry_points: iterable of starting codeIndex values (real per-course
        event-index -> starting-offset table, see the container format
        note in ActorEventRecord.h).
    target_pos: the codeIndex to test reachability of.

    Returns (reached: bool, visited_positions: set, steps: int).
    """
    n = len(codes)
    seen = set()
    worklist = deque((e, ()) for e in entry_points)
    reached_target = False
    visited_positions = set()
    steps = 0
    while worklist and steps < max_steps:
        steps += 1
        pos, stack = worklist.popleft()
        if pos < 0 or pos >= n:
            continue
        if (pos, len(stack)) in seen:
            continue
        seen.add((pos, len(stack)))
        visited_positions.add(pos)
        if pos == target_pos:
            reached_target = True
        cls = classify(codes[pos])
        if cls is None:
            continue
        kind, extra = cls
        if kind == 'syscall':
            worklist.append((pos + 1, stack))
        elif kind == 'lin':
            worklist.append((pos + 1 + extra, stack))
        elif kind == 'jmp_rel':
            if pos + 1 < n:
                worklist.append((pos + codes[pos + 1] + 1, stack))
        elif kind == 'jmp_rel2':
            if pos + 1 < n:
                worklist.append((pos + codes[pos + 1], stack))
        elif kind == 'jmp_cond':
            if pos + 1 < n:
                worklist.append((pos + 2, stack))                      # fallthrough
                worklist.append((pos + codes[pos + 1] + 1, stack))     # taken
        elif kind == 'call':
            if pos + 2 < n:
                target_lo = codes[pos + 1] & 0xFFFF
                target_hi = codes[pos + 2] & 0xFFFF
                target = target_lo | (target_hi << 16)
                worklist.append((target, stack + (pos + 3,)))
        elif kind == 'ret':
            if stack:
                worklist.append((stack[-1], stack[:-1]))
            # else: dead end, stream terminates
        elif kind == 'dead':
            pass
    return reached_target, visited_positions, steps


def load_blob(path):
    """Decompress a real DVD .db asset (6-byte 'LZ'+u32-size header + zlib stream)."""
    data = open(path, 'rb').read()
    assert data[0:2] == b'LZ'
    dec = zlib.decompress(data[6:])
    return dec


def load_container(path, off30=None, off34=None):
    """Return (entry_table, codes) for a .db file. The script container's
    offset/length default to the u32s at +0x30/+0x34 of the decompressed
    blob."""
    dec = load_blob(path)
    if off30 is None:
        off30, off34 = struct.unpack_from('>II', dec, 0x30)
    blob = dec[off30:off30 + off34]
    count = struct.unpack_from('>I', blob, 0)[0]
    table = list(struct.unpack_from('>%dI' % count, blob, 4))
    n_off = 4 + count * 4
    total_words = struct.unpack_from('>I', blob, n_off)[0]
    codes_off = n_off + 4
    n_use = min(total_words, (len(blob) - codes_off) // 2)
    codes = list(struct.unpack_from('>%dh' % n_use, blob, codes_off))
    return table, codes


def load_high_op_names(header='include/game/ActorEventOpcode.h'):
    """Map opcode value -> enum name from the generated ActorEventOpcode.h."""
    names = {}
    for m in re.finditer(r'(ACTOR_OP_\w+) = 0x100 \+ (\d+)', open(header, encoding='utf-8').read()):
        names[0x100 + int(m.group(2))] = m.group(1)
    return names


def disassemble(path, off30=None, off34=None, out=sys.stdout):
    """Print every instruction reachable from the file's entry points, in
    address order, with low ops and ACTOR_OP_* names, operands, jump and
    call targets."""
    table, codes = load_container(path, off30, off34)
    high = load_high_op_names()
    visited = set()
    for entry in table:
        visited |= simulate(codes, [entry], -1)[1]
    entries = {pos: i for i, pos in enumerate(table)}
    targets = set()
    for pos in visited:
        kind, extra = classify(codes[pos]) or (None, 0)
        if kind in ('jmp_rel', 'jmp_cond') and pos + 1 < len(codes):
            targets.add(pos + codes[pos + 1] + 1)
        elif kind == 'jmp_rel2' and pos + 1 < len(codes):
            targets.add(pos + codes[pos + 1])
        elif kind == 'call' and pos + 2 < len(codes):
            targets.add((codes[pos + 1] & 0xFFFF) | ((codes[pos + 2] & 0xFFFF) << 16))
    print(f"; {path}: {len(table)} entries, {len(codes)} code words, {len(visited)} reachable", file=out)
    for pos in sorted(visited):
        op = codes[pos]
        if pos in entries:
            print(f"\nentry_{entries[pos]}:", file=out)
        elif pos in targets:
            print(f"L{pos:05X}:", file=out)
        cls = classify(op)
        if cls is None:
            print(f"  {pos:05X}  .word {op}", file=out)
            continue
        kind, extra = cls
        if op >= 0x100:
            name = high.get(op, f"op_{op:#x}")
            operands = ''
        else:
            name = LOW_OPS.get(op, UNKNOWN_LOW_DEFAULT)[2] or f"low_{op}"
            words = codes[pos + 1:pos + 1 + extra]
            if kind in ('jmp_rel', 'jmp_cond'):
                operands = f" -> L{pos + words[0] + 1:05X}" if words else ''
            elif kind == 'jmp_rel2':
                operands = f" -> L{pos + words[0]:05X}" if words else ''
            elif kind == 'call' and len(words) == 2:
                operands = f" -> L{(words[0] & 0xFFFF) | ((words[1] & 0xFFFF) << 16):05X}"
            else:
                operands = ''.join(f" {w}" for w in words)
        print(f"  {pos:05X}  {op:#06x}  {name}{operands}", file=out)


def analyze(path, off30, off34, target_opcode=0x21F):
    """Decompress `path`, slice its container at [off30:off30+off34], parse the
    real entryCount/offsetTable/codeWordCount/codes[] format, find every raw
    occurrence of `target_opcode` in codes[], and BFS-check whether each one
    is actually reachable as a real opcode fetch from the file's own event
    entry points (vs. being operand data of a preceding instruction)."""
    dec = load_blob(path)
    blob = dec[off30:off30 + off34]
    count = struct.unpack_from('>I', blob, 0)[0]
    table = list(struct.unpack_from('>%dI' % count, blob, 4))
    n_off = 4 + count * 4
    total_words = struct.unpack_from('>I', blob, n_off)[0]
    codes_off = n_off + 4
    avail = (len(blob) - codes_off) // 2
    n_use = min(total_words, avail)
    codes = list(struct.unpack_from('>%dh' % n_use, blob, codes_off))
    hits = [i for i, v in enumerate(codes) if v == target_opcode]
    print(f"{path}: count={count} table={table}")
    print(f"  codeWordCount={total_words:#x} n_use={n_use} raw hits at positions={hits}")
    for target_pos in hits:
        reached, visited, steps = simulate(codes, table, target_pos)
        print(f"  target_pos={target_pos}: REACHABLE={reached} (visited {len(visited)} positions, {steps} steps)")


if __name__ == '__main__':
    if len(sys.argv) >= 3 and sys.argv[1] == '--disasm':
        disassemble(sys.argv[2], *(int(a, 0) for a in sys.argv[3:5]))
        sys.exit(0)
    if len(sys.argv) < 4:
        print(__doc__)
        sys.exit(1)
    _path = sys.argv[1]
    _off30 = int(sys.argv[2], 0)
    _off34 = int(sys.argv[3], 0)
    _target = int(sys.argv[4], 0) if len(sys.argv) > 4 else 0x21F
    analyze(_path, _off30, _off34, target_opcode=_target)
