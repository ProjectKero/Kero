/* zcalloc.c -- Kero's MY_ZCALLOC override of zlib's default allocator
 * (see the "#ifndef MY_ZCALLOC" guard in zutil.c). The game has no libc
 * calloc, so this is Z_Malloc(items*size) plus a memset. `opaque` is
 * unused. inflateInit2_ uses it as the default `z->zalloc`.
 *
 * @note Address: 0x8013F0A0
 * @note Size: 0x50
 */

#include "game/zlib.h"
#include "doom/z_zone.h"
#include <string.h>

voidpf zcalloc (opaque, items, size)
    voidpf opaque;
    unsigned items;
    unsigned size;
{
    unsigned total = size * items;
    voidpf buf = Z_Malloc(total);

    if (buf != Z_NULL) memset(buf, 0, total);
    return buf;
}
