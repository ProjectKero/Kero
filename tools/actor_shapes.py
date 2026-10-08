"""Lists, for a stage .db, which actor code each pool node (shape + event index)
gets from its event script.

A pool node record names a shape and an event index; the event index's script
starts with the ops that turn the node into a coded actor (the INIT_ACTOR_CODE*
opcodes). Reading those off the script pairs every code with the shape it
wears, so shape_sheet.py can be pointed at the right shapes.

usage: python tools/actor_shapes.py <name.db> [--code 0x1C] [--ops]
       --ops also prints the script ops reached per entry that this tool
       could not turn into a code (candidates for the op-to-code table).
"""
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import kerovm_sim as vm  # noqa: E402

# Opcodes that are not named INIT_ACTOR_CODE<hex> but still set an actor's code.
EXTRA_OPS = {
    'KERO_NATIVE_INIT_ACTOR_COLLISION_SHAPE_AND_LEVEL_EXIT_CALLBACK': 0x02,
}


def op_codes():
    """Opcode value -> actor code, from the generated enum's names."""
    out = dict(handler_codes())
    for value, name in vm.load_high_op_names().items():
        m = re.fullmatch(r'KERO_NATIVE_INIT_ACTOR_CODE([0-9A-F]+(?:_[0-9A-F]+)?)', name)
        if m:
            out[value] = int(m.group(1).replace('_', ''), 16)
        elif name in EXTRA_OPS:
            out[value] = EXTRA_OPS[name]
    return out


def source_index():
    """Function name -> body text, over src/game/*.c."""
    import glob
    index = {}
    for path in glob.glob('src/game/*.c'):
        text = open(path, encoding='utf-8', errors='replace').read()
        for m in re.finditer(r'^[A-Za-z_][^\n;{}()]*?(\w+)\([^;{}]*\)\s*\{\n(.*?)^\}', text, re.M | re.S):
            index[m.group(1)] = m.group(2)
    return index


ACTOR_CODES = {m.group(1): int(m.group(2), 0) for m in re.finditer(
    r'\b(ACTOR_CODE_\w+)\s*=\s*(0x[0-9A-Fa-f]+|\d+)', open('include/game/ActorCode.h').read())}


def handler_codes():
    """Opcode value -> actor code, for every table handler that reaches
    InitCtxSubtypeAndAllocExtraData(actor, code) or an InitActorCodeNN within two calls."""
    index = source_index()

    def codes_of(name, depth):
        body = index.get(name)
        if body is None:
            return set()
        found = set()
        for m in re.finditer(r'InitCtxSubtypeAndAllocExtraData\([^,()]+,\s*(0x[0-9A-Fa-f]+|\d+|ACTOR_CODE_\w+)\)', body):
            v = m.group(1)
            if v.startswith('ACTOR_CODE_'):
                if v in ACTOR_CODES:
                    found.add(ACTOR_CODES[v])
            else:
                found.add(int(v, 0))
        m = re.fullmatch(r'InitActorCode([0-9A-F]{2})', name)
        if m:
            found.add(int(m.group(1), 16))
        if depth:
            for callee in set(re.findall(r'\b([A-Za-z_]\w*)\(', body)):
                if callee != name:
                    found |= codes_of(callee, depth - 1)
        return found

    out = {}
    for line in open('config/GKREB2/kero_native_table.txt'):
        m = re.match(r'(\d+) (\w+)', line)
        if m:
            for depth in range(3):  # the nearest init call decides
                found = codes_of(m.group(2), depth)
                if found:
                    if len(found) == 1:
                        out[0x100 + int(m.group(1))] = found.pop()
                    break
    return out


def pool_records(data):
    count, off, _size = struct.unpack_from('>III', data, 0)
    for i in range(count):
        base = off + i * 0x44
        head, flags, event, slot = struct.unpack_from('>HHhH', data, base)
        pos = struct.unpack_from('>3f', data, base + 8)
        yield i, head >> 4, head & 0xF, flags, event, slot, pos


def init_statements(codes, table, to_code):
    """(actor code, render slot) for each init op in the reachable script, the slot being
    the first push of the statement when that is a constant."""
    visited = set()
    for entry in table:
        visited |= vm.simulate(codes, [entry], -1)[1]
    pos = sorted(visited)
    out = []
    for k, p in enumerate(pos):
        if codes[p] not in to_code:
            continue
        j = k - 1
        while j >= 0 and not (codes[pos[j]] == 0x1C and not (j + 1 < len(pos) and codes[pos[j + 1]] == 0x2C)):
            j -= 1
        first = pos[j + 1]
        slot = codes[first + 1] if codes[first] == 0x19 else None
        out.append((to_code[codes[p]], slot))
    return out


def code_shapes(name):
    """{actor code: sorted db shape indices} from the init statements whose slot names pool nodes."""
    path = os.path.join('orig/GKREB2/files', name)
    data = vm.load_blob(path)
    table, codes = vm.load_container(path)
    by_slot = {}
    for _i, shape, _d, _f, _e, slot, _p in pool_records(data):
        by_slot.setdefault(slot, set()).add(shape)
    result = {}
    for code, slot in init_statements(codes, table, op_codes()):
        result.setdefault(code, set()).update(by_slot.get(slot, ()))
    return {c: sorted(v) for c, v in sorted(result.items())}


def main():
    argv = sys.argv[1:]
    if not argv:
        sys.exit(__doc__)
    name = argv[0]
    if '--shapes' in argv:
        for code, shapes in code_shapes(name).items():
            print('0x%02X' % code, shapes)
        return
    want = int(argv[argv.index('--code') + 1], 0) if '--code' in argv else None
    show_ops = '--ops' in argv
    data = vm.load_blob(os.path.join('orig/GKREB2/files', name))
    table, codes = vm.load_container(os.path.join('orig/GKREB2/files', name))
    to_code = op_codes()
    high = vm.load_high_op_names()
    for i, shape, depth, flags, event, slot, pos in pool_records(data):
        if event < 0 or event >= len(table):
            continue
        reached = vm.simulate(codes, [table[event]], -1)[1]
        found = sorted({to_code[codes[p]] for p in reached if codes[p] in to_code})
        if want is not None and want not in found:
            continue
        line = 'node %4d shape %4d event %4d slot %3d codes %s pos (%.1f %.1f %.1f)' % (
            i, shape, event, slot, ' '.join('0x%02X' % c for c in found) or '-', *pos)
        print(line)
        if show_ops and not found:
            ops = sorted({high.get(codes[p], hex(codes[p])) for p in reached if codes[p] >= 0x100})
            print('    ops:', ', '.join(ops[:12]))


if __name__ == '__main__':
    main()
