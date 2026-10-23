#!/usr/bin/env python3
"""Show how MWCC 1.3.2 colors one function's registers.

    python tools/coloring_trace.py src/game/DrawShapePrimitive.c DrawIndexedTriangles

Runs the unit's real compile command (from ninja) under gdb, and stops in
the register allocator of build/compilers/GC/1.3.2/mwcceppc.exe at its
simplify and select steps (addresses found in the 1.3.2 binary, see
.claude/skills/kero-register-tiebreak/SKILL.md, "How MWCC picks
callee-saved registers"). For the function it prints every GPR virtual
register:

    v33 vertices deg=28 -> r28  nbrs: v32 v34 ... | r0 r3 ... r12

deg is the node's degree before simplification. A node is simplified in
a pass once its degree is below K (printed per function), and nodes are
colored in the order listed (last simplified first), so a node simplified
in a later pass gets the higher callee-saved register. By default only
named variables and nodes that got a callee-saved register are shown;
--all shows every node. The output object is a scratch file; the build is
not touched. Linux only (gdb and wibo).
"""
import os
import re
import shlex
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

GDB_SCRIPT = r'''
import gdb, struct
OUT = open(OUT_PATH, 'w')
def mem(a, n): return bytes(gdb.selected_inferior().read_memory(a, n))
def u32(a): return struct.unpack('<I', mem(a, 4))[0]
def s16(a): return struct.unpack('<h', mem(a, 2))[0]
def u16(a): return struct.unpack('<H', mem(a, 2))[0]
GRAPH, FIRST, COUNT, CLASS = 0x5e87d0, 0x5e8778, 0x5e8a7c, 0x5e931f
GPR = 4
def esp(): return int(gdb.parse_and_eval('$rsp')) & 0xffffffff
def name_of(obj):
    if not obj: return '-'
    try:
        p = u32(obj + 0xa)
        nm = mem(p + 10, 64).split(b'\0')[0]
        return nm.decode('latin-1') or '?'
    except Exception:
        return '?'
st = {'fn': '?', 'nodes': {}, 'K': 0, 'pass': {}, 'stack': 0}
class Driver(gdb.Breakpoint):
    def stop(self):
        st['fn'] = name_of(u32(esp() + 4)); return False
class Simplify(gdb.Breakpoint):
    def stop(self):
        st['pass'] = {}
        if mem(CLASS, 1)[0] != GPR: st['nodes'] = None; return False
        first, count = u32(FIRST + 4 * GPR), u32(COUNT + 4 * GPR)
        nodes = {}
        for i in range(first, count):
            n = u32(u32(GRAPH) + 4 * i)
            nb = [s16(n + 0x1a + 2 * k) for k in range(s16(n + 0x18))]
            nodes[i] = (name_of(u32(n + 4)), s16(n + 0x12), u16(n + 0x16), nb)
        st['nodes'] = nodes; return False
class K(gdb.Breakpoint):
    def stop(self):
        st['K'] = u32(esp()); return False
class AfterSimplify(gdb.Breakpoint):
    def stop(self):
        st['stack'] = int(gdb.parse_and_eval('$rax')) & 0xffffffff; return False
class AfterSelect(gdb.Breakpoint):
    def stop(self):
        if st['nodes'] is None: return False
        n, order = st['stack'], []
        while n:
            order.append((s16(n + 0x10), s16(n + 0x14))); n = u32(n)
        OUT.write(f"== {st['fn']} K={st['K']}\n")
        for v, r in order:
            nm, deg, fl, nb = st['nodes'][v]
            virt = ' '.join(f'v{x}' for x in sorted(x for x in nb if x >= 32))
            phys = ' '.join(f'r{x}' for x in sorted(x for x in nb if x < 32))
            OUT.write(f'  v{v} {nm} deg={deg} flags={fl:x} -> r{r}  nbrs: {virt} | {phys}\n')
        OUT.flush()
        return False
gdb.execute('set pagination off'); gdb.execute('set confirm off')
for sig in ('SIGSEGV', 'SIGILL', 'SIGSYS', 'SIGUSR1'):
    gdb.execute(f'handle {sig} nostop noprint pass')
gdb.execute('break wibo::Executable::resolveImports')
gdb.execute('run'); gdb.execute('delete')
Driver('*0x5077b0'); Simplify('*0x507b50'); K('*0x507b66'); AfterSimplify('*0x507890'); AfterSelect('*0x507896')
gdb.execute('continue')
OUT.close()
'''


def compile_command(src):
    obj = 'build/GKREB2/' + src[:-2] + '.o'
    cmd = subprocess.run(['ninja', '-t', 'commands', obj], cwd=ROOT, capture_output=True, text=True,
                         check=True).stdout.strip().splitlines()[-1]
    cmd = cmd.split(' && ')[0]
    if '1.3.2/mwcceppc.exe' not in cmd:
        sys.exit(f'{src} is not built with MWCC 1.3.2; this tool only knows that binary')
    return shlex.split(cmd)


def main():
    if len([a for a in sys.argv[1:] if a != '--all']) < 1:
        sys.exit(__doc__)
    show_all = '--all' in sys.argv
    rest = [a for a in sys.argv[1:] if a != '--all']
    src, funcs = rest[0], rest[1:]
    args = compile_command(src)
    with tempfile.TemporaryDirectory() as tmp:
        args[args.index('-o') + 1] = os.path.join(tmp, 'out.o')
        args = [a for a in args if a != '-MMD']
        out = os.path.join(tmp, 'trace.txt')
        script = os.path.join(tmp, 'trace.py')
        open(script, 'w').write(f'OUT_PATH = {out!r}\n' + GDB_SCRIPT)
        subprocess.run(['gdb', '-q', '-batch', '-x', script, '--args'] + args, cwd=ROOT,
                       capture_output=True, text=True)
        text = open(out).read() if os.path.exists(out) else ''
    if not text:
        sys.exit('no trace produced (did the compile fail?)')
    blocks = re.split(r'(?m)^(?==\= )', text)
    shown = [b for b in blocks if b.strip() and (not funcs or b.split()[1] in funcs)]
    if not show_all:
        shown = [''.join(l for l in b.splitlines(True)
                         if l.startswith('==') or l.split()[1] != '-' or int(l.split('-> r')[1].split()[0]) >= 13)
                 for b in shown]
    print(''.join(shown) if shown else f'no GPR coloring for {", ".join(funcs)}', end='')


if __name__ == '__main__':
    main()
