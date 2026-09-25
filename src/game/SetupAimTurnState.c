#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <string.h>
#include "m2c_macros.h"
#include "game/fn_80010C58.h"
#include "game/CopyActorManagerSlotWidget.h"
#include "game/PlayUISound.h"
#include "game/fn_800224DC.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/fn_8012F588.h"
#include "game/fn_8003ED64.h"
#include "game/fn_80040FEC.h"
#include "game/fn_80095534.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/ActivateActorManagerWidget.h"
#include "game/MaybeSetSlotModeFlag.h"
#include "game/fn_8006CCF0.h"
#include "game/fn_800BD6A8.h"
#include "game/fn_800BD73C.h"
#include "game/fn_800BDAA8.h"
#include "game/SetActorReactionKindAndSwitchAnim.h"
#include "game/PlaceAimTurnChildActors.h"
#include "game/MaybeSetTargetIdAndFlag.h"
#include "game/SetupAimTrailMarker.h"
#include "game/SwitchAnimChannel.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern f32 kRoundDataField0x3CZero; /* 0.0f */
extern f32 lbl_8029E9E4;
extern f32 lbl_8029E9EC;
extern f32 lbl_8029E9F0;
extern f32 lbl_8029E9F4;
extern f32 lbl_8029EA0C;
extern f32 lbl_8029EA40;

/**
 * @note Address: 0x800966BC
 * @note Size: 0x828
 * @note Match: 84.87% (fuzzy)
 *
 * Real level-state per-turn setup helper for the same "aim/turn"
 * subsystem as game/SetupLevelStateTurn.c/game/UpdateChampionAimPhase.c (sibling
 * functions, all 3 share this same shape): on the first frame of a new
 * turn (`arg0->2 == 0`), sets up the active-slot targeting reticle
 * (`PlaceAimTurnChildActors`/`MaybeSetTargetIdAndFlag`/`fn_800224DC`) and aim
 * trail render state (`ActivateActorManagerWidget`/`SetupVec3AddPairedSingle`/`fn_800BDAA8`),
 * ensures a spline-cache buffer exists (`fn_8012F588`), and evaluates
 * one spline step (`fn_80040FEC`/`fn_8003ED64`). Then handles the
 * current pad-input event mask (`arg1->8`), an aim-camera state
 * transition (`ActivateActorManagerWidget`/`fn_800BD73C`/`fn_800BD6A8`/`SetupAimTrailMarker`),
 * and (when the active camera isn't in "action replay" mode) applies a
 * D-pad-shaped power-tilt adjustment to `var_r30`'s own 4-float array
 * fields (0x0/0x8, tilted toward 0x18/0x20 or 0xC/0x14 by
 * `arg1->0xD`/`arg1->0xC`, hand-transcribed paired-single `ps_madds0`
 * m2c can't decode) before delegating the rest of the turn-power logic
 * to `fn_80095534` (now landed, game/fn_80095534.c - the real "hold the
 * stick to charge power" mechanic, see that file's own top comment).
 * Finishes with a 3D distance recompute
 * (`ComputeDistance3D` against a hand-transcribed delta subtract) and
 * copies the active slot's own spline-cache buffer into up to 2 mirror
 * slots via `fn_80010C58`.
 *
 * Confirmed via m2c (build/GKREB2/asm/auto_01_80094F40_text.s) plus
 * ground-truth disasm of the 3 paired-single blocks m2c can't decode.
 * NonMatching first pass - real struct shapes for `arg0`/`var_r30`/the
 * per-slot player record kept as raw M2C_FIELD offset casts, not
 * independently confirmed; not chased to byte parity given size.
 */
