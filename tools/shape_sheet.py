"""Draws the shapes of a stage .db file as textured contact sheets.

A stage's shape table (header word 3 = count, word 4 = offset) holds the
models its actors draw. This decodes each shape's primitives (the vertex
block, the separate texture-coordinate rows when the primitive has them, and
the triangle and quad index streams the engine draws with
g_shapeTriangleStreamFns/g_shapeQuadStreamFns) and renders it with the
texture the primitive names, from the front (x/y), the side (z/y) and from
above (x/z). Shapes are numbered by table index; the sheet labels each cell
with it, so a shape a decompiled function names can be looked up directly.

usage: python tools/shape_sheet.py <name.db> [first[-last] ...] [--out sheet.png]
                                   [--cols N] [--cell PX] [--list]
       name is a file under orig/GKREB2/files (ice2.db); with no ranges every
       shape is drawn, 20 to a sheet (sheets are numbered sheet_<name>_<n>.png).
"""
import os
import struct
import sys

import numpy as np
from PIL import Image, ImageDraw

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import kerovm_sim as vm  # noqa: E402
from asset_dump import decode  # noqa: E402

FLAG_INDEXED_UVS = 0x1
FLAG_HAS_COLOR = 0x2
FLAG_NEEDS_VERTEX_BUFFER = 0x40
FLAG_SEPARATE_UVS = 0x80
FLAG_FACE_TAGS = 0x200


class Primitive:
    def __init__(self, flags, texture, pos, uvs, tris):
        self.flags = flags
        self.texture = texture
        self.pos = pos      # list of (x, y, z)
        self.uvs = uvs      # list of (u, v) per vertex (None when unknown)
        self.tris = tris    # list of ((p, uv), (p, uv), (p, uv)) corner pairs


def read_textures(data):
    count, off, total = struct.unpack_from('>III', data, 0x24)
    textures = []
    for _ in range(count):
        w, h, fmt, lods = struct.unpack_from('>HHBB', data, off)
        size = struct.unpack_from('>I', data, off + 8)[0]
        pixels = data[off + 0x20:off + 0x20 + size]
        textures.append((w, h, fmt, pixels))
        off += 0x20 + size
    return textures


def read_bindings(data):
    """The texture bindings (header words 6/7: count, offset): DrawItemLists whose
    items name the texture index in their +8 field. A primitive's texture id is
    a binding index, not a texture index; a binding with several items layers
    textures, of which the first real one is shown."""
    count, off = struct.unpack_from('>II', data, 0x18)
    out = []
    for _ in range(count):
        items = data[off + 0x1E]
        textures = [(struct.unpack_from('>h', data, off + 0x20 + k * 0x28 + 8)[0], data[off + 0x20 + k * 0x28 + 0xB]) for k in range(items)]
        out.append(textures)
        off += 0x20 + items * 0x28
    return out


def shape_offsets(data):
    h = struct.unpack_from('>24I', data, 0)
    return struct.unpack_from('>%dI' % h[3], data, h[4])


def read_shape(data, off):
    mn = struct.unpack_from('>3f', data, off)
    flags = data[off + 0xC]
    if flags & 1:
        return mn, struct.unpack_from('>3f', data, off + 0x10), flags, []  # a collision face mesh, not drawn
    count = struct.unpack_from('>H', data, off + 0xE)[0]
    mx = struct.unpack_from('>3f', data, off + 0x10)
    prims = []
    p = off + 0x20
    for _ in range(count):
        pf, tex = struct.unpack_from('>HH', data, p + 0xC)
        vc = struct.unpack_from('>H', data, p + 0x1C)[0]
        size = struct.unpack_from('>I', data, p + 0x20)[0]
        uv_rows, tri_hint = struct.unpack_from('>HH', data, p + 0x28)
        uv_sets = data[p + 0x2D]
        has_color = bool(pf & FLAG_HAS_COLOR)
        stride = 0x18 if has_color else 0x14
        if pf & FLAG_NEEDS_VERTEX_BUFFER:
            stride = 0x14
        sep = bool(pf & FLAG_SEPARATE_UVS)
        base = p + 0x30
        pos = [struct.unpack_from('>3f', data, base + j * stride) for j in range(vc)]
        nrm = [tuple(c / 16384.0 for c in struct.unpack_from('>3h', data, base + j * stride + 0xC)) for j in range(vc)]
        uvs = None
        cursor = base + vc * stride
        sep_rows = None
        if sep and uv_sets > 0:
            n = uv_rows * uv_sets
            sep_rows = [struct.unpack_from('>2h', data, cursor + 4 * k) for k in range(n)]
            cursor += 4 * n
        elif not sep and uv_sets > 0:
            # texture coordinates trail each vertex (after position, normal, color)
            uv_off = 0x18 if has_color else 0x14
            uvs = [struct.unpack_from('>2h', data, base + j * (stride + 4 * uv_sets) + uv_off) for j in range(vc)]
            stride_full = stride + 4 * uv_sets
            pos = [struct.unpack_from('>3f', data, base + j * stride_full) for j in range(vc)]
            cursor = base + vc * stride_full
        tri_count, quad_count = struct.unpack_from('>HH', data, cursor)
        cursor += 4
        # one vertex index (position/normal/colour) and, with separate rows, one
        # uv row index shared by every uv set (set s's row is index + s * uv_rows)
        per = 2 if (sep and uv_sets) else 1
        tris = []

        # with FLAG_FACE_TAGS every triangle and quad ends in one more halfword
        # (a per-face attribute, 0 or 0x0B00 in the stages), not a corner
        tag = 2 if pf & FLAG_FACE_TAGS else 0
        q = cursor

        def corner():
            nonlocal q
            vals = struct.unpack_from('>%dH' % per, data, q)
            q += 2 * per
            return vals[0], (vals[1] if (sep and uv_sets) else None)

        try:
            for _t in range(tri_count):
                tris.append((corner(), corner(), corner()))
                q += tag
            for _q in range(quad_count):
                a, b, c, d = corner(), corner(), corner(), corner()
                q += tag
                tris.append((a, b, c))
                tris.append((a, c, d))
        except struct.error:
            pass
        prim = Primitive(pf, tex, pos, uvs, tris)
        prim.nrm = nrm
        prim.sep_rows = sep_rows
        prims.append(prim)
        p += size
    return mn, mx, flags, prims


