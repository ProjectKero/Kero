"""Replaces raw state numbers with enum names.

Usage: python tools/name_states.py SPEC.json [--apply]

SPEC: {"file": "src/game/Ufo.c",
       "fields": ["extra->state", "marker->state"],        # receivers whose `= N`, `== N`, `!= N` are replaced
       "names": {"0": "UFO_STATE_WAITING", ...},
       "case_ranges": [[245, 440]],                          # line ranges whose `case N:` labels are replaced
       "returns": [[100, 200]],                              # optional: `return N;` in these ranges
       "lines": [[100, 600]],                               # optional: only these line ranges change at all
       "case_indent": 8}                                     # optional: only `case` labels indented exactly this much

Values are matched as decimal or hex literals (with an optional U suffix). Only the numbers in "names" change.
Verify afterwards with the object hash comparison: the section bytes must not change.
"""
import json
import re
import sys

spec = json.load(open(sys.argv[1]))
apply = '--apply' in sys.argv
names = {int(k, 0): v for k, v in spec['names'].items()}
lit = r'(0x[0-9A-Fa-f]+|\d+)U?'

fields = '|'.join(re.escape(f) for f in spec.get('fields', []))
field_pat = re.compile(r'((?:%s)\s*(?:=|==|!=)\s*)%s(?![\w.])' % (fields, lit)) if fields else None
case_pat = re.compile(r'(\bcase\s+)%s(\s*:)' % lit)
ret_pat = re.compile(r'(\breturn\s+)%s(\s*;)' % lit)


def in_ranges(i, ranges):
    return any(a <= i <= b for a, b in ranges)


f = spec['file']
raw = open(f, encoding='latin-1', newline='').read()
L = raw.split('\n')
n = 0
for i, line in enumerate(L, 1):
    out = line
    if 'lines' in spec and not in_ranges(i, spec['lines']):
        continue
    if field_pat:
        out = field_pat.sub(lambda m: m.group(1) + names[int(m.group(2), 0)] if int(m.group(2), 0) in names else m.group(0), out)
    if in_ranges(i, spec.get('case_ranges', [])) and ('case_indent' not in spec or len(line) - len(line.lstrip(' ')) == spec['case_indent']):
        out = case_pat.sub(lambda m: m.group(1) + names[int(m.group(2), 0)] + m.group(3) if int(m.group(2), 0) in names else m.group(0), out)
    if in_ranges(i, spec.get('returns', [])):
        out = ret_pat.sub(lambda m: m.group(1) + names[int(m.group(2), 0)] + m.group(3) if int(m.group(2), 0) in names else m.group(0), out)
    if out != line:
        n += 1
        print('%d: %s' % (i, out.strip()[:110]))
        L[i - 1] = out
print(n, 'lines')
if apply:
    open(f, 'w', encoding='latin-1', newline='').write('\n'.join(L))
