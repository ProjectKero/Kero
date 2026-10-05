#!/usr/bin/env python3
"""Tie a course's Bottle Cap awards to the actors that earn them.

A course .db holds a placed-node table (PoolNodeInitRecord, see
include/game/LoadPoolNodeTree.h: each node's event-script entry and
1-based g_actorTable slot) and an actor-event script container (see
tools/actor_event_vm_sim.py). The scripts set actors up by calling
init opcodes on slots (`push slot, args..., push argc; ACTOR_OP_INIT_*`,
or through a small helper subroutine that takes the slot), and award caps
with ACTOR_OP_UNLOCK_BOTTLE_CAP_AND_ADVANCE_MILESTONE(cap).

This script sweeps the code words linearly (the setup code is not reached
by actor_event_vm_sim's walk from the entry table), then reports:
  - nodes: every placed node with an event entry or slot
  - inits: actor code per slot, from the init opcodes (opcode -> actor
    code from the C call graph of InitCtxSubtypeAndAllocExtraData)
  - caps: each cap award, the event entries whose code reaches it (directly
    or through OpCall), and those entries' nodes with their actor codes

usage: python tools/course_gimmicks.py <file.db> [...]
"""
import glob
import re
import struct
import sys
from collections import defaultdict

sys.path.insert(0, 'tools')
from actor_event_vm_sim import classify, load_blob, load_container  # noqa: E402

OP_UNLOCK_CAP = 0x100 + 427
OP_CALL = 0x17
OP_PUSH16 = 0x19
OP_END = 0x18  # OpJumpOrTerminate: ends a routine


def init_opcode_codes():
    """opcode value -> set of actor codes its handler sets up."""
    tbl = {}
    for line in open('config/GKREB2/actor_opcode_table.txt'):
        parts = line.split()
        if len(parts) == 2 and parts[0].isdigit():
            tbl[parts[1]] = int(parts[0])
    codes = {m.group(1): int(m.group(2), 16)
             for m in re.finditer(r'ACTOR_CODE_(\w+) = 0x([0-9A-F]+)', open('include/game/ActorCode.h').read())}
    src = ''.join(open(f, encoding='latin-1').read() for f in glob.glob('src/game/**/*.c', recursive=True))
    funcs = {}
    for m in re.finditer(r'\n[A-Za-z_][\w \*]*?\b(\w+)\s*\([^;{)]*\)\s*\{(.*?)\n\}', src, re.S):
        funcs.setdefault(m.group(1), m.group(2))
    callees = {f: set(re.findall(r'\b([A-Za-z_]\w+)\s*\(', b)) for f, b in funcs.items()}

    def val(c):
        return codes.get(c[11:], c[11:]) if c.startswith('ACTOR_CODE_') else int(c, 0)

    sets = defaultdict(set)
    for f, b in funcs.items():
        for c in re.findall(r'InitCtxSubtypeAndAllocExtraData\s*\([^,]+,\s*(ACTOR_CODE_\w+|0x[0-9A-Fa-f]+|\d+)', b):
            sets[f].add(val(c))
    for _ in range(3):
        for f, cs in callees.items():
            for c in cs:
                if c in sets and c != f:
                    sets[f] |= sets[c]
    return {0x100 + idx: sets[name] for name, idx in tbl.items() if sets.get(name)}


def placed_nodes(path):
    d = load_blob(path)
    count, off, _ = struct.unpack_from('>3I', d, 0)
    nodes = []
    for i in range(count):
        w0, flags, event, slot = struct.unpack_from('>HHhH', d, off + i * 0x44)
        pos = struct.unpack_from('>3f', d, off + i * 0x44 + 8)
        if event >= 0 or slot:
            nodes.append({'index': i, 'shape': w0 & 0xFFF, 'event': event, 'slot': slot, 'pos': pos})
    return nodes


def sweep(codes):
    """Linear decode: list of (pos, op, inline words)."""
    out, i = [], 0
    while i < len(codes):
        op = codes[i]
        kind, extra = classify(op) or (None, 0)
        out.append((i, op, codes[i + 1:i + 1 + extra]))
        i += 1 + extra
    return out


def routines(instrs, entries):
    """Split the sweep into routines: each starts at an entry or call target
    and runs to OpJumpOrTerminate."""
    starts = set(entries)
    for _, op, w in instrs:
        if op == OP_CALL and len(w) == 2:
            starts.add((w[0] & 0xFFFF) | ((w[1] & 0xFFFF) << 16))
    by_start, cur = {}, None
    for ins in instrs:
        if ins[0] in starts:
            cur = ins[0]
            by_start[cur] = []
        if cur is not None:
            by_start[cur].append(ins)
            if ins[1] == OP_END:
                cur = None
    return by_start


def analyze(path, init_codes):
    entries, codes = load_container(path)
    instrs = sweep(codes)
    rts = routines(instrs, entries)
    call_target = lambda w: (w[0] & 0xFFFF) | ((w[1] & 0xFFFF) << 16)

    # A routine's init ops whose slot is its own first argument (OpPushLocal of
    # a negative frame slot) make it a slot-taking init helper.
    helper_codes = {}
    for start, body in rts.items():
        cs = set()
        for _, op, _w in body:
            cs |= init_codes.get(op, set())
        if cs:
            helper_codes[start] = cs

    slot_codes = defaultdict(set)
    for start, body in rts.items():
        pushes = []
        for _, op, w in body:
            if op == OP_PUSH16:
                pushes.append(w[0])
                continue
            if op in init_codes and len(pushes) >= 2:
                argc = pushes[-1]
                if 0 < argc < len(pushes):
                    slot_codes[pushes[-1 - argc]] |= init_codes[op]
            elif op == OP_CALL and len(w) == 2 and call_target(w) in helper_codes and pushes:
                slot_codes[pushes[-1]] |= helper_codes[call_target(w)]
            if op not in (0x1c, 0x1d):  # arg-slot bookkeeping keeps the push run
                pushes = []

    # Cap awards, and which routines reach them (transitively through OpCall).
    awards = defaultdict(set)  # routine start -> caps awarded in its own body
    calls = defaultdict(set)
    for start, body in rts.items():
        pushes = []
        for _, op, w in body:
            if op == OP_PUSH16:
                pushes.append(w[0])
                continue
            if op == OP_UNLOCK_CAP and len(pushes) >= 2:
                awards[start].add(pushes[-2])
            if op == OP_CALL and len(w) == 2:
                calls[start].add(call_target(w))
            if op not in (0x1c, 0x1d):
                pushes = []

    def reach(start, seen):
        caps = set(awards[start])
        for t in calls[start]:
            if t not in seen:
                seen.add(t)
                caps |= reach(t, seen)
        return caps

    entry_caps = {}
    for e, start in enumerate(entries):
        caps = reach(start, {start})
        if caps:
            entry_caps[e] = caps
    return placed_nodes(path), slot_codes, entry_caps


def main():
    init_codes = init_opcode_codes()
    for path in sys.argv[1:]:
        nodes, slot_codes, entry_caps = analyze(path, init_codes)
        print(f'== {path}')
        for e, caps in sorted(entry_caps.items()):
            mine = [n for n in nodes if n['event'] == e]
            codes = set()
            for n in mine:
                codes |= slot_codes.get(n['slot'], set())
            shapes = sorted({n['shape'] for n in mine})
            print(f"  caps {sorted(caps)} <- entry {e}: {len(mine)} node(s), shapes {shapes}, "
                  f"slots {[n['slot'] for n in mine][:8]}, actor codes {sorted(hex(c) for c in codes) or '-'}")


if __name__ == '__main__':
    main()
