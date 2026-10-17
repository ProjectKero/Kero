#ifndef ZLIB_CRC32_H
#define ZLIB_CRC32_H

#include "zlib/zconf.h"

#ifndef Z_NULL
#define Z_NULL 0
#endif

/* Kero's crc32 variant takes the lookup table as its first parameter, unlike
 * zlib.h's crc32(crc, buf, len), so it has its own name. */
extern uLong crc32_with_table(const uLongf *crc_table, uLong crc, const Bytef *buf, int len);
extern void make_crc_table(uLongf *crc_table);

#endif
