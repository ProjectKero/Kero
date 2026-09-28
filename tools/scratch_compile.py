"""Compile a scratch C file with an existing unit's exact compiler command.

usage: python tools/scratch_compile.py <unit .o> <scratch.c> <out.o>

`<unit .o>` is a build target such as build/GKREB2/src/game/Foo.o; its
`ninja -t commands` line supplies the compiler and every flag. Useful for
trying a fused TU or a variant without touching src/, then comparing with
`python tools/elfutil.py diff build/GKREB2/obj/<unit>.o <out.o> <symbol>`.
"""
import os
import shlex
import subprocess
import sys


def main():
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    unit, src, out = sys.argv[1:4]
    lines = subprocess.run(['ninja', '-t', 'commands', unit], capture_output=True, text=True).stdout.strip().splitlines()
    if not lines:
        sys.exit('no ninja command for %s' % unit)
    args = shlex.split(lines[-1].replace(os.sep, '/'))
    c = args.index('-c')
    args = [a for a in args[:c] if a != '-MMD'] + ['-c', src, '-o', out]
    args[0] = os.path.abspath(args[0])
    result = subprocess.run(args, capture_output=True, text=True)
    sys.stdout.write(result.stdout)
    sys.stderr.write(result.stderr)
    sys.exit(result.returncode)


if __name__ == '__main__':
    main()
