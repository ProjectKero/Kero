"""python tools/try_body.py FILE UNIT FUNC VARIANTFILE: try each body (separated by lines '====')
for FUNC, print mismatch counts, keep the best (or original if none better)."""
import re, subprocess, sys
path, unit, func, vf = sys.argv[1:5]
def rd():
    raw = open(path, 'rb').read().decode('latin-1'); return raw.replace('\r\n', '\n'), '\r\n' in raw
def wr(s, crlf): open(path, 'wb').write((s.replace('\n', '\r\n') if crlf else s).encode('latin-1'))
def score():
    if subprocess.run('ninja build/GKREB2/src/%s.o' % unit, shell=True, capture_output=True).returncode:
        return (999, 0)
    out = subprocess.run('python tools/elfutil.py diff build/GKREB2/obj/%s.o build/GKREB2/src/%s.o %s' % (unit, unit, func), shell=True, capture_output=True, text=True).stdout
    m = re.search(r'(\d+) mismatches of (\d+)', out)
    return (int(m.group(1)), int(m.group(2))) if m else (999, 0)
s, crlf = rd()
m = re.search(r'(\n[^\n]*\b%s\([^)]*\) \{\n)(.*?)(\n\}\n)' % re.escape(func), s, re.S)
orig = m.group(2)
best = (score(), orig)
print('orig', best[0])
for i, body in enumerate(open(vf).read().split('\n====\n')):
    body = body.strip('\n')
    wr(s[:m.start(2)] + body + s[m.end(2):], crlf)
    sc = score()
    print(i, sc)
    if sc[0] < best[0][0]: best = (sc, body)
wr(s[:m.start(2)] + best[1] + s[m.end(2):], crlf)
score()
print('kept', best[0])
