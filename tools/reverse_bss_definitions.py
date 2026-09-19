"""Usage: python tools/reverse_bss_definitions.py <file.c> [...]

MWCC emits a translation unit's .bss/.sbss objects in REVERSE declaration
order, so to reproduce retail's layout, uninitialized definitions must be
written in reverse of their retail address order. This reverses the (single,
contiguous) run of uninitialized top-level definitions in each file, keeping
each definition's leading/trailing comment lines attached to it.

Check `python tools/matching_section_audit.py` afterwards.
"""
import re, sys

DEF = re.compile(r'^(?:static\s+)?(?:volatile\s+)?[A-Za-z_][\w]*(?:\s+[\w\*]+)*\s*\**\s*\w+\s*(?:\[[^\]]*\])*'
                 r'(?:\s*__attribute__\(\([^)]*\)\))?\s*;'
                 r'|^(?:static\s+)?[A-Za-z_][\w\s\*]*\(\s*\*\s*\w+\s*(?:\[[^\]]*\])*\s*\)\s*\([^)]*\)\s*;')


def entries_of(lines):
    """Return (start, end, entries) for the definition run; entries are lists of lines."""
    idx = [i for i, l in enumerate(lines) if DEF.match(l) and '=' not in l.split('/*')[0]
           and not l.startswith(('extern', 'typedef', 'return'))]
    if len(idx) < 2:
        return None
    start, end = idx[0], idx[-1]
    # extend end over the last definition's trailing comment continuation lines
    while end + 1 < len(lines) and lines[end + 1].startswith((' *', '  ', '\t')) and lines[end + 1].strip():
        end += 1
    entries, cur, pending = [], None, []
    i = start
    in_comment = False
    while i <= end:
        l = lines[i]
        s = l.strip()
        if i in idx:
            cur = pending + [l]
            pending = []
            entries.append(cur)
            in_comment = '/*' in l and '*/' not in l.split('/*', 1)[1]
        elif in_comment or (cur is not None and l.startswith((' *', '  ', '\t')) and s):
            cur.append(l)
            if '*/' in l:
                in_comment = False
        elif not s:
            pass  # blank lines between definitions are dropped
        elif s.startswith(('/*', '//', '*')):
            pending.append(l)
            if s.startswith('/*') and '*/' not in s:
                in_comment = True
                # collect the rest of this standalone comment
                while not lines[i].rstrip().endswith('*/'):
                    i += 1
                    pending.append(lines[i])
                in_comment = False
        else:
            raise ValueError('unexpected line %d inside the definition run: %r' % (i + 1, l))
        i += 1
    if pending:
        entries[-1].extend(pending)
    return start, end, entries


for p in sys.argv[1:]:
    s = open(p, encoding='latin-1', newline='').read()
    nl = '\r\n' if '\r\n' in s else '\n'
    lines = s.split(nl)
    try:
        r = entries_of(lines)
    except ValueError as e:
        print(p, ':', e)
        continue
    if not r:
        print(p, ': fewer than 2 definitions, skipped')
        continue
    start, end, entries = r
    out = [l for e in reversed(entries) for l in e]
    lines[start:end + 1] = out
    open(p, 'w', encoding='latin-1', newline='').write(nl.join(lines))
    print(p, ': reversed %d definitions (lines %d-%d)' % (len(entries), start + 1, end + 1))
