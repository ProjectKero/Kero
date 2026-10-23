"""Try reading each field through a one-line accessor.

    python tools/accessor_search.py [Func ...]

For every NonMatching function in src/game (or the ones named), and each
statement `x = p->field;` in it, routes that one read through a trial
`static inline T Accessor(P *p) { return p->field; }` defined just before
the function, and prints the trials that lower rawdiff. Retail evidently
reads some fields through small accessors (see kero-register-tiebreak,
"Read a field through an accessor"). Land a hit by hand with a real name,
then try the accessor at the file's other reads of that field (keep the
sites that compile the same). Every file is restored.
"""
import os, sys, re, glob
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))) + '/'
sys.path.insert(0, ROOT + 'tools')
import source_minimize as m
NOTE = re.compile(r'@note Match: [0-9.]+% \(fuzzy\) (\d+) \(objcmp\) (\d+) \(rawdiff\)(.*?)\*/\n([^\n]*?)(\w+)\(([^)]*)\)\s*\{', re.S)
only = sys.argv[1:]
for path in sorted(glob.glob(ROOT + 'src/game/*.c')):
    orig = open(path).read()
    for nm in NOTE.finditer(orig):
        fn = nm.group(5)
        if only and fn not in only:
            continue
        span = m.function_span(orig, fn)
        if not span:
            continue
        a, b = span
        head = orig.rindex('/**', 0, a) if '/**' in orig[:a] else a
        body = orig[a:b]
        trials = []
        for sm in re.finditer(r'(?m)^([ \t]*(?:[\w ]+?\*?\s*)?\w+\s*=\s*)([A-Za-z_]\w*)->(\w+);', body):
            p, f = sm.group(2), sm.group(3)
            dm = re.search(r'(?m)(?:^|[(,])\s*((?:const\s+|struct\s+)?\w+\s*\*+)\s*' + re.escape(p) + r'\b', orig[a:b] if p not in nm.group(6) else nm.group(6))
            if not dm:
                continue
            ptype = dm.group(1).strip()
            acc = (f'static inline __typeof__((({ptype}) 0)->{f}) TrialAccessor({ptype} p) {{\n'
                   f'    return p->{f};\n}}\n\n')
            nb = body[:sm.start(2)] + f'TrialAccessor({p})' + body[sm.end(3):]
            trials.append((f'{p}->{f} at +{body.count(chr(10), 0, sm.start())}', orig[:head] + acc + orig[head:a] + nb + orig[b:]))
        if not trials:
            continue
        base = m.measure(path, fn)
        if not base:
            continue
        try:
            for label, t in trials:
                open(path, 'w').write(t)
                r = m.measure(path, fn)
                if r and r[0] < base[0]:
                    same = m.counts(r[1]) == m.counts(base[1])
                    print(f'{path[len(ROOT):]} {fn}: {label}: {base[0]} -> {r[0]}{"" if same else "  (other functions change)"}', flush=True)
        finally:
            open(path, 'w').write(orig)
            m.measure(path, fn)
