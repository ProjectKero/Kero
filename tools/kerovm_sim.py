#!/usr/bin/env python3
"""
Actor-event bytecode VM simulator - reachability checker for the game's
scripted actor-init/event system (see include/game/KeroVM.h for
the full real mechanism this models).

Built 2026-09-11 while investigating whether the Sound Test debug menu's
own trigger opcode (543 / 0x21F, g_keroNatives[287]) is ever
actually reached by any real placed actor/trigger in retail game data -
see memory kero_sound_test_unreachable.md for the conclusion (it is not:
both raw occurrences of that opcode value in the retail .db files are
operand data of a preceding instruction, not real opcode fetches).

Kept as a general-purpose tool: this same technique (BFS reachability
over the low-opcode table's real control-flow semantics) applies to ANY
question of the form "is opcode/instruction X ever actually reached in
a given course/menu's compiled bytecode stream", not just this one case.

Usage as a library:
    from kerovm_sim import load_blob, analyze
    analyze(r"orig/GKREB2/files/city1.db", off30, off34, target_opcode=0x21F)

Usage from the command line:
    python tools/kerovm_sim.py <path.db> <off30> <off34> [target_opcode_hex]
    python tools/kerovm_sim.py --disasm <path.db> [off30 off34] [--names <dump.c>]
        (disassembles every code word with native handler names; the
        container offsets default to the u32s at +0x30/+0x34; --names
        labels functions by the names the C dump gives them)

`off30`/`off34` are the decompressed blob's own byte offset/length for
the actor-script container (found by tracing the writer of
owner+4/owner+0xC). The container format is `u32 entryCount; u32 offsetTable[entryCount]; u32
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
#  - 'lin', extra: linear, consumes `extra` inline words, falls through to pc+1+extra
#  - 'jmp_rel': unconditional relative jump. target = pc + offset (offset = codes[pc+1]),
#         after accounting for the dispatcher's own +1.
#  - 'jmp_rel2': same as OpJumpRelativeFromOpcode (pc + offset, via a -1 internal trick, net = pc+offset)
#  - 'jmp_cond': conditional; explore both fallthrough (pc+2) and taken (pc+offset)
#  - 'call': unconditional; push return addr pc+3 onto call-stack, jump to absolute target (2 words)
#  - 'ret': pop call-stack if non-empty and continue there; else dead-end (waitFlags|=0x80, stream ends)

# REAL indices, read directly from the raw table bytes at .data:0x8025EDD8
# (56 x 4-byte function pointers), cross-referenced against every handler's
# own already-landed C source body (game/KeroVM.c).
LOW_OPS = {
    0: ('lin', 0, 'OpNop'),
    1: ('lin', 0, 'OpAddAlt'),
    2: ('lin', 0, 'OpMultiply'),
    3: ('lin', 0, 'OpSubtract'),
    4: ('lin', 0, 'OpDivide'),
    5: ('lin', 0, 'OpModulo'),
    6: ('lin', 0, 'OpBitwiseOr'),
    7: ('lin', 0, 'OpBitwiseAnd'),
    8: ('lin', 0, 'OpLogicalNot'),
    9: ('lin', 0, 'OpSetSignBit'),
    10: ('lin', 0, 'OpLogicalOr'),
    11: ('lin', 0, 'OpLogicalAnd'),
    12: ('lin', 0, 'OpXor'),
    13: ('lin', 0, 'OpGreaterThan'),
    14: ('lin', 0, 'OpGreaterOrEqual'),
    15: ('lin', 0, 'OpLessThan'),
    16: ('lin', 0, 'OpLessOrEqual'),
    17: ('lin', 0, 'OpEqual'),
    18: ('lin', 0, 'OpNotEqual'),
    19: ('jmp_rel2', 1, 'OpJumpRelativeFromOpcode'),
    20: ('jmp_cond', 1, 'OpJumpRelativeIfZero'),
    21: ('jmp_cond', 1, 'OpJumpRelativeIfNonZero'),
    22: ('jmp_rel', 1, 'OpJumpRelative'),
    23: ('call', 2, 'OpCall'),
    24: ('ret', 0, 'OpReturn'),
    25: ('lin', 1, 'OpPushImmediate16'),
    26: ('lin', 2, 'OpPushImmediateWord'),
    27: ('lin', 1, 'OpPushLocalRef'),
    28: ('lin', 0, 'OpPop'),
    29: ('lin', 1, 'OpDrop'),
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
    42: ('lin', 0, 'OpNop'),
    43: ('lin', 0, 'OpSetResult'),
    44: ('lin', 0, 'OpPushResult'),
    45: ('lin', 0, 'OpStringEquals'),
    46: ('lin', 0, 'OpEnd'),
    47: ('lin', 0, 'OpShowMessage'),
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
    return ('syscall', 0)  # code>=0x100: g_keroNatives[code-0x100], always falls through +1


def simulate(codes, entry_points, target_pos, max_steps=2_000_000):
    """BFS reachability over a codes[] stream.

    codes: list of s16 (the real event/opcode stream).
    entry_points: iterable of starting pc values (real per-course
        event-index -> starting-offset table, see the container format
        at the top of this file).
    target_pos: the pc to test reachability of.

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


