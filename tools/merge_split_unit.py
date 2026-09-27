"""Usage: python tools/merge_split_unit.py <prev_unit.c> <unit.c> [--dry-run]

Folds <unit.c> into <prev_unit.c> when the split between them cuts through one
original translation unit (e.g. a Matching unit's .data/.bss/.sbss starting at
an address that isn't 8-aligned - MWCC always 8-aligns those sections, so the
piece can only link at its retail address as part of the unit before it).

- appends <unit.c>'s source to <prev_unit.c> (skipping #include lines the
  destination already has)
- extends <prev_unit.c>'s split ranges over <unit.c>'s (a section both have
  must be contiguous; one only <unit.c> has is added) and removes <unit.c>'s
  splits.txt block
- removes <unit.c>'s Object(...) line from configure.py and deletes the file

Paths are relative to src/ (e.g. game/GameStates.c). Rebuild afterwards and
check `python tools/matching_section_audit.py`.
"""
import os, re, subprocess, sys

SPLITS = 'config/GKREB2/splits.txt'


def read(p):
    with open(p, encoding='latin-1', newline='') as f:
        return f.read()


def write(p, s):
    with open(p, 'w', encoding='latin-1', newline='') as f:
        f.write(s)


def unit_blocks(text, nl):
    """Return {unit: (start_idx, end_idx, {section: (start, end)})} for splits.txt."""
    out = {}
    for m in re.finditer(r'^(\S[^\r\n]*):' + re.escape(nl) + r'((?:\t[^\r\n]*' + re.escape(nl) + r')*)', text, re.M):
        secs = {}
        for sm in re.finditer(r'\t(\.\w+)\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)', m.group(2)):
            secs[sm.group(1)] = (int(sm.group(2), 16), int(sm.group(3), 16))
        out[m.group(1)] = (m.start(), m.end(), secs)
    return out


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    dry = '--dry-run' in sys.argv
    prev, unit = args
    s = read(SPLITS)
    nl = '\r\n' if '\r\n' in s else '\n'
    blocks = unit_blocks(s, nl)
    if prev not in blocks or unit not in blocks:
        sys.exit('unit not found in splits.txt: %s' % (prev if prev not in blocks else unit))
    psecs, usecs = blocks[prev][2], blocks[unit][2]
    for sec, (a, b) in usecs.items():
        if sec in psecs and psecs[sec][1] != a:
            sys.exit('%s %s (%#x) is not contiguous with %s (%s)' % (unit, sec, a, prev, psecs.get(sec)))
    # rewrite prev's ranges
    pstart, pend, _ = blocks[prev]
    pblock = s[pstart:pend]
    order = ['.init', '.text', '.ctors', '.dtors', '.rodata', '.data', '.bss', '.sdata', '.sbss', '.sdata2', '.sbss2']
    for sec, (a, b) in usecs.items():
        if sec not in psecs:
            # prev has no such section: insert the piece's range in section order
            line = '	%-11s start:0x%08X end:0x%08X' % (sec, a, b) + nl
            later = [m for m in re.finditer(r'	(\.\w+)\s', pblock) if order.index(m.group(1)) > order.index(sec)]
            at = later[0].start() if later else len(pblock)
            pblock = pblock[:at] + line + pblock[at:]
            continue
        pa = psecs[sec][0]
        pblock = re.sub(r'(\t' + re.escape(sec) + r'\s+start:0x%08X end:)0x[0-9A-Fa-f]+' % pa,
                        lambda m: m.group(1) + '0x%08X' % b, pblock, flags=re.I)
    ustart, uend, _ = blocks[unit]
    # remove the unit block plus one following blank line
    tail = s[uend:]
    if tail.startswith(nl):
        uend += len(nl)
    new = s[:pstart] + pblock + s[pend:ustart] + s[uend:] if ustart > pstart else None
    if new is None:
        sys.exit('expected %s to follow %s in splits.txt' % (unit, prev))

    psrc, usrc = 'src/' + prev, 'src/' + unit
    pc, uc = read(psrc), read(usrc)
    snl = '\r\n' if '\r\n' in pc else '\n'
    # this merge works line by line, so a comment trailing an #include that
    # wraps onto further lines would be split from its include; drop it
    uc = re.sub(r'^([ \t]*#include[^\r\n]*?)[ \t]*/\*(?:(?!\*/)[^\r\n])*\r?\n.*?\*/',
                r'\1', uc, flags=re.M | re.S)
    # includes go into prev's include block; externs prev already declares are dropped
    plines = pc.splitlines()
    have = set(l.strip() for l in plines)
    new_includes = [l for l in uc.splitlines() if l.strip().startswith('#include') and l.strip() not in have]
    body = snl.join(l for l in uc.splitlines()
                    if not (l.strip().startswith('#include') or (l.startswith('extern ') and l.rstrip().endswith(';') and l.strip() in have)))
    last_inc = max([i for i, l in enumerate(plines) if l.strip().startswith('#include')], default=-1)
    plines[last_inc + 1:last_inc + 1] = new_includes
    merged = snl.join(plines).rstrip() + snl + snl + re.sub(r'^(\s*\r?\n)+', '', body).rstrip() + snl

    cfg = read('configure.py')
    # per-object compile flags must survive the merge: a unit compiled with
    # its own extra_cflags was compiled that way as part of the whole TU
    def flags_of(u):
        m = re.search(r'Object\(\w+, "' + re.escape(u) + r'"(, extra_cflags=\[[^\]]*\])?', cfg)
        return m.group(1) if m else None
    uflags, pflags = flags_of(unit), flags_of(prev)
    if uflags and uflags != pflags:
        if pflags:
            sys.exit('%s and %s have different extra_cflags; merge by hand' % (prev, unit))
        cfg = re.sub(r'(Object\(\w+, "' + re.escape(prev) + r'")', lambda m: m.group(1) + uflags, cfg, count=1)
        print('carried %s over from %s' % (uflags.lstrip(', '), unit))
    cfg2, n = re.subn(r'^[ \t]*Object\(\w+, "' + re.escape(unit) + r'"[^\r\n]*\r?\n', '', cfg, flags=re.M)
    if n != 1:
        sys.exit('expected exactly one configure.py Object line for %s, found %d' % (unit, n))
    print('merge %s -> %s: %s' % (unit, prev, ', '.join('%s %#x-%#x' % (k, *v) for k, v in usecs.items())))
    if dry:
        return
    write(SPLITS, new)
    write(psrc, merged)
    write('configure.py', cfg2)
    if subprocess.run(['git', 'rm', '-q', usrc], capture_output=True).returncode:
        os.remove(usrc)  # never committed, so git can't remove it


main()
