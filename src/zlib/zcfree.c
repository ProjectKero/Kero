/* zcfree.c -- Kero's MY_ZCALLOC override of zlib's default deallocator
 * (see zcalloc.c and the "#ifndef MY_ZCALLOC" guard in zutil.c): zlib
 * 1.1.3's zcfree with free(ptr) replaced by Z_Free(ptr), since the game has
 * no libc free. inflateInit2_ uses it as the default `z->zfree`.
 *
 * @note Address: 0x8013F06C
 * @note Size: 0x34
 */

#include "game/zlib.h"
#include "doom/z_zone.h"

void  zcfree (opaque, ptr)
    voidpf opaque;
    voidpf ptr;
{
    Z_Free(ptr);
    if (opaque) return; /* make compiler happy */
}
