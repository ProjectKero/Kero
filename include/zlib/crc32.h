#ifndef ZLIB_CRC32_H
#define ZLIB_CRC32_H

#include "zlib/zconf.h"

#ifndef Z_NULL
#define Z_NULL 0
#endif

/* Kero's crc32 takes the lookup table as its first parameter; this is not
 * zlib.h's crc32(crc, buf, len). Do not include both headers in one unit. */
extern uLong crc32(const uLongf *crc_table, uLong crc, const Bytef *buf, int len);
extern void make_crc_table(uLongf *crc_table);

#endif
