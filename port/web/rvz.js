/* Dolphin's RVZ disc images, expanded back to the plain disc image they hold.
 * The format is described in Dolphin's docs/WiaAndRvz.md. Only what a
 * GameCube disc uses is handled: raw data (no Wii partitions), stored either
 * uncompressed or with Zstandard (Dolphin's default), plus RVZ packing of the
 * disc's pseudorandom padding. */

const KERO_RVZ_MAGIC = 0x52565A01; /* "RVZ\1" */
const KERO_WIA_MAGIC = 0x57494101; /* "WIA\1" */

/* The generator that made the padding between files on GameCube discs: a
 * lagged Fibonacci generator (xor, j = 32, k = 521), seeded with 17 words. */
class KeroPaddingGenerator {
    constructor(seed) {
        const words = new Uint32Array(521);
        for (let i = 0; i < 17; i++) {
            words[i] = seed.getUint32(i * 4);
        }
        for (let i = 17; i < 521; i++) {
            words[i] = (words[i - 17] << 23) ^ (words[i - 16] >>> 9) ^ words[i - 1];
        }
        /* The disc's bytes come out of each word with the third byte taken
         * from bits 18-25, not 16-23. */
        for (let i = 0; i < 521; i++) {
            words[i] = (words[i] & 0xFF00FFFF) | ((words[i] >>> 2) & 0x00FF0000);
        }
        this.words = words;
        this.position = 0; /* in bytes, within words */
        for (let i = 0; i < 4; i++) {
            this.nextBlock();
        }
    }

    nextBlock() {
        const words = this.words;
        for (let i = 0; i < 32; i++) {
            words[i] ^= words[i + 521 - 32];
        }
        for (let i = 32; i < 521; i++) {
            words[i] ^= words[i - 32];
        }
    }

    skip(count) {
        this.position += count;
        while (this.position >= 521 * 4) {
            this.nextBlock();
            this.position -= 521 * 4;
        }
    }

    fill(out, start, count) {
        for (let i = start; i < start + count; i++) {
            out[i] = this.words[this.position >> 2] >>> (24 - 8 * (this.position & 3));
            this.skip(1);
        }
    }
}

/* Undoes RVZ packing: runs of stored bytes, and runs of padding given by a
 * seed. `discOffset` is where the output starts on the disc. */
function keroRvzUnpack(packed, length, discOffset) {
    const out = new Uint8Array(length);
    const view = new DataView(packed.buffer, packed.byteOffset, packed.byteLength);
    let from = 0;
    let to = 0;
    while (from < packed.length && to < length) {
        const size = view.getUint32(from);
        const count = Math.min(size & 0x7FFFFFFF, length - to);
        from += 4;
        if (size & 0x80000000) {
            const generator = new KeroPaddingGenerator(new DataView(packed.buffer, packed.byteOffset + from, 68));
            from += 68;
            generator.skip((discOffset + to) % 0x8000);
            generator.fill(out, to, count);
        } else {
            out.set(packed.subarray(from, from + count), to);
            from += count;
        }
        to += count;
    }
    return out;
}

/* Whether `file` starts like a WIA or RVZ image. */
async function keroIsRvz(file) {
    const magic = new DataView(await file.slice(0, 4).arrayBuffer());
    return magic.byteLength === 4 && [KERO_RVZ_MAGIC, KERO_WIA_MAGIC].includes(magic.getUint32(0));
}

/* Reads the RVZ image `file`'s tables. Throws if it holds something other
 * than a GameCube disc this reader can expand. */
async function keroOpenRvz(file) {
    const head = new DataView(await file.slice(0, 0x124).arrayBuffer());
    if (head.byteLength < 0x124) {
        throw new Error('This RVZ file is cut short.');
    }
    if (head.getUint32(0) === KERO_WIA_MAGIC) {
        throw new Error('WIA images are not supported. Convert the disc to RVZ or ISO in Dolphin.');
    }
    const u64 = (offset) => Number(head.getBigUint64(offset));
    if (head.getUint32(0x48) !== 1) {
        throw new Error('This RVZ file does not hold a GameCube disc.');
    }
    const compression = head.getUint32(0x4C);
    if (compression !== 0 && compression !== 5) {
        throw new Error('This RVZ file uses bzip2 or LZMA. Convert it again in Dolphin with Zstandard (the default), or to ISO.');
    }
    const rvz = {
        file,
        isoSize: u64(0x24),
        compressed: compression === 5,
        chunkSize: head.getUint32(0x54),
        discHeader: new Uint8Array(head.buffer, 0x58, 0x80),
    };
    if (head.getUint32(0xD8) !== 0) {
        throw new Error('This RVZ file has Wii partitions.');
    }
    const table = async (offset, size, count, entrySize) => {
        let bytes = new Uint8Array(await file.slice(offset, offset + size).arrayBuffer());
        if (rvz.compressed) {
            bytes = fzstd.decompress(bytes);
        }
        if (bytes.length < count * entrySize) {
            throw new Error('This RVZ file is damaged.');
        }
        return new DataView(bytes.buffer, bytes.byteOffset, count * entrySize);
    };
    const rawCount = head.getUint32(0xFC);
    const raw = await table(u64(0x100), head.getUint32(0x108), rawCount, 0x18);
    rvz.raw = [];
    for (let i = 0; i < rawCount; i++) {
        rvz.raw.push({
            offset: Number(raw.getBigUint64(i * 0x18)),
            size: Number(raw.getBigUint64(i * 0x18 + 8)),
            group: raw.getUint32(i * 0x18 + 0x10),
            groups: raw.getUint32(i * 0x18 + 0x14),
        });
    }
    const groupCount = head.getUint32(0x10C);
    const groups = await table(u64(0x110), head.getUint32(0x118), groupCount, 0xC);
    rvz.groups = [];
    for (let i = 0; i < groupCount; i++) {
        rvz.groups.push({
            offset: groups.getUint32(i * 0xC) * 4,
            size: groups.getUint32(i * 0xC + 4),
            packedSize: groups.getUint32(i * 0xC + 8),
        });
    }
    return rvz;
}

/* Writes the disc image `rvz` holds to `writable`, calling progress(fraction). */
async function keroExpandRvz(rvz, writable, progress) {
    let done = 0;
    let total = 0;
    for (const raw of rvz.raw) {
        total += raw.size;
    }
    await writable.truncate(rvz.isoSize);
    for (const raw of rvz.raw) {
        /* Each run of groups starts on a 32KB boundary of the disc. */
        const start = raw.offset - raw.offset % 0x8000;
        const size = raw.size + raw.offset % 0x8000;
        for (let i = 0; i < raw.groups; i++) {
            const group = rvz.groups[raw.group + i];
            const groupStart = i * rvz.chunkSize;
            const length = Math.min(rvz.chunkSize, size - groupStart);
            const stored = group.size & 0x7FFFFFFF;
            let data;
            if (stored === 0) {
                data = new Uint8Array(length);
            } else {
                data = new Uint8Array(await rvz.file.slice(group.offset, group.offset + stored).arrayBuffer());
                if (rvz.compressed && (group.size & 0x80000000)) {
                    data = fzstd.decompress(data);
                }
                data = group.packedSize ? keroRvzUnpack(data, length, start + groupStart) : data.subarray(0, length);
            }
            if (data.length !== length) {
                throw new Error('This RVZ file is damaged.');
            }
            await writable.write({ type: 'write', position: start + groupStart, data });
            done += length;
            progress(Math.min(1, done / total));
        }
    }
    await writable.write({ type: 'write', position: 0, data: rvz.discHeader });
}
