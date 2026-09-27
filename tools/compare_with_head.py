"""Usage: python tools/compare_with_head.py UNIT [UNIT ...]

Per-function mismatch counts against retail for each unit (a path under
src/ without the .c, e.g. game/HolePreviewStateCluster), for HEAD's source
and for the working tree side by side. HEAD's source is compiled against
HEAD's versions of any headers changed since, so a header retype can be
checked for regressions in every unit it touches, including ones that no
longer compile unchanged. Needs a current build (build/GKREB2/obj and
build/GKREB2/src) of each unit.
"""
import os
import re
import shutil
import subprocess
import sys

OUT = 'build/compare_with_head'


def run(args, **kw):
    return subprocess.run(args, capture_output=True, text=True, **kw)


SYMBOL_OPERAND = re.compile(r'[\w@$.]+@(sda21|ha|l)\b|@\d+')


def mismatches(target, obj, fn):
    """Mismatching instructions, not counting ones that differ only in the
    name of a relocation target (a pool literal's @N versus retail's
    symbol name for the same constant)."""
    d = run([sys.executable, 'tools/elfutil.py', 'diff', target, obj, fn, '--full']).stdout
    if 'IS identical' in d:
        return 0
    if not re.search(r'(\d+) mismatches', d):
        return None
    count = 0
    for line in d.splitlines():
        if '<>' not in line:
            continue
        left, right = line.split('<>', 1)
        if SYMBOL_OPERAND.sub('SYM', left).strip() != SYMBOL_OPERAND.sub('SYM', right).strip():
            count += 1
    return count


def functions(target):
    out = run([sys.executable, 'tools/elfutil.py', 'symbols', target]).stdout
    return [name for name, size in
            re.findall(r'^(\S+)\s+addr=\S+ size=0x([0-9a-fA-F]+) shndx=\d+ \(\.text\)', out, re.M)
            if int(size, 16) > 0]


def main():
    units = sys.argv[1:]
    if not units:
        sys.exit(__doc__)
    # Start clean: a header overlay left from an earlier run would shadow
    # the current HEAD's version.
    shutil.rmtree(OUT, ignore_errors=True)
    os.makedirs(OUT)
    headers = run(['git', 'diff', '--name-only', 'HEAD', '--', 'include']).stdout.split()
    for h in headers:
        dst = os.path.join(OUT, h)
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        open(dst, 'wb').write(subprocess.run(['git', 'show', 'HEAD:' + h], capture_output=True).stdout)
    for unit in units:
        obj_now = 'build/GKREB2/src/%s.o' % unit
        target = 'build/GKREB2/obj/%s.o' % unit
        cmd = run(['ninja', '-t', 'commands', obj_now]).stdout.strip().splitlines()[-1]
        flags = cmd.split(' -c ')[0].replace(' -MMD', '')
        src_head = os.path.join(OUT, unit.replace('/', '_') + '.c')
        obj_head = os.path.join(OUT, unit.replace('/', '_') + '.o')
        open(src_head, 'wb').write(subprocess.run(['git', 'show', 'HEAD:src/%s.c' % unit],
                                                  capture_output=True).stdout)
        r = run(flags.replace(' -i include', ' -i %s/include -i include' % OUT) +
                ' -c %s -o %s' % (src_head, obj_head), shell=True)
        if r.returncode:
            print('%s: HEAD version failed to compile\n%s' % (unit, r.stdout[-600:]))
            continue
        for fn in functions(target):
            before = mismatches(target, obj_head, fn)
            after = mismatches(target, obj_now, fn)
            if before == after:
                verdict = ''
            elif after is not None and (before is None or after < before):
                verdict = '  better'
            else:
                verdict = '  WORSE'
            print('%-40s %-40s HEAD=%s now=%s%s' % (unit, fn, before, after, verdict))


if __name__ == '__main__':
    main()