s32 SetupAimTurnState(void *arg0, void *arg1, f32 farg0) {
    void *actorManager = g_actorManager;
    void *rec = (u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0) + 0x14;
    void *varR30;

    if ((u8) M2C_FIELD(arg0, u8 *, 2) == 0) {
        void *dst2;

        SetActorReactionKindAndSwitchAnim(M2C_FIELD(rec, s32 *, 4), 1);
        if ((u32) M2C_FIELD(rec, u32 *, 8) != 0U) {
            SetActorReactionKindAndSwitchAnim(M2C_FIELD(rec, s32 *, 8), 1);
        }
        if ((u32) M2C_FIELD(rec, u32 *, 0xC) != 0U) {
            SetActorReactionKindAndSwitchAnim(M2C_FIELD(rec, s32 *, 0xC), 1);
        }
        {
            Actor *childA = M2C_FIELD(rec, Actor **, 0x10);
            void *childB = M2C_FIELD(rec, void **, 0x14);
            if (!(M2C_FIELD(arg0, s32 *, 4) & 1)) {
                PlaceAimTurnChildActors(rec, childA, childB);
                M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) & 0xDFFFFFBF);
                MaybeSetTargetIdAndFlag(childB, 0);
                fn_800224DC(childA, 1);
            } else {
                PlaceAimTurnChildActors(rec, childA, NULL);
                M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) | 0x20000000 | 0x40);
                fn_800224DC(childA, 1);
                SwitchAnimChannel(childA, 0);
            }
        }
        M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) | 0xC0000000);
        M2C_FIELD(arg0, f32 *, 0x468) = (f32) kRoundDataField0x3CZero;
        MaybeSetSlotModeFlag((u8 *) arg0 + 0x460, 1);
        dst2 = ActivateActorManagerWidget(actorManager, 0);
        SetupVec3AddPairedSingle(dst2, M2C_FIELD((u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0), void **, 0x24), kRoundDataField0x3CZero, lbl_8029E9F4, kRoundDataField0x3CZero);
        fn_800BDAA8(dst2, (u8 *) arg0 + 0x324, 0);
        CopyActorManagerSlotWidget(actorManager, 2, 0);
        if ((u32) M2C_FIELD(arg0, u32 *, 0x378) == 0U) {
            M2C_FIELD(arg0, void **, 0x378) = fn_8012F588(0xC, 0x100, 0x40);
        }
        if (fn_80040FEC((u8 *) arg0 + 0x300, (u8 *) arg0 + 0x354, 1) != 0) {
            fn_8003ED64((u8 *) arg0 + 0x300);
        }
        CopyActorManagerSlotWidget(actorManager, 1, 0);
        M2C_FIELD(arg0, f32 *, 0x388) = (f32) kRoundDataField0x3CZero;
        M2C_FIELD(arg0, f32 *, 0x70C) = (f32) kRoundDataField0x3CZero;
        M2C_FIELD(arg0, u8 *, 2) = (u8) (M2C_FIELD(arg0, u8 *, 2) + 1);
    }

    if (arg1 == NULL) {
        s32 flags;
        M2C_FIELD(arg0, f32 *, 0x70C) = (f32) (M2C_FIELD(arg0, f32 *, 0x70C) + farg0);
        flags = M2C_FIELD(arg0, s32 *, 4);
        if (!(flags & 0x1000) && (M2C_FIELD(arg0, f32 *, 0x70C) > lbl_8029EA40)) {
            return 2;
        }
        if ((flags & 0x1000) && (flags & 0x2000)) {
            if (fn_80040FEC((u8 *) arg0 + 0x300, (u8 *) arg0 + 0x354, 1) != 0) {
                fn_8003ED64((u8 *) arg0 + 0x300);
            }
            M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) & 0xFFFFDFFF);
        }
        return -1;
    }

    {
        s32 mask = M2C_FIELD(arg1, s32 *, 8);
        varR30 = ((ActorManager *) actorManager)->primaryWidget;

        if (mask & 0x200) {
            MaybeSetSlotModeFlag((u8 *) arg0 + 0x460, 0);
            return 0;
        }
        if (mask & 0x800) {
            if (varR30 != (u8 *) actorManager + 0x410) {
                if (varR30 == (u8 *) actorManager + 0x70) {
                    CopyActorManagerSlotWidget(actorManager, 2, 0);
                    ActivateActorManagerWidget(actorManager, 2);
                    fn_800BD73C((u8 *) arg0 + 0x300, 0);
                }
                varR30 = ActivateActorManagerWidget(actorManager, 1);
                SetupAimTrailMarker(varR30, (u8 *) arg0 + 0x354, (u8 *) arg0 + 0x324, M2C_FIELD(arg0, f32 *, 0x8600));
                M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) & 0x7FFFFFFF);
            } else {
                varR30 = ActivateActorManagerWidget(actorManager, 2);
                fn_800BD73C((u8 *) arg0 + 0x300, 1);
                fn_800BD6A8(varR30, (u8 *) arg0 + 0x300);
            }
            goto block_40;
        }
        if (mask & 0x100) {
            if (varR30 != (u8 *) actorManager + 0x70) {
                varR30 = ActivateActorManagerWidget(actorManager, 0);
                fn_800BDAA8((u8 *) arg0 + 0x324, NULL, 0);
                memcpy((u8 *) actorManager + 0x7B0, varR30, 0x3A0);
                MaybeSetSlotModeFlag((u8 *) arg0 + 0x460, 1);
                M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) | 0x80000000);
                goto block_40;
            }
            return 2;
        }
        if (mask & 0x400) {
            if ((u8) M2C_FIELD((u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0), u8 *, 0x8B) > 5U) {
                MaybePlayUISound(0x17C);
            } else {
                fn_8006CCF0((u8 *) arg0 + 0x808);
            }
            return 7;
        }
    }
