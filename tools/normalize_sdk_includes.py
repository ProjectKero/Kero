"""Usage: python tools/normalize_sdk_includes.py [--dry-run]

Outside the SDK itself (src/dolphin, include/dolphin), rewrites
`#include <dolphin/<lib>/<Header>.h>` of a public dolsdk2004 sub-header to
that library's umbrella header (only when the umbrella itself includes it) (`<dolphin/os.h>`, `<dolphin/gx.h>`, ...),
the way the community decomps include the SDK. Sub-headers in the
dolsdk2004 layout assume they are reached through the umbrella. Duplicate
include lines produced by the rewrite are dropped.
"""
import os, re, sys

UMBRELLA = {
    'os': 'dolphin/os.h', 'gx': 'dolphin/gx.h', 'vi': 'dolphin/vi.h',
    'dvd': 'dolphin/dvd.h', 'exi': 'dolphin/exi.h', 'card': 'dolphin/card.h',
    'si': 'dolphin/si.h', 'pad': 'dolphin/pad.h', 'ai': 'dolphin/ai.h',
    'dsp': 'dolphin/dsp.h', 'db': 'dolphin/db.h', 'mtx': 'dolphin/mtx.h',
    'gd': 'dolphin/gd.h',
}
DOLSDK = 'C:/Dev/ttyd/libs/dolsdk2004/include/dolphin'
PAT = re.compile(r'#include\s*[<"]dolphin/([a-z]+)/([A-Za-z_0-9]+\.h)[>"]')
dry = '--dry-run' in sys.argv
changed = 0
for top in ('src', 'include'):
    for root, _, files in os.walk(top):
        rp = root.replace(os.sep, '/')
        if rp.startswith(('src/dolphin', 'include/dolphin')):
            continue
        for f in files:
            if not f.endswith(('.c', '.h')):
                continue
            p = os.path.join(root, f)
            s = open(p, encoding='latin-1', newline='').read()

            def rep(m):
                lib, h = m.group(1), m.group(2)
                umbrella = '%s/%s.h' % (DOLSDK, lib)
                if (lib in UMBRELLA and os.path.exists('%s/%s/%s' % (DOLSDK, lib, h))
                        and 'dolphin/%s/%s' % (lib, h) in open(umbrella).read()):
                    return '#include <%s>' % UMBRELLA[lib]
                return m.group(0)
            t = PAT.sub(rep, s)
            if t == s:
                continue
            seen, out = set(), []
            for line in t.split('\n'):
                k = line.strip()
                if k.startswith('#include'):
                    if k in seen:
                        continue
                    seen.add(k)
                out.append(line)
            changed += 1
            if not dry:
                open(p, 'w', encoding='latin-1', newline='').write('\n'.join(out))
print('%d files' % changed)
