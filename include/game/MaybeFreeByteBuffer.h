#ifndef _GAME_MAYBEFREEBYTEBUFFER
#define _GAME_MAYBEFREEBYTEBUFFER

#include <dolphin/types.h>

/* Real zlib default deallocator (zcfree's own `free(ptr);` one-liner) -
 * see src/zlib/inflate.c's own comment, right next to
 * MaybeAllocZeroedByteBuffer/zcalloc. Referenced only by address (cast
 * to zlib's own free_func type), never called directly there. */
void MaybeFreeByteBuffer(void *opaque, void *ptr);

#endif
