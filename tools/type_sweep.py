#!/usr/bin/env python3
"""Fix a field's signedness instead of casting it.

A cast like `(s32) obj->count` on a `u32 count` field says the field is
signed. For every numeric cast of a field (`(T) a->f` / `(T) a.f`) where a
struct field `f` is declared with the same width but the other signedness,
this flips that declaration to T and removes every `(T) ...f` cast in the
game sources, recompiles every unit that names `f`, and keeps the change
when no unit's code gets worse (each object is byte-identical, or its raw
diff against retail improves with no function worse). Width changes are
never tried: they would move the struct layout. Candidates whose widths
differ are printed for review.

    python tools/type_sweep.py [-j 4] [--dry-run]
"""
import argparse
import glob
import hashlib
import os
import re
import shutil
import sys
import tempfile
from multiprocessing import Pool

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import cast_sweep  # noqa: E402

SIGNED = {'s8': 'u8', 's16': 'u16', 's32': 'u32', 'u8': 's8', 'u16': 's16', 'u32': 's32'}
WIDTH = {'s8': 1, 'u8': 1, 's16': 2, 'u16': 2, 's32': 4, 'u32': 4, 'int': 4, 'f32': 4}
CAST = re.compile(r'\((s8|u8|s16|u16|s32|u32)\) ?(?:[A-Za-z_][A-Za-z0-9_]*)(?:(?:->|\.)[A-Za-z_][A-Za-z0-9_]*|\[[^\]]*\])*(?:->|\.)([A-Za-z_][A-Za-z0-9_]*)\b(?![\[(])')
SOURCES = sorted(glob.glob(os.path.join(ROOT, 'src/game/*.c')) + glob.glob(os.path.join(ROOT, 'src/doom/*.c')))
HEADERS = sorted(glob.glob(os.path.join(ROOT, 'include/game/*.h')) + glob.glob(os.path.join(ROOT, 'include/doom/*.h')))


def unit_job(job):
    """Compile one unit with optional source/header overrides; return (rel, md5, score)."""
    src, text, header_rel, header_text, want_score = job
    args, rel = cast_sweep.compile_cmd(src)
    target = os.path.join(ROOT, 'build/GKREB2/obj', rel[len('src/'):-2] + '.o')
    with tempfile.TemporaryDirectory() as wd:
        if header_rel:
            inc = os.path.join(wd, 'inc')
            path = os.path.join(inc, header_rel[len('include/'):])
            os.makedirs(os.path.dirname(path))
            with open(path, 'w') as f:
                f.write(header_text)
            i = args.index('-i')
            args = args[:i] + ['-i', inc] + args[i:]
        r = cast_sweep.build(args, rel, text, wd)
        if r is None:
            return rel, None, None
        objpath, data = r
        md5 = hashlib.md5(data).hexdigest()
        sc = cast_sweep.score(target, objpath, data) if want_score and os.path.exists(target) else None
        return rel, md5, sc


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('-j', type=int, default=4)
    ap.add_argument('--dry-run', action='store_true')
    a = ap.parse_args()

    texts = {s: open(s).read() for s in SOURCES}
    casts = {}  # field -> set of cast types
    for s, t in texts.items():
        for m in CAST.finditer(t):
            casts.setdefault(m.group(2), set()).add(m.group(1))

    cands = []
    for h in HEADERS:
        for i, line in enumerate(open(h).read().split('\n')):
            m = re.match(r'^(\s+)(s8|u8|s16|u16|s32|u32|int)( +)([A-Za-z_][A-Za-z0-9_]*);', line)
            if not m or m.group(4) not in casts:
                continue
            decl = 's32' if m.group(2) == 'int' else m.group(2)
            for ct in casts[m.group(4)]:
                if ct == decl:
                    continue
                if WIDTH[ct] == WIDTH[decl] and SIGNED[decl] == ct:
                    cands.append((h, i, m.group(4), m.group(2), ct))
                else:
                    print(f'review: {os.path.relpath(h, ROOT)}:{i + 1} {m.group(2)} {m.group(4)} cast to ({ct})')

    pool = Pool(a.j)
    baseline = {}

    def base(units):
        need = [u for u in units if u not in baseline]
        for rel, md5, sc in pool.imap_unordered(unit_job, [(u, texts[u], None, None, True) for u in need]):
            baseline[os.path.join(ROOT, rel)] = (md5, sc)

    for h, line_no, field, decl, ct in cands:
        hrel = os.path.relpath(h, ROOT)
        lines = open(h).read().split('\n')
        lines[line_no] = re.sub(r'\b' + decl + r'\b', ct, lines[line_no], count=1)
        htext = '\n'.join(lines)
        pat = re.compile(r'\(' + ct + r'\) ?((?:[A-Za-z_][A-Za-z0-9_]*)(?:(?:->|\.)[A-Za-z_][A-Za-z0-9_]*|\[[^\]]*\])*(?:->|\.)' + field + r')\b(?![\[(])')
        units = [s for s in SOURCES if re.search(r'\b' + field + r'\b', texts[s])]
        base(units)
        new_texts = {u: pat.sub(r'\1', texts[u]) for u in units}
        ok = True
        changed = {}
        results = pool.imap_unordered(unit_job, [(u, new_texts[u], hrel, htext, True) for u in units])
        for rel, md5, sc in results:
            u = os.path.join(ROOT, rel)
            bmd5, bsc = baseline[u]
            if md5 is None:
                ok = False
                break
            if md5 == bmd5:
                continue
            if sc is None or bsc is None or sc.keys() != bsc.keys() or any(sc[k] > bsc[k] for k in sc) \
                    or sum(sc.values()) >= sum(bsc.values()):
                ok = False
                break
            changed[u] = (md5, sc, sum(bsc.values()) - sum(sc.values()))
        removed = sum(len(pat.findall(texts[u])) for u in units)
        if not ok:
            print(f'reject: {hrel}:{line_no + 1} {decl} {field} -> {ct}', flush=True)
            continue
        print(f'accept: {hrel}:{line_no + 1} {decl} {field} -> {ct}, {removed} casts removed'
              + ''.join(f', {os.path.relpath(u, ROOT)} -{d}' for u, (_, _, d) in changed.items()), flush=True)
        if not a.dry_run:
            with open(h, 'w') as f:
                f.write(htext)
            for u in units:
                if new_texts[u] != texts[u]:
                    with open(u, 'w') as f:
                        f.write(new_texts[u])
                    texts[u] = new_texts[u]
            for u, (md5, sc, _) in changed.items():
                baseline[u] = (md5, sc)
            # Units that only include the header still need a fresh baseline.
            for u in units:
                if u not in changed:
                    baseline.pop(u, None)
    pool.close()


if __name__ == '__main__':
    main()