def load_high_op_names(table_src='src/game/KeroNativeTable.c'):
    """Map opcode value -> native handler name from the g_keroNatives table."""
    src = open(table_src, encoding='latin-1').read()
    body = src[src.index('g_keroNatives[KERO_NATIVE_COUNT] = {'):]
    body = body[:body.index('};')]
    return {int(m.group(2), 16): m.group(1)
            for m in re.finditer(r'(\w+),\s*/\*\s*0x([0-9A-Fa-f]+)\s*\*/', body)}


def insn_size(codes, pos):
    """Words taken by the instruction at pos (opcode plus inline operands),
    clipped to the end of the stream."""
    cls = classify(codes[pos])
    extra = cls[1] if cls and cls[0] != 'syscall' else 0
    return min(1 + extra, len(codes) - pos)


def covered_words(codes, positions):
    """Every word of the instructions starting at `positions`."""
    words = set()
    for p in positions:
        words.update(range(p, p + insn_size(codes, p)))
    return words


def uncovered_spans(n, covered):
    """Maximal [lo, hi) runs of the stream's n words not in `covered`."""
    spans, i = [], 0
    while i < n:
        if i in covered:
            i += 1
            continue
        j = i
        while j < n and j not in covered:
            j += 1
        spans.append((i, j))
        i = j
    return spans


def linear_decode(codes, lo, hi):
    """Instruction start positions of [lo, hi) decoded one after another."""
    out, q = [], lo
    while q < hi:
        out.append(q)
        q += insn_size(codes, q)
    return out


# Words after which a new function can begin: the script magic / module
# marker (OpNop 0x2A), OpReturn, and OpEnd.
FUNCTION_BOUNDARY_OPS = (42, 24, 46)


def frame_starts(codes, lo, hi):
    """Functions in a span nothing reaches: each OpEnterFrame at the span's
    start or right after OpNop/OpReturn/OpEnd in its linear decoding. The
    compiler emits every script function as OpEnterFrame ... OpRestoreFrame,
    OpReturn, and starts each module with OpNop, so these are the starts of
    script functions no event, script start or call reaches."""
    starts, prev = [], None
    for q in linear_decode(codes, lo, hi):
        if codes[q] == 31 and (prev is None or prev in FUNCTION_BOUNDARY_OPS):
            starts.append(q)
        prev = codes[q]
    return starts


def format_insn(codes, pos, high):
    """One disassembly line for the instruction at pos."""
    op = codes[pos]
    cls = classify(op)
    if cls is None:
        return f"  {pos:05X}  .word {op}"
    kind, extra = cls
    if op >= 0x100:
        name = "native " + high.get(op, f"op_{op:#x}")
        operands = ''
    else:
        name = LOW_OPS.get(op, UNKNOWN_LOW_DEFAULT)[2] or f"low_{op}"
        words = codes[pos + 1:pos + 1 + extra]
        if len(words) < extra:  # operands cut off by the end of the stream
            operands = ''.join(f" {w}" for w in words) + ' <truncated>'
        elif kind in ('jmp_rel', 'jmp_cond'):
            operands = f" -> L{pos + words[0] + 1:05X}"
        elif kind == 'jmp_rel2':
            operands = f" -> L{pos + words[0]:05X}"
        elif kind == 'call':
            operands = f" -> L{(words[0] & 0xFFFF) | ((words[1] & 0xFFFF) << 16):05X}"
        else:
            operands = ''.join(f" {w}" for w in words)
    return f"  {pos:05X}  {op:#06x}  {name}{operands}"


