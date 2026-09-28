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
    """Every .db file's script-section strings (dialogue, labels) to build/assets/text/."""
    out_dir = os.path.join(ASSETS, 'text')
    os.makedirs(out_dir, exist_ok=True)
    for f in sorted(os.listdir(ASSETS)):
        if not f.endswith('.db.bin') or (names and f[:-7] not in names):
            continue
        data = open(os.path.join(ASSETS, f), 'rb').read()
        off, size = struct.unpack_from('>II', data, 0x30)
        runs = text_runs(data[off:off + size])
        with open(os.path.join(out_dir, f[:-7] + '.txt'), 'w', encoding='utf-8') as out:
            for pos, s in runs:
                out.write('%06x  %s\n' % (off + pos, s))
        print('%-20s %5d strings' % (f[:-7], len(runs)))


def main():
    commands = {'textures': textures, 'audio': audio, 'text': text}
    if len(sys.argv) < 2 or sys.argv[1] not in commands:
        sys.exit(__doc__)
    commands[sys.argv[1]](sys.argv[2:])


if __name__ == '__main__':
    main()
