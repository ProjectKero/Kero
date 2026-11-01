#!/usr/bin/env python3
"""Remove numeric casts that do not change codegen (or that improve it).

For each source file given, every numeric cast like `(s32) x` or `(u8)x` is
removed in turn; the unit is recompiled with its real compile command, and
the removal is kept when the object is byte-identical to before, or when no
function's raw diff against retail gets worse and the total gets better.
Kept removals become the new baseline for the next cast. Pointer casts are
left alone unless --pointers is given: dropping one can lean on an implicit
pointer conversion, so those removals are kept only for a byte-identical object.

    python tools/cast_sweep.py src/game/Foo.c [src/game/Bar.c ...] [-j 4] [--dry-run]

Files are worked in parallel (one worker per file); each writes its result
back only when it finishes. Rebuild with ninja afterwards and run the usual
checks (DOL hash, sync_match_percentages).

An identical object only verifies code the compiler emitted: an edit in an
unused static inline, an inactive #if branch or a clang fallback is never
checked, so review those (`*(s32 *) &f` reinterprets a float's bits, while
`*&f` converts its value). It also only shows the meaning is unchanged where MWCC's
behaviour is defined. Two kinds of cast are never tried, because removing
them introduces undefined behaviour MWCC happens to compile the same way:
a link of a cast chain (`(u8) (s32) f`), and an argument of a call to a
function declared with `...`. Review the diff anyway before committing.
"""
import argparse
import hashlib
import os
import re
import shlex
import subprocess
import sys
import tempfile
from multiprocessing import Pool

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import elfutil  # noqa: E402

NUMERIC = r'(?:const )?(?:unsigned |signed )?(?:s8|u8|s16|u16|s32|u32|s64|u64|f32|f64|int|char|short|long|BOOL)'
CAST_RE = re.compile(r'\(' + NUMERIC + r'\) ?(?=[A-Za-z_(&*~!-])')
VEC_COPY_RE = re.compile(r'^(?P<ind>[ \t]*)(?P<a>[\w.\[\]>*()&-]+)\.x = (?P<b>[\w.\[\]>*()&-]+)\.x;\r?\n(?P=ind)(?P=a)\.y = (?P=b)\.y;\r?\n(?P=ind)(?P=a)\.z = (?P=b)\.z;', re.M)
POINTER_CAST_RE = re.compile(r'\((?:const )?(?:struct )?[A-Za-z_]\w*(?: ?\*)+\) ?(?=[A-Za-z_(&*~!-])')


CHAINED_RE = re.compile(r'\(' + NUMERIC + r'\) ?$')
VARIADIC_RE = re.compile(r'\b([A-Za-z_][A-Za-z0-9_]*)\s*\([^;{]*\.\.\.\s*\)')


def variadic_functions():
    """Every function the headers and sources declare with `...`."""
    names = set()
    for d in ('include', 'src'):
        for dirpath, _, files in os.walk(os.path.join(ROOT, d)):
            for fn in files:
                if fn.endswith(('.h', '.c')):
                    text = open(os.path.join(dirpath, fn), errors='replace').read()
                    names.update(m.group(1) for m in VARIADIC_RE.finditer(text))
    return names


def unsafe(text, m, variadic):
    """A cast whose removal can change meaning even when MWCC's code does not:
    one link of a cast chain (`(u8) (s32) f`: float to a narrow type is
    undefined out of range, through s32 it wraps), or an argument of a
    variadic call, where nothing converts it to the callee's expected type."""
    if CHAINED_RE.search(text[max(0, m.start() - 24):m.start()]):
        return True
    if re.match(r'\(' + NUMERIC + r'\)', text[m.end():]):
        return True
    depth = 0
    i = m.start() - 1
    while i >= 0:
        c = text[i]
        if c == ')':
            depth += 1
        elif c == '(':
            if depth == 0:
                name = re.search(r'([A-Za-z_][A-Za-z0-9_]*)\s*$', text[:i])
                if name and name.group(1) in variadic:
                    return True
            else:
                depth -= 1
        elif c in ';{}':
            break
        i -= 1
    return False


COMMENT_RE = re.compile(r'/\*.*?\*/|//[^\n]*', re.S)


def in_comment(text, pos):
    """Whether `pos` is inside a comment: a cast quoted in a doc comment must not be edited."""
    return any(m.start() <= pos < m.end() for m in COMMENT_RE.finditer(text))


