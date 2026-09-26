#!/usr/bin/env python3
"""Walk src/ and include/ and list any file that is not valid UTF-8.

Exit 0 = every source/header decodes as UTF-8. Exit 1 = undecodable files
found (printed one per line). Catches cp1252-era strays like the 0xd7 byte
that once made tools/fieldify_offsets.py die mid-scan.
"""
import os
import sys

ROOTS = ('src', 'include')


def main():
    bad = []
    for root in ROOTS:
        for r, _, fs in os.walk(root):
            for f in fs:
                p = os.path.join(r, f)
                try:
                    with open(p, 'rb') as fh:
                        fh.read().decode('utf-8')
                except UnicodeDecodeError as e:
                    bad.append(f'{p}: byte 0x{e.object[e.start]:02X} at offset {e.start}')
    if bad:
        print('\n'.join(bad))
        print(f'{len(bad)} non-UTF-8 file(s)')
        sys.exit(1)
    print('all sources valid UTF-8')


if __name__ == '__main__':
    main()
