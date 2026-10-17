#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Mtx44Identity.h"
#include "game/SharedConstants.h"
#include "game/BlizzardMonster.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

const f32 g_zeroFloat;

/**
 * @note Address: 0x80140570
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Writes a 4x4 identity matrix into `dst`. Not the SDK's own
 * PSMTXIdentity (that one operates on the SDK's 3x4 Mtx and uses a
 * different instruction pattern); this is a distinct game-specific
 * Mtx44 writer. Real Gekko paired-single SIMD, hand-transcribed
 * directly from disasm.
 *
 * Asm: written with paired-single stores; MWCC compiles the C form below
 * to scalar loads and stores instead.
 */
void Mtx44Identity(register Mtx44 dst) {
    register f32 ps_0, ps_1, ps_2;
    register const f32 *pOne = &kFloatOne;
    register const f32 *pZero = &g_zeroFloat;

#ifdef __MWERKS__ // clang-format off
    ASM {
        lfs        ps_1, 0(pOne)
        lfs        ps_0, 0(pZero)
        ps_merge00 ps_2, ps_0, ps_1
        ps_merge00 ps_1, ps_1, ps_0
        psq_st     ps_1, 0(dst), 0, 0
        psq_st     ps_0, 8(dst), 0, 0
        psq_st     ps_2, 0x10(dst), 0, 0
        psq_st     ps_0, 0x18(dst), 0, 0
        psq_st     ps_0, 0x20(dst), 0, 0
        psq_st     ps_1, 0x28(dst), 0, 0
        psq_st     ps_0, 0x30(dst), 0, 0
        psq_st     ps_2, 0x38(dst), 0, 0
    }
#else
    s32 row, col;

    for (row = 0; row < 4; row++) {
        for (col = 0; col < 4; col++) {
            dst[row][col] = (row == col) ? *pOne : *pZero;
        }
    }
#endif // clang-format on
}