def compile_cmd(src):
    """The unit's real compile command, minus dependency output."""
    rel = os.path.relpath(src, ROOT).replace(os.sep, "/")
    obj = 'build/GKREB2/' + rel[:-2] + '.o'
    out = subprocess.run(['ninja', '-t', 'commands', obj], cwd=ROOT, capture_output=True, text=True).stdout
    line = out.strip().splitlines()[-1].split(' && ')[0]
    args = shlex.split(line.replace("\\", "/"))
    args = [a for a in args if a != '-MMD']
    args[0] = os.path.join(ROOT, args[0])  # CreateProcess resolves a relative path against our cwd, not `cwd=`
    return args, rel


def build(args, rel, text, workdir):
    base = os.path.basename(rel)
    srcpath = os.path.join(workdir, base)
    with open(srcpath, 'w') as f:
        f.write(text)
    a = list(args)
    a[a.index(rel)] = srcpath
    a[a.index('-o') + 1] = workdir
    r = subprocess.run(a, cwd=ROOT, capture_output=True, text=True)
    objpath = os.path.join(workdir, base[:-2] + '.o')
    if r.returncode != 0 or not os.path.exists(objpath):
        return None
    with open(objpath, 'rb') as f:
        data = f.read()
    os.remove(objpath)
    return objpath, data


def score(target, objpath, data):
    with open(objpath, 'wb') as f:
        f.write(data)
    out = {}
    for s in elfutil.list_symbols(objpath):
        name = s[0]
        try:
            ok, diffs = elfutil.raw_bytes_match(target, objpath, name)
        except Exception:
            continue
        out[name] = 0 if ok else len(diffs)
    return out


def sweep(job):
    try:
        return sweep_file(job)
    except Exception as e:  # a unit that is not built has no compile command
        return os.path.relpath(job[0], ROOT), 0, 0, 'skipped: %s' % e


def sweep_file(job):
    src, dry, mode = job
    pointers = mode != 'numeric'  # pointer casts and Vec copies are kept only for a byte-identical object
    variadic = variadic_functions()
    args, rel = compile_cmd(src)
    target = os.path.join(ROOT, 'build/GKREB2/obj', rel[len('src/'):-2] + '.o')
    text = open(os.path.join(ROOT, rel)).read()
    with tempfile.TemporaryDirectory() as wd:
        b = build(args, rel, text, wd)
        if b is None:
            return rel, 0, 0, 'baseline does not compile'
        objpath, data = b
        have_target = os.path.exists(target)
        base_md5 = hashlib.md5(data).hexdigest()
        base_score = score(target, objpath, data) if have_target else {}
        kept = improved = 0
        pos = 0
        while True:
            m = (VEC_COPY_RE if mode == 'veccopy' else POINTER_CAST_RE if pointers else CAST_RE).search(text, pos)
            if not m:
                break
            if in_comment(text, m.start()) or (mode != 'veccopy' and unsafe(text, m, variadic)):
                pos = m.end()
                continue
            if mode == 'veccopy':
                cand = text[:m.start()] + '%s%s = %s;' % (m.group('ind'), m.group('a'), m.group('b')) + text[m.end():]
            else:
                cand = text[:m.start()] + text[m.end():]
            r = build(args, rel, cand, wd)
            accept = better = False
            if r is not None:
                cobj, cdata = r
                if hashlib.md5(cdata).hexdigest() == base_md5:
                    accept = True
                elif have_target and not pointers:
                    cs = score(target, cobj, cdata)
                    if cs.keys() == base_score.keys() and all(cs[k] <= base_score[k] for k in cs) \
                            and sum(cs.values()) < sum(base_score.values()):
                        accept = better = True
                        base_score = cs
                        base_md5 = hashlib.md5(cdata).hexdigest()
            if accept:
                text = cand
                kept += 1
                improved += better
                pos = m.start()
            else:
                pos = m.end()
        if not dry and kept:
            with open(os.path.join(ROOT, rel), 'w') as f:
                f.write(text)
    return rel, kept, improved, ''


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('files', nargs='+')
    ap.add_argument('-j', type=int, default=4)
    ap.add_argument('--dry-run', action='store_true')
    ap.add_argument('--pointers', action='store_true', help='try pointer casts instead of numeric ones; kept only when the object is byte-identical')
    ap.add_argument('--veccopy', action='store_true', help='try `a.x = b.x; a.y = b.y; a.z = b.z;` as `a = b;`; kept only when the object is byte-identical')
    a = ap.parse_args()
    mode = 'veccopy' if a.veccopy else 'pointers' if a.pointers else 'numeric'
    jobs = [(os.path.abspath(f), a.dry_run, mode) for f in a.files]
    with Pool(a.j) as p:
        for rel, kept, improved, err in p.imap_unordered(sweep, jobs):
            print(f'{rel}: {kept} removed, {improved} improved {err}'.rstrip(), flush=True)


if __name__ == '__main__':
    main()
