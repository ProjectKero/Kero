#include "game/Crc32.h"

/* zlib's crc32.c (1.1.x), reworked to take the lookup table as a parameter
 * instead of a file-scope crc_table: the save/card code keeps its table
 * inline in its own state block (state + 0x8C) and builds it once on screen
 * entry. Same DO1..DO8 unrolled body and dynamic table generator as zlib. */

#define DO1(buf) crc = table[((s32) crc ^ (*buf++)) & 0xFF] ^ (crc >> 8);
#define DO2(buf) DO1(buf); DO1(buf);
#define DO4(buf) DO2(buf); DO2(buf);
#define DO8(buf) DO4(buf); DO4(buf);

/**
 * @note Address: 0x800A132C
 * @note Size: 0x130
 *
 * zlib's make_crc_table(): builds the 256-entry CRC-32 lookup table into
 * `table`, deriving the polynomial 0xEDB88320 from its list of terms.
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 2 (rawdiff)
 */
void MakeCrc32Table(u32 *table) {
    u32 c;
    s32 n, k;
    u32 poly;
    /* terms of polynomial defining this crc (except x^32): */
    static const u8 p[] = {0, 1, 2, 4, 5, 7, 8, 10, 11, 12, 16, 22, 23, 26};

    /* make exclusive-or pattern from polynomial (0xEDB88320) */
    poly = 0;
    for (n = 0; n < sizeof(p) / sizeof(u8); n++) {
        poly |= 1 << (31 - p[n]);
    }

    for (n = 0; n < 256; n++) {
        c = (u32) n;
        for (k = 0; k < 8; k++) {
            c = c & 1 ? poly ^ (c >> 1) : c >> 1;
        }
        table[n] = c;
    }
}

/**
 * @note Address: 0x800A1200
 * @note Size: 0x12C
 *
 * zlib's crc32(): the reflected CRC-32 (polynomial 0xEDB88320) of `len`
 * bytes at `buf`, continuing from `crc`, using a table built by
 * MakeCrc32Table. Returns 0 for a NULL buffer. The save code checksums its
 * 0x414-byte save block with a starting crc of 0.
 * @note Match: 100%
 */
u32 Crc32(const u32 *table, u32 crc, const u8 *buf, s32 len) {
    if (buf == NULL) {
        return 0;
    }
    crc ^= 0xFFFFFFFF;
    while (len >= 8) {
        DO8(buf);
        len -= 8;
    }
    if (len) {
        do {
            DO1(buf);
        } while (--len);
    }
    return crc ^ 0xFFFFFFFF;
}
