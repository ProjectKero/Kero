#!/usr/bin/env python3
"""Rename identifiers inside one function: rename_in_function.py FILE FUNC old=new [old=new ...]

Word-boundary replacement limited to FUNC's body (and its parameter list).
Refuses a rename whose new name already appears in the function.
"""
import re
import sys

path, func = sys.argv[1], sys.argv[2]
pairs = [a.split('=', 1) for a in sys.argv[3:]]
raw = open(path, 'rb').read().decode('latin-1')
crlf = '\r\n' in raw
s = raw.replace('\r\n', '\n')
m = re.search(r'(\n[^\n]*\b%s\([^)]*\) \{\n)(.*?)(\n\}\n)' % re.escape(func), s, re.S)
if not m:
    sys.exit('%s not found' % func)
head, body, tail = m.group(1), m.group(2), m.group(3)
for old, new in pairs:
    if re.search(r'\b%s\b' % re.escape(new), body + head):
        sys.exit('refusing: %s already used in %s' % (new, func))
    if not re.search(r'\b%s\b' % re.escape(old), body):
        sys.exit('not found: %s' % old)
    body = re.sub(r'\b%s\b' % re.escape(old), new, body)
s = s[:m.start()] + head + body + tail + s[m.end():]
open(path, 'wb').write((s.replace('\n', '\r\n') if crlf else s).encode('latin-1'))
print('renamed %d names in %s' % (len(pairs), func))
