#include <dolphin/types.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

ASM void TRK_flush_cache(u32 param_1, int param_2) {
#ifdef __MWERKS__ // clang-format off
    nofralloc
    lis r5, 0xFFFFFFF1@h
    ori r5, r5, 0xFFFFFFF1@l
    and r5, r5, r3
    subf r3, r5, r3
    add r4, r4, r3
loop:
    dcbst 0, r5
    dcbf 0, r5
    sync
    icbi 0, r5
    addic r5, r5, 8
    addic. r4, r4, -8
    bge loop
    isync
    blr
#endif // clang-format on
}

/**
 * @note Address: 0x800F5094
 * @note Size: 0xBC
 * @note Match: 89%
 *
 * Landed against ac-decomp's real source (mem_TRK.c) - appended, exactly
 * contiguous with TRK_flush_cache above. Ported verbatim including the
 * `cDest`/`lDest` cast-as-lvalue macro trick (a real MWCC extension this
 * SDK source relies on to view `dest` through 2 pointer types via the same
 * storage). NonMatching: real logic/control-flow 100% confirmed (only 5 of
 * 47 instructions differ, all one root cause) - the final `length &= 3;`
 * compiles to retail's real `li r0,0x3 / and r5,r5,r0` (2 instructions) vs
 * our compile's single `clrlwi r5,r5,30` (MWCC folding the same mask into
 * one rotate-and-mask instruction) - tried `length = length & 0x3`, a
 * separate `u32 mask3=3;` local, and `length %= 4` as alternate source
 * shapes, all 3 compiled identically (MWCC's own constant-mask peephole
 * applies regardless of source spelling). Same accepted instruction-
 * selection-tie residual class as several other "true 100% except a
 * register/instruction tie" functions project-wide - not chased further
 * per this cluster's low-priority status.
 */
#define cDest ((u8 *) dest)
#define lDest ((u32 *) dest)
void TRK_fill_mem(void *dest, int value, u32 length) {
    u32 val = (u8) value;
    u32 i;
    lDest = (u32 *) dest;
    cDest = (u8 *) dest;

    cDest--;

    if (length >= 32) {
        i = ~(u32) dest & 3;

        if (i) {
            length -= i;
            do {
                *++cDest = val;
            } while (--i);
        }

        if (val) {
            val |= val << 24 | val << 16 | val << 8;
        }

        lDest = (u32 *) (cDest + 1) - 1;

        i = length >> 5;
        if (i) {
            do {
                *++lDest = val;
                *++lDest = val;
                *++lDest = val;
                *++lDest = val;
                *++lDest = val;
                *++lDest = val;
                *++lDest = val;
                *++lDest = val;
            } while (--i);
        }

        i = (length & 31) >> 2;

        if (i) {
            do {
                *++lDest = val;
            } while (--i);
        }

        cDest = (u8 *) (lDest + 1) - 1;

        length &= 3;
    }

    if (length) {
        do {
            *++cDest = val;
        } while (--length);
    }
}
#undef cDest
#undef lDest
