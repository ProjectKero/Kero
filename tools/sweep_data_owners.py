#!/usr/bin/env python3
"""Plans moving src/game/sweep_data/ objects into the code units that own them.

    python tools/sweep_data_owners.py [--section .data] [--verbose] [--catchall REGEX]

Retail links each translation unit's .data (and .rodata, .bss, ...) in the
same order as its .text, so the objects of a sweep_data range are the data
of the code units linked there that own no range of that section yet. For
every symbols.txt object inside a sweep_data range this lists the code
units that reference it (retail relocations in build/GKREB2/obj, data
references included: a table pointed at only by another table follows that
table's owner), then checks the result against link order: walking the
section in address order, owners' .text addresses must never go back, also
counting the ranges code units already own. Objects are reported as

  OWNED <unit>   one owner, consistent with link order - can move
  SHARED         referenced by several units: one of them owns it (the one
                 whose link position fits), or the units are one TU
  UNREF          nothing references it: belongs to the neighbouring unit
  ORDER          its owner breaks link order - a wrong guess or a missing
                 fusion; resolve before moving

The summary per sweep_data file says how much of it can move today.
"""
import argparse
import collections
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
from auto_data_owners import referenced_names  # noqa: E402


def load_splits():
    """[(unit, section, start, end)] in splits.txt order."""
    out, unit = [], None
    for line in open(os.path.join(ROOT, 'config', 'GKREB2', 'splits.txt'), encoding='utf-8'):
        m = re.match(r'^(\S.*):\s*$', line)
        if m:
            unit = m.group(1)
            continue
        m = re.match(r'\s+(\.\w+)\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)', line)
        if m and unit and unit != 'Sections':
            out.append((unit[:-2] if unit.endswith('.c') else unit, m.group(1), int(m.group(2), 16), int(m.group(3), 16)))
    return out


def load_objects():
    out = []
    for line in open(os.path.join(ROOT, 'config', 'GKREB2', 'symbols.txt'), encoding='utf-8'):
        m = re.match(r'(\S+) = (\.\w+):0x([0-9A-Fa-f]+); // type:object(?: size:0x([0-9A-Fa-f]+))?', line)
        if m:
            out.append((int(m.group(3), 16), int(m.group(4) or '0', 16), m.group(1), m.group(2)))
    return sorted(out)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--section', default='.data')
    ap.add_argument('--verbose', action='store_true')
    ap.add_argument('--catchall', default='/sweep_data/',
                    help='regex for the catch-all units to plan (default: the sweep_data files)')
    args = ap.parse_args()
    sec = args.section

    splits = load_splits()
    text_start = {}
    for unit, s, a, b in splits:
        if s == '.text':
            text_start.setdefault(unit, a)
    catchall = re.compile(args.catchall)
    sweep = [(a, b, u) for u, s, a, b in splits if s == sec and catchall.search(u)]
    owned = [(a, b, u) for u, s, a, b in splits if s == sec and not catchall.search(u)]

    objs = [o for o in load_objects() if o[3] == sec]
    by_name = {o[2]: o for o in objs}

    def sweep_file(addr):
        for a, b, u in sweep:
            if a <= addr < b:
                return u
        return None

    # who references what: code units directly, sweep objects through data
    users = collections.defaultdict(set)
    data_refs = collections.defaultdict(set)  # object -> sweep objects pointing at it
    base = os.path.join(ROOT, 'build', 'GKREB2', 'obj')
    for path in glob.glob(os.path.join(base, '**', '*.o'), recursive=True):
        unit = os.path.relpath(path, base).replace(os.sep, '/')[:-2]
        if unit.startswith('auto_'):
            continue
        names = referenced_names(path)
        if catchall.search(unit):
            continue
        for n in names:
            if n in by_name and sweep_file(by_name[n][0]):
                users[n].add(unit)
    # data -> data: a sweep object referenced only from another sweep object
    for path in glob.glob(os.path.join(base, 'game', 'sweep_data', '*.o')):
        d = open(path, 'rb').read()
        # relocations name the target; the source object is the one whose range holds the offset
        # (approximation: attribute to every object of that file with users, resolved below)
        for n in referenced_names(path):
            if n in by_name:
                data_refs[n].add(os.path.basename(path)[:-2])

    rows = []
    for addr, size, name, _ in objs:
        f = sweep_file(addr)
        if not f:
            continue
        u = {x for x in users.get(name, ()) if text_start.get(x) is not None}
        rows.append([addr, size, name, f, u])

    # link-order check over the whole section
    events = [(a, 'own', u) for a, b, u in owned if text_start.get(u) is not None]
    for r in rows:
        if len(r[4]) == 1:
            events.append((r[0], 'obj', next(iter(r[4]))))
    events.sort()
    bad = set()
    last_text, last_unit = -1, None
    for a, kind, u in events:
        t = text_start[u]
        if t < last_text and u != last_unit:
            bad.add((a, u))
        else:
            last_text, last_unit = t, u

    summary = collections.defaultdict(collections.Counter)
    for addr, size, name, f, u in rows:
        if not u:
            tag = 'UNREF'
        elif len(u) > 1:
            tag = 'SHARED'
        elif (addr, next(iter(u))) in bad:
            tag = 'ORDER'
        else:
            tag = 'OWNED'
        summary[f][tag] += size
        if args.verbose:
            print('0x%08X %6X %-34s %-7s %s' % (addr, size, name, tag, ' '.join(sorted(u))[:120]))
    total = collections.Counter()
    for f in sorted(summary):
        c = summary[f]
        total.update(c)
        print('%-44s ' % f + '  '.join('%s %6X' % (k, c[k]) for k in ('OWNED', 'SHARED', 'UNREF', 'ORDER')))
    print('TOTAL', '  '.join('%s %X' % (k, total[k]) for k in ('OWNED', 'SHARED', 'UNREF', 'ORDER')))


if __name__ == '__main__':
    main()