def corner_uv(prim, corner):
    vertex, uv_index = corner
    if prim.sep_rows is not None and uv_index is not None and uv_index < len(prim.sep_rows):
        u, v = prim.sep_rows[uv_index]
    elif prim.uvs is not None and vertex < len(prim.uvs):
        u, v = prim.uvs[vertex]
    else:
        return 0.0, 0.0
    return u / 1024.0, v / 1024.0


def binding_reflects(bindings, index):
    """True when the binding's first real item maps with the reflection texgen
    (item +0xB high nibble 0x10 or 0x30): its coordinates come from the normals."""
    if bindings is None or not 0 <= index < len(bindings):
        return False
    real = [t for t in bindings[index] if t[0] >= 0]
    return bool(real) and (real[0][1] & 0xF0) in (0x10, 0x30)


def texture_image(textures, cache, index, bindings=None):
    if bindings is not None:
        real = [t for t in (bindings[index] if 0 <= index < len(bindings) else []) if t[0] >= 0]
        index = real[0][0] if real else -1
    if index in cache:
        return cache[index]
    img = None
    if 0 <= index < len(textures):
        w, h, fmt, pixels = textures[index]
        img = decode(fmt, w, h, pixels)
        if img is not None:
            img = np.asarray(img.convert('RGBA'))
    cache[index] = img
    return img


def project(pts, axes):
    return [(p[axes[0]], p[axes[1]]) for p in pts]


def render_view(prims, textures, cache, axes, size, flip_y=True, bindings=None):
    """Renders the shape's triangles with their textures; returns an RGBA image."""
    canvas = np.full((size, size, 4), 255, dtype=np.uint8)
    zbuf = np.full((size, size), -1e30)
    depth_axis = 3 - axes[0] - axes[1]  # the camera looks along it from its positive side
    allp = [p for pr in prims for p in pr.pos]
    if not allp:
        return Image.fromarray(canvas)
    xs = [p[axes[0]] for p in allp]
    ys = [p[axes[1]] for p in allp]
    minx, maxx, miny, maxy = min(xs), max(xs), min(ys), max(ys)
    span = max(maxx - minx, maxy - miny) or 1.0
    scale = (size - 8) / span
    ox = (size - (maxx - minx) * scale) / 2 - minx * scale
    oy = (size - (maxy - miny) * scale) / 2 - miny * scale

    def to_px(pt):
        x = pt[axes[0]] * scale + ox
        y = pt[axes[1]] * scale + oy
        return x, (size - y) if flip_y else y

    reflect_prims = {id(pr): binding_reflects(bindings, pr.texture) for pr in prims}
    for pr in prims:
        tex = texture_image(textures, cache, pr.texture, bindings)
        for a, b, c in pr.tris:
            try:
                pa, pb, pc = pr.pos[a[0]], pr.pos[b[0]], pr.pos[c[0]]
            except IndexError:
                continue
            if reflect_prims.get(id(pr)):
                def refl(corner, pr=pr):
                    n = pr.nrm[corner[0]] if corner[0] < len(pr.nrm) else (0, 0, 1)
                    return 0.5 + 0.5 * n[axes[0]], 0.5 - 0.5 * n[axes[1]]
                ua, ub, uc = refl(a), refl(b), refl(c)
            else:
                ua, ub, uc = corner_uv(pr, a), corner_uv(pr, b), corner_uv(pr, c)
            (x0, y0), (x1, y1), (x2, y2) = to_px(pa), to_px(pb), to_px(pc)
            minx_i = max(int(min(x0, x1, x2)), 0)
            maxx_i = min(int(max(x0, x1, x2)) + 1, size - 1)
            miny_i = max(int(min(y0, y1, y2)), 0)
            maxy_i = min(int(max(y0, y1, y2)) + 1, size - 1)
            if maxx_i < minx_i or maxy_i < miny_i:
                continue
            den = (y1 - y2) * (x0 - x2) + (x2 - x1) * (y0 - y2)
            if abs(den) < 1e-9:
                continue
            gx, gy = np.meshgrid(np.arange(minx_i, maxx_i + 1) + 0.5, np.arange(miny_i, maxy_i + 1) + 0.5)
            l0 = ((y1 - y2) * (gx - x2) + (x2 - x1) * (gy - y2)) / den
            l1 = ((y2 - y0) * (gx - x2) + (x0 - x2) * (gy - y2)) / den
            l2 = 1 - l0 - l1
            inside = (l0 >= -0.02) & (l1 >= -0.02) & (l2 >= -0.02)
            if not inside.any():
                continue
            if tex is not None:
                th, tw = tex.shape[:2]
                u = (l0 * ua[0] + l1 * ub[0] + l2 * uc[0]) % 1.0
                v = (l0 * ua[1] + l1 * ub[1] + l2 * uc[1]) % 1.0
                color = tex[(v * (th - 1)).astype(int), (u * (tw - 1)).astype(int)]
            else:
                color = np.zeros(inside.shape + (4,), dtype=np.uint8)
                color[...] = (180, 180, 180, 255)
            depth = l0 * pa[depth_axis] + l1 * pb[depth_axis] + l2 * pc[depth_axis]
            region = canvas[miny_i:maxy_i + 1, minx_i:maxx_i + 1]
            zregion = zbuf[miny_i:maxy_i + 1, minx_i:maxx_i + 1]
            draw = inside & (color[..., 3] >= 128) & (depth > zregion)
            region[draw] = color[draw]
            zregion[draw] = depth[draw]
    return Image.fromarray(canvas)


