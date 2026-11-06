"""Dump the game's disc assets into viewable form (run tools/extract_assets.py first).

Textures: every .cat texture catalogue (u32 count, u32 offsets[count],
each entry a TexImageDesc + pixels) and every .db file's texture section
(ResolvedCourseHandle.texCacheRecord*: records of a 0x20-byte TexImageDesc
+ pixels, each record's own +8 field its pixel byte size) are decoded
to PNG under build/assets/png/<file>/.

Audio: every .adp stream (Nintendo DVD-streaming ADPCM, 32-byte blocks of
two predictor/shift headers + 28 bytes of 4-bit stereo samples) is decoded
to a 48 kHz stereo WAV under build/assets/wav/.

Text: every .db file's script-section strings (ASCII and Shift-JIS) to
build/assets/text/<file>.txt.

usage: python tools/asset_dump.py textures [name ...]
       python tools/asset_dump.py audio [name ...]
       python tools/asset_dump.py text [name ...]
"""
import os
import re
import struct
import sys

from PIL import Image

ASSETS = 'build/assets'
PNG_DIR = os.path.join(ASSETS, 'png')

# GXTexFmt -> (block width, block height, bits per pixel)
BLOCKS = {0: (8, 8, 4), 1: (8, 4, 8), 2: (8, 4, 8), 3: (4, 4, 16), 4: (4, 4, 16),
          5: (4, 4, 16), 6: (4, 4, 32), 0xE: (8, 8, 4)}
NAMES = {0: 'I4', 1: 'I8', 2: 'IA4', 3: 'IA8', 4: 'RGB565', 5: 'RGB5A3', 6: 'RGBA8',
         8: 'C4', 9: 'C8', 0xA: 'C14X2', 0xE: 'CMPR'}


