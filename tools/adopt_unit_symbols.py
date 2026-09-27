"""Usage: python tools/adopt_unit_symbols.py <unit> [<unit> ...] [--apply] [--from-elf]
   e.g. python tools/adopt_unit_symbols.py zlib/inftrees zlib/inflate --apply

For a unit that owns its data sections in splits.txt and whose compiled
sections have retail's exact size (i.e. it links byte-exact), replaces the
symbols.txt entries inside each owned .rodata/.data/.sdata/.sdata2/.bss/
.sbss range with our compiled object's own symbols: real names for named
objects, MWCC's anonymous pool/jump-table/string names (@N) and
function-local statics (name$N) as scope:local. Afterwards rawdiff shows
retail and our object referencing identical symbol names, so the unit's
functions come out IDENTICAL rather than "relocation differs".

Existing entries' annotations (data:, align:) are kept when an entry with
the same address and size survives. Global names already used elsewhere in
symbols.txt are refused. Delete build/GKREB2/config.json afterwards, then
check `ninja build/GKREB2/ok` and rawdiff.

When the linker dead-strips some of a section's objects, our compiled
section is larger than retail's and is skipped; --from-elf instead takes
that range's names from the freshly linked build/GKREB2/main.elf (the unit
must be Matching and main.dol OK).
"""
import re, struct, sys

sys.path.insert(0, 'tools')
from elfutil import read_elf_sections, get_str  # noqa: E402

SECS = ('.rodata', '.data', '.sdata', '.sdata2', '.bss', '.sbss')
units = [a.rstrip('/').removesuffix('.c') for a in sys.argv[1:] if not a.startswith('--')]
apply = '--apply' in sys.argv

splits, unit = {}, None
for l in open('config/GKREB2/splits.txt', encoding='utf-8'):
    m = re.match(r'^(\S.*):\s*$', l)
    if m:
        unit = m.group(1)
        continue
    m = re.match(r'\s+(\.\w+)\s+start:0x(\w+) end:0x(\w+)', l)
    if m and unit:
        splits.setdefault(unit, {})[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))

path = 'config/GKREB2/symbols.txt'
lines = open(path, encoding='utf-8', newline='').read().split('\n')
ENTRY = re.compile(r'^(\S+) = (\.\w+):0x([0-9A-Fa-f]+); // (.*)$')


def parse(line):
    m = ENTRY.match(line.rstrip('\r'))
    if not m:
        return None
    return m.group(1), m.group(2), int(m.group(3), 16), m.group(4)


