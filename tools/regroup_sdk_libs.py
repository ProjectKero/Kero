"""One-off: move every Object("dolphin/<lib>/...") in configure.py into its own
"dolphin/<lib>" library block (created after the last existing dolphin/* block
if missing), dropping the per-object mw_version="GC/1.2.5n" that the SDK
blocks already default to. Empty blocks left behind are removed. SDK blocks
get cflags_sdk (cflags_base + dolsdk2004 private-header include dirs) unless
they already use something else, which then gets cflags_sdk_inc appended."""
import re

p = 'configure.py'
s = open(p, encoding='utf-8').read()

obj_re = re.compile(r'^[ \t]*Object\((?:Matching|NonMatching|Equivalent), "(dolphin/(?!Runtime/)[^"]+)"[^\n]*\n', re.M)
moved = {}
def take(m):
    path = m.group(1)
    lib = path.split('/')[1]
    line = m.group(0).strip()
    line = line.replace(', mw_version="GC/1.2.5n"', '')
    moved.setdefault(lib, []).append('            ' + line + '\n')
    return ''
s = obj_re.sub(take, s)

blocks = ''
for lib in sorted(moved):
    name = 'dolphin/' + lib
    m = re.search(r'        "lib": "%s",\n' % re.escape(name), s)
    if m:
        i = s.index('        "objects": [\n', m.end()) + len('        "objects": [\n')
        s = s[:i] + ''.join(moved[lib]) + s[i:]
    else:
        blocks += ('    {\n        "lib": "%s",\n        "mw_version": "GC/1.2.5n",\n        "cflags": cflags_sdk,\n'
                   '        "progress_category": "sdk",\n        "objects": [\n%s        ],\n    },\n') % (name, ''.join(moved[lib]))
# insert new blocks right after the dolphin/gx block
m = re.search(r'        "lib": "dolphin/gx",\n', s)
end = s.index('\n    },\n', m.end()) + len('\n    },\n')
s = s[:end] + blocks + s[end:]
# remove blocks left empty (comment lines alone don't count)
s = re.sub(r'    \{\n        "lib": "[^"]+",\n(?:        (?!"objects")[^\n]*\n)*?        "objects": \[\n(?:[ \t]*#[^\n]*\n)*        \],\n    \},\n', '', s)
# every dolphin/* block: cflags_base -> cflags_sdk, others get the include dirs appended
def fix(m):
    c = m.group(2)
    if c == 'cflags_base':
        c = 'cflags_sdk'
    elif 'cflags_sdk' not in c:
        c = c.replace('cflags_runtime_125n', 'cflags_runtime_125n + cflags_sdk_inc')
    return m.group(1) + c + ','
s = re.sub(r'("lib": "dolphin/[^"]+",\n        "mw_version": "GC/1\.2\.5n",\n        "cflags": )([^,\n]+(?: \+ [^,\n]+)*),', fix, s)
s = s.replace('# MSL library flags', '# Dolphin SDK: dolsdk2004 sources include private headers as "__os.h" / "os/__os.h"\ncflags_sdk_inc = ["-i src/dolphin", "-i src/dolphin/os"]\ncflags_sdk = [*cflags_base, *cflags_sdk_inc]\n\n# MSL library flags', 1)
open(p, 'w', encoding='utf-8').write(s)
print({k: len(v) for k, v in moved.items()})
