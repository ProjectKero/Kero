#include <dolphin/types.h>
#include "game/InflateBuffer.h"
#include "zlib/zlib.h"

/* Real retail data: the literal 6-byte C string "1.1.3" - zlib 1.1.3's own
 * ZLIB_VERSION string, passed to inflateInit_ exactly the way zlib's real
 * `inflateInit(strm)` macro passes ZLIB_VERSION to inflateInit_(). */
extern const char lbl_8029FF00[6];

/**
 * @note Address: 0x8013EF9C
 * @note Size: 0xD0
 *
 * A single-shot zlib `inflate` wrapper: decompresses one whole buffer in a
 * single `inflate(&strm, Z_FINISH)` call, assuming the caller has already
 * sized `dst` to fit the entire decompressed payload (matches
 * game/LoadDvdAssetEntry.c's own call shape, which reads the real
 * decompressed size out of its own 6-byte "LZ" asset header before
 * allocating `dst`). NOT itself the bit-twiddling LZ/deflate core - that
 * lives inside real zlib's own `inflate_blocks`/`inflate_codes` state
 * machines (see src/zlib/inflate.c and the confirmed-address cluster
 * documented in configure.py's own zlib Object() entries).
 *
 * Builds a local `z_stream` on the stack, wires up `next_in`/`avail_in`
 * (the caller's compressed payload and its length) and, once that's
 * validated, `next_out`/`avail_out` (the destination buffer and its
 * size), zeroes `zalloc`/`zfree` to request zlib's default allocator, then:
 *   1. inflateInit_(&strm, "1.1.3", sizeof(z_stream)) - real zlib
 *      inflateInit_() call shape (version string + struct size, both
 *      checked by real zlib against its own compiled-in expectations).
 *   2. inflate(&strm, Z_FINISH) - one decode step, done in one call.
 *   3. If the step reports Z_STREAM_END (fully done), zlib's own
 *      `total_out` field holds the real decompressed size - copied back
 *      out through `sizeInOut` before the stream is torn down via
 *      inflateEnd, whose own result is returned directly (matches
 *      retail's real fallthrough, not an oversight).
 *   4. Otherwise the stream is still torn down regardless, then the
 *      result is normalized: Z_OK (0, meaning the single call didn't
 *      finish decoding - "ran out of room") becomes Z_BUF_ERROR (-5),
 *      while any other zlib status code (a real error) passes straight
 *      through.
 *
 * The two early "validation" checks (`avail_in`/`avail_out` read back
 * against the source `s32` they were just narrowed from) are a genuine
 * narrowing-truncation guard - real, idiomatic code for a wrapper that
 * hands `s32` sizes into zlib's `uInt`-typed fields - but on this 32-bit
 * target `uInt`/`s32` are the same width, so the check can never actually
 * fail; retail keeps the dead `return Z_BUF_ERROR` arms rather than
 * optimizing them away, and this compiles the same way here for the same
 * reason (confirmed via direct compiler experiment: a literal `x == x`
 * comparison IS optimized away by this compiler, but a freshly-narrowed
 * struct field compared back against its own un-narrowed source value is
 * not, even though it also always holds on this target).
 *
 * TRUE 100% - confirmed via rawdiff against the real retail bytes.
 */
s32 InflateBuffer(void *dst, s32 *sizeInOut, const void *src, s32 srcLen) {
    z_stream strm;
    s32 result;
    s32 stepResult;

    strm.next_in = (u8 *) src;
    strm.avail_in = (u32) srcLen;

    if (strm.avail_in != srcLen) {
        return Z_BUF_ERROR;
    }

    strm.next_out = (u8 *) dst;
    strm.avail_out = (u32) *sizeInOut;

    if (strm.avail_out != *sizeInOut) {
        return Z_BUF_ERROR;
    }

    strm.zalloc = 0;
    strm.zfree = 0;

    result = inflateInit_(&strm, lbl_8029FF00, sizeof(z_stream));
    if (result != Z_OK) {
        return result;
    }

    stepResult = inflate(&strm, Z_FINISH);
    if (stepResult != Z_STREAM_END) {
        inflateEnd(&strm);
        return (stepResult == Z_OK) ? Z_BUF_ERROR : stepResult;
    }

    *sizeInOut = strm.total_out;
    return inflateEnd(&strm);
}