block_40:
    if ((varR30 == (u8 *) actorManager + 0x70) && (((s8) M2C_FIELD(arg1, u8 *, 0xC) != 0) || ((s8) M2C_FIELD(arg1, u8 *, 0xD) != 0))) {
        memcpy((u8 *) actorManager + 0x7B0, varR30, 0x3A0);
        varR30 = ActivateActorManagerWidget(actorManager, 2);
        fn_800BD73C((u8 *) arg0 + 0x300, 0);
        fn_800BD6A8(varR30, (u8 *) arg0 + 0x300);
        MaybeSetSlotModeFlag((u8 *) arg0 + 0x460, 0);
    }

    if ((u8) M2C_FIELD(varR30, u8 *, 0x2F0) == 3) {
        if (((s8) M2C_FIELD(arg1, u8 *, 0xC) != 0) || ((s8) M2C_FIELD(arg1, u8 *, 0xD) != 0)) {
            s8 tilt = M2C_FIELD(arg1, s8 *, 0xD);
            if (tilt != 0) {
                M2C_FIELD(varR30, f32 *, 0x374) = (f32) (M2C_FIELD(varR30, f32 *, 0x374) + ((lbl_8029E9E4 * ((f32) tilt * farg0)) / lbl_8029EA0C));
                if (M2C_FIELD(varR30, f32 *, 0x374) > lbl_8029E9F4) {
                    M2C_FIELD(varR30, f32 *, 0x374) = (f32) lbl_8029E9F4;
                }
                if (M2C_FIELD(varR30, f32 *, 0x374) < kRoundDataField0x3CZero) {
                    M2C_FIELD(varR30, f32 *, 0x374) = (f32) kRoundDataField0x3CZero;
                }
                fn_800BD6A8(varR30, (u8 *) arg0 + 0x300);
            }
        }
    } else {
        /* Real Gekko paired-single madds0 tilt-blend, hand-transcribed
         * from disasm (m2c cannot decode ps_madds0) - each block
         * blends varR30's own [0x0,0x4]/[0x8,0xC] float pair toward a
         * different source pair by a scale factor k derived from the
         * signed D-pad tilt byte, dt, and 3 shared constants. Applied
         * in program order (both can run, second reads the first's
         * own output). */
        if ((s8) M2C_FIELD(arg1, u8 *, 0xD) != 0) {
            register f32 ps_k, ps_tmp1, ps_tmp2, ps_c1, ps_c2, ps_c3;
            register f32 *pC1 = &lbl_8029E9EC;
            register f32 *pC2 = &lbl_8029E9E4;
            register f32 *pC3 = &lbl_8029EA0C;
            register f32 tiltF = (f32) (s8) M2C_FIELD(arg1, s8 *, 0xD);
            register f32 dt = farg0;
            register f32 *p18 = (f32 *) ((u8 *) varR30 + 0x18);
            register f32 *p0 = (f32 *) ((u8 *) varR30 + 0x0);
            register f32 *p20 = (f32 *) ((u8 *) varR30 + 0x20);
            register f32 *p8 = (f32 *) ((u8 *) varR30 + 0x8);
#ifdef __MWERKS__ // clang-format off
            ASM {
                lfs      ps_c1, 0(pC1)
                lfs      ps_c2, 0(pC2)
                lfs      ps_c3, 0(pC3)
                fmuls    ps_k, tiltF, dt
                fmuls    ps_k, ps_c1, ps_k
                fmuls    ps_k, ps_c2, ps_k
                fdivs    ps_k, ps_k, ps_c3
                psq_l    ps_tmp1, 0(p18), 0, 0
                psq_l    ps_c1, 0(p0), 0, 0
                psq_l    ps_tmp2, 0(p20), 1, 0
                psq_l    ps_c2, 0(p8), 1, 0
                ps_madds0 ps_tmp1, ps_tmp1, ps_k, ps_c1
                ps_madds0 ps_tmp2, ps_tmp2, ps_k, ps_c2
                psq_st   ps_tmp1, 0(p0), 0, 0
                psq_st   ps_tmp2, 0(p8), 1, 0
            }
#endif // clang-format on
        }
        if ((s8) M2C_FIELD(arg1, u8 *, 0xC) != 0) {
            register f32 ps_k, ps_tmp1, ps_tmp2, ps_c1, ps_c2, ps_c3;
            register f32 *pC1 = &lbl_8029E9EC;
            register f32 *pC2 = &lbl_8029E9E4;
            register f32 *pC3 = &lbl_8029EA0C;
            register f32 tiltF = (f32) (s8) M2C_FIELD(arg1, s8 *, 0xC);
            register f32 dt = farg0;
            register f32 *pC = (f32 *) ((u8 *) varR30 + 0xC);
            register f32 *p0 = (f32 *) ((u8 *) varR30 + 0x0);
            register f32 *p14 = (f32 *) ((u8 *) varR30 + 0x14);
            register f32 *p8 = (f32 *) ((u8 *) varR30 + 0x8);
#ifdef __MWERKS__ // clang-format off
            ASM {
                lfs      ps_c1, 0(pC1)
                lfs      ps_c2, 0(pC2)
                lfs      ps_c3, 0(pC3)
                fmuls    ps_k, tiltF, dt
                fmuls    ps_k, ps_c1, ps_k
                fmuls    ps_k, ps_c2, ps_k
                fdivs    ps_k, ps_k, ps_c3
                psq_l    ps_tmp1, 0(pC), 0, 0
                psq_l    ps_c1, 0(p0), 0, 0
                psq_l    ps_tmp2, 0(p14), 1, 0
                psq_l    ps_c2, 0(p8), 1, 0
                ps_madds0 ps_tmp1, ps_tmp1, ps_k, ps_c1
                ps_madds0 ps_tmp2, ps_tmp2, ps_k, ps_c2
                psq_st   ps_tmp1, 0(p0), 0, 0
                psq_st   ps_tmp2, 0(p8), 1, 0
            }
#endif // clang-format on
        }
    }

    fn_80095534(arg0, varR30, arg1, farg0);

    {
        f32 delta[4];
        void *field = M2C_FIELD((u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0), void **, 0x24);
        register f32 ps_a0, ps_a1, ps_b0, ps_b1;
        register f32 *pA = (f32 *) ((u8 *) arg0 + 0x354);
        register f32 *pB = (f32 *) ((u8 *) field + 0x38);
        register f32 *pDst = delta;
#ifdef __MWERKS__ // clang-format off
        ASM {
            psq_l    ps_a0, 0(pA), 0, 0
            psq_l    ps_b0, 0(pB), 0, 0
            psq_l    ps_a1, 8(pA), 1, 0
            psq_l    ps_b1, 8(pB), 1, 0
            ps_sub   ps_a0, ps_a0, ps_b0
            ps_sub   ps_a1, ps_a1, ps_b1
            psq_st   ps_a0, 0(pDst), 0, 0
            psq_st   ps_a1, 8(pDst), 1, 0
        }
#endif // clang-format on
        M2C_FIELD(arg0, f32 *, 0x484) = ComputeDistance3D(delta);
    }

    if (M2C_FIELD(arg0, f32 *, 0x300) > M2C_FIELD(arg0, f32 *, 0x304)) {
        M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) | 2);
    } else {
        M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) & 0xFFFFFFFD);
    }

    {
        s32 flags = M2C_FIELD(arg0, s32 *, 4);
        if (flags & 1) {
            if (M2C_FIELD(arg0, f32 *, 0x484) > lbl_8029E9F0) {
                void *rec2 = (u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0) + 0x14;
                Actor *childA;
                void *childB;
                M2C_FIELD(arg0, s32 *, 4) = (s32) (flags & 0xFFFFFFFE);
                childA = M2C_FIELD(rec2, Actor **, 0x10);
                childB = M2C_FIELD(rec2, void **, 0x14);
                if (!(M2C_FIELD(arg0, s32 *, 4) & 1)) {
                    PlaceAimTurnChildActors(rec2, childA, childB);
                    M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) & 0xDFFFFFBF);
                    MaybeSetTargetIdAndFlag(childB, 0);
                    fn_800224DC(childA, 1);
                } else {
                    PlaceAimTurnChildActors(rec2, childA, NULL);
                    M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) | 0x20000000 | 0x40);
                    fn_800224DC(childA, 1);
                    SwitchAnimChannel(childA, 0);
                }
            }
        } else if (M2C_FIELD(arg0, f32 *, 0x484) < lbl_8029E9E4) {
            void *rec2 = (u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0) + 0x14;
            Actor *childA;
            void *childB;
            M2C_FIELD(arg0, s32 *, 4) = (s32) (flags | 1);
            childA = M2C_FIELD(rec2, Actor **, 0x10);
            childB = M2C_FIELD(rec2, void **, 0x14);
            if (!(M2C_FIELD(arg0, s32 *, 4) & 1)) {
                PlaceAimTurnChildActors(rec2, childA, childB);
                M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) & 0xDFFFFFBF);
                MaybeSetTargetIdAndFlag(childB, 0);
                fn_800224DC(childA, 1);
            } else {
                PlaceAimTurnChildActors(rec2, childA, NULL);
                M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) | 0x20000000 | 0x40);
                fn_800224DC(childA, 1);
                SwitchAnimChannel(childA, 0);
            }
        }
    }

    {
        void *slotBuf = M2C_FIELD(rec, void **, 4);
        fn_80010C58(slotBuf, (u8 *) slotBuf + 0x38);
        {
            void *m1 = M2C_FIELD(rec, void **, 8);
            if (m1 != NULL) {
                memcpy(m1, slotBuf, 0xC);
            }
        }
        {
            void *m2 = M2C_FIELD(rec, void **, 0xC);
            if (m2 != NULL) {
                memcpy(m2, slotBuf, 0xC);
            }
        }
    }
    return -1;
}
