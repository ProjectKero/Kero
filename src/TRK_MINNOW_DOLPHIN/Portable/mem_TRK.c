#include <dolphin/types.h>

#if defined(__MWERKS__)
#define SECTION_INIT __declspec(section ".init")
#else
#define SECTION_INIT
#endif

/* real name/size confirmed via disasm (0x800F5094, size 0xBC vs the
 * reference decomp's 0xB8 - a real, not-yet-understood structural
 * difference) - not ported yet. */
extern void TRK_fill_mem(void *dst, int val, u32 n);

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
