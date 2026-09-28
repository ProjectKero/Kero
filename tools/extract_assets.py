"""Decompress every LZ+zlib asset on the disc into build/assets/.

Custom disc files (.db, .cat, .msf, .sfx, .pack) are "LZ" + u32
little-endian decompressed size + a raw zlib stream. This writes each
decompressed image to build/assets/<name>.bin (other files are copied
as-is) and prints a size summary per extension.

usage: python tools/extract_assets.py [--disc orig/GKREB2/files] [--out build/assets]
"""
import argparse
import collections
import os
import struct
import zlib


def decompress(data):
    """The decompressed image of an LZ+zlib asset, or None if `data` isn't one."""
    if data[:2] != b'LZ' or len(data) < 6:
        return None
    size = struct.unpack_from('<I', data, 2)[0]
    out = zlib.decompress(data[6:])
    if len(out) != size:
        raise ValueError('decompressed %d bytes, header says %d' % (len(out), size))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--disc', default='orig/GKREB2/files')
    ap.add_argument('--out', default='build/assets')
    args = ap.parse_args()
    os.makedirs(args.out, exist_ok=True)
    stats = collections.defaultdict(lambda: [0, 0, 0])
    for name in sorted(os.listdir(args.disc)):
        path = os.path.join(args.disc, name)
        if not os.path.isfile(path):
            continue
        data = open(path, 'rb').read()
        dec = decompress(data)
        ext = os.path.splitext(name)[1] or '(none)'
        stats[ext][0] += 1
        stats[ext][1] += len(data)
        stats[ext][2] += len(dec) if dec is not None else len(data)
        open(os.path.join(args.out, name + ('.bin' if dec is not None else '')), 'wb').write(
            dec if dec is not None else data)
    for ext, (n, packed, unpacked) in sorted(stats.items()):
        print('%-7s %4d files  %10d bytes on disc  %10d unpacked' % (ext, n, packed, unpacked))


if __name__ == '__main__':
    main()
