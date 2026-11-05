#ifndef _GAME_INFLATEBUFFER
#define _GAME_INFLATEBUFFER

#include <dolphin/types.h>

/* A single-shot zlib 1.1.3 `inflate` wrapper - decompresses one whole
 * buffer via inflateInit_/inflate(Z_FINISH)/inflateEnd in one call each.
 * Called by LoadCompressedAsset (game/LoadLevelThread.c) (the generic "load a DVD asset-table
 * entry, decompress if LZ-tagged" step) and by
 * LoadResultsDemoArchive (game/Results.c), the multi-section archive loader.
 *
 * `dst` is the pre-allocated destination buffer (must already be sized to
 * fit the whole decompressed payload), `sizeInOut` is that buffer's size in
 * (only overwritten with the real decompressed size - zlib's own
 * `total_out` - on success), `src`/`srcLen` are the compressed payload
 * (right after the caller's own 6-byte "LZ"+size header) and its length.
 * Returns Z_OK/0 family zlib status codes - 0 on success is NOT returned by
 * this wrapper itself, since it always tears the stream down via
 * inflateEnd() and returns THAT call's own result on success; returns
 * Z_BUF_ERROR (-5) if the single inflate() call didn't finish, or the
 * inflate()/inflateInit_() error code directly otherwise.
 */
s32 InflateBuffer(void *dst, s32 *sizeInOut, const void *src, s32 srcLen);

#endif
