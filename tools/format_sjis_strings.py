#!/usr/bin/env python3
"""Rewrite Shift-JIS string data in C sources into the project's readable form.

Project rule: Japanese (Shift-JIS) text in a string literal is written with
`\\xNN` escapes for every non-ASCII byte, and the declaration carries a
comment with the decoded text, e.g.

    /* #1  プリプリ */
    char kScooterBcNameJp[16] =
        "#1  \\x83v\\x83\\x8A\\x83v\\x83\\x8A\\0\\0\\0\\0";

For every `char`/`u8`/`s8` array whose string-literal initializer contains a
byte >= 0x80 and decodes cleanly as cp932, this re-emits each literal line
with the same bytes (so the compiled object is unchanged) and adds or
refreshes the comment line directly above the declaration. Arrays whose bytes
don't decode as cp932 are left alone and reported.

Usage:
    python tools/format_sjis_strings.py <file.c> [...]            # dry run
    python tools/format_sjis_strings.py --apply <file.c> [...]

Always confirm the object file is byte-identical afterwards
(`cmp before.o after.o`).
"""
import re
import sys

DECL_RE = re.compile(r'^((?:const\s+)?(?:char|u8|s8)\s+\w+\s*\[[^\]\n]*\]\s*=\s*)\n?')
LIT_RE = re.compile(r'"((?:[^"\\\n]|\\.)*)"')
SIMPLE = {'n': 10, 't': 9, 'r': 13, '0': 0, '\\': 92, '"': 34, "'": 39, '?': 63,
          'a': 7, 'b': 8, 'f': 12, 'v': 11}
HEX = set('0123456789abcdefABCDEF')


def parse_literal(body):
    out = bytearray()
    i = 0
    while i < len(body):
        c = body[i]
        if c != '\\':
            out.append(ord(c))
            i += 1
            continue
        n = body[i + 1]
        if n in '01234567':
            j = i + 1
            while j < len(body) and j < i + 4 and body[j] in '01234567':
                j += 1
            out.append(int(body[i + 1:j], 8) & 0xFF)
            i = j
        elif n == 'x':
            j = i + 2
            while j < len(body) and body[j] in HEX:
                j += 1
            out.append(int(body[i + 2:j], 16) & 0xFF)
            i = j
        else:
            out.append(SIMPLE[n])
            i += 2
    return bytes(out)


def emit_literal(data):
    """Emit `data` as one or more adjacent C literals: non-ASCII bytes as
    \\xNN, control bytes as 3-digit octal, splitting after a \\xNN whenever
    the next character is a hex digit."""
    parts, cur, after_hex = [], '', False
    for b in data:
        ch = chr(b)
        if b >= 0x80:
            cur += '\\x%02X' % b
            after_hex = True
            continue
        if after_hex and ch in HEX:
            parts.append(cur)
            cur = ''
        after_hex = False
        if ch in '"\\':
            cur += '\\' + ch
        elif ch == '?':
            cur += '\\?'
        elif 0x20 <= b < 0x7F:
            cur += ch
        else:
            cur += '\\%03o' % b
    parts.append(cur)
    return ' '.join('"%s"' % p for p in parts)


JP_RANGES = [(0x3000, 0x30FF), (0x4E00, 0x9FFF), (0xFF01, 0xFF60), (0xFFE0, 0xFFEF),
             (0x2010, 0x203B), (0x2190, 0x21FF), (0x2200, 0x22FF), (0x2460, 0x24FF),
             (0x25A0, 0x25FF), (0x2600, 0x266F), (0x0391, 0x03C9), (0x0401, 0x0451),
             (0x00A7, 0x00A8), (0x00B0, 0x00B1), (0x00B4, 0x00B6), (0x00D7, 0x00D7),
             (0x00F7, 0x00F7)]


def is_japanese(text):
    """Latin-1 European text can also decode as cp932 (an accented letter
    followed by ASCII forms a kanji pair; uppercase accents become half-width
    katakana). Real Japanese text has full-width kana or full-width Latin
    (lead byte 0x82/0x83, a Latin-1 control code, never European text), no
    half-width kana, and every non-ASCII character in a Japanese range."""
    has_kana = False
    for ch in text:
        o = ord(ch)
        if o < 0x80:
            continue
        if not any(lo <= o <= hi for lo, hi in JP_RANGES):
            return False
        if 0x3041 <= o <= 0x30FF or 0xFF01 <= o <= 0xFF5E:
            has_kana = True
    return has_kana


def comment_text(data):
    text = data.rstrip(b'\0').decode('cp932')
    if not is_japanese(text):
        raise UnicodeDecodeError('cp932', data, 0, len(data), 'not Japanese text')
    text = text.replace('\r', '\\r').replace('\n', '\\n').replace('\0', '\\0')
    return text.replace('*/', '* /')


def process(src):
    lines = src.split('\n')
    out, i, changed, skipped = [], 0, 0, []
    while i < len(lines):
        m = DECL_RE.match(lines[i])
        if not m:
            out.append(lines[i])
            i += 1
            continue
        # collect the declaration through its terminating ';'
        j = i
        while not lines[j].rstrip().endswith(';'):
            j += 1
        block = lines[i:j + 1]
        lits = [LIT_RE.findall(l) for l in block]
        data = b''.join(parse_literal(x) for ls in lits for x in ls)
        if not any(b >= 0x80 for b in data):
            out.extend(block)
            i = j + 1
            continue
        try:
            text = comment_text(data)
        except UnicodeDecodeError:
            skipped.append(block[0].strip())
            out.extend(block)
            i = j + 1
            continue
        new_block = []
        for line, ls in zip(block, lits):
            if not ls:
                new_block.append(line)
                continue
            head = line[:line.index('"')]
            tail = line[line.rindex('"') + 1:]
            new_block.append(head + emit_literal(b''.join(parse_literal(x) for x in ls)) + tail)
        comment = '/* %s */' % text
        if out and re.match(r'^\s*/\*.*\*/\s*$', out[-1]) and not out[-1].lstrip().startswith('/**'):
            out[-1] = comment
        elif out and out[-1].startswith('// FIXME: Japanese Shift_JIS'):
            out[-1] = comment
        else:
            out.append(comment)
        out.extend(new_block)
        if new_block != block:
            changed += 1
        i = j + 1
    return '\n'.join(out), changed, skipped


def main():
    args = sys.argv[1:]
    apply = '--apply' in args
    for path in [a for a in args if a != '--apply']:
        src = open(path, encoding='utf-8', newline='').read()
        new, changed, skipped = process(src)
        print(f'{path}: {changed} array(s) reformatted'
              + (f', {len(skipped)} left alone (not Japanese text): {skipped[:5]}' if skipped else ''))
        if apply and new != src:
            open(path, 'w', encoding='utf-8', newline='').write(new)


if __name__ == '__main__':
    main()
