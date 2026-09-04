#ifndef _GAME_ZLIB
#define _GAME_ZLIB

#include <dolphin/types.h>

/* This game links a copy of zlib 1.1.3 for LZ/deflate decompression -
 * confirmed, not guessed: InflateBuffer (see game/InflateBuffer.c) passes the
 * literal version string "1.1.3" (real retail data at lbl_8029FF00, a
 * .sdata2 string) and a size of exactly 0x38 (56) bytes - together an exact
 * match for zlib's own `inflateInit(strm)` macro, which expands to
 * `inflateInit_((strm), ZLIB_VERSION, (int)sizeof(z_stream))`, and
 * sizeof(z_stream) on a 32-bit target is exactly 56 bytes for this era of
 * zlib. The mode/status constants this project's wrapper code checks (4, 1,
 * -5) also match zlib's own Z_FINISH/Z_STREAM_END/Z_BUF_ERROR. This is a
 * real, verified structural match, not a naming convenience - do not rename
 * these fields without re-checking against real zlib 1.1.3 source.
 *
 * fn_8013C9AC/fn_8013C3DC/fn_8013CB84 (all still undecompiled as of this
 * writing) are almost certainly this game's own thin cover functions for
 * zlib's real inflateInit_/inflate/inflateEnd (their argument shapes match
 * exactly: (z_streamp, version, size) / (z_streamp, flush) / (z_streamp)) -
 * a strong lead for a future pass to port real zlib 1.1.3 inflate source
 * against them directly instead of reversing from scratch.
 */
typedef struct z_stream_s {
    const u8 *next_in;  /* 0x00 - next input byte */
    u32 avail_in;        /* 0x04 - number of bytes available at next_in */
    u32 total_in;         /* 0x08 - total number of input bytes read so far */

    u8 *next_out;         /* 0x0C - next output byte should be put there */
    u32 avail_out;         /* 0x10 - remaining free space at next_out */
    u32 total_out;          /* 0x14 - total number of bytes output so far */

    const char *msg;        /* 0x18 - last error message, NULL if no error */
    void *state;             /* 0x1C - not visible by applications */

    void *zalloc;              /* 0x20 - used to allocate the internal state */
    void *zfree;                /* 0x24 - used to free the internal state */
    void *opaque;                 /* 0x28 - private data object passed to zalloc/zfree */

    s32 data_type;                 /* 0x2C - best guess about the data type: ascii or binary */
    u32 adler;                      /* 0x30 - adler32 value of the uncompressed data */
    u32 reserved;                     /* 0x34 - reserved for future use */
} z_stream;

#define Z_OK 0
#define Z_STREAM_END 1
#define Z_NEED_DICT 2
#define Z_ERRNO (-1)
#define Z_STREAM_ERROR (-2)
#define Z_DATA_ERROR (-3)
#define Z_MEM_ERROR (-4)
#define Z_BUF_ERROR (-5)

#define Z_NO_FLUSH 0
#define Z_PARTIAL_FLUSH 1
#define Z_SYNC_FLUSH 2
#define Z_FULL_FLUSH 3
#define Z_FINISH 4

#endif
