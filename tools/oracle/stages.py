#!/usr/bin/env python3
"""The real 1.3.2 compiler's PCode at every optimizer stage, for one function.

The relinked oracle binary (MWCC_ORACLE_ROOT/build/GC_1_3_2/oracle/mwcceppc.exe)
hooks COptimizer_Optimize and the passes it runs (crates/mwcc-oracle-hooks
src/blocks.rs); with MWCC_ORACLE_STAGES=1 it snapshots the whole function's
PCode around each one, and the allocator adds its per-class snapshots. Stages,
in order (some repeat once per optimizer round):

    codegen            straight out of instruction selection: before value
                       numbering, copy propagation and add propagation
    detect.before/after, codemotion.*, sr.* (strength reduction),
    looptx.* (loop transformations), constprop.*
    optimized          after COptimizer_Optimize, before pre-RA scheduling
    precolor.fpr/gpr   what the colourer sees: pre-RA scheduled, coalesced

Usage:
    MWCC_ORACLE_ROOT=... python tools/oracle/stages.py src/game/Foo.c Func
        lists the stages
    ... stages.py src/game/Foo.c Func codegen precolor.gpr   (or stage numbers)
        prints those snapshots: one block per `-- B<index>` line, each
        instruction as `op dst=, src, ...  ;line flags`; `rN=` is a def,
        `rN` a use; virtual registers are >= 32, memory operands name their
        object (`@1057+4[1]` = 4 bytes into stack temp @1057).
    --names     also print the GPR virtual registers' object names
                (`32:screen 33:frogId ... 49:@1047 ...`), from the allocator
    --graph OUT write the interference graph (--graph-class GPR|FPR, default
                GPR), simplify order and select
                colours as JSON (input for colour_dfs.py)
    --trace T   reuse a trace written earlier instead of compiling
    --write-trace T
                compile and write the trace to T instead of /tmp/stages.trace
                (lets several variant compiles run at once)

SRC can be any file (a variant copy); it is compiled with the unit's real
ninja flags. A compile takes ~13 s.
"""
import argparse
import json
import os
import re
import shlex
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
MWCC = os.environ.get('MWCC_ORACLE_ROOT')

CLASS = {4: 'r', 3: 'f', 1: 'cr', 0: 'spr', 2: 'v'}


def compile_trace(src, unit_src, trace):
    if not MWCC:
        sys.exit('set MWCC_ORACLE_ROOT to a built mwcc-tools checkout')
    unit = os.path.splitext(os.path.relpath(unit_src, 'src'))[0]
    cmd = subprocess.run(['ninja', '-t', 'commands', f'build/GKREB2/src/{unit}.o'], cwd=ROOT,
                         capture_output=True, text=True, check=True).stdout.strip().split('\n')[-1]
    cmd = cmd.split(' && ')[0]
    args = shlex.split(cmd)
    i = next(k for k, a in enumerate(args) if a.endswith('mwcceppc.exe'))
    args[i] = os.path.join(MWCC, 'build/GC_1_3_2/oracle/mwcceppc.exe')
    out = args.index('-o')
    args[out + 1] = trace + '.o'
    args = [a for a in args if a != '-MMD']
    args[args.index('-c') + 1] = os.path.abspath(src)
    if os.path.exists(trace):
        os.remove(trace)  # the oracle appends to an existing trace file
    env = dict(os.environ, MWCC_ORACLE_STAGES='1', MWCC_ORACLE_NAMES='1', MWCC_ORACLE_TRACE_FILE=trace)
    r = subprocess.run(args, cwd=ROOT, env=env, capture_output=True, text=True)
    if r.returncode:
        sys.exit(r.stdout + r.stderr)


