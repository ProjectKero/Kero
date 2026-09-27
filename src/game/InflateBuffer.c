#include <dolphin/types.h>
#include "game/InflateBuffer.h"
#include "zlib/zlib.h"

/* Real retail data: the literal 6-byte C string "1.1.3" - zlib 1.1.3's own
 * ZLIB_VERSION string, passed to inflateInit_ exactly the way zlib's real
 * `inflateInit(strm)` macro passes ZLIB_VERSION to inflateInit_(). */
__declspec(section ".sdata2")
const char lbl_8029FF00[6] = "1.1.3"; /* ZLIB_VERSION, confirmed via tools/elfutil.py dolval */

/**
 * @note Address: 0x8013EF9C
 * @note Size: 0xD0
 * @note Match: 100% (fuzzy)
 *
 * A single-shot zlib `inflate` wrapper: decompresses one whole buffer
 * in a single `inflate(&strm, Z_FINISH)` call, assuming the caller has
 * already sized `dst` to fit the entire decompressed payload. Not
 * itself the bit-twiddling LZ/deflate core - that lives inside real
 * zlib's own `inflate_blocks`/`inflate_codes` state machines.
 *
 * Builds a local `z_stream` on the stack, wires up `next_in`/`avail_in`
 * and `next_out`/`avail_out`, zeroes `zalloc`/`zfree` to request
 * zlib's default allocator, then: (1) inflateInit_(&strm, "1.1.3",
 * sizeof(z_stream)); (2) inflate(&strm, Z_FINISH); (3) if that reports
 * Z_STREAM_END, copies zlib's own `total_out` back through `sizeInOut`
 * before tearing the stream down via inflateEnd and returning its
 * result; (4) otherwise the stream is still torn down, then the
 * result is normalized: Z_OK (meaning the single call didn't finish -
 * "ran out of room") becomes Z_BUF_ERROR, any other status passes
 * through unchanged.
 *
 * The 2 early `avail_in`/`avail_out` narrowing-truncation checks can
 * never actually fail on this 32-bit target (`uInt`/`s32` are the same
 * width), but retail keeps them rather than optimizing them away, and
 * this compiles the same way for the same reason.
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
