"""Find explicit padding fields that the compiler's own alignment makes redundant.

    python tools/pad_audit.py [--apply] [include/game/Foo.h ...]

For every struct in the given headers (default: all of include/game) that has a
field named pad*/padding*/reserved*, this asks MWCC itself for the layout: it
compiles a probe that records sizeof(struct) and offsetof() of every other
top-level field, then deletes one pad field (in a shadow copy of the header) and
compiles the probe again. A pad is redundant when every other offset and the
size are unchanged. Pads found redundant one at a time are then deleted together
and checked once more. --apply writes the surviving deletions into the headers.

Bitfields and members of nested anonymous structs/unions are not probed by
offsetof (sizeof still is), so a pad inside such a block is never deleted.
Structs whose header doesn't compile on its own are reported and skipped.
"""
import argparse
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elfutil import raw_symbol_bytes  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PAD_RE = re.compile(r'^(_?pad\w*|padding\w*|reserved\w*)$')


def mwcc_command():
    """The project's compile command for a game unit, as a list (source/output left out)."""
    out = subprocess.run(['ninja', '-t', 'commands', 'build/GKREB2/src/game/Chomp.o'],
                         capture_output=True, text=True, cwd=ROOT).stdout.strip().splitlines()[-1]
    exe, rest = out.split(' -MMD ')[0].split(' ', 1)
    return '"%s" %s' % (os.path.normpath(os.path.join(ROOT, exe)), rest)


def strip_comments(s):
    """Replaces comments with spaces of the same length, so offsets stay valid."""
    out, i, n = [], 0, len(s)
    while i < n:
        if s.startswith('//', i):
            j = s.find('\n', i)
            j = n if j < 0 else j
            out.append(' ' * (j - i))
            i = j
        elif s.startswith('/*', i):
            j = s.find('*/', i + 2)
            j = n if j < 0 else j + 2
            out.append(re.sub(r'[^\n]', ' ', s[i:j]))
            i = j
        elif s[i] in '"\'':
            q, j = s[i], i + 1
            while j < n and s[j] != q and s[j] != '\n':
                j += 2 if s[j] == '\\' else 1
            out.append(s[i:j + 1])
            i = j + 1
        else:
            out.append(s[i])
            i += 1
    return ''.join(out)


def find_structs(text):
    """Yields (type_expr, body_start, body_end) for each struct definition in a header."""
    code = strip_comments(text)
    for m in re.finditer(r'\b(typedef\s+)?struct\s+(\w+)?\s*\{', code):
        start = m.end()
        depth, i = 1, start
        while depth and i < len(code):
            depth += {'{': 1, '}': -1}.get(code[i], 0)
            i += 1
        end = i - 1
        tail = code[end + 1:end + 200]
        tag = m.group(2)
        if m.group(1):
            t = re.match(r'\s*(\w+)\s*;', tail)
            if t:
                yield t.group(1), start, end
                continue
        if tag:
            yield 'struct ' + tag, start, end


def top_level_fields(code, start, end):
    """Returns [(name, decl_start, decl_end, probeable)] for every member at depth 1, in order.

    A nested struct/union member is one entry (named after its declarator, or
    '<anonymous>'); a bitfield or an anonymous block can't be probed by offsetof."""
    fields, depth, member_start, had_block, block_end = [], 0, start, False, start
    for i in range(start, end):
        c = code[i]
        if c == '{':
            depth += 1
        elif c == '}':
            depth -= 1
            if depth == 0:
                had_block, block_end = True, i + 1
        elif c == ';' and depth == 0:
            decl = code[member_start:i]
            if decl.strip():
                if had_block:
                    m = re.search(r'(\w+)\s*(\[[^\]]*\]\s*)*$', code[block_end:i].strip())
                    name = m.group(1) if m else '<anonymous>'
                    fields.append((name, member_start, i + 1, bool(m)))
                else:
                    m = re.search(r'(\w+)\s*(\[[^\]]*\]\s*)*(:\s*\w+\s*)?$', decl.strip())
                    if m:
                        fields.append((m.group(1), member_start, i + 1, not m.group(3)))
            member_start, had_block = i + 1, False
    return fields


