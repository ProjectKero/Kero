"""Usage: python tools/matching_section_audit.py

For every Object(Matching, ...) in configure.py, compare the retail obj/
and our src/ object's allocated sections (name -> size). Symbol-level rawdiff
can't see a whole object landing in the wrong section."""
import os, re, sys

sys.path.insert(0, 'tools')
from elfutil import read_elf_sections, get_str  # noqa: E402

ALLOC = ('.text', '.data', '.rodata', '.sdata', '.sdata2', '.bss', '.sbss', '.sbss2', '.ctors', '.dtors', '.init')


def sections(p):
    d = open(p, 'rb').read()
    secs, sh = read_elf_sections(d)
    out = {}
    for s in secs:
        n = get_str(d, s[0], sh)
        if n in ALLOC and s[3]:
            out[n] = out.get(n, 0) + s[3]
    return out


units = re.findall(r'Object\(Matching, "([^"]+)\.(?:c|cpp|s)"', open('configure.py', encoding='utf-8').read())
bad = 0
for u in units:
    o = 'build/GKREB2/obj/%s.o' % u
    s = 'build/GKREB2/src/%s.o' % u
    if not (os.path.exists(o) and os.path.exists(s)):
        continue
    so, ss = sections(o), sections(s)
    if so != ss:
        bad += 1
        print('%-55s retail=%s ours=%s' % (u, {k: hex(v) for k, v in so.items()}, {k: hex(v) for k, v in ss.items()}))
print('checked', len(units), 'mismatched', bad)
