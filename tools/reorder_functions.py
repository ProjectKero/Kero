"""Usage: python tools/reorder_functions.py <unit> [--deferred] [--dry-run]
   e.g. python tools/reorder_functions.py TRK_MINNOW_DOLPHIN/Portable/serpoll

Rewrites src/<unit>.c so its top-level function definitions appear in the
same order as retail's .text (read from build/GKREB2/obj/<unit>.o). MWCC
emits functions in source order, so a different order shifts every function
after the first mismatch. Each function moves together with the comment
block directly above it; everything else (includes, externs, statics, data)
stays where it is. For a library built with `-inline deferred` (MSL_C,
OdemuExi2), MWCC emits functions in REVERSE definition order, so pass
--deferred to write them in reverse retail order. Functions only our source has (e.g. static helpers that
retail inlined) keep their position relative to the next retail function.
--glue lets declarations/data sitting between two definitions move with the
definition below them (otherwise such files are refused); data order can
change, so check `ninja build/GKREB2/ok` afterwards.

Reordering can change what -inline auto inlines (a callee must be defined
before its caller), so rawdiff every function afterwards.
"""
import re, struct, sys

sys.path.insert(0, 'tools')
from elfutil import read_elf_sections, get_str  # noqa: E402


def retail_order(obj):
    d = open(obj, 'rb').read()
    secs, sh = read_elf_sections(d)
    names = [get_str(d, s[0], sh) for s in secs]
    st = [s for s in secs if s[1] == 2][0]
    stro = secs[st[4]][2]
    out = []
    for i in range(st[3] // 16):
        no, val, sz, info, oth, shn = struct.unpack('>IIIBBH', d[st[2] + i * 16:st[2] + i * 16 + 16])
        if info & 0xF == 2 and 0 < shn < len(names) and names[shn] == '.text':
            out.append((val, get_str(d, no, stro)))
    return [n for v, n in sorted(out)]


FUNC = re.compile(r'^(?:static\s+|inline\s+|asm\s+)*[A-Za-z_][\w\s\*]*?\b(\w+)\s*\([^;]*$')


def blocks(lines):
    """Yield (start, end, name) for each top-level function definition incl. its leading comment."""
    out = []
    i = 0
    n = len(lines)
    while i < n:
        m = FUNC.match(lines[i])
        if m and not lines[i].startswith(('typedef', 'extern', '#', ' ', '\t')):
            # find the opening brace (signature may span lines) before any ';'
            j = i
            while j < n and '{' not in lines[j] and ';' not in lines[j]:
                j += 1
            # K&R definition: `int f(a, b)` then `type a;` parameter lines before `{`
            if j < n and '{' not in lines[j] and re.sub(r'/\*.*?\*/', '', lines[j - 1]).rstrip().endswith(')'):
                while j < n and lines[j].strip() and '{' not in lines[j] and ';' in lines[j]:
                    j += 1
            if j < n and '{' in lines[j]:
                depth = 0
                k = j
                while k < n:
                    depth += lines[k].count('{') - lines[k].count('}')
                    if depth == 0 and '}' in lines[k]:
                        break
                    k += 1
                # leading comment / pragma lines directly above
                s = i
                while s > 0 and (lines[s - 1].strip().startswith(('/*', '*', '//')) or lines[s - 1].rstrip().endswith('*/')):
                    s -= 1
                out.append((s, k, m.group(1)))
                i = k + 1
                continue
        i += 1
    return out


def main():
    unit = sys.argv[1]
    dry = '--dry-run' in sys.argv
    order = retail_order('build/GKREB2/obj/%s.o' % unit)
    if '--deferred' in sys.argv:
        order = order[::-1]
    path = 'src/%s.c' % unit
    s = open(path, encoding='latin-1', newline='').read()
    nl = '\r\n' if '\r\n' in s else '\n'
    lines = s.split(nl)
    bl = blocks(lines)
    if '--glue' in sys.argv:
        # declarations between two definitions travel with the definition below them
        bl = [(bl[i - 1][1] + 1 if i else b[0], b[1], b[2]) for i, b in enumerate(bl)]
    names = [b[2] for b in bl]
    rank = {n: i for i, n in enumerate(order)}
    known = [b for b in bl if b[2] in rank]
    if not known:
        sys.exit('%s: found none of retail\'s functions %r in the source' % (unit, order))
    if [b[2] for b in known] == sorted((b[2] for b in known), key=rank.get):
        print('%s: already in retail order' % unit)
        return
    # keep non-retail functions glued to the retail function that follows them
    groups, pending = [], []
    for b in bl:
        pending.append(b)
        if b[2] in rank:
            groups.append(pending)
            pending = []
    tail = pending
    groups.sort(key=lambda g: rank[g[-1][2]])
    first, last = bl[0][0], bl[-1][1]
    # keep the non-function lines that sat between blocks in place, after the moved blocks
    inside = set()
    for b in bl:
        inside.update(range(b[0], b[1] + 1))
    between = [lines[i] for i in range(first, last + 1) if i not in inside and lines[i].strip()]
    out = []
    for g in groups + ([tail] if tail else []):
        for b in g:
            out.extend(lines[b[0]:b[1] + 1])
            out.append('')
    if between and '--glue' not in sys.argv:
        sys.exit('%s: non-function code between definitions, reorder by hand (or --glue): %r' % (unit, between[:3]))
    new = lines[:first] + out[:-1] + lines[last + 1:]
    print('%s: %s -> %s' % (unit, names, [b[2] for g in groups for b in g] + [b[2] for b in tail]))
    if not dry:
        open(path, 'w', encoding='latin-1', newline='').write(nl.join(new))


main()