def disassemble(path, off30=None, off34=None, out=sys.stdout, names_from=None):
    """Print every code word of the file, in address order, with low ops and
    native handler names, operands, jump and call targets.

    Code is what the entry table reaches through jumps, calls and returns,
    plus every function kerovm_decompile.py finds (subroutines, script
    starts named by StartScript and the gadget inits' code-index arguments,
    and orphan functions nothing reaches). Whatever is still left over (dead jumps after a jump,
    the OpNop module markers, a module's trailing pushes) is decoded in place
    under an `; unreachable` line.

    names_from: the file's C dump (kerovm_decompile.py); the functions it
    names (a header line ending in `// <address>`) are labeled by those
    names."""
    table, codes = load_container(path, off30, off34)
    high = load_high_op_names()
    n = len(codes)
    reach = set()
    for entry in table:
        reach |= simulate(codes, [entry], -1)[1]
    visited = set(reach)
    scripts, orphans = set(), set()
    names = {}
    if names_from:
        with open(names_from, encoding='utf-8') as fh:
            names = {int(m.group(2), 16): m.group(1)
                     for m in re.finditer(r'^(\w+)\(.*\) \{  // ([0-9A-F]{5})$', fh.read(), re.M)}
    if off30 is None:
        # the decompiler's functions: a call also falls through, even into
        # code after a call that never returns
        from kerovm_decompile import Decompiler
        d = Decompiler(path)
        for f in d.discover()[0]:
            visited |= d.body(f.start)
        scripts, orphans = d.script_roots, d.orphan_roots
    # Leftovers: decode each uncovered span linearly
    dead = set()
    for lo, hi in uncovered_spans(n, covered_words(codes, visited)):
        dead.update(linear_decode(codes, lo, hi))
    emitted = covered_words(codes, visited | dead)
    entries = {pos: i for i, pos in enumerate(table)}
    targets = set()
    for pos in visited | dead:
        kind, extra = classify(codes[pos]) or (None, 0)
        if pos + insn_size(codes, pos) <= pos + extra:
            continue
        if kind in ('jmp_rel', 'jmp_cond'):
            targets.add(pos + codes[pos + 1] + 1)
        elif kind == 'jmp_rel2':
            targets.add(pos + codes[pos + 1])
        elif kind == 'call':
            targets.add((codes[pos + 1] & 0xFFFF) | ((codes[pos + 2] & 0xFFFF) << 16))
    print(f"; {path}: {len(table)} entries, {n} code words, {len(reach)} reachable from the entries,"
          f" {len(emitted & set(range(n)))} emitted ({len(scripts)} script starts,"
          f" {len(orphans)} orphan functions, {len(covered_words(codes, dead))} unreachable words)", file=out)
    prev_dead = False
    for pos in sorted(visited | dead):
        is_dead = pos in dead
        if prev_dead and not is_dead:
            print("  ; end unreachable", file=out)
        if pos in entries:
            print(f"\nentry_{entries[pos]}:", file=out)
        elif (pos in scripts or pos in orphans) and pos in names:
            print(f"\n{names[pos]}:  ; {pos:05X}", file=out)
        elif pos in scripts:
            print(f"\nscript_{pos:05X}:", file=out)
        elif pos in orphans:
            print(f"\norphan_{pos:05X}:", file=out)
        elif pos in targets:
            print(f"L{pos:05X}:" + (f"  ; {names[pos]}" if pos in names else ""), file=out)
        if is_dead and not prev_dead:
            print("  ; unreachable", file=out)
        prev_dead = is_dead
        print(format_insn(codes, pos, high), file=out)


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
        argv = sys.argv[2:]
        names_from = None
        if '--names' in argv:
            i = argv.index('--names')
            names_from = argv[i + 1]
            del argv[i:i + 2]
        disassemble(argv[0], *(int(a, 0) for a in argv[1:3]), names_from=names_from)
        sys.exit(0)
    if len(sys.argv) < 4:
        print(__doc__)
        sys.exit(1)
    _path = sys.argv[1]
    _off30 = int(sys.argv[2], 0)
    _off34 = int(sys.argv[3], 0)
    _target = int(sys.argv[4], 0) if len(sys.argv) > 4 else 0x21F
    analyze(_path, _off30, _off34, target_opcode=_target)