def parse_ranges(args, total):
    out = []
    for a in args:
        if '-' in a:
            lo, hi = a.split('-')
            out.extend(range(int(lo), int(hi) + 1))
        else:
            out.append(int(a))
    return out or list(range(total))


def main():
    argv = sys.argv[1:]
    if not argv:
        sys.exit(__doc__)
    name = argv[0]
    out = None
    cols = 5
    cell = 170
    listing = '--list' in argv
    rest = []
    i = 1
    while i < len(argv):
        if argv[i] == '--out':
            out = argv[i + 1]
            i += 2
        elif argv[i] == '--cols':
            cols = int(argv[i + 1])
            i += 2
        elif argv[i] == '--cell':
            cell = int(argv[i + 1])
            i += 2
        elif argv[i].startswith('--'):
            i += 1
        else:
            rest.append(argv[i])
            i += 1
    path = os.path.join('orig/GKREB2/files', name)
    data = vm.load_blob(path)
    textures = read_textures(data)
    bindings = read_bindings(data)
    offsets = shape_offsets(data)
    wanted = parse_ranges(rest, len(offsets))
    if listing:
        for s in wanted:
            mn, mx, fl, prims = read_shape(data, offsets[s])
            print(s, 'flags', fl, 'bbox', tuple(round(x, 2) for x in mn), tuple(round(x, 2) for x in mx),
                  'prims', [(hex(p.flags), 'binding %d -> %s' % (p.texture, bindings[p.texture] if p.texture < len(bindings) else '?'), len(p.pos), len(p.tris)) for p in prims])
        return
    cache = {}
    per_sheet = cols * 4
    sheet_no = 0
    for start in range(0, len(wanted), per_sheet):
        group = wanted[start:start + per_sheet]
        rows = (len(group) + cols - 1) // cols
        w = cell * 3
        sheet = Image.new('RGB', (w * cols // 1, (cell + 14) * rows), 'white')
        dr = ImageDraw.Draw(sheet)
        for n, s in enumerate(group):
            try:
                mn, mx, fl, prims = read_shape(data, offsets[s])
            except (struct.error, IndexError):
                continue
            cx = (n % cols) * w
            cy = (n // cols) * (cell + 14)
            dr.text((cx + 3, cy + 1), 'shape %d  prims %d  flags %d' % (s, len(prims), fl), fill='red')
            for k, axes in enumerate(((0, 1), (2, 1), (0, 2))):
                img = render_view(prims, textures, cache, axes, cell, flip_y=True, bindings=bindings)
                sheet.paste(img.convert('RGB'), (cx + k * cell, cy + 14))
        sheet_no += 1
        dest = out if out and len(wanted) <= per_sheet else 'build/scratch/sheet_%s_%d.png' % (os.path.splitext(name)[0], sheet_no)
        sheet.save(dest)
        print('wrote', dest, '(%d shapes)' % len(group))


if __name__ == "__main__":
    main()
