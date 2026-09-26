"""Usage: python tools/classify_near.py [MIN_FUZZY] [--top N]

Classifies every not-quite-matching function (fuzzy >= MIN_FUZZY, default
95) by what its elfutil diff residual is made of, largest first:
  reloc - only relocation target names differ (e.g. a pooled literal
          `@N` vs retail's named constant), instruction bytes identical
  reg   - every differing instruction differs only in register numbers
  struct- some instruction differs in opcode/operands, or the length does
"""
import json, re, subprocess, sys

REG = re.compile(r'\b[rf]\d+\b')
BRANCH = re.compile(r'^b[a-z]*\s+0x[0-9a-f]+$')


def classify(unit, fn):
    t = 'build/GKREB2/obj/%s.o' % unit
    b = 'build/GKREB2/src/%s.o' % unit
    out = subprocess.run([sys.executable, 'tools/elfutil.py', 'diff', t, b, fn],
                         capture_output=True, text=True).stdout
    if 'length differs' in out:
        return 'struct', out
    if 'IS identical' in out:
        return 'noise', out
    kinds = set()
    for line in out.splitlines():
        if '<>' not in line:
            continue
        l, r = (x.strip() for x in line.split('<>', 1))
        if BRANCH.match(l) and BRANCH.match(r):
            continue
        if REG.sub('R', l) == REG.sub('R', r):
            kinds.add('reg')
        elif re.sub(r'@\d+|lbl_[0-9A-F]+|\w+@(ha|l|sda21)', 'SYM', l) == re.sub(r'@\d+|lbl_[0-9A-F]+|\w+@(ha|l|sda21)', 'SYM', r):
            kinds.add('reloc')
        else:
            kinds.add('struct')
    if not kinds and 'relocation differs' in out:
        kinds.add('reloc')
    if 'struct' in kinds:
        return 'struct', out
    return '+'.join(sorted(kinds)) or 'noise', out


def main(argv):
    lo = float(argv[1]) if len(argv) > 1 and not argv[1].startswith('--') else 95.0
    top = int(argv[argv.index('--top') + 1]) if '--top' in argv else 40
    report = json.load(open('build/GKREB2/report.json'))
    rows = []
    for u in report['units']:
        name = u['name'].replace('main/', '', 1)
        if 'auto_' in name:
            continue
        for f in u.get('functions', []) or []:
            p = f.get('fuzzy_match_percent', 0)
            if lo <= p < 100:
                rows.append((int(f.get('size', 0)), p, name, f['name']))
    rows.sort(reverse=True)
    for size, p, unit, fn in rows[:top]:
        kind, _ = classify(unit, fn)
        print('%6d %6.2f %-12s %-44s %s' % (size, p, kind, unit, fn))


if __name__ == '__main__':
    main(sys.argv)
