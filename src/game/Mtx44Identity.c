#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Mtx44Identity.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 kFloatOne; /* 1.0f */
extern f32 lbl_8029C898; /* 0.0f */

/**
 * @note Address: 0x80140570
 * @note Size: 0x34
 *
 * Writes a 4x4 identity matrix into `dst`. NOT the SDK's own
 * PSMTXIdentity (checked pikmin2's src/Dolphin/mtx/mtx.c - that one
 * operates on the SDK's 3x4 Mtx and uses a different instruction
 * pattern); this is a distinct game-specific Mtx44 (full 4x4) writer,
 * matching this project's own MtxRowConcat.c/MtxTranspose44.c/
 * MtxInverseAffine.c naming for the 4x4 variants. Confirms
 * kFloatOne = 1.0f (already used as the fdivs numerator in
 * game/Vec3NormalizeH.c) and lbl_8029C898 = 0.0f (already used as a
 * comparison threshold there - a shared, unrelated-purpose constant,
 * not a coincidence). Real Gekko paired-single SIMD
 * (`ps_merge00`/`psq_st`) m2c can't decode, hand-transcribed directly
 * from disasm (build/GKREB2/asm/auto_01_8014038C_text.s). Called from
 * game/AllocTask.c to give a fresh task's transform sub-struct an
 * identity default, and from 4 functions in
 * game/BuildRotationMatrices.c (each had a stale K&R `fn_80140570()`
 * 0-arg declaration - fixed to a real 1-arg call, confirmed
 * unregressed). TRUE 100% match, 13/13 instructions.
 */
void Mtx44Identity(register Mtx44 dst) {
    register f32 ps_0, ps_1, ps_2;
    register const f32 *pOne = &kFloatOne;
    register f32 *pZero = &lbl_8029C898;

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
#endif // clang-format on
}