def probe(cmd, tmp, header_rel, type_expr, names):
    """Compiles a probe; returns [sizeof, offsetof(name)...] or None if it doesn't compile."""
    src = os.path.join(tmp, 'probe.c')
    obj = os.path.join(tmp, 'probe.o')
    lines = ['#include "%s"' % header_rel,
             '#define PROBE_OFS(T, f) ((unsigned long) &((T *) 0)->f)',
             'unsigned long kero_pad_probe[] = {', '    sizeof(%s),' % type_expr]
    lines += ['    PROBE_OFS(%s, %s),' % (type_expr, n) for n in names]
    lines += ['    0, 0, 0,', '};', '']
    with open(src, 'w') as f:
        f.write('\n'.join(lines))
    if os.path.exists(obj):
        os.remove(obj)
    full = cmd.replace(' -i include ', ' -i %s -i include ' % os.path.join(tmp, 'inc')) + \
        ' -c %s -o %s' % (src, obj)
    r = subprocess.run(full, shell=True, capture_output=True, text=True, cwd=ROOT)
    if r.returncode or not os.path.exists(obj):
        return None
    data = raw_symbol_bytes(obj, 'kero_pad_probe')
    if isinstance(data, tuple):
        data = data[0]
    return list(struct.unpack('>%dI' % (len(names) + 1), data[:4 * (len(names) + 1)]))


def delete_member(text, code, start, end):
    """Deletes one member declaration: `start` is just after the previous member's ';'
    (so text[start:...] may hold the previous member's trailing comment, which stays),
    `end` just after this member's ';'. The member's own line goes when nothing else
    is on it (a comment in front of it on that line and its trailing comment, even one
    running onto later lines, go with it); otherwise only the declaration text."""
    decl = start + (len(code[start:end]) - len(code[start:end].lstrip()))
    line_start = text.rfind('\n', 0, decl) + 1
    before = text[line_start:decl]
    m = re.match(r'[ \t]*(/\*.*?\*/|//[^\n]*)?[ \t]*(\r?\n|$)', text[end:], re.S)
    if re.fullmatch(r'\s*(/\*.*?\*/\s*)*', before, re.S) and m:
        return text[:line_start] + text[end + m.end():]
    return text[:decl] + text[end:]


def audit_header(cmd, path, apply):
    text = open(path, encoding='utf-8', newline='').read()
    code = strip_comments(text)
    header_rel = os.path.relpath(path, os.path.join(ROOT, 'include')).replace('\\', '/')
    shown = os.path.relpath(path, ROOT).replace('\\', '/')
    removals, report = [], []
    with tempfile.TemporaryDirectory() as tmp:
        shadow = os.path.join(tmp, 'inc', header_rel)
        os.makedirs(os.path.dirname(shadow))

        def layout(src_text, type_expr, names):
            with open(shadow, 'w', encoding='utf-8', newline='') as f:
                f.write(src_text)
            return probe(cmd, tmp, header_rel, type_expr, names)

        for type_expr, start, end in find_structs(text):
            fields = top_level_fields(code, start, end)
            pads = [f for f in fields if PAD_RE.match(f[0])]
            if not pads:
                continue
            others = [f[0] for f in fields if f[3] and not PAD_RE.match(f[0])]
            base = layout(text, type_expr, others)
            if base is None:
                report.append('%s: %s: header does not compile on its own; skipped' % (shown, type_expr))
                continue
            free = []
            for k, p in enumerate(pads):
                if not p[3]:
                    continue
                # Layout is sequential: the pad is free exactly when the member after it
                # keeps its offset. If that member can't be probed, keep the pad.
                idx = fields.index(p)
                if idx + 1 < len(fields) and not fields[idx + 1][3]:
                    continue
                trial = text[:p[1]] + text[p[2]:]
                if layout(trial, type_expr, others) == base:
                    free.append(p)
            if free:
                trial = text
                for p in sorted(free, key=lambda f: -f[1]):
                    trial = trial[:p[1]] + trial[p[2]:]
                if layout(trial, type_expr, others) != base:
                    report.append('%s: %s: pads free one at a time but not together: %s'
                                  % (shown, type_expr, ', '.join(p[0] for p in free)))
                    continue
                removals += free
                report.append('%s: %s: redundant: %s' % (shown, type_expr, ', '.join(p[0] for p in free)))
    if apply and removals:
        for p in sorted(removals, key=lambda f: -f[1]):
            text = delete_member(text, code, p[1], p[2])
        with open(path, 'w', encoding='utf-8', newline='') as f:
            f.write(text)
    return report, len(removals)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--apply', action='store_true')
    ap.add_argument('headers', nargs='*')
    args = ap.parse_args()
    headers = args.headers or sorted(
        os.path.join('include', 'game', f) for f in os.listdir(os.path.join(ROOT, 'include', 'game'))
        if f.endswith('.h'))
    cmd = mwcc_command()
    total = 0
    for h in headers:
        text = open(os.path.join(ROOT, h), encoding='utf-8', errors='replace').read()
        if not re.search(r'\b(_?pad\w*|padding\w*|reserved\w*)\s*(\[[^\]]*\])*\s*;', text):
            continue
        report, n = audit_header(cmd, os.path.join(ROOT, h), args.apply)
        total += n
        for line in report:
            print(line)
    print('%d redundant pad field(s)%s' % (total, ' removed' if args.apply else ''))


if __name__ == '__main__':
    main()
