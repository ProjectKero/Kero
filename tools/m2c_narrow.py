#!/usr/bin/env python3
"""
Narrows void* parameters to their real pointer type and eliminates M2C_FIELD
where every access to that parameter uses one consistent type AND every
offset is an exact multiple of that type's size (so the access can become
plain array indexing, argN[idx], instead of byte-offset macro machinery).

Safety model: for every candidate function's FILE, compile the file as-is
and record its compiled .text bytes, apply the source rewrite, recompile,
and only keep the change if the recompiled .text bytes are byte-identical
to the original. Since the original was already a confirmed match, identical
bytes after the rewrite prove the rewrite is safe by transitivity - no need
to re-diff against the retail DOL at all.

Usage: python tools/m2c_narrow.py [--apply] [--limit N]
Default is a dry run (report only). --apply writes changes (each verified
individually; a file whose rewrite doesn't reproduce identical bytes is left
untouched and reported).
"""
import sys, os, re, glob, subprocess, tempfile

PROJECT_ROOT = os.path.dirname(os.path.abspath(__file__)) + "/.."
os.chdir(PROJECT_ROOT)
sys.path.insert(0, "build")
sys.path.insert(0, "tools")
import elfutil
import m2c_sweep as sweep

TYPE_SIZE = {
    "u8": 1, "s8": 1, "u16": 2, "s16": 2, "u32": 4, "s32": 4,
    "f32": 4, "f64": 8, "u64": 8, "s64": 8, "void *": 4, "void **": 4,
    "BOOL": 4,
}

FUNC_RE = re.compile(r'^([A-Za-z_][A-Za-z0-9_ ]*?\**)\s*\b(\w+)\(([^)]*)\)\s*\{', re.MULTILINE)
FIELD_RE = re.compile(r'M2C_FIELD\((\w+),\s*([A-Za-z_][A-Za-z0-9_ ]*\*+),\s*(-?0[xX][0-9A-Fa-f]+|-?\d+)\)')


def find_candidates():
    files = glob.glob("src/game/sweep/*.c")
    out = []  # (path, func_name, param_index, param_name, base_type, offsets_and_matches)
    for path in files:
        src = open(path, encoding="utf-8").read()
        for m in FUNC_RE.finditer(src):
            params_str = m.group(3)
            fname = m.group(2)
            start = m.end()
            depth = 1
            i = start
            while depth > 0 and i < len(src):
                if src[i] == '{': depth += 1
                elif src[i] == '}': depth -= 1
                i += 1
            body = src[start:i-1]
            params = [p.strip() for p in params_str.split(",")] if params_str.strip() else []
            for pidx, p in enumerate(params):
                pm = re.match(r'void\s*\*\s*(\w+)$', p)
                if not pm:
                    continue
                pname = pm.group(1)
                accesses = [fm for fm in FIELD_RE.finditer(body) if fm.group(1) == pname]
                if not accesses:
                    continue
                types = set(fm.group(2).strip() for fm in accesses)
                if len(types) != 1:
                    continue
                base_type = next(iter(types))
                size = TYPE_SIZE.get(base_type.rstrip(" *") + " *" if base_type.endswith("*") else base_type)
                # normalize "f32 *" -> lookup by stripping the trailing " *"
                key = base_type.rstrip("* ").strip()
                size = TYPE_SIZE.get(key)
                if not size:
                    continue
                offsets_ok = True
                for fm in accesses:
                    off = int(fm.group(3), 0)
                    if off % size != 0:
                        offsets_ok = False
                        break
                if not offsets_ok:
                    continue
                # make sure pname isn't used bare (outside M2C_FIELD) anywhere in the body
                bare_uses = len(re.findall(r'\b' + re.escape(pname) + r'\b', body))
                field_uses = len(accesses)
                if bare_uses != field_uses:
                    continue
                out.append((path, fname, pname, base_type, size))
    return out


def rewrite(path, fname, pname, base_type, size):
    src = open(path, encoding="utf-8").read()
    # narrow the parameter type in this function's signature only
    def sig_repl(m):
        params = m.group(3)
        new_params = re.sub(r'\bvoid\s*\*\s*' + re.escape(pname) + r'\b', f"{base_type}{pname}" if base_type.endswith('*') else f"{base_type} *{pname}", params)
        sep = "" if m.group(1).endswith("*") else " "
        return m.group(1) + sep + m.group(2) + "(" + new_params + ") {"
    new_src = None
    for m in FUNC_RE.finditer(src):
        if m.group(2) != fname:
            continue
        start = m.end()
        depth = 1
        i = start
        while depth > 0 and i < len(src):
            if src[i] == '{': depth += 1
            elif src[i] == '}': depth -= 1
            i += 1
        body = src[start:i-1]

        def field_repl(fm):
            if fm.group(1) != pname:
                return fm.group(0)
            off = int(fm.group(3), 0)
            idx = off // size
            return f"{pname}[{idx}]"

        new_body = FIELD_RE.sub(field_repl, body)
        new_sig = sig_repl(m)
        new_src = src[:m.start()] + new_sig + new_body + src[i-1:]
        break
    if new_src is None:
        return None
    return new_src


def compile_text_bytes(path):
    with tempfile.NamedTemporaryFile(suffix=".o", delete=False) as f:
        out_o = f.name
    rc, out, err, to = sweep._run(
        [sweep.MWCCEPPC, "-c", *sweep.CFLAGS_VARIANTS["base"], "-o", out_o, path],
        sweep.COMPILE_TIMEOUT,
    )
    if to or rc != 0 or not os.path.exists(out_o):
        return None, (out + err).decode("utf-8", "replace")[-500:]
    data = open(out_o, "rb").read()
    sections, shstrtab_off = elfutil.read_elf_sections(data)
    for s in sections:
        if elfutil.get_str(data, s[0], shstrtab_off) == ".text":
            off, size = s[2], s[3]
            text = data[off:off+size]
            os.unlink(out_o)
            return text, None
    os.unlink(out_o)
    return None, "no .text section"


def main():
    apply = "--apply" in sys.argv
    limit = None
    for a in sys.argv:
        if a.startswith("--limit="):
            limit = int(a.split("=")[1])

    candidates = find_candidates()
    print(f"{len(candidates)} narrowing candidates found.")
    if limit:
        candidates = candidates[:limit]

    ok, failed, skipped_files = 0, 0, set()
    for path, fname, pname, base_type, size in candidates:
        if path in skipped_files:
            continue
        before, err = compile_text_bytes(path)
        if before is None:
            print(f"  SKIP {fname} ({path}): baseline compile failed: {err}")
            continue
        orig_src = open(path, encoding="utf-8").read()
        new_src = rewrite(path, fname, pname, base_type, size)
        if new_src is None:
            continue
        open(path, "w", encoding="utf-8").write(new_src)
        after, err2 = compile_text_bytes(path)
        if after == before:
            ok += 1
            print(f"  OK   {fname}: void *{pname} -> {base_type}{'*' if not base_type.endswith('*') else ''} {pname}".replace("  ", " "))
            if not apply:
                open(path, "w", encoding="utf-8").write(orig_src)  # dry run: revert
        else:
            failed += 1
            print(f"  FAIL {fname}: bytes changed after narrowing{' (' + err2 + ')' if err2 else ''} - reverted")
            open(path, "w", encoding="utf-8").write(orig_src)

    print(f"\n{ok} verified-safe narrowings{' applied' if apply else ' (dry run - not written; rerun with --apply)'}, {failed} rejected (byte mismatch), out of {len(candidates)} candidates.")


if __name__ == "__main__":
    main()
