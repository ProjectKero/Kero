"""Count each course's ground kinds (ModelExtraData.surface's upper byte).

A course's static shapes are merged into its collision mesh
(AddShapeToCourseMesh). A primitive flagged SHAPE_PRIMITIVE_FACE_KINDS
(0x200) follows each face's vertex indices with a u16 kind, and that kind
becomes CourseMeshFace.kind, which the frog reads as its `surface`. Faces with
no kind are kind 0.

For every .db.bin under build/assets (run tools/extract_assets.py first),
this prints the number of faces of each upper-byte kind (0x100 ... 0xB00),
and with --where KIND, the placed nodes and the course-space centre of the
faces of that kind, each with its distance to the nearest of the course's
three zones (ResolvedCourseHandle.zones at header +0x15C: the start and aim
positions LevelData.startZone/aimZone pick).

--map DIR also draws each course top-down to DIR/<name>.png: every face
filled by its kind (grey for kind 0, brighter for higher ground), the
--where kind in red, and the three zones as numbered yellow circles.

usage: python tools/surface_kinds.py [--where 0xB00] [--map DIR] [name ...]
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


def zones(data):
    return [struct.unpack_from('>3f', data, 0x15C + 12 * i) for i in range(3)]


def course(data, where):
    count, off = struct.unpack_from('>II', data, 0x0C)
    shapes = {index: prims for index, _, prims in shape_records(data, count, off)} if count else {}
    totals = Counter()
    found = defaultdict(list)
    polys = []
    for node, shape, m in placed_nodes(data):
        for p in shapes.get(shape, ()):
            positions, faces = face_kinds(data, p)
            for idx, kind in faces:
                pts = [transform(m, positions[i]) for i in idx if i < len(positions)]
                if not pts:
                    continue
                totals[kind & 0xFF00] += 1
                polys.append((pts, kind & 0xFF00))
                if where is not None and kind & 0xFF00 == where:
                    found[(node, shape)].append(tuple(sum(c) / len(pts) for c in zip(*pts)))
    return totals, found, polys


KIND_COLORS = {
    0x100: (90, 160, 90), 0x200: (150, 120, 70), 0x300: (120, 200, 230), 0x400: (60, 120, 230),
    0x500: (200, 160, 220), 0x700: (170, 230, 250), 0x800: (130, 100, 60), 0x900: (220, 200, 120),
    0xA00: (110, 90, 50), 0x8000: (40, 40, 40),
}


def draw_map(path, polys, where, zone_list, size=1024):
    from PIL import Image, ImageDraw
    xs = [p[0] for pts, _ in polys for p in pts] + [z[0] for z in zone_list]
    zs = [p[2] for pts, _ in polys for p in pts] + [z[2] for z in zone_list]
    ys = [p[1] for pts, _ in polys for p in pts] or [0.0]
    if not xs:
        return
    x0, x1, z0, z1 = min(xs), max(xs), min(zs), max(zs)
    y0, y1 = min(ys), max(ys)
    scale = (size - 40) / max(x1 - x0, z1 - z0, 1e-3)

    def px(x, z):
        return (20 + (x - x0) * scale, 20 + (z - z0) * scale)

    img = Image.new('RGB', (size, size), (16, 16, 24))
    d = ImageDraw.Draw(img)
    # Lowest faces first so the top surface wins.
    for pts, kind in sorted(polys, key=lambda pk: max(p[1] for p in pk[0])):
        h = (sum(p[1] for p in pts) / len(pts) - y0) / max(y1 - y0, 1e-3)
        if kind == where:
            color = (255, 40, 40)
        elif kind in KIND_COLORS:
            color = KIND_COLORS[kind]
        else:
            g = int(90 + 120 * h)
            color = (g, g, g)
        d.polygon([px(p[0], p[2]) for p in pts], fill=color)
    for i, z in enumerate(zone_list):
        cx, cy = px(z[0], z[2])
        d.ellipse((cx - 10, cy - 10, cx + 10, cy + 10), outline=(255, 230, 0), width=3)
        d.text((cx + 12, cy - 6), 'zone %d' % i, fill=(255, 230, 0))
    d.text((8, size - 16), 'red: kind %#x   yellow: zones   +x right, +z down' % where if where else 'zones in yellow',
           fill=(255, 255, 255))
    img.save(path)


def main():
    args = sys.argv[1:]
    where = None
    map_dir = None
    if '--where' in args:
        i = args.index('--where')
        where = int(args[i + 1], 0)
        del args[i:i + 2]
    if '--map' in args:
        i = args.index('--map')
        map_dir = args[i + 1]
        del args[i:i + 2]
        os.makedirs(map_dir, exist_ok=True)
    for f in sorted(os.listdir(ASSETS)):
        if not f.endswith('.db.bin'):
            continue
        name = f[:-7]
        if args and name not in args:
            continue
        data = open(os.path.join(ASSETS, f), 'rb').read()
        totals, found, polys = course(data, where)
        kinds = ' '.join('%#x:%d' % (k, n) for k, n in sorted(totals.items()) if k)
        print('%-14s %s' % (name, kinds or '-'))
        zone_list = zones(data) if totals else []
        if zone_list:
            print('    zones: ' + '  '.join('%d (%.1f, %.1f, %.1f)' % ((i,) + z) for i, z in enumerate(zone_list)))
        if map_dir and polys:
            draw_map(os.path.join(map_dir, name + '.png'), polys, where, zone_list)
        for (node, shape), centres in sorted(found.items()):
            xs = [c[0] for c in centres]
            ys = [c[1] for c in centres]
            zs = [c[2] for c in centres]
            c = (sum(xs) / len(xs), sum(ys) / len(ys), sum(zs) / len(zs))
            near = min(range(len(zone_list)), key=lambda i: sum((a - b) ** 2 for a, b in zip(c, zone_list[i]))) if zone_list else None
            dist = sum((a - b) ** 2 for a, b in zip(c, zone_list[near])) ** 0.5 if zone_list else 0.0
            print('    node %d shape %d: %d faces around (%.1f, %.1f, %.1f), y %.1f..%.1f; nearest zone %s at %.1f'
                  % (node, shape, len(centres), c[0], c[1], c[2], min(ys), max(ys), near, dist))


if __name__ == '__main__':
    main()
