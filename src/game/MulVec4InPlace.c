#include <dolphin/types.h>
#include "game/MulVec4InPlace.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x80140FA0
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Component-wise multiplies a 4-float vector (2 paired-single pairs)
 * into `dst` in place: `dst[0..3] *= other[0..3]`. Real Gekko
 * paired-single SIMD, hand-transcribed directly from disasm.
 */
void MulVec4InPlace(register f32 *dst, register const f32 *other) {
    register f32 ps_0, ps_1, ps_2, ps_3;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l    ps_0, 0(other), 0, 0
        psq_l    ps_2, 0(dst), 0, 0
        psq_l    ps_1, 8(other), 0, 0
        psq_l    ps_3, 8(dst), 0, 0
        ps_mul   ps_0, ps_0, ps_2
        ps_mul   ps_1, ps_1, ps_3
        psq_st   ps_0, 0(dst), 0, 0
        psq_st   ps_1, 8(dst), 0, 0
    }
#endif // clang-format on
}
