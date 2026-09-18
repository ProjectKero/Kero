/* zcalloc.c -- Kero's MY_ZCALLOC override of zlib's default allocator
 * (see zutil.c's own "#ifndef MY_ZCALLOC" guard around the stock
 * calloc()-based zcalloc/zcfree - upstream zlib's documented extension
 * point for platforms with their own heap). Minimum substitution a
 * platform port requires: calloc(items,size) ->
 * GameHeapAlloc(items*size)+memset, since this project has no libc
 * calloc. Confirmed via disasm: this exact function materializes at
 * 0x8013F0A0 as `z->zalloc`'s fallback in inflateInit2_ (see inflate.c).
 * `opaque` is real zlib's per-stream user-data pointer - genuinely dead
 * here (unlike zcfree.c's sibling override, retail does NOT keep it
 * alive across the call; the real upstream "make compiler happy"
 * `if (opaque) items += size - size;` idiom was tried and regresses
 * this to 78.95% fuzzy - retail's real source for this override plainly
 * omitted it).
 *
 * @note Address: 0x8013F0A0
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 */

#include "game/zlib.h"
#include "game/GameHeap.h"
#include <string.h>

voidpf zcalloc (opaque, items, size)
    voidpf opaque;
    unsigned items;
    unsigned size;
{
    unsigned total = size * items;
    voidpf buf = GameHeapAlloc(total);

    if (buf != Z_NULL) memset(buf, 0, total);
    return buf;
}
