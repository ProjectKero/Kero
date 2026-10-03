#!/usr/bin/env python3
"""List units whose .sdata2 constant pool holds different VALUES from
retail's (ignoring order and alignment padding).

    python tools/pool_value_diff.py [--section .sdata2]

For each unit that owns a range of the section, compares the multiset of
4-byte words in build/GKREB2/src/<unit>.o with build/GKREB2/obj/<unit>.o.
A value only retail has, or only ours has, usually means a wrong literal in
the source (a decompile slip like 176.0f for 10.0f, 4.0f for 20.0f), a
missing or extra conversion (signed vs unsigned int->float bias), or a
constant folded differently. An ours-only value can also be a literal of a
function retail never links (mwld strips it along with the function; e.g.
creverb's ReverbSTDModify 100.0f). Order-only differences are not reported; use
build/scratch/pool_values.py <unit> or tools/literal_pool_names.py for those.
"""
import collections
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
from literal_pool_names import section_data, unit_ranges  # noqa: E402


def words(b):
    b = b + bytes(-len(b) % 4)
    return collections.Counter(b[i:i + 4].hex() for i in range(0, len(b), 4))


def main():
    section = sys.argv[sys.argv.index('--section') + 1] if '--section' in sys.argv else '.sdata2'
    for unit in sorted(unit_ranges(section)):
        stem = os.path.splitext(unit)[0]
        src, obj = 'build/GKREB2/src/%s.o' % stem, 'build/GKREB2/obj/%s.o' % stem
        if not (os.path.exists(src) and os.path.exists(obj)):
            continue
        ours, _ = section_data(src, section)
        theirs, _ = section_data(obj, section)
        if ours is None or theirs is None:
            continue
        a, b = words(ours), words(theirs)
        a.pop('00000000', None)
        b.pop('00000000', None)
        only_ours = a - b
        only_retail = b - a
        if only_ours or only_retail:
            print('%s: retail-only %s ours-only %s' % (
                stem, ' '.join(sorted(only_retail.elements())), ' '.join(sorted(only_ours.elements()))))


if __name__ == '__main__':
    main()
