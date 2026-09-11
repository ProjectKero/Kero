#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

#if defined(__MWERKS__)
#define SECTION_INIT __declspec(section ".init")
#else
#define SECTION_INIT
#endif

/* TRK_fill_mem: landed in TRK_MINNOW_DOLPHIN/Portable/targimpl_5.c (real
 * address 0x800F5094, sandwiched between that file's own TRK_flush_cache
 * and targimpl_2.c - not address-contiguous with this file's own .init
 * range), see that file's own comment. */

SECTION_INIT void *TRK_memset(void *dst, int val, u32 n) {
    TRK_fill_mem(dst, val, n);
    return dst;
}

SECTION_INIT void *TRK_memcpy(void *dst, const void *src, u32 n) {
    const u8 *s = (const u8 *)src - 1;
    u8 *d = (u8 *)dst - 1;

    n++;
    while (--n != 0) {
        *++d = *++s;
    }
    return dst;
}