def objsyms(obj, sec):
    d = open(obj, 'rb').read()
    secs, sh = read_elf_sections(d)
    names = [get_str(d, s[0], sh) for s in secs]
    idx = [i for i, n in enumerate(names) if n == sec]
    if not idx:
        return None, []
    st = [s for s in secs if s[1] == 2][0]
    stro = secs[st[4]][2]
    out = []
    for i in range(st[3] // 16):
        no, val, sz, info, oth, shn = struct.unpack('>IIIBBH', d[st[2] + i * 16:st[2] + i * 16 + 16])
        n = get_str(d, no, stro)
        if shn == idx[0] and info & 0xF == 1 and n:
            body = d[secs[idx[0]][2] + val:secs[idx[0]][2] + val + sz] if secs[idx[0]][1] != 8 else b''
            is_str = sz > 1 and body.endswith(b'\0') and all(32 <= c < 127 or c in (9, 10, 13) for c in body[:-1])
            out.append((val, sz, n, info >> 4 == 0, is_str))
    return secs[idx[0]][3], sorted(out)


def section_bytes(obj, sec):
    """The raw contents of section `sec` in `obj`, or None (absent or bss)."""
    d = open(obj, 'rb').read()
    secs, sh = read_elf_sections(d)
    for s in secs:
        if get_str(d, s[0], sh) == sec and s[1] != 8:
            return d[s[2]:s[2] + s[3]]
    return None


_elf_cache = []


def elfsyms(a, b):
    """Object symbols of the linked main.elf inside [a, b), as (offset, size,
    name, local, is_str). Used when the linker dead-stripped part of a
    section, so our object's section no longer lines up with retail's."""
    if not _elf_cache:
        d = open('build/GKREB2/main.elf', 'rb').read()
        secs, sh = read_elf_sections(d)
        st = [s for s in secs if s[1] == 2][0]
        stro = secs[st[4]][2]
        for i in range(st[3] // 16):
            no, val, sz, info, oth, shn = struct.unpack('>IIIBBH', d[st[2] + i * 16:st[2] + i * 16 + 16])
            n = get_str(d, no, stro)
            if info & 0xF == 1 and n and 0 < shn < len(secs):
                s = secs[shn]
                body = d[s[2] + val - s[5]:s[2] + val - s[5] + sz] if s[1] != 8 else b''
                is_str = sz > 1 and body.endswith(b'\0') and all(32 <= c < 127 or c in (9, 10, 13) for c in body[:-1])
                _elf_cache.append((val, sz, n, info >> 4 == 0, is_str))
    return sorted((v - a, sz, n, loc, st) for v, sz, n, loc, st in _elf_cache if a <= v < b)


globals_elsewhere = set()
changes = []  # (sec, start, end, [(addr, newline)])
for u in units:
    secs = splits.get(u + '.c')
    if not secs:
        sys.exit('%s: not in splits.txt' % u)
    obj = 'build/GKREB2/src/%s.o' % u
    for sec, (a, b) in secs.items():
        if sec not in SECS:
            continue
        size, syms = objsyms(obj, sec)
        if size is None:
            print('# %s %s: not in our object, skipped' % (u, sec))
            continue
        if size != b - a and (size + 7) & ~7 != b - a and (size + 3) & ~3 != b - a:
            if '--from-elf' not in sys.argv:
                print('# %s %s: compiled %#x vs split %#x, skipped (--from-elf uses the linked names)' % (u, sec, size, b - a))
                continue
            syms = elfsyms(a, b)
            print('# %s %s: compiled %#x vs split %#x, using main.elf' % (u, sec, size, b - a))
        else:
            # same size isn't enough: names are adopted by offset, so the
            # contents must be retail's too (a pool in a different order
            # would give retail's constants the wrong names)
            ours = section_bytes(obj, sec)
            theirs = section_bytes('build/GKREB2/obj/%s.o' % u, sec)
            if ours is not None and theirs is not None and ours[:len(theirs)] != theirs[:len(ours)]:
                print('# %s %s: contents differ from retail, skipped' % (u, sec))
                n = min(len(ours), len(theirs)) // 4
                for k in range(n):
                    ow, tw = ours[k * 4:k * 4 + 4], theirs[k * 4:k * 4 + 4]
                    of, tf = struct.unpack('>f', ow)[0], struct.unpack('>f', tw)[0]
                    print('#   %08X  ours %s (%.7g)  retail %s (%.7g)%s' % (
                        a + k * 4, ow.hex(), of, tw.hex(), tf, '' if ow == tw else '   <-- differs'))
                continue
        old = {}
        for ln in lines:
            p = parse(ln)
            if p and p[1] == sec and a <= p[2] < b:
                old[p[2]] = p
        new = []
        for val, sz, n, local, is_str in syms:
            addr = a + val
            ann = ['type:object', 'size:%#X' % sz if sz else 'size:0x0']
            ann[1] = 'size:0x%X' % sz
            if local:
                ann.append('scope:local')
            else:
                ann.append('scope:global')
            prev = old.get(addr)
            if prev:
                m = re.search(r'size:0x([0-9A-Fa-f]+)', prev[3])
                if m and int(m.group(1), 16) == sz:
                    ann += [t for t in prev[3].split() if t.startswith(('align:', 'data:'))]
            if is_str and not any(t.startswith('data:') for t in ann):
                ann.append('data:string')
            new.append((addr, '%s = %s:0x%08X; // %s' % (n, sec, addr, ' '.join(ann)), n, local))
        for addr, line, n, local in new:
            prev = old.get(addr)
            print('%-8s %08X %-28s -> %s' % (sec, addr, prev[0] if prev else '(none)', n))
        for addr in sorted(set(old) - {x[0] for x in new}):
            print('%-8s %08X %-28s -> (removed)' % (sec, addr, old[addr][0]))
        changes.append((sec, a, b, new))

existing_global = {}
for ln in lines:
    p = parse(ln)
    if p and 'scope:local' not in p[3]:
        existing_global[p[0]] = (p[1], p[2])
for sec, a, b, new in changes:
    for addr, line, n, local in new:
        if not local and n in existing_global and existing_global[n] != (sec, addr):
            sys.exit('global name %s already used at %s:%08X' % (n, *existing_global[n]))

if apply and changes:
    out = []
    pending = {(sec, a): new for sec, a, b, new in changes}
    ranges = [(sec, a, b) for sec, a, b, _ in changes]
    inserted = set()
    for ln in lines:
        p = parse(ln)
        hit = p and next(((s, a, b) for s, a, b in ranges if p[1] == s and a <= p[2] < b), None)
        if hit:
            if (hit[0], hit[1]) not in inserted:
                inserted.add((hit[0], hit[1]))
                out.extend(x[1] for x in pending[(hit[0], hit[1])])
            continue
        # a range with no old entries at all: insert before the first later address in that section
        for s, a, b in ranges:
            if (s, a) not in inserted and p and p[1] == s and p[2] >= b:
                inserted.add((s, a))
                out.extend(x[1] for x in pending[(s, a)])
        out.append(ln)
    open(path, 'w', encoding='utf-8', newline='').write('\n'.join(out))
    print('updated %s; rm build/GKREB2/config.json and rebuild' % path)
