#!/usr/bin/env python3
"""Count (and list) symbols whose names end in an address - fn_80123456,
lbl_80123456, Nop_80123456, ForwardToFn80123456, jumptable_80123456 - the
names still to be replaced with real ones.

    python tools/address_names.py [--list PREFIX] [--section SEC]

Without --list it prints counts by name kind and section.
"""
import collections
import re
import sys

ADDR = re.compile(r'(?:_|[A-Za-z])8[0-9A-Fa-f]{7}(?:_\w+)?$')


def address_names(path='config/GKREB2/symbols.txt'):
    for line in open(path):
        m = re.match(r'(\S+) = (\.\w+):0x([0-9A-Fa-f]+);', line)
        if m and ADDR.search(m.group(1)) and not m.group(1).startswith('@'):
            yield m.group(1), m.group(2), int(m.group(3), 16)


def kind(name):
    m = re.match(r'([A-Za-z]+?)_?8[0-9A-Fa-f]{7}', name)
    return m.group(1) if m else re.sub(r'8[0-9A-Fa-f]{7}.*', '', name)


def main():
    args = sys.argv[1:]
    want = args[args.index('--list') + 1] if '--list' in args else None
    sec = args[args.index('--section') + 1] if '--section' in args else None
    counts = collections.Counter()
    for name, s, addr in address_names():
        if sec and s != sec:
            continue
        k = kind(name)
        if want is not None:
            if k == want or name.startswith(want):
                print('%s %s 0x%08X' % (name, s, addr))
            continue
        counts[(k, s)] += 1
    if want is None:
        total = 0
        for (k, s), n in counts.most_common():
            print('%6d  %-24s %s' % (n, k, s))
            total += n
        print('%6d  total' % total)


if __name__ == '__main__':
    main()
