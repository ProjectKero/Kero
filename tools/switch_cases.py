"""Recover a function's switch case grouping by simulating its compare tree.

MWCC lowers a sparse `switch` into a binary search of `cmpwi rX, imm` +
conditional branches. This walks that tree for every value in a range and
reports which target block each value reaches, grouped by target, so the
real case sets (and which cases share a body) can be read off retail's
disassembly and compared with ours.

usage: python tools/switch_cases.py <asm.s> <function> [lo] [hi] [reg]
  asm.s  a dtk .s file (build/GKREB2/asm/...)
  lo/hi  value range to try (default 0..0x200)
  reg    the switched register (default: the one the function's first
         cmpwi/cmplwi compares)
"""
import re
import sys


def load(path, func):
    ins = []  # (addr, mnemonic, operands)
    labels = {}
    inside = False
    for line in open(path, errors='replace'):
        if line.startswith('.fn ' + func + ','):
            inside = True
            continue
        if inside and line.startswith('.endfn'):
            break
        if not inside:
            continue
        m = re.match(r'(\.L_[0-9A-F]+):', line.strip())
        if m:
            labels[m.group(1)] = len(ins)
            continue
        m = re.match(r'/\* ([0-9A-F]{8}) [^*]*\*/\s+(\S+)\s*(.*)', line.strip())
        if m:
            ins.append((int(m.group(1), 16), m.group(2), m.group(3)))
    return ins, labels


def run(ins, labels, value, reg):
    addr_index = {a: i for i, (a, _, _) in enumerate(ins)}
    # the tree starts at the first compare of `reg`
    i = next(k for k, (_, mn, ops) in enumerate(ins)
             if mn in ('cmpwi', 'cmplwi') and ops.split(',')[0].strip() == reg)
    cr = None
    jumped = False
    for _ in range(400):
        if i >= len(ins):
            return None
        a, mn, ops = ins[i]
        m = re.match(r'(cmpwi|cmplwi) (r\d+), (-?0x[0-9a-f]+|-?\d+)', mn + ' ' + ops)
        if m and m.group(2) == reg:
            imm = int(m.group(3), 0)
            v = value if m.group(1) == 'cmpwi' else value & 0xFFFFFFFF
            cr = (v > imm) - (v < imm)
            i += 1
            jumped = False
            continue
        if mn in ('beq', 'bne', 'blt', 'bge', 'bgt', 'ble', 'b') and cr is not None or mn == 'b':
            target = ops.split(',')[-1].strip()
            take = {'b': True, 'beq': cr == 0, 'bne': cr != 0, 'blt': cr == -1, 'bge': cr != -1,
                    'bgt': cr == 1, 'ble': cr != 1}[mn]
            if take:
                if target in labels:
                    i = labels[target]
                elif target.startswith('0x') and int(target, 16) in addr_index:
                    i = addr_index[int(target, 16)]
                else:
                    return 'ext:' + target
                jumped = True
            else:
                i += 1
            continue
        if jumped or cr is None:
            return hex(a)
        # an instruction the scheduler interleaved into the compare tree
        i += 1
    return None


def main():
    path, func = sys.argv[1], sys.argv[2]
    lo = int(sys.argv[3], 0) if len(sys.argv) > 3 else 0
    hi = int(sys.argv[4], 0) if len(sys.argv) > 4 else 0x200
    ins, labels = load(path, func)
    if not ins:
        sys.exit('%s not found in %s' % (func, path))
    compares = [ops.split(',')[0].strip() for _, mn, ops in ins if mn in ('cmpwi', 'cmplwi')]
    if not compares:
        sys.exit('%s has no cmpwi/cmplwi compare tree' % func)
    reg = sys.argv[5] if len(sys.argv) > 5 else compares[0]
    if reg not in compares:
        sys.exit('%s never compares %s (it compares %s)' % (func, reg, ', '.join(sorted(set(compares)))))
    groups = {}
    for v in range(lo, hi):
        groups.setdefault(run(ins, labels, v, reg), []).append(v)
    default = max(groups, key=lambda k: len(groups[k]))
    for target, vals in sorted(groups.items(), key=lambda kv: kv[1][0]):
        if target == default:
            continue
        print(target, ' '.join(hex(v) for v in vals))
    print('default ->', default, '(switch on %s)' % reg)


if __name__ == '__main__':
    main()