def operand(h, objs):
    b = bytes.fromhex(h)
    k = b[0]
    if k == 0:
        flags, reg = struct.unpack_from('<Hh', b, 2)
        return f"{CLASS.get(b[1], '?')}{reg}" + ('=' if flags & 2 else '')
    if k == 2:
        return str(struct.unpack_from('<i', b, 2)[0])
    if k == 3:
        v = struct.unpack_from('<i', b, 2)[0]
        o = struct.unpack_from('<I', b, 6)[0]
        return f"{objs.get(o, hex(o))}{'+' + str(v) if v else ''}[{b[1]}]"
    if k == 4:
        return 'L%x' % struct.unpack_from('<I', b, 2)[0]
    if k == 6:
        return ''
    return f'k{k}:{h}'


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('src')
    ap.add_argument('func')
    ap.add_argument('stages', nargs='*')
    ap.add_argument('--unit', help='unit source whose flags to use (default: SRC)')
    ap.add_argument('--trace')
    ap.add_argument('--write-trace')
    ap.add_argument('--names', action='store_true')
    ap.add_argument('--graph')
    ap.add_argument('--graph-class', default='GPR', choices=['GPR', 'FPR'],
                    help='which class --graph writes (default GPR)')
    ap.add_argument('--calls', action='store_true', help="print calls' clobber lists in full")
    a = ap.parse_args()

    trace = a.trace or a.write_trace or '/tmp/stages.trace'
    if not a.trace:
        compile_trace(a.src, a.unit or a.src, trace)
    lines = open(trace, errors='replace').read().split('\n')

    ops, objs = {}, {}
    for l in lines:
        if l.startswith('pc.opcode'):
            m = re.match(r'pc.opcode op=(\d+) rank=\d+ name=(\S+)', l)
            ops[int(m[1])] = m[2].lower()
        elif l.startswith('pc.object'):
            m = re.match(r'pc.object p=([0-9a-f]+) name=(.*)', l)
            objs[int(m[1], 16)] = m[2]

    cur, n, stages = None, 0, []
    for l in lines:
        m = re.match(r'st\.(\S+) function=(\S+)', l)
        if m:
            cur = m[1] if m[2] == a.func else None
            if cur:
                n += 1
                stages.append(f'{n}:{cur}')
            continue
        if cur is None or not a.stages or not (cur in a.stages or str(n) in a.stages):
            continue
        if l.startswith('st.block'):
            m = re.match(r'st.block p=(\S+) index=(\d+) weight=(\d+)', l)
            print(f'-- B{m[2]} w={m[3]}  [{n}:{cur}]')
        elif l.startswith('st.i '):
            m = re.match(r'st.i p=(\S+) op=(\d+) flags=(\S+) n=\d+ line=(-?\d+) ops=(.*)', l)
            os_ = [x for x in (operand(h, objs) for h in m[5].split()) if x]
            name = ops.get(int(m[2]), m[2])
            if name in ('bl', 'bctrl') and not a.calls:
                os_ = [x for x in os_ if not x.endswith('=')]
            print(f"  {name:8s} {', '.join(os_)}   ;{m[4]} {m[3]}")
    if not a.stages:
        print(' '.join(stages))

    gpr = [k for k, l in enumerate(lines) if l.startswith(f'st.precolor.gpr function={a.func} ')]
    if not gpr or not (a.names or a.graph):
        return
    end = gpr[0]
    # A function with no float values has no FPR stage: start from its own optimized snapshot.
    fpr = max(k for k in range(end) if lines[k].startswith('st.precolor.fpr')
              or lines[k].startswith(f'st.optimized function={a.func} '))
    if a.names:
        vals = [lines[k] for k in range(fpr, end) if lines[k].startswith('ra.value')]
        print(' '.join(re.sub(r'ra.value v=(\d+).*name=(.*)', r'\1:\2', x) for x in vals))
    if a.graph:
        cls = {'GPR': 4, 'FPR': 3}[a.graph_class]
        g = max(k for k in range(end) if lines[k].startswith(f'ra.graph cls={cls}'))
        nodes, p2v, i = {}, {}, g + 1
        while lines[i].startswith('ra.node'):
            m = re.match(r'ra.node v=(\d+) p=(\S+) deg=(\d+) flags=(\S+) color=(-?\d+) n=(.*)', lines[i])
            nodes[int(m[1])] = dict(deg=int(m[3]), flags=int(m[4], 16), color=int(m[5]),
                                    n=[int(x) for x in m[6].split(',') if x])
            p2v[m[2]] = int(m[1])
            i += 1
        while not lines[i].startswith(f'ra.order cls={cls}'):
            i += 1
        order = [p2v[x.split(':')[0]] for x in lines[i].split('v=')[1].split(',') if x]
        while not lines[i].startswith(f'ra.select cls={cls}'):
            i += 1
        sel = [(p2v[x.split(':')[0]], int(x.split(':')[1])) for x in lines[i].split('v=')[1].split(',') if x]
        json.dump(dict(nodes=nodes, order=order, sel=sel), open(a.graph, 'w'))


if __name__ == '__main__':
    main()
