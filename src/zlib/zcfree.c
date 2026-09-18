/* zcfree.c -- Kero's MY_ZCALLOC override of zlib's default deallocator
 * (see zcalloc.c / zutil.c's own "#ifndef MY_ZCALLOC" guard). Body is
 * real zlib 1.1.3 text (down to the "make compiler happy" opaque idiom)
 * with the minimum substitution a platform port requires: free(ptr) ->
 * GameHeapFree(ptr), since this project has no libc free. Confirmed via
 * disasm: this exact function materializes at 0x8013F06C as `z->zfree`'s
 * fallback in inflateInit2_ (see inflate.c).
 *
 * @note Address: 0x8013F06C
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Retail's real disasm-observed shape (keeps `opaque` alive across the
 * `GameHeapFree` call, saved to r31 beforehand, then compares it against
 * 0) was previously mis-modeled as an approximated "inert leftover
 * check" (an empty `if (opaque) {}` block / bare `opaque != 0;`
 * statement, both eliminated entirely by MWCC, leaving 8/13 real word
 * diffs). Restoring the actual real upstream `if (opaque) return;`
 * idiom below - real control flow, not just an inert compare - closed
 * the gap completely.
 */

#include "game/zlib.h"
#include "game/GameHeap.h"

void  zcfree (opaque, ptr)
    voidpf opaque;
    voidpf ptr;
{
    GameHeapFree(ptr);
    if (opaque) return; /* make compiler happy */
}
