#!/usr/bin/env python3
"""Rewrite Shift-JIS text in C string literals as \\xNN escapes.

    python tools/escape_sjis_literals.py [--check] [FILES...]

Project rule: Shift-JIS game data goes in string literals with every byte of
every double-byte character written as a \\xNN escape ("\\x82\\xB9\\x82\\xF1"),
never as raw bytes and never with a trail byte left as a plain character
("\\x83v"). A run of adjacent literal pieces ("..." "...", possibly over
several lines) is one string: the pieces of the sweep data files sometimes
split a character between two lines.

A string counts as Shift-JIS when its bytes decode as cp932 and are mostly
kana and full-width punctuation. European text is written with octal
escapes (\\341) and is left alone. A string is rewritten only when some
double-byte character in it is not fully escaped. ASCII characters outside
double-byte characters stay readable, except that one directly after a \\x
escape that is itself a hex digit is escaped too (a hex escape would
otherwise swallow it). Pieces are re-split on character boundaries. The bytes
a string stands for never change.

Every Shift-JIS string also needs its text in a UTF-8 comment (the files
themselves are UTF-8; Japanese only ever appears in comments). One that has
no comment with the same text (ignoring spacing, quotes and written \r/\n)
up to five lines above or on its own line gets ` /* text */` after it.

--check lists the strings that would change and exits 1 if there are any.
Without FILES it covers src/ and include/.
"""
import re
import subprocess
import sys

BODY = r'"((?:[^"\\\n]|\\.)*)"'
LIT = re.compile(BODY)
PIECE = r'"(?:[^"\\\n]|\\.)*"'
RUN = re.compile(PIECE + r'(?:[ \t]*(?:\r?\n[ \t]*)?' + PIECE + r')*')
SEP = re.compile(r'"([ \t]*\r?\n[ \t]*)"')
HI_OCTAL = re.compile(r'\\(2[0-7][0-7]|3[0-7][0-7])')
SIMPLE = {'n': 10, 't': 9, 'r': 13, '\\': 92, '"': 34, "'": 39, '?': 63, 'a': 7, 'b': 8, 'f': 12, 'v': 11}
HEX = set('0123456789abcdefABCDEF')


def tokens(body):
    """C literal body -> [(byte, written_plain)] (None if unexpected)."""
    out = []
    i = 0
    while i < len(body):
        c = body[i]
        if c != '\\':
            if ord(c) > 0xFF:
                return None
            out.append((ord(c), True))
            i += 1
            continue
        n = body[i + 1]
        if n == 'x':
            m = re.match(r'[0-9A-Fa-f]+', body[i + 2:])
            v = int(m.group(0), 16)
            if v > 0xFF:
                return None
            out.append((v, False))
            i += 2 + len(m.group(0))
        elif n in '01234567':
            m = re.match(r'[0-7]{1,3}', body[i + 1:])
            out.append((int(m.group(0), 8), False))
            i += 1 + len(m.group(0))
        elif n in SIMPLE:
            out.append((SIMPLE[n], False))
            i += 2
        else:
            return None
    return out


def is_lead(b):
    return 0x81 <= b <= 0x9F or 0xE0 <= b <= 0xFC


def chars(data):
    """Split bytes into characters (double-byte ones kept together)."""
    i = 0
    while i < len(data):
        n = 2 if is_lead(data[i]) and i + 1 < len(data) else 1
        yield data[i:i + n]
        i += n


def encode_char(ch, prev_hex):
    """-> (source text, ends with a \\x escape)"""
    if len(ch) == 2:
        return '\\x%02X\\x%02X' % (ch[0], ch[1]), True
    b = ch[0]
    c = chr(b)
    if b == 0:
        return '\\000', False
    if c in '"\\':
        return '\\' + c, False
    if c == '?':
        return '\\?', False
    if c == '\n':
        return '\\n', False
    if 0x20 <= b < 0x7F and not (prev_hex and c in HEX):
        return c, False
    return '\\x%02X' % b, True


def encode_pieces(data, width):
    pieces = ['']
    prev_hex = False
    for ch in chars(data):
        if pieces[-1] and len(pieces[-1]) >= width:
            pieces.append('')
            prev_hex = False        # a new piece ends any escape
        text, prev_hex = encode_char(ch, prev_hex)
        pieces[-1] += text
    return pieces


def is_sjis(data):
    text = data.split(b'\0')[0]
    if not any(is_lead(b) for b in text):
        return False
    try:
        t = text.decode('cp932')
    except UnicodeDecodeError:
        return False
    wide = [c.encode('cp932') for c in t if len(c.encode('cp932')) == 2]
    if not wide:
        return False
    kana = sum(1 for w in wide if w[0] in (0x81, 0x82, 0x83))
    return kana * 2 >= len(wide)


def norm_comment(t):
    t = t.replace('\\r', '').replace('\\n', '').replace('"', '')
    return re.sub(r'\s+', '', t)


def trail_left_plain(toks):
    i = 0
    while i < len(toks):
        if is_lead(toks[i][0]) and i + 1 < len(toks):
            if toks[i][1] or toks[i + 1][1]:
                return True
            i += 2
        else:
            i += 1
    return False


def main():
    args = sys.argv[1:]
    check = '--check' in args
    files = [a for a in args if not a.startswith('--')]
    if not files:
        files = [f for f in subprocess.run(['git', 'ls-files', 'src', 'include'], capture_output=True,
                                           text=True).stdout.split() if f.endswith(('.c', '.h'))]
    changed = 0
    for f in files:
        s = open(f, encoding='latin-1', newline='').read()

        def fix(m):
            nonlocal changed
            run = m.group(0)
            bodies = LIT.findall(run)
            toks = []
            for b in bodies:
                t = tokens(b)
                if t is None:
                    return run
                toks += t
            data = bytes(b for b, _ in toks)
            if HI_OCTAL.search(''.join(bodies)) or not is_sjis(data):
                return run
            out = run
            if trail_left_plain(toks):
                sep = SEP.search(run)
                pieces = encode_pieces(data, 48 if sep else 1 << 30)
                joiner = ('"' + sep.group(1) + '"') if sep else ''
                out = '"' + joiner.join(pieces) + '"'
                check_bytes = bytes(b for x in LIT.findall(out) for b, _ in tokens(x))
                assert check_bytes == data, (f, run)
            # the text, as UTF-8 held in this latin-1 view of the file
            text = data.split(b'\0')[0].decode('cp932').replace('\r', ' ').replace('\n', ' ').replace('*/', '* /').strip()
            text_l1 = text.encode('utf-8').decode('latin-1')
            # an existing comment with the same text (ignoring spacing, quotes
            # and written \r/\n) up to five lines above or on the same line
            start = m.start()
            for _ in range(5):
                start = s.rfind('\n', 0, start - 1) if start > 0 else 0
            line_end = s.find('\n', m.end())
            near = s[max(start, 0):line_end if line_end >= 0 else len(s)]
            comments = [norm_comment(c.encode('latin-1').decode('utf-8', 'replace'))
                        for c in re.findall(r'/\*(.*?)\*/', near, re.S)]
            if norm_comment(text) not in comments:
                out += ' /* %s */' % text_l1
            if out != run:
                changed += 1
                if check:
                    print('%s: %s' % (f, run[:70].replace('\n', ' ')))
            return out
        t = RUN.sub(fix, s)
        if t != s and not check:
            open(f, 'w', encoding='latin-1', newline='').write(t)
    print('%d string(s) %s' % (changed, 'to rewrite' if check else 'rewritten'), file=sys.stderr)
    sys.exit(1 if check and changed else 0)


if __name__ == '__main__':
    main()
