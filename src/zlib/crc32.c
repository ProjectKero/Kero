/* crc32.c -- compute the CRC-32 of a data stream
 * Copyright (C) 1995-1998 Mark Adler
 * For conditions of distribution and use, see copyright notice in zlib.h
 *
 * Kero's copy takes the lookup table as a parameter instead of keeping a
 * file-scope crc_table: the save/card code holds its table inline in its own
 * state block (state + 0x8C) and builds it once on screen entry.
 */

#include "zlib/crc32.h"

#define DO1(buf) crc = crc_table[((int) crc ^ (*buf++)) & 0xff] ^ (crc >> 8);
#define DO2(buf) DO1(buf); DO1(buf);
#define DO4(buf) DO2(buf); DO2(buf);
#define DO8(buf) DO4(buf); DO4(buf);

/**
 * @note Address: 0x800A132C
 * @note Size: 0x130
 * @note Match: 100%
 *
 * Builds the 256-entry CRC-32 lookup table into `crc_table`, deriving the
 * polynomial 0xEDB88320 from its list of terms.
 */
void make_crc_table(uLongf *crc_table)
{
    uLong c;
    int n, k;
    uLong poly;
    /* terms of polynomial defining this crc (except x^32): */
    static const Byte p[] = {0, 1, 2, 4, 5, 7, 8, 10, 11, 12, 16, 22, 23, 26};

    /* make exclusive-or pattern from polynomial (0xEDB88320) */
    poly = 0L;
    for (n = 0; n < sizeof(p) / sizeof(Byte); n++) {
        poly |= 1L << (31 - p[n]);
    }

    for (n = 0; n < 256; n++) {
        c = (uLong) n;
        for (k = 0; k < 8; k++) {
            c = c & 1 ? poly ^ (c >> 1) : c >> 1;
        }
        crc_table[n] = c;
    }
}

/**
 * @note Address: 0x800A1200
 * @note Size: 0x12C
 * @note Match: 100%
 *
 * Updates the running CRC-32 `crc` with `len` bytes at `buf`, using a table
 * built by make_crc_table. Returns 0 for a NULL buffer. The save code
 * checksums its 0x414-byte save block with a starting crc of 0.
 */
uLong crc32_with_table(const uLongf *crc_table, uLong crc, const Bytef *buf, int len)
{
    if (buf == Z_NULL) {
        return 0L;
    }
    crc = crc ^ 0xffffffffL;
    while (len >= 8) {
        DO8(buf);
        len -= 8;
    }
    if (len) {
        do {
            DO1(buf);
        } while (--len);
    }
    return crc ^ 0xffffffffL;
}
