#!/usr/bin/env python3
"""Give address-named literal-pool symbols the compiler's own `@N` names.

    python tools/literal_pool_names.py [--section .sdata2] [--by-value] [--list] [--renumber] [--apply]

MWCC names a unit's anonymous constants (float literals, string literals,
switch tables) `@N`, local to the object. Where symbols.txt still calls one
of them `lbl_8xxxxxxx`, that slot has no other name, so the real name is the
`@N` our own build of the unit gives the same slot.

For every unit in splits.txt with a range in the section, this compares the
section in our src object with retail's (the extracted obj/ object). Only
when the bytes are identical is the layout trusted: each `lbl_` in the range
that src/include never mention by name, and that starts where one of our
local `@N` symbols starts (with the same size), is renamed to that `@N` and
marked scope:local, like the existing `@N` entries. Without --apply it only
prints the counts and the units whose pools differ.

--by-value also handles a unit whose pool differs from retail's (literals in
another order, or one more or fewer): a retail slot whose bytes occur exactly
once in retail's pool and exactly once in ours, at an `@N` of the same size,
takes that `@N`.
"""
import os
import re
import sys
import subprocess
import collections

sys.path.insert(0, os.path.dirname(__file__))
from elfutil import list_symbols, read_elf_sections, get_str  # noqa: E402

SYMBOLS = 'config/GKREB2/symbols.txt'
# Names that only stand in for a compiler-generated object: address labels,
# dtk's switch-table labels, and the kStr content names strings get while
# they are still referenced by name rather than written as literals.
ANON = r'lbl_[0-9A-F]{8}|jumptable_\w+|kStr\w+'


def unit_ranges(section):
    out = {}
    unit = None
    for line in open('config/GKREB2/splits.txt'):
        m = re.match(r'^(\S.*\.(?:c|cpp|s)):\s*$', line)
        if m:
            unit = m.group(1)
            continue
        m = re.match(r'^\s+(\.\w+)\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)', line)
        if m and unit and m.group(1) == section:
            out[unit] = (int(m.group(2), 16), int(m.group(3), 16))
    return out


def section_data(path, section):
    data = open(path, 'rb').read()
    sections, shstr = read_elf_sections(data)
    for i, s in enumerate(sections):
        if get_str(data, s[0], shstr) == section:
            return data[s[2]:s[2] + s[3]] if s[1] != 8 else bytes(s[3]), i
    return None, None


def main():
    args = sys.argv[1:]
    section = args[args.index('--section') + 1] if '--section' in args else '.sdata2'
    apply = '--apply' in args
    by_value = '--by-value' in args
    listing = '--list' in args
    # --renumber also re-points stale @N names (our numbering shifts as the
    # sources change) at whatever @N our build now gives the same slot.
    anon = ANON + r'|@\d+' if '--renumber' in args else ANON
    # --named also gives k-named pool slots their @N once no source uses the
    # name: the unit writes those constants as literals.
    if '--named' in args:
        anon += r'|k[A-Z]\w*'
    skipped = []
    # Names src/include use in code; a mention inside a comment doesn't count.
    grep = subprocess.run(['git', 'grep', '-hwE', anon, '--', 'src', 'include'],
                          capture_output=True, text=True).stdout.splitlines()
    mentioned = set()
    for line in grep:
        code = line.strip()
        if code.startswith(('*', '/*', '//')):
            continue
        mentioned.update(re.findall(anon, code.split('/*')[0].split('//')[0]))
    # config.yml's force_active list keeps data alive by name.
    mentioned.update(re.findall(r'^  - (\S+)$', open('config/GKREB2/config.yml').read(), re.M))
    lbls = {}
    for line in open(SYMBOLS):
        m = re.match(r'(%s) = (\.\w+):0x([0-9A-F]+);.*?size:0x([0-9A-F]+)' % anon, line)
        if m and m.group(2) == section:
            lbls[int(m.group(3), 16)] = (m.group(1), int(m.group(4), 16))
    renames = {}
    differ = []
    stats = collections.Counter()
    for unit, (start, end) in sorted(unit_ranges(section).items(), key=lambda x: x[1]):
        stem = os.path.splitext(unit)[0]
        src_o = 'build/GKREB2/src/%s.o' % stem
        obj_o = 'build/GKREB2/obj/%s.o' % stem
        inside = [a for a in lbls if start <= a < end]
        if not inside:
            continue
        if not (os.path.exists(src_o) and os.path.exists(obj_o)):
            stats['no object'] += len(inside)
            continue
        ours, shndx = section_data(src_o, section)
        theirs, _ = section_data(obj_o, section)
        # Equal up to trailing zero padding (the section's own alignment) counts.
        same = ours is not None and theirs is not None and ours.rstrip(bytes(1)) == theirs.rstrip(bytes(1))
        if ours is None or theirs is None or (not same and not by_value):
            differ.append((unit, len(inside)))
            stats['pool differs'] += len(inside)
            continue
        locals_ = {}
        for name, value, size, info, sh, secname in list_symbols(src_o):
            if sh == shndx and name.startswith('@'):
                locals_[value] = (name, size)
        if not same:
            # Key each of our @N by its bytes; drop values that repeat.
            ours_by_bytes = collections.defaultdict(list)
            for off, (n, sz) in locals_.items():
                ours_by_bytes[ours[off:off + sz]].append((n, sz))
            theirs_count = collections.Counter(theirs[a - start:a - start + lbls[a][1]] for a in inside)
        for a in inside:
            name, size = lbls[a]
            if same:
                hit = locals_.get(a - start)
            else:
                key = theirs[a - start:a - start + size]
                cands = ours_by_bytes.get(key, [])
                hit = cands[0] if len(cands) == 1 and theirs_count[key] == 1 else None
            if name in mentioned:
                stats['named in src'] += 1
                skipped.append((unit, name, 'named in src'))
            elif hit and (hit[1] == size or (same and hit[1] <= size)):
                if hit[0] != name:
                    # keyed by address: @N names repeat across units
                    renames[a] = hit[0]
                    stats['renamed'] += 1
                else:
                    stats['already named'] += 1
            else:
                stats['no @N at slot'] += 1
                skipped.append((unit, name, 'no @N at slot'))
    for k, v in stats.most_common():
        print('%6d  %s' % (v, k))
    if listing:
        for unit, name, why in skipped:
            print('  %s: %s (%s)' % (unit, name, why))
    for unit, n in sorted(differ, key=lambda x: -x[1])[:25]:
        print('  pool differs: %s (%d)' % (unit, n))
    if apply and renames:
        out = []
        for line in open(SYMBOLS):
            m = re.match(r'(%s)( = (\.\w+):0x([0-9A-F]+);.*)$' % anon, line.rstrip('\n'))
            if m and m.group(3) == section and int(m.group(4), 16) in renames:
                rest = m.group(2)
                if 'scope:' not in rest:
                    rest = re.sub(r'(size:0x[0-9A-Fa-f]+)', r'\1 scope:local', rest, count=1)
                line = renames[int(m.group(4), 16)] + rest + '\n'
            out.append(line)
        open(SYMBOLS, 'w', newline='\n').writelines(out)
        print('applied %d' % len(renames))


if __name__ == '__main__':
    main()
