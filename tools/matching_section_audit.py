"""Usage: python tools/matching_section_audit.py [--verbose]

For every Object(Matching, ...) in configure.py, compare the retail obj/ and
our src/ object's layout: allocated section names/sizes, and each global
symbol's section/offset/size. Per-symbol rawdiff can't see an object that
compiles into the wrong section, emits extra dead copies/literal pools, or
defines its functions/data in a different order than retail."""
import os, re, struct, sys

sys.path.insert(0, 'tools')
from elfutil import read_elf_sections, get_str  # noqa: E402

ALLOC = ('.text', '.data', '.rodata', '.sdata', '.sdata2', '.bss', '.sbss', '.sbss2', '.ctors', '.dtors', '.init')


def layout(p):
    d = open(p, 'rb').read()
    secs, sh = read_elf_sections(d)
    names = [get_str(d, s[0], sh) for s in secs]
    sizes = {}
    for n, s in zip(names, secs):
        if n in ALLOC and s[3]:
            sizes[n] = sizes.get(n, 0) + s[3]
    globs = {}
    st = [s for s in secs if s[1] == 2][0]
    stro = secs[st[4]][2]
    for i in range(st[3] // 16):
        no, val, sz, info, oth, shn = struct.unpack('>IIIBBH', d[st[2] + i * 16:st[2] + i * 16 + 16])
        if info >> 4 != 1 or not (0 < shn < len(names)) or names[shn] not in ALLOC:
            continue
        globs[get_str(d, no, stro)] = (names[shn], val, sz)
    return sizes, globs


verbose = '--verbose' in sys.argv
units = re.findall(r'Object\(Matching, "([^"]+)\.(?:c|cpp|s)"', open('configure.py', encoding='utf-8').read())
bad = 0
for u in units:
    o = 'build/GKREB2/obj/%s.o' % u
    s = 'build/GKREB2/src/%s.o' % u
    if not (os.path.exists(o) and os.path.exists(s)):
        continue
    (so, go), (ss, gs) = layout(o), layout(s)
    moved = [n for n in go if n in gs and gs[n] != go[n]]
    if so != ss or moved:
        bad += 1
        print('%-55s retail=%s ours=%s' % (u, {k: hex(v) for k, v in so.items()}, {k: hex(v) for k, v in ss.items()}))
        if moved:
            print('    %d global(s) at different section/offset/size, e.g. %s: retail %s ours %s'
                  % (len(moved), moved[0], go[moved[0]], gs[moved[0]]))
            if verbose:
                for n in moved[1:]:
                    print('      %s: retail %s ours %s' % (n, go[n], gs[n]))
print('checked', len(units), 'mismatched', bad)
