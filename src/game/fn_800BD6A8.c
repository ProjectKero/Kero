#include <dolphin/types.h>
#include "game/fn_800BD6A8.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 kHalf;       /* 0.5f */
extern const f32 lbl_8029EE3C; /* 9.81f (gravity) */

/**
 * @note Address: 0x800BD6A8
 * @note Size: 0x94
 * @note Match: 99.68% (fuzzy)
 *
 * NonMatching: pure register-allocation tiebreak on the final
 * position-copy store order (2/37-instruction residual), accepted as
 * honest.
 *
 * Given `ctx`'s own struct: computes a ballistic-style trajectory
 * offset using `ctx`'s own +0x368/+0x36c/+0x370/+0x374 fields (a
 * velocity/time/gravity-coefficient set) and 2 constant vectors at
 * +0x350/+0x354/+0x358 (base) and +0x35c/+0x360/+0x364 (velocity
 * direction): X/Z components use a plain `velDir*speedFactor + base`
 * form, while the Y component additionally folds in a
 * `-0.5*gravity*speedFactor^2` term (matching the classic ballistic
 * `p = v*t - 0.5*g*t^2` shape). Stores the result into `ctx`'s own
 * +0x328/+0x32c/+0x330, and copies `pos`'s own +0x54/+0x58/+0x5c
 * position triple into `ctx`'s own +0x31c/+0x320/+0x324. Real caller
 * confirmed (game/SetupAimTurnState.c, game/UpdateChampionAimPhase.c,
 * game/fn_80092000.c). Hand-transcribed directly from disasm (real
 * Gekko paired-single SIMD with a deliberate stack-overwrite trick -
 * the 2nd word of a paired store is immediately overwritten by a
 * separate scalar store), not derived - real struct/field names
 * unconfirmed, kept as raw offsets.
 */
void fn_800BD6A8(register void *ctx, register void *pos) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6;
    register const f32 *pHalf = &kHalf;
    register const f32 *pGrav = &lbl_8029EE3C;
    s32 stack[3];
    register s32 *pStack = stack;

#ifdef __MWERKS__ // clang-format off
    ASM {
        lfs       ps_0, 0(pHalf)
        lfs       ps_4, 0x368(ctx)
        lfs       ps_3, 0x374(ctx)
        fneg      ps_1, ps_0
        lfs       ps_2, 0(pGrav)
        fmuls     ps_6, ps_4, ps_3
        lfs       ps_0, 0x370(ctx)
        fmuls     ps_2, ps_2, ps_1
        lfs       ps_1, 0x36c(ctx)
        psq_l     ps_4, 0x35c(ctx), 0, 0
        fmuls     ps_5, ps_0, ps_6
        psq_l     ps_3, 0x350(ctx), 0, 0
        fmadds    ps_1, ps_2, ps_6, ps_1
        lfs       ps_0, 0x354(ctx)
        ps_madds0 ps_4, ps_4, ps_5, ps_3
        psq_l     ps_3, 0x364(ctx), 1, 0
        psq_l     ps_2, 0x358(ctx), 1, 0
        fmadds    ps_0, ps_6, ps_1, ps_0
        psq_st    ps_4, 0(pStack), 0, 0
        ps_madds0 ps_3, ps_3, ps_5, ps_2
        stfs      ps_0, 4(pStack)
        psq_st    ps_3, 8(pStack), 1, 0
    }
#endif // clang-format on

    *(s32 *) ((u8 *) ctx + 0x328) = stack[0];
    *(s32 *) ((u8 *) ctx + 0x32c) = stack[1];
    *(s32 *) ((u8 *) ctx + 0x330) = stack[2];

    {
        s32 p0 = *(s32 *) ((u8 *) pos + 0x54);

        *(s32 *) ((u8 *) ctx + 0x320) = *(s32 *) ((u8 *) pos + 0x58);
        *(s32 *) ((u8 *) ctx + 0x31c) = p0;
        *(s32 *) ((u8 *) ctx + 0x324) = *(s32 *) ((u8 *) pos + 0x5c);
    }
}
