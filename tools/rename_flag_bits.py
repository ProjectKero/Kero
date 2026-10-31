"""Replaces raw constants with macro names after `->FIELD op` on the sites member_sites.py found.
Usage: python tools/rename_flag_bits.py BITS.json SITES.json FIELD   (BITS: {"0x20": "ACTOR_FLAG_X", ...}).
Verify with tools/object_hashes.py before and after: the section bytes must not change.
"""
import re, sys, json

bits = {int(k, 16): v for k, v in json.load(open(sys.argv[1])).items()}
sites = json.load(open(sys.argv[2]))
field = sys.argv[3]
WIDTH = 32
FULL = (1 << WIDTH) - 1
const = r'~?\s*(?:0x[0-9A-Fa-f]+|\d+)U?'
expr = r'(?:%s)(?:\s*\|\s*(?:%s))*' % (const, const)
pat = re.compile(r'((?:->|\.)%s)\s*(&=|\|=|\^=|==|!=|&|=)\s*(%s)(?![\w.])' % (field, expr))


def names(v):
    if v == 0:
        return None
    if v in bits:
        return bits[v]
    out = [bits[b] for b in sorted(bits, reverse=True) if b & v == b and (b & (b - 1)) == 0]
    rest = v
    for b in bits:
        if (b & (b - 1)) == 0 and b & v == b:
            rest &= ~b
    if rest:
        return None
    return ' | '.join(out)


def conv(op, text):
    parts = [p.strip() for p in text.split('|')]
    vals = []
    for p in parts:
        neg = p.startswith('~')
        v = int(p.lstrip('~').strip().rstrip('U'), 0)
        vals.append((neg, v))
    if any(n for n, _ in vals):
        if len(vals) == 1:
            n = names(vals[0][1])
            return None if n is None else '~' + (n if ' | ' not in n else '(' + n + ')')
        return None
    v = 0
    for _, x in vals:
        v |= x
    if op in ('&=', '&') and bin(v & FULL).count('1') > WIDTH // 2:
        n = names((~v) & FULL)
        if n is None:
            return None
        return '~' + (n if ' | ' not in n else '(' + n + ')')
    n = names(v)
    if n is None:
        return None
    if op == '&' and ' | ' in n:
        return '(' + n + ')'
    return n


bad = []
changed = 0
for f, lines in sites.items():
    raw = open(f, encoding='latin-1', newline='').read()
    L = raw.split('\n')
    for ln in lines:
        if ln > len(L):
            continue
        line = L[ln - 1]

        def sub(m):
            global changed
            r = conv(m.group(2), m.group(3))
            if r is None:
                bad.append((f, ln, m.group(0).strip()))
                return m.group(0)
            changed += 1
            return '%s %s %s' % (m.group(1), m.group(2), r)
        L[ln - 1] = pat.sub(sub, line)
    new = '\n'.join(L)
    if new != raw:
        open(f, 'w', encoding='latin-1', newline='').write(new)
print('changed', changed)
for b in bad:
    print('UNRESOLVED %s:%d  %s' % b)
