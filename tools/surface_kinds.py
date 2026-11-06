"""Count each course's ground kinds (ModelExtraData.surface's upper byte).

A course's static shapes are merged into its collision octree
(AddShapeToOctreeMesh). A primitive flagged SHAPE_PRIMITIVE_FACE_KINDS
(0x200) follows each face's vertex indices with a u16 kind, and that kind
becomes OctreeFace.kind, which the frog reads as its `surface`. Faces with
no kind are kind 0.

For every .db.bin under build/assets (run tools/extract_assets.py first),
this prints the number of faces of each upper-byte kind (0x100 ... 0xB00),
and with --where KIND, the placed nodes and the course-space centre of the
faces of that kind.

usage: python tools/surface_kinds.py [--where 0xB00] [name ...]
"""
import os
import struct
import sys
from collections import Counter, defaultdict

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from asset_dump import (ASSETS, PRIM_FACE_TRAILER, PRIM_HAS_COLOR,  # noqa: E402
                        PRIM_SEPARATE_UVS, placed_nodes, shape_records)


def face_kinds(data, p):
    """(positions, [(vertex indices, kind)]) of one ShapePrimitive."""
    flags = struct.unpack_from('>H', data, p + 0x0C)[0]
    vertex_count = struct.unpack_from('>H', data, p + 0x1C)[0]
    uv_count = struct.unpack_from('>H', data, p + 0x28)[0]
    uv_sets = data[p + 0x2D]
    vsize = 0x18 if flags & PRIM_HAS_COLOR else 0x14
    base = p + 0x30
    if flags & PRIM_SEPARATE_UVS:
        stride = vsize
        stream = base + vertex_count * stride + uv_count * uv_sets * 4
    else:
        stride = vsize + uv_sets * 4
        stream = base + vertex_count * stride
    positions = [struct.unpack_from('>3f', data, base + v * stride) for v in range(vertex_count)]
    stream += struct.unpack_from('>I', data, p + 0x24)[0]
    tris, quads = struct.unpack_from('>HH', data, stream)
    pos = stream + 4
    corner = 4 if flags & PRIM_SEPARATE_UVS else 2
    faces = []
    for corners, count in ((3, tris), (4, quads)):
        for _ in range(count):
            idx = [struct.unpack_from('>H', data, pos + c * corner)[0] for c in range(corners)]
            pos += corners * corner
            kind = 0
            if flags & PRIM_FACE_TRAILER:
                kind = struct.unpack_from('>H', data, pos)[0]
                pos += 2
            faces.append((idx, kind))
    return positions, faces


def transform(m, v):
    return tuple(v[0] * m[0][c] + v[1] * m[1][c] + v[2] * m[2][c] + m[3][c] for c in range(3))


def course(data, where):
    count, off = struct.unpack_from('>II', data, 0x0C)
    shapes = {index: prims for index, _, prims in shape_records(data, count, off)} if count else {}
    totals = Counter()
    found = defaultdict(list)
    for node, shape, m in placed_nodes(data):
        for p in shapes.get(shape, ()):
            positions, faces = face_kinds(data, p)
            for idx, kind in faces:
                totals[kind & 0xFF00] += 1
                if where is not None and kind & 0xFF00 == where:
                    pts = [transform(m, positions[i]) for i in idx if i < len(positions)]
                    if pts:
                        found[(node, shape)].append(tuple(sum(c) / len(pts) for c in zip(*pts)))
    return totals, found


def main():
    args = sys.argv[1:]
    where = None
    if '--where' in args:
        i = args.index('--where')
        where = int(args[i + 1], 0)
        del args[i:i + 2]
    for f in sorted(os.listdir(ASSETS)):
        if not f.endswith('.db.bin'):
            continue
        name = f[:-7]
        if args and name not in args:
            continue
        totals, found = course(open(os.path.join(ASSETS, f), 'rb').read(), where)
        kinds = ' '.join('%#x:%d' % (k, n) for k, n in sorted(totals.items()) if k)
        print('%-14s %s' % (name, kinds or '-'))
        for (node, shape), centres in sorted(found.items()):
            xs = [c[0] for c in centres]
            ys = [c[1] for c in centres]
            zs = [c[2] for c in centres]
            print('    node %d shape %d: %d faces around (%.1f, %.1f, %.1f), y %.1f..%.1f'
                  % (node, shape, len(centres), sum(xs) / len(xs), sum(ys) / len(ys), sum(zs) / len(zs),
                     min(ys), max(ys)))


if __name__ == '__main__':
    main()
