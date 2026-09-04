#ifndef _GAME_FN_8013F06C
#define _GAME_FN_8013F06C

#include <dolphin/types.h>

/* Not yet independently decompiled - plausibly zcfree's own `free(ptr);`
 * one-liner (see src/zlib/inflate.c's own comment, right next to
 * MaybeAllocZeroedByteBuffer/zcalloc). Referenced only by address (cast
 * to zlib's own free_func type), never called directly here. */
void fn_8013F06C(void *opaque, void *ptr);

#endif