def rgb565(v):
    return (((v >> 11) & 0x1F) * 255 // 31, ((v >> 5) & 0x3F) * 255 // 63, (v & 0x1F) * 255 // 31, 255)


def rgb5a3(v):
    if v & 0x8000:
        return (((v >> 10) & 0x1F) * 255 // 31, ((v >> 5) & 0x1F) * 255 // 31, (v & 0x1F) * 255 // 31, 255)
    return (((v >> 8) & 0xF) * 17, ((v >> 4) & 0xF) * 17, (v & 0xF) * 17, ((v >> 12) & 0x7) * 255 // 7)


def cmpr_block(data, off):
    c0, c1 = struct.unpack_from('>HH', data, off)
    p = [rgb565(c0), rgb565(c1)]
    if c0 > c1:
        p.append(tuple((2 * a + b) // 3 for a, b in zip(p[0][:3], p[1][:3])) + (255,))
        p.append(tuple((a + 2 * b) // 3 for a, b in zip(p[0][:3], p[1][:3])) + (255,))
    else:
        p.append(tuple((a + b) // 2 for a, b in zip(p[0][:3], p[1][:3])) + (255,))
        p.append((0, 0, 0, 0))
    bits = struct.unpack_from('>I', data, off + 4)[0]
    return [p[(bits >> (30 - 2 * i)) & 3] for i in range(16)]


def decode(fmt, w, h, data):
    """RGBA image of a GX texture's top LOD, or None for an unsupported format."""
    if fmt not in BLOCKS:
        return None
    bw, bh, bpp = BLOCKS[fmt]
    img = Image.new('RGBA', (w, h))
    px = img.load()
    off = 0
    for by in range(0, h, bh):
        for bx in range(0, w, bw):
            if fmt == 0xE:
                for sub in range(4):
                    sx, sy = bx + (sub & 1) * 4, by + (sub >> 1) * 4
                    colors = cmpr_block(data, off)
                    off += 8
                    for i, c in enumerate(colors):
                        x, y = sx + (i & 3), sy + (i >> 2)
                        if x < w and y < h:
                            px[x, y] = c
                continue
            if fmt == 6:
                ar = data[off:off + 32]
                gb = data[off + 32:off + 64]
                off += 64
                for i in range(16):
                    x, y = bx + (i & 3), by + (i >> 2)
                    if x < w and y < h:
                        px[x, y] = (ar[2 * i + 1], gb[2 * i], gb[2 * i + 1], ar[2 * i])
                continue
            for i in range(bw * bh):
                x, y = bx + i % bw, by + i // bw
                if fmt == 0:
                    b = data[off + i // 2]
                    v = ((b >> 4) if i % 2 == 0 else (b & 0xF)) * 17
                    c = (v, v, v, 255)
                elif fmt == 1:
                    v = data[off + i]
                    c = (v, v, v, 255)
                elif fmt == 2:
                    b = data[off + i]
                    v = (b & 0xF) * 17
                    c = (v, v, v, (b >> 4) * 17)
                elif fmt == 3:
                    a, v = data[off + 2 * i], data[off + 2 * i + 1]
                    c = (v, v, v, a)
                elif fmt == 4:
                    c = rgb565(struct.unpack_from('>H', data, off + 2 * i)[0])
                else:
                    c = rgb5a3(struct.unpack_from('>H', data, off + 2 * i)[0])
                if x < w and y < h:
                    px[x, y] = c
            off += bw * bh * bpp // 8
    return img


def save_texture(out_dir, index, desc_data, pixels):
    w, h, fmt, lods = struct.unpack_from('>HHBB', desc_data, 0)
    img = decode(fmt, w, h, pixels)
    tag = '%03d_%dx%d_%s' % (index, w, h, NAMES.get(fmt, 'fmt%d' % fmt))
    if img is None:
        return tag + ' (skipped)'
    os.makedirs(out_dir, exist_ok=True)
    img.save(os.path.join(out_dir, tag + '.png'))
    return tag


def cat_textures(name, data):
    count = struct.unpack_from('>I', data, 0)[0]
    offsets = struct.unpack_from('>%dI' % count, data, 4)
    out = os.path.join(PNG_DIR, name)
    for i, off in enumerate(offsets):
        size = struct.unpack_from('>I', data, off + 8)[0]
        yield save_texture(out, i, data[off:off + 0x20], data[off + 0x20:off + 0x20 + size])


def db_textures(name, data):
    count, off, total = struct.unpack_from('>III', data, 0x24)
    out = os.path.join(PNG_DIR, name)
    end = off + total
    for i in range(count):
        size = struct.unpack_from('>I', data, off + 8)[0]
        yield save_texture(out, i, data[off:off + 0x20], data[off + 0x20:off + 0x20 + size])
        off += 0x20 + size
        if off > end:
            break


def texture_records(out, data, off, count, first=0):
    """`count` records of a 0x20-byte TexImageDesc + pixels (sized by its +8 field)."""
    for i in range(count):
        size = struct.unpack_from('>I', data, off + 8)[0]
        yield save_texture(out, first + i, data[off:off + 0x20], data[off + 0x20:off + 0x20 + size])
        off += 0x20 + size


def msf_textures(name, data):
    """A model file: u32 count, u32 offsets[count] (then the end offset). The
    first entry is the model blob as ParseResourceBlobAndComputeBounds reads it
    (texture count at +0, texture records at blob + blob[1]); the later
    entries aren't model blobs (animation data, not yet decoded)."""
    base = struct.unpack_from('>I', data, 4)[0]
    tex_count, tex_off = struct.unpack_from('>II', data, base)
    return texture_records(os.path.join(PNG_DIR, name), data, base + tex_off, tex_count)


def textures(names):
    files = sorted(f for f in os.listdir(ASSETS) if f.endswith(('.cat.bin', '.db.bin', '.msf.bin')))
    if names:
        files = [f for f in files if f[:-4] in names or f.split('.')[0] in names]
    for f in files:
        data = open(os.path.join(ASSETS, f), 'rb').read()
        name = f[:-4]
        try:
            if f.endswith('.cat.bin'):
                tags = list(cat_textures(name, data))
            elif f.endswith('.msf.bin'):
                tags = list(msf_textures(name, data))
            else:
                tags = list(db_textures(name, data))
        except (struct.error, IndexError) as e:
            print('%-20s FAILED: %s' % (name, e))
            continue
        skipped = sum(1 for t in tags if t.endswith('(skipped)'))
        print('%-20s %3d textures%s' % (name, len(tags), '  (%d skipped)' % skipped if skipped else ''))


def adp_sample(nibble, header, hist):
    """One sample of Nintendo's DVD-streaming ADPCM (the GameCube AI stream
    format), updating `hist` = [hist1, hist2] in place."""
    filt = header >> 4
    if filt == 1:
        pred = hist[0] * 0x3C
    elif filt == 2:
        pred = hist[0] * 0x73 - hist[1] * 0x34
    elif filt == 3:
        pred = hist[0] * 0x62 - hist[1] * 0x37
    else:
        pred = 0
    pred = max(-0x200000, min(0x1FFFFF, (pred + 0x20) >> 6))
    signed = nibble - 16 if nibble & 8 else nibble
    cur = ((signed << 12) >> (header & 0xF) << 6) + pred
    hist[1], hist[0] = hist[0], cur
    return max(-0x8000, min(0x7FFF, cur >> 6))


def adp_to_wav(src, dst, rate=48000):
    import wave
    data = open(src, 'rb').read()
    left_hist, right_hist = [0, 0], [0, 0]
    out = bytearray()
    for off in range(0, len(data) - 31, 32):
        hl, hr = data[off], data[off + 1]
        for b in data[off + 4:off + 32]:
            out += struct.pack('<hh', adp_sample(b & 0xF, hl, left_hist), adp_sample(b >> 4, hr, right_hist))
    with wave.open(dst, 'wb') as w:
        w.setnchannels(2)
        w.setsampwidth(2)
        w.setframerate(rate)
        w.writeframes(bytes(out))
    return len(out) // 4 / rate


def audio(names):
    out_dir = os.path.join(ASSETS, 'wav')
    os.makedirs(out_dir, exist_ok=True)
    for f in sorted(os.listdir(ASSETS)):
        if not f.endswith('.adp') or (names and f[:-4] not in names):
            continue
        secs = adp_to_wav(os.path.join(ASSETS, f), os.path.join(out_dir, f[:-4] + '.wav'))
        print('%-24s %6.1f s' % (f, secs))


def text_runs(data, min_len=4):
    """(offset, text) for every NUL-terminated run that decodes as cp932
    (Shift-JIS, which includes ASCII) and holds at least one letter."""
    runs = []
    start = 0
    while start < len(data):
        end = data.find(b'\0', start)
        if end < 0:
            end = len(data)
        chunk = data[start:end]
        if len(chunk) >= min_len:
            try:
                s = chunk.decode('cp932')
            except UnicodeDecodeError:
                s = None
            # Half-width katakana (U+FF61-FF9F) is what float bytes decode
            # as; the game's text uses ASCII and full-width Japanese.
            if s and s.isprintable() and not any(0xFF61 <= ord(c) <= 0xFF9F for c in s) and \
                    sum(1 for c in s if c.isalpha()) >= 3 and \
                    sum(1 for c in s if c.isalnum() or c in " .,!?'-:%" or ord(c) > 0x7F) >= len(s) * 3 // 4:
                runs.append((start, s.replace('\r', '\\r').replace('\n', '\\n')))
        start = end + 1
    return runs


def text(names):
    """Every .db file's script-section strings (dialogue, labels) to
    build/assets/text/. The planet courses (green1, fire2, ...) have scripts
    without text, so they are skipped, as are files with no strings."""
    out_dir = os.path.join(ASSETS, 'text')
    os.makedirs(out_dir, exist_ok=True)
    for f in sorted(os.listdir(ASSETS)):
        if not f.endswith('.db.bin') or (names and f[:-7] not in names):
            continue
        if re.fullmatch(r'(green|fire|city|ice|space)\d', f[:-7]):
            continue
        data = open(os.path.join(ASSETS, f), 'rb').read()
        off, size = struct.unpack_from('>II', data, 0x30)
        runs = text_runs(data[off:off + size])
        if not runs:
            continue
        with open(os.path.join(out_dir, f[:-7] + '.txt'), 'w', encoding='utf-8') as out:
            for pos, s in runs:
                out.write('%06x  %s\n' % (off + pos, s))
        print('%-20s %5d strings' % (f[:-7], len(runs)))


PRIM_HAS_COLOR = 0x2
PRIM_SEPARATE_UVS = 0x80
PRIM_FACE_TRAILER = 0x200  # a u16 ground kind after each face's corners (SHAPE_PRIMITIVE_FACE_KINDS; tools/surface_kinds.py)


def read_primitive(data, p):
    """Positions, texcoord set 0 (or None) and faces (lists of vertex slots) of
    one ShapePrimitive, following DrawShapePrimitive: vertices of pos f32x3 +
    normal s16x3 + pad (+ RGBA8 when PRIM_HAS_COLOR), texcoords trailing each
    vertex or (PRIM_SEPARATE_UVS) in a `uvCount` x `uvSetCount` table after
    them, then u16 triangleCount, u16 quadCount and the corners: one u16
    vertex index (shared by position, normal, color and texcoords), or with
    PRIM_SEPARATE_UVS a u16 vertex index and a u16 texcoord row, as the
    g_shapeTriangleStreamFns / g_shapeQuadStreamFns entries consume them;
    PRIM_FACE_TRAILER adds a u16 after each face. A skinned primitive puts
    its bone weights (per vertex a u16 count, then that many u16 bone and
    u16 weight pairs, 14 fraction bits) before the corners, sized by +0x24."""
    flags = struct.unpack_from('>H', data, p + 0x0C)[0]
    vertex_count = struct.unpack_from('>H', data, p + 0x1C)[0]
    uv_count = struct.unpack_from('>H', data, p + 0x28)[0]
    uv_sets = data[p + 0x2D]
    has_color = 1 if flags & PRIM_HAS_COLOR else 0
    base = p + 0x30
    vsize = 0x18 if has_color else 0x14
    uvs = []
    if flags & PRIM_SEPARATE_UVS:
        stride = vsize
        uv_table = base + vertex_count * stride
        for r in range(uv_count):
            uvs.append(struct.unpack_from('>hh', data, uv_table + r * uv_sets * 4) if uv_sets else None)
        stream = uv_table + uv_count * uv_sets * 4
    else:
        stride = vsize + uv_sets * 4
        for v in range(vertex_count):
            uvs.append(struct.unpack_from('>hh', data, base + v * stride + vsize) if uv_sets else None)
        stream = base + vertex_count * stride
    positions = [struct.unpack_from('>3f', data, base + v * stride) for v in range(vertex_count)]
    stream += struct.unpack_from('>I', data, p + 0x24)[0]  # skinned: the bone weight stream
    tris, quads = struct.unpack_from('>HH', data, stream)
    separate = flags & PRIM_SEPARATE_UVS
    pos = stream + 4
    faces = []
    for corners, count in ((3, tris), (4, quads)):
        for _ in range(count):
            face = []
            for _ in range(corners):
                if separate:
                    vtx, uv = struct.unpack_from('>HH', data, pos)
                    pos += 4
                else:
                    vtx = uv = struct.unpack_from('>H', data, pos)[0]
                    pos += 2
                face.append((vtx, uv if uv_sets else None))
            if flags & PRIM_FACE_TRAILER:
                pos += 2
            faces.append(face)
    return positions, uvs, faces


def shape_records(data, count, offsets_at, base=0):
    """(index, offset, primitive offsets) for each of `count` ShapeRecords
    whose u32 offsets (from `base`) are at `offsets_at`, skipping
    collision-only records (whose +0x20 is a face mesh)."""
    offsets = struct.unpack_from('>%dI' % count, data, offsets_at)
    for index, o in enumerate(offsets):
        s = base + o
        flags, _, prim_count = struct.unpack_from('>BBH', data, s + 0x0C)
        if flags & 1:
            continue
        prims = []
        p = s + 0x20
        for _ in range(prim_count):
            prims.append(p)
            size = struct.unpack_from('>I', data, p + 0x20)[0]
            if not size:
                break
            p += size
        yield index, s, prims


def placed_nodes(data):
    """(node index, shape index, transform) for each PoolNodeInitRecord of a
    .db file's +0x00/+0x04 section, as LoadPoolNodeTree links them: a u16 of
    shape index (12 bits) and tree depth (4), flags, event index, render
    slot, then position, three basis rows and a per-row scale. `transform`
    maps a model-space point to course space through every ancestor."""
    count, off = struct.unpack_from('>II', data, 0)
    stack = []
    for i in range(count):
        r = off + i * 0x44
        packed = struct.unpack_from('>H', data, r)[0]
        depth = packed & 0xF
        pos = struct.unpack_from('>3f', data, r + 8)
        rows = [struct.unpack_from('>3f', data, r + 0x14 + k * 12) for k in range(3)]
        scale = struct.unpack_from('>3f', data, r + 0x38)
        local = [[c * scale[k] for c in rows[k]] for k in range(3)] + [list(pos)]
        del stack[depth:]
        world = mtx_concat(local, stack[-1]) if stack else local
        stack.append(world)
        yield i, packed >> 4, world


def mtx_concat(a, b):
    """The row-vector 4x3 product a * b (apply a, then b)."""
    out = [[sum(a[r][k] * b[k][c] for k in range(3)) for c in range(3)] for r in range(3)]
    out.append([sum(a[3][k] * b[k][c] for k in range(3)) + b[3][c] for c in range(3)])
    return out


IDENTITY = [[1, 0, 0], [0, 1, 0], [0, 0, 1], [0, 0, 0]]


def texture_bindings(data, count, off):
    """Each texture binding's first texture index (-1 for none): `count`
    DrawItemListDesc records at `off`, a 0x20-byte header with a u8 item
    count at +0x1E, then 0x28-byte DrawItemRecords whose s16 +8 is a texture
    index. A ShapePrimitive's textureId picks one."""
    first = []
    for _ in range(count):
        n = data[off + 0x1E]
        first.append(struct.unpack_from('>h', data, off + 0x28)[0] if n else -1)
        off += 0x20 + n * 0x28
    return first


def course_model(data):
    """A .db file's texture bindings and (object name, primitives, transform)
    for every placed node. The bindings are at +0x18/+0x1C, the shape offset
    table at +0x10 (+0x0C shapes)."""
    bindings = texture_bindings(data, *struct.unpack_from('>II', data, 0x18))
    count, off = struct.unpack_from('>II', data, 0x0C)
    shapes = {index: prims for index, _, prims in shape_records(data, count, off)} if count else {}
    parts = [('node%d_shape%d' % (node, shape), shapes[shape], m)
             for node, shape, m in placed_nodes(data) if shape in shapes]
    return bindings, parts


def character_model(data):
    """A .msf file's texture bindings and (object name, primitives, identity)
    for every shape of its model blob (entry 0), in bind pose: the blob has
    textures at +0/+4, bindings at +0xC/+0x10 and shapes at +0x18/+0x1C, all
    offsets from the blob, as ParseResourceBlobAndComputeBounds reads it."""
    base = struct.unpack_from('>I', data, 4)[0]
    count, off = struct.unpack_from('>II', data, base + 0x0C)
    bindings = texture_bindings(data, count, base + off)
    count, off = struct.unpack_from('>II', data, base + 0x18)
    parts = [('shape%d' % index, prims, IDENTITY)
             for index, _, prims in shape_records(data, count, base + off, base)]
    return bindings, parts


def write_obj(name, data, bindings, parts, png_dir):
    """build/assets/obj/<name>.obj and .mtl: one object per part, texcoord
    set 0 scaled from 1024 = 1.0, each primitive's binding mapped to its
    texture's PNG."""
    out_dir = os.path.join(ASSETS, 'obj')
    os.makedirs(out_dir, exist_ok=True)
    pngs = sorted(os.listdir(os.path.join(PNG_DIR, png_dir))) if os.path.isdir(os.path.join(PNG_DIR, png_dir)) else []
    materials = set()
    lines, vbase, tbase, nfaces = ['mtllib %s.mtl' % name], 1, 1, 0
    for obj, prims, m in parts:
        lines.append('o ' + obj)
        for p in prims:
            try:
                positions, uvs, faces = read_primitive(data, p)
            except struct.error:
                continue
            for x, y, z in positions:
                lines.append('v %.5f %.5f %.5f' % tuple(x * m[0][c] + y * m[1][c] + z * m[2][c] + m[3][c] for c in range(3)))
            for uv in uvs:
                lines.append('vt %.5f %.5f' % ((uv[0] / 1024.0, 1 - uv[1] / 1024.0) if uv else (0, 0)))
            binding = struct.unpack_from('>H', data, p + 0x0E)[0]
            tex = bindings[binding] if binding < len(bindings) else -1
            materials.add(tex)
            lines.append('usemtl tex%d' % tex)
            for face in faces:
                lines.append('f ' + ' '.join('%d/%d' % (vbase + v, tbase + (t if t is not None else 0)) for v, t in face))
            vbase += len(positions)
            tbase += len(uvs)
            nfaces += len(faces)
    if nfaces:
        open(os.path.join(out_dir, name + '.obj'), 'w').write('\n'.join(lines) + '\n')
        mtl = []
        for tex in sorted(materials):
            mtl.append('newmtl tex%d' % tex)
            if 0 <= tex < len(pngs):
                mtl.append('map_Kd ../png/%s/%s' % (png_dir, pngs[tex]))
        open(os.path.join(out_dir, name + '.mtl'), 'w').write('\n'.join(mtl) + '\n')
    print('%-20s %6d vertices %6d faces %4d objects' % (name, vbase - 1, nfaces, len(parts)))


def models(names):
    """Course geometry (.db, every node placed in course space) and
    character models (.msf, bind pose) to build/assets/obj/<file>.obj."""
    for f in sorted(os.listdir(ASSETS)):
        name = f[:-7] if f.endswith('.db.bin') else f[:-8] if f.endswith('.msf.bin') else None
        if name is None or (names and name not in names):
            continue
        data = open(os.path.join(ASSETS, f), 'rb').read()
        bindings, parts = (course_model if f.endswith('.db.bin') else character_model)(data)
        write_obj(name, data, bindings, parts, f[:-4])


def main():
    commands = {'textures': textures, 'audio': audio, 'text': text, 'models': models}
    if len(sys.argv) < 2 or sys.argv[1] not in commands:
        sys.exit(__doc__)
    commands[sys.argv[1]](sys.argv[2:])


if __name__ == '__main__':
    main()
