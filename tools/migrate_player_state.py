"""Rewrite PlayerRecord accesses in a source file as LevelData.playerStates.

python tools/migrate_player_state.py FILE...

PlayerRecord is the old view of a level player, based 0x14 bytes before the
real record, so its fieldNN is PlayerState's field at NN-0x14. This rewrites
the common shapes of that view:

    (PlayerRecord *) (ctx + i * 0xA0)   ->  &((LevelData *) ctx)->playerStates[i]
    ((PlayerRecord *) x)[i]             ->  ((LevelData *) x)->playerStates[i]
    (PlayerRecord *) x                  ->  ((LevelData *) x)->playerStates
    lv->players[i]                      ->  lv->playerStates[i]
    PlayerRecord *p                     ->  PlayerState *p

and renames PlayerRecord field names on the lines it touched or that use a
variable it retyped. PlayerState shares no fieldNN names with PlayerRecord,
so anything missed fails to compile rather than reading a wrong offset.
Shapes it doesn't know are left alone and listed.

The rewrite is not codegen-neutral everywhere: where retail adds
`i * 0xA0` to the base and then loads at the PlayerRecord offset
(`add r3,r6,r0; lwz r7,0x18(r3)`), playerStates[i] folds the 0x14 into the
index instead (`addi; lwzx`). Compare report.json per function afterwards
and put back the functions that drop."""
import re
import sys

FIELDS = {
    'field0x14': 'field00', 'field0x15': 'active', 'field0x16': 'finished',
    'field0x17': 'character', 'field0x18': 'parts', 'field0x24': 'frog',
    'field0x28': 'catapult', 'field0x38': 'field24', 'field0x3C': 'aimCap',
    'field0x7C': 'score', 'field0x8C': 'field78', 'field0x92': 'field7E',
    'field0x93': 'field7F', 'field0x94': 'field80', 'field0x9C': 'field88',
}
G = r'g_levelData'
# names that hold the LevelData itself; anything else may be a player pointer
LEVEL = r'ctx_?|g_levelData|level|ld|lv'
EXPR = r'(?:\(u8 \*\) )?(%s)\b' % LEVEL


def levelData(x):
    return x if x == G else '((LevelData *) %s)' % x


def strip_parens(e):
    e = e.strip()
    while e.startswith('(') and e.endswith(')'):
        depth = 0
        for i, c in enumerate(e):
            depth += c == '('
            depth -= c == ')'
            if depth == 0 and i != len(e) - 1:
                return e
        e = e[1:-1].strip()
    return e


def offset_casts(line):
    """(PlayerRecord *) (base + index * 0xA0) with any nesting of parens."""
    out = ''
    while True:
        i = line.find('(PlayerRecord *) (')
        if i < 0:
            return out + line
        j = i + len('(PlayerRecord *) ')
        depth = 0
        for k in range(j, len(line)):
            depth += line[k] == '('
            depth -= line[k] == ')'
            if depth == 0:
                break
        inner = strip_parens(line[j:k + 1])
        m = re.match(r'(?:\(u8 \*\) )?(%s) \+ (.*)$' % LEVEL, inner)
        scaled = m and re.match(r'(.*) \* 0xA0$', strip_parens(m.group(2)))
        if not scaled:
            out += line[:j]
            line = line[j:]
            continue
        base = m.group(1)
        index = strip_parens(scaled.group(1))
        index = re.sub(r'^\(s32\) ', '', index)
        index = re.sub(r'^\*\(u8 \*\) \(\(u8 \*\) %s \+ 0xE\)$' % G, G + '->activePlayer', index)
        index = re.sub(r'^\*\(u8 \*\) \(%s \+ 0xE\)$' % base, '%s[0xE]' % base, index)
        index = re.sub(r'^\(\(u8 \*\) %s\)\[0xE\]$' % G, G + '->activePlayer', index)
        prefix = line[:i]
        # (PlayerRecord *) (...)->f  must keep its parens around the &
        rest = line[k + 1:]
        expr = '%s->playerStates[%s]' % (levelData(base), index)
        if prefix.endswith('(') and rest.startswith(')->'):
            out += prefix[:-1] + expr + '.'
            line = rest[3:]
        else:
            out += prefix + '&' + expr
            line = rest


def rewrite(text):
    out = []
    retyped = set()
    for line in text.split('\n'):
        orig = line
        if not line.lstrip().startswith('*'):
            line = offset_casts(line)
            line = re.sub(r'&\(\(PlayerRecord \*\) %s\)\[' % EXPR,
                          lambda m: '&%s->playerStates[' % levelData(m.group(1)), line)
            line = re.sub(r'\(\(PlayerRecord \*\) %s\)\[' % EXPR,
                          lambda m: '%s->playerStates[' % levelData(m.group(1)), line)
            line = re.sub(r'\(PlayerRecord \*\) %s\b(?!\s*[+\[])' % EXPR,
                          lambda m: '%s->playerStates' % levelData(m.group(1)), line)
            line = re.sub(r'\b(%s)->players\b' % LEVEL, r'\1->playerStates', line)
            # declarations only, and not one still initialized from a
            # leftover cast, which keeps its raw offset base
            if '(PlayerRecord *)' not in line:
                for m in re.finditer(r'\bPlayerRecord\s*\*\s*(\w+)', line):
                    retyped.add(m.group(1))
                line = re.sub(r'\bPlayerRecord(\s*\*\s*\w)', r'PlayerState\1', line)
        out.append((orig, line))
    # second pass: field renames on touched lines and on retyped variables
    res = []
    for orig, line in out:
        uses = line != orig or 'playerStates' in line or any(
            re.search(r'\b%s\b' % re.escape(v), line) for v in retyped)
        if uses and not line.lstrip().startswith('*'):
            line = re.sub(r'(\.|->)(field0x[0-9A-F]+)\b',
                          lambda m: m.group(1) + FIELDS.get(m.group(2), m.group(2)), line)
        res.append(line)
    return '\n'.join(res)


for p in sys.argv[1:]:
    raw = open(p, 'rb').read().decode('latin-1')
    crlf = '\r\n' in raw
    s = raw.replace('\r\n', '\n')
    t = rewrite(s)
    open(p, 'wb').write((t.replace('\n', '\r\n') if crlf else t).encode('latin-1'))
    for i, l in enumerate(t.split('\n'), 1):
        if re.search(r'\bPlayerRecord\b', l) and not l.lstrip().startswith(('*', '/*')):
            print('%s:%d: left: %s' % (p, i, l.strip()))
