#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "m2c_macros.h"
#include "game/SwitchAnimChannel.h"
#include "game/AdvanceAnimTimerAndEvaluate.h"
#include "game/fn_80026D7C.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/SetConfigStateWord.h"
#include "game/PoolNodeList.h"
#include "game/fn_80141044.h"
#include "game/fn_8004B898.h"
#include "game/fn_8004BEE4.h"
#include "game/CompareConfigStateWords.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* Not yet decompiled (still an auto blob) - real 18-entry sub-state
 * dispatch handler for state 17 (see jumptable_80168840,
 * game/sweep_data/sweep_data_80167448.c). */
/* Not yet decompiled (still an auto blob) - real sub-state handler for
 * state 12. */

/* Real courseId/dst/out 3-arg call shape confirmed at this function's own
 * case 0 (no float register live before the call); a 4th and 5th float
 * are genuinely live (and presumably real parameters) at this function's
 * own case 3 call site instead - the true FindNearestNodeAndStoreResult signature is not
 * independently confirmed (still an auto blob itself), so both shapes
 * are declared here as one 5-float-arg superset rather than picking a
 * single real arity; case 0's call passes 0.0f/0.0f placeholders for the
 * unused tail, a known non-byte-exact residual (retail leaves those 2
 * FP registers as whatever was already live, not a fresh 0.0f load). */
extern s32 FindNearestNodeAndStoreResult(s32 courseId, void *dst, f32 *out, f32 arg4, f32 arg5);
extern u32 SpawnActorMarker(s32 code, void *ctx, f32 arg2);
extern void fn_8012B7E4(void *ctx, s32 flag, s16 *idxOut, f32 *posOut, s32 arg4);
/* Not yet decompiled (still an auto blob) - real 6-arg call shape
 * (4 GPR-class args + 2 float args) confirmed via this function's own
 * case 9 call site: no other project-wide caller exists yet to
 * cross-check the guess. */
extern void fn_80022108(void *ctx, s32 arg1, void *dst, const f32 *nrCoef, f32 arg4, f32 arg5);
extern void fn_80134C74(s32 poolBase, s32 idx, void *arg1, s32 code);

extern void *g_currentSaveSlot;
extern void *g_levelData;
extern const f32 kRsqrtNRCoeffs; /* real {3.0f, 0.5f} pair, see game/Vec3NormalizeH.c */
extern u8 lbl_8029BD28;
extern f32 lbl_8029D4B4;
extern f32 lbl_8029D4C4; /* 0.0f */
extern f32 lbl_8029D4E4;
extern f32 lbl_8029D4F0;
extern f32 lbl_8029D4F4;

/**
 * @note Address: 0x8004ADBC
 * @note Size: 0xADC
 * @note Match: 85.44%
 *
 * Real 18-state sub-state dispatcher, driven by `arg1->unk74` (referred
 * to below as `sub`, real struct shape not independently confirmed):
 * dispatches on `sub[0x1C]` (0-17, matching `jumptable_80168840`'s own
 * 18 entries, game/sweep_data/sweep_data_80167448.c) unless `sub[0x1D]`
 * is already set. Every state transitions by writing a new value to
 * `sub[0x1C]`; most states gate on `g_levelData->unk294` (the active
 * player/actor, same field used throughout the AttractMode/StrokePlay
 * clusters) being NULL or non-NULL and on `g_levelData->unk4`'s 0x800/
 * 0x820 flag bits. Several states (3/4/9) compute a 2D XZ-plane distance
 * via the standard 3-iteration high-precision paired-single
 * `ps_rsqrte`+Newton-Raphson-refine idiom (same `kRsqrtNRCoeffs`
 * coefficients as game/Vec3NormalizeH.c/game/ComputeDistanceHelpers.c,
 * but refined 3 times here instead of those files' single-iteration
 * fast form) to gate a state transition or to build a normalized
 * direction vector for `SwitchAnimChannel`. Always finishes by advancing the
 * shared keyframe-animation sub-record via `AdvanceAnimTimerAndEvaluate(sub+8, arg0->4)`
 * (real signature/behavior: game/AdvanceAnimTimerAndEvaluate.c) and clearing
 * `sub[3]`; if `sub[5]` is set, also forces the active actor's own
 * `+0x74->0x7A` byte to 8 (the same "animation kind" field
 * game/MaybeUpdateSuddenDeathThrowResult.c's own caption dispatch
 * reads/writes).
 *
 * `arg0` supplies only one field here (`arg0->4`, a per-frame delta
 * used both as the case-3/case-15 position-integration step and as
 * the final `AdvanceAnimTimerAndEvaluate` delta) - real struct shape not confirmed.
 * `fn_8004B898`/`fn_8004BEE4` (states 12/17, called with `sub+0x1C`)
 * are separate, still-undecompiled functions physically packed into
 * the same dtk auto blob as this one; not touched by this pass.
 *
 * Confirmed via m2c (build/GKREB2/asm/auto_01_8004ADBC_text.s +
 * game/sweep_data/sweep_data_80167448.c's own jump-table data) plus
 * ground-truth disasm of the 3 paired-single blocks m2c can't decode.
 * NonMatching first pass - real struct shapes for `sub`/`arg0`/the
 * per-actor player record kept as raw M2C_FIELD offset casts (same
 * convention as game/MaybeUpdateSuddenDeathThrowResult.c), not chased
 * to byte parity given this function's size.
 */
s32 fn_8004ADBC(void *arg0, void *arg1) {
    void *sub = M2C_FIELD(arg1, void **, 0x74);
    void *st = (u8 *) sub + 0x1C; /* == &sub[0x1C], real name unconfirmed */

    if ((u8) M2C_FIELD(sub, u8 *, 0x1D) == 0) {
        switch ((u8) M2C_FIELD(sub, u8 *, 0x1C)) {
        case 0: {
            void *rec = M2C_FIELD(st, void **, 8);
            if (M2C_FIELD(g_levelData, void **, 0x294) == NULL) {
                M2C_FIELD(rec, f32 *, 0x38) = (f32) M2C_FIELD(arg1, f32 *, 0x38);
                M2C_FIELD(rec, f32 *, 0x3C) = (f32) M2C_FIELD(arg1, f32 *, 0x3C);
                M2C_FIELD(rec, f32 *, 0x40) = (f32) M2C_FIELD(arg1, f32 *, 0x40);
                {
                    f32 adjusted;
                    if (FindNearestNodeAndStoreResult((s32) g_actorManager->field0x1C, (u8 *) rec + 0x38, &adjusted, 0.0f, 0.0f) != 0) {
                        M2C_FIELD(rec, f32 *, 0x3C) = adjusted;
                    }
                }
                M2C_FIELD(sub, u8 *, 0x1C) = 0xCU;
            } else if (!(M2C_FIELD(g_levelData, s32 *, 4) & 0x820) && ((u8) M2C_FIELD(st, u8 *, 3) != 0)) {
                M2C_FIELD(sub, u8 *, 0x1C) = 1U;
            }
            break;
        }
        case 1: {
            void *rec = M2C_FIELD(st, void **, 8);
            void *actor = M2C_FIELD(g_levelData, void **, 0x294);
            if ((actor == NULL) || (M2C_FIELD(g_levelData, s32 *, 4) & 0x820)) {
                M2C_FIELD(sub, u8 *, 0x1C) = 0U;
            } else {
                void *anim = M2C_FIELD(actor, void **, 0x74);
                if ((u8) M2C_FIELD(anim, u8 *, 0x7A) == 6) {
                    M2C_FIELD(anim, u8 *, 0x7A) = 8U;
                    M2C_FIELD(sub, u8 *, 0x1C) = 0x11U;
                    M2C_FIELD(st, u8 *, 5) = 1U;
                    M2C_FIELD(rec, f32 *, 0x38) = (f32) M2C_FIELD(st, f32 *, 0x28);
                    M2C_FIELD(rec, f32 *, 0x3C) = (f32) M2C_FIELD(st, f32 *, 0x2C);
                    M2C_FIELD(rec, f32 *, 0x40) = (f32) M2C_FIELD(st, f32 *, 0x30);
                    FindNearestNodeAndStoreResult((s32) g_actorManager->field0x1C, (u8 *) rec + 0x38, (f32 *) ((u8 *) rec + 0x3C), 0.0f, 0.0f);
                    fn_80134C74((s32) g_actorManager->eventRecords, M2C_FIELD(st, s32 *, 0x10), arg1, 1);
                }
            }
            break;
        }
        case 17:
            fn_8004BEE4(st);
            break;
        case 2: {
            s32 *flags = M2C_FIELD(M2C_FIELD(st, void **, 8), s32 **, 0x74);
            if (*flags & 0x80000000) {
                SwitchAnimChannel(NULL, 0);
                *flags &= 0xBFFFFFFF;
                M2C_FIELD(sub, u8 *, 0x1C) = 3U;
                fn_80134C74((s32) g_actorManager->eventRecords, M2C_FIELD(st, s32 *, 0x10), arg1, 2);
            }
            break;
        }
        case 3: {
            void *rec = M2C_FIELD(st, void **, 8);
            f32 dt = M2C_FIELD(arg0, f32 *, 4);
            void *actor = M2C_FIELD(g_levelData, void **, 0x294);
            register f32 dist;

            M2C_FIELD(rec, f32 *, 0x38) = (f32) ((M2C_FIELD(rec, f32 *, 0x5C) * dt) + M2C_FIELD(rec, f32 *, 0x38));
            {
                f32 vz = M2C_FIELD(rec, f32 *, 0x64);
                M2C_FIELD(rec, f32 *, 0x40) = (f32) ((vz * dt) + M2C_FIELD(rec, f32 *, 0x40));
                {
                    f32 adjusted;
                    if (FindNearestNodeAndStoreResult((s32) g_actorManager->field0x1C, (u8 *) rec + 0x38, &adjusted, vz, dt) != 0) {
                        M2C_FIELD(rec, f32 *, 0x3C) = adjusted;
                    }
                }
            }

            /* Real Gekko paired-single 3-iteration high-precision rsqrt
             * idiom, hand-transcribed from disasm (m2c cannot decode
             * ps_rsqrte/ps_muls1) - computes the XZ-plane distance
             * between `actor` and `rec`. */
            {
                register f32 ps_dz, ps_dx, ps_coef, ps_distsq, ps_inv, ps_tmp;
                register const f32 *pNRCoef = &kRsqrtNRCoeffs;
                register f32 *pActorZ = (f32 *) ((u8 *) actor + 0x40);
                register f32 *pRecZ = (f32 *) ((u8 *) rec + 0x40);
                register f32 *pActorX = (f32 *) ((u8 *) actor + 0x38);
                register f32 *pRecX = (f32 *) ((u8 *) rec + 0x38);
#ifdef __MWERKS__ // clang-format off
                ASM {
                    lfs      ps_dz, 0(pActorZ)
                    lfs      ps_tmp, 0(pRecZ)
                    fsubs    ps_dz, ps_dz, ps_tmp
                    lfs      ps_dx, 0(pActorX)
                    lfs      ps_tmp, 0(pRecX)
                    fsubs    ps_dx, ps_dx, ps_tmp
                    psq_l    ps_coef, 0(pNRCoef), 0, 0
                    fmuls    ps_tmp, ps_dz, ps_dz
                    fmadds   ps_distsq, ps_dx, ps_dx, ps_tmp
                    ps_rsqrte ps_inv, ps_distsq
                    fmuls    ps_tmp, ps_inv, ps_inv
                    ps_muls1 ps_inv, ps_inv, ps_coef
                    fnmsubs  ps_tmp, ps_tmp, ps_distsq, ps_coef
                    fmuls    ps_inv, ps_tmp, ps_inv
                    fmuls    ps_tmp, ps_inv, ps_inv
                    ps_muls1 ps_inv, ps_inv, ps_coef
                    fnmsubs  ps_tmp, ps_tmp, ps_distsq, ps_coef
                    fmuls    ps_inv, ps_tmp, ps_inv
                    fmuls    ps_tmp, ps_inv, ps_inv
                    ps_muls1 ps_inv, ps_inv, ps_coef
                    fnmsubs  ps_tmp, ps_tmp, ps_distsq, ps_coef
                    fmuls    ps_tmp, ps_tmp, ps_inv
                    fmuls    ps_tmp, ps_tmp, ps_distsq
                    fmr      dist, ps_tmp
                }
#endif // clang-format on
            }

            if (dist <= lbl_8029D4C4) {
                s32 *flags;
                SwitchAnimChannel(rec, 3);
                flags = M2C_FIELD(rec, s32 **, 0x74);
                *flags |= 0x40000000;
                M2C_FIELD(sub, u8 *, 0x1C) = 4U;
                fn_80134C74((s32) g_actorManager->eventRecords, M2C_FIELD(st, s32 *, 0x10), arg1, 3);
            }
            break;
        }
        case 4: {
            void *rec = M2C_FIELD(st, void **, 8);
            void *actor = M2C_FIELD(g_levelData, void **, 0x294);
            if ((u32) M2C_FIELD(M2C_FIELD(rec, s32 **, 0x74), u32 *, 0xB8) >= 0x258U) {
                register f32 dxN, dzN;

                /* Same 3-iteration rsqrt idiom as case 3 above, computing
                 * a normalized (actor - rec) XZ direction instead of a
                 * plain distance. Real store destination is `actor`
                 * (confirmed via disasm - r3 stays live from the initial
                 * `lfs f1, 0x40(r3)` load through every store below),
                 * NOT `rec`. */
                {
                    register f32 ps_dz, ps_dx, ps_coef, ps_distsq, ps_inv, ps_tmp;
                    register const f32 *pNRCoef = &kRsqrtNRCoeffs;
                    register f32 *pActorZ = (f32 *) ((u8 *) actor + 0x40);
                    register f32 *pRecZ = (f32 *) ((u8 *) rec + 0x40);
                    register f32 *pActorX = (f32 *) ((u8 *) actor + 0x38);
                    register f32 *pRecX = (f32 *) ((u8 *) rec + 0x38);
#ifdef __MWERKS__ // clang-format off
                    ASM {
                        lfs      ps_dz, 0(pActorZ)
                        lfs      ps_tmp, 0(pRecZ)
                        fsubs    ps_dz, ps_dz, ps_tmp
                        lfs      ps_dx, 0(pActorX)
                        lfs      ps_tmp, 0(pRecX)
                        fsubs    ps_dx, ps_dx, ps_tmp
                        psq_l    ps_coef, 0(pNRCoef), 0, 0
                        fmuls    ps_tmp, ps_dz, ps_dz
                        fmadds   ps_distsq, ps_dx, ps_dx, ps_tmp
                        ps_rsqrte ps_inv, ps_distsq
                        fmuls    ps_tmp, ps_inv, ps_inv
                        ps_muls1 ps_inv, ps_inv, ps_coef
                        fnmsubs  ps_tmp, ps_tmp, ps_distsq, ps_coef
                        fmuls    ps_inv, ps_tmp, ps_inv
                        fmuls    ps_tmp, ps_inv, ps_inv
                        ps_muls1 ps_inv, ps_inv, ps_coef
                        fnmsubs  ps_tmp, ps_tmp, ps_distsq, ps_coef
                        fmuls    ps_inv, ps_tmp, ps_inv
                        fmuls    ps_tmp, ps_inv, ps_inv
                        ps_muls1 ps_inv, ps_inv, ps_coef
                        fnmsubs  ps_tmp, ps_tmp, ps_distsq, ps_coef
                        fmuls    ps_tmp, ps_tmp, ps_inv
                        fmuls    ps_dx, ps_dx, ps_tmp
                        fmuls    ps_dz, ps_dz, ps_tmp
                        fmr      dxN, ps_dx
                        fmr      dzN, ps_dz
                    }
#endif // clang-format on
                }

                M2C_FIELD(actor, f32 *, 0x44) = dxN;
                M2C_FIELD(actor, f32 *, 0x48) = (f32) lbl_8029D4B4;
                M2C_FIELD(actor, f32 *, 0x4C) = dzN;
                M2C_FIELD(actor, f32 *, 0x50) = (f32) lbl_8029D4B4;
                M2C_FIELD(actor, f32 *, 0x54) = (f32) lbl_8029D4C4;
                M2C_FIELD(actor, f32 *, 0x58) = (f32) lbl_8029D4B4;
                M2C_FIELD(actor, f32 *, 0x5C) = (f32) -dzN;
                M2C_FIELD(actor, f32 *, 0x60) = (f32) lbl_8029D4B4;
                M2C_FIELD(actor, f32 *, 0x64) = dxN;
                SwitchAnimChannel(actor, 0x10);
                /* Retail loads lbl_8029D4F0 (20.0f, confirmed via
                 * ground-truth disasm) into f1 right before this call - a
                 * real, threaded 3rd argument, not dead: it survives
                 * untouched through MaybeInvokeMarkerCallbackB/
                 * MaybeInvokeMarker's own transparent-forwarding bodies
                 * down to fn_80119718's real float parameter (see
                 * game/InvokeMarkerCallbackA.c). */
                MaybeInvokeMarkerCallbackB(0x170, (u8 *) rec + 0x38, 20.0f);
                M2C_FIELD(st, u32 *, 0xC) = 0U;
                M2C_FIELD(st, u8 *, 2) = 0U;
                M2C_FIELD(sub, u8 *, 0x1C) = 5U;
                fn_80134C74((s32) g_actorManager->eventRecords, M2C_FIELD(st, s32 *, 0x10), arg1, 4);
            }
            break;
        }
        case 5: {
            void *rec = M2C_FIELD(st, void **, 8);
            void *actor = M2C_FIELD(g_levelData, void **, 0x294);
            s16 idx = 0;
            f32 pos[3];
            fn_8012B7E4(rec, 1, &idx, pos, 0);
            M2C_FIELD(actor, f32 *, 0x38) = pos[0];
            M2C_FIELD(actor, f32 *, 0x3C) = pos[1];
            M2C_FIELD(actor, f32 *, 0x40) = pos[2];
            if (*M2C_FIELD(rec, s32 **, 0x74) & 0x80000000) {
                M2C_FIELD(st, u32 *, 0xC) = SpawnActorMarker(0x171, rec, lbl_8029D4F0);
                M2C_FIELD(st, u8 *, 4) = 0U;
                SwitchAnimChannel(rec, 4);
                M2C_FIELD(sub, u8 *, 0x1C) = 6U;
                fn_80134C74((s32) g_actorManager->eventRecords, M2C_FIELD(st, s32 *, 0x10), arg1, 5);
            }
            break;
        }
        case 6: {
            void *rec = M2C_FIELD(st, void **, 8);
            void *actor = M2C_FIELD(g_levelData, void **, 0x294);
            s16 idx = 0;
            f32 pos[3];
            s32 *flags;
            fn_8012B7E4(rec, 1, &idx, pos, 0);
            M2C_FIELD(actor, f32 *, 0x38) = pos[0];
            M2C_FIELD(actor, f32 *, 0x3C) = pos[1];
            M2C_FIELD(actor, f32 *, 0x40) = pos[2];
            flags = M2C_FIELD(rec, s32 **, 0x74);
            if ((u8) M2C_FIELD(st, u8 *, 2) == 0) {
                s32 tblIdx = M2C_FIELD(flags, s32 *, 0xB8);
                u8 slot = M2C_FIELD(st, u8 *, 4);
                s32 wordIdx = slot * 2;
                MaybeSetConfigStateWord((s8) lbl_8029BD28, wordIdx + ((u32) ((tblIdx | ~0x2EE) - ((u32) (tblIdx - 0x2EE) >> 1U)) >> 0x1FU));
            }
            if (M2C_FIELD(flags, s32 *, 0) & 0x80000000) {
                if ((u8) M2C_FIELD(st, u8 *, 2) == 0) {
                    M2C_FIELD(st, u8 *, 2) = (u8) CompareConfigStateWords();
                }
                M2C_FIELD(st, u8 *, 4) = (u8) (M2C_FIELD(st, u8 *, 4) + 1);
                if (((u8) M2C_FIELD(st, u8 *, 2) != 0) || ((u8) M2C_FIELD(st, u8 *, 4) >= 5U)) {
                    if ((u32) M2C_FIELD(st, u32 *, 0xC) != 0U) {
                        MaybeReleasePoolNode((s32) g_actorManager->actorPool, (void *) M2C_FIELD(st, u32 *, 0xC));
                        M2C_FIELD(st, u32 *, 0xC) = 0U;
                    }
                    SwitchAnimChannel(rec, 5);
                    M2C_FIELD(sub, u8 *, 0x1C) = 9U;
                    fn_80134C74((s32) g_actorManager->eventRecords, M2C_FIELD(st, s32 *, 0x10), arg1, 8);
                } else {
                    SwitchAnimChannel(rec, 4);
                }
            }
            break;
        }
        case 9: {
            void *rec = M2C_FIELD(st, void **, 8);
            void *actor = M2C_FIELD(g_levelData, void **, 0x294);
            s16 idx = 0;
            f32 pos[3];
            fn_8012B7E4(rec, 1, &idx, pos, 0);
            M2C_FIELD(actor, f32 *, 0x38) = pos[0];
            M2C_FIELD(actor, f32 *, 0x3C) = pos[1];
            M2C_FIELD(actor, f32 *, 0x40) = pos[2];
            if ((u32) M2C_FIELD(M2C_FIELD(rec, s32 **, 0x74), u32 *, 0xB8) >= 0xFAU) {
                void *dst = M2C_FIELD(M2C_FIELD(actor, void **, 0x74), void **, 0x110);
                register f32 dxN, dzN;

                /* Same 3-iteration rsqrt idiom as case 3/4 above,
                 * normalized (st - actor) XZ direction - note the
                 * operand order is reversed vs. case 3/4 (st minus
                 * actor here, actor minus rec there). */
                {
                    register f32 ps_dz, ps_dx, ps_coef, ps_distsq, ps_inv, ps_tmp;
                    register const f32 *pNRCoef = &kRsqrtNRCoeffs;
                    register f32 *pSpZ = (f32 *) ((u8 *) st + 0x1C);
                    register f32 *pActorZ = (f32 *) ((u8 *) actor + 0x40);
                    register f32 *pSpX = (f32 *) ((u8 *) st + 0x18);
                    register f32 *pActorX = (f32 *) ((u8 *) actor + 0x38);
#ifdef __MWERKS__ // clang-format off
                    ASM {
                        lfs      ps_dz, 0(pSpZ)
                        lfs      ps_tmp, 0(pActorZ)
                        fsubs    ps_dz, ps_dz, ps_tmp
                        lfs      ps_dx, 0(pSpX)
                        lfs      ps_tmp, 0(pActorX)
                        fsubs    ps_dx, ps_dx, ps_tmp
                        psq_l    ps_coef, 0(pNRCoef), 0, 0
                        fmuls    ps_tmp, ps_dz, ps_dz
                        fmadds   ps_distsq, ps_dx, ps_dx, ps_tmp
                        ps_rsqrte ps_inv, ps_distsq
                        fmuls    ps_tmp, ps_inv, ps_inv
                        ps_muls1 ps_inv, ps_inv, ps_coef
                        fnmsubs  ps_tmp, ps_tmp, ps_distsq, ps_coef
                        fmuls    ps_inv, ps_tmp, ps_inv
                        fmuls    ps_tmp, ps_inv, ps_inv
                        ps_muls1 ps_inv, ps_inv, ps_coef
                        fnmsubs  ps_tmp, ps_tmp, ps_distsq, ps_coef
                        fmuls    ps_inv, ps_tmp, ps_inv
                        fmuls    ps_tmp, ps_inv, ps_inv
                        ps_muls1 ps_inv, ps_inv, ps_coef
                        fnmsubs  ps_tmp, ps_tmp, ps_distsq, ps_coef
                        fmuls    ps_tmp, ps_tmp, ps_inv
                        fmuls    ps_dx, ps_dx, ps_tmp
                        fmuls    ps_dz, ps_dz, ps_tmp
                        fmr      dxN, ps_dx
                        fmr      dzN, ps_dz
                    }
#endif // clang-format on
                }

                M2C_FIELD(dst, f32 *, 0x24) = dxN;
                M2C_FIELD(dst, f32 *, 0x28) = (f32) lbl_8029D4B4;
                M2C_FIELD(dst, f32 *, 0x2C) = dzN;
                fn_80022108(actor, 0, dst, &kRsqrtNRCoeffs, M2C_FIELD(st, f32 *, 0x20), M2C_FIELD(st, f32 *, 0x24));
                M2C_FIELD(st, u8 *, 5) = 0U;
                {
                    u16 count = M2C_FIELD(g_currentSaveSlot, u16 *, 0x90);
                    if (count < 0x32U) {
                        count++;
                        M2C_FIELD(g_currentSaveSlot, u16 *, 0x90) = count;
                        if (count >= 0x32U) {
                            fn_80026D7C(0x14);
                        }
                    }
                }
                M2C_FIELD(sub, u8 *, 0x1C) = 0xAU;
            }
            break;
        }
        case 10: {
            void *rec = M2C_FIELD(st, void **, 8);
            void *actor = M2C_FIELD(g_levelData, void **, 0x294);
            s16 idx = 0;
            f32 pos[3];
            fn_8012B7E4(rec, 1, &idx, pos, 0);
            M2C_FIELD(actor, f32 *, 0x38) = pos[0];
            M2C_FIELD(actor, f32 *, 0x3C) = pos[1];
            M2C_FIELD(actor, f32 *, 0x40) = pos[2];
            if (*M2C_FIELD(rec, s32 **, 0x74) & 0x80000000) {
                SwitchAnimChannel(rec, 6);
                M2C_FIELD(sub, u8 *, 0x1C) = 0xBU;
                fn_80134C74((s32) g_actorManager->eventRecords, M2C_FIELD(st, s32 *, 0x10), arg1, 9);
            }
            break;
        }
        case 11: {
            void *rec = M2C_FIELD(st, void **, 8);
            if ((M2C_FIELD(g_levelData, void **, 0x294) == NULL) && (*M2C_FIELD(rec, s32 **, 0x74) & 0x80000000)) {
                M2C_FIELD(rec, f32 *, 0x38) = (f32) M2C_FIELD(st, f32 *, 0x28);
                M2C_FIELD(rec, f32 *, 0x3C) = (f32) M2C_FIELD(st, f32 *, 0x2C);
                M2C_FIELD(rec, f32 *, 0x40) = (f32) M2C_FIELD(st, f32 *, 0x30);
                FindNearestNodeAndStoreResult((s32) g_actorManager->field0x1C, (u8 *) rec + 0x38, (f32 *) ((u8 *) rec + 0x3C), 0.0f, 0.0f);
                M2C_FIELD(rec, s32 *, 0x10) = (s32) (M2C_FIELD(rec, s32 *, 0x10) | 0x40);
                M2C_FIELD(sub, u8 *, 0x1C) = 0U;
            }
            break;
        }
        case 12:
            fn_8004B898(st);
            break;
        case 13: {
            void *rec = M2C_FIELD(st, void **, 8);
            if ((M2C_FIELD(g_levelData, void **, 0x294) != NULL) || (M2C_FIELD(g_levelData, s32 *, 4) & 0x800)) {
                M2C_FIELD(rec, f32 *, 0x38) = (f32) M2C_FIELD(st, f32 *, 0x28);
                M2C_FIELD(rec, f32 *, 0x3C) = (f32) M2C_FIELD(st, f32 *, 0x2C);
                M2C_FIELD(rec, f32 *, 0x40) = (f32) M2C_FIELD(st, f32 *, 0x30);
                FindNearestNodeAndStoreResult((s32) g_actorManager->field0x1C, (u8 *) rec + 0x38, (f32 *) ((u8 *) rec + 0x3C), 0.0f, 0.0f);
                M2C_FIELD(rec, s32 *, 0x10) = (s32) (M2C_FIELD(rec, s32 *, 0x10) | 0x40);
                M2C_FIELD(sub, u8 *, 0x1C) = 0U;
            } else if (*M2C_FIELD(rec, s32 **, 0x74) & 0x80000000) {
                M2C_FIELD(rec, s32 *, 0x10) = (s32) (M2C_FIELD(rec, s32 *, 0x10) | 0x40);
                M2C_FIELD(sub, f32 *, 0x34) = (f32) ((lbl_8029D4F0 * fn_80141044()) + lbl_8029D4F4);
                M2C_FIELD(sub, u8 *, 0x1C) = 0xCU;
            }
            break;
        }
        case 14: {
            void *rec = M2C_FIELD(st, void **, 8);
            if ((M2C_FIELD(g_levelData, void **, 0x294) != NULL) || (M2C_FIELD(g_levelData, s32 *, 4) & 0x800)) {
                M2C_FIELD(rec, f32 *, 0x38) = (f32) M2C_FIELD(st, f32 *, 0x28);
                M2C_FIELD(rec, f32 *, 0x3C) = (f32) M2C_FIELD(st, f32 *, 0x2C);
                M2C_FIELD(rec, f32 *, 0x40) = (f32) M2C_FIELD(st, f32 *, 0x30);
                FindNearestNodeAndStoreResult((s32) g_actorManager->field0x1C, (u8 *) rec + 0x38, (f32 *) ((u8 *) rec + 0x3C), 0.0f, 0.0f);
                M2C_FIELD(rec, s32 *, 0x10) = (s32) (M2C_FIELD(rec, s32 *, 0x10) | 0x40);
                M2C_FIELD(sub, u8 *, 0x1C) = 0U;
            } else if (*M2C_FIELD(rec, s32 **, 0x74) & 0x80000000) {
                SwitchAnimChannel(rec, 0);
                M2C_FIELD(st, u8 *, 4) = 0U;
                M2C_FIELD(sub, u8 *, 0x1C) = 0xFU;
            }
            break;
        }
        case 15: {
            void *rec = M2C_FIELD(st, void **, 8);
            s32 *flags = M2C_FIELD(rec, s32 **, 0x74);
            f32 dt = M2C_FIELD(arg0, f32 *, 4);
            if ((M2C_FIELD(g_levelData, void **, 0x294) != NULL) || (M2C_FIELD(g_levelData, s32 *, 4) & 0x800)) {
                M2C_FIELD(rec, f32 *, 0x38) = (f32) M2C_FIELD(st, f32 *, 0x28);
                M2C_FIELD(rec, f32 *, 0x3C) = (f32) M2C_FIELD(st, f32 *, 0x2C);
                M2C_FIELD(rec, f32 *, 0x40) = (f32) M2C_FIELD(st, f32 *, 0x30);
                FindNearestNodeAndStoreResult((s32) g_actorManager->field0x1C, (u8 *) rec + 0x38, (f32 *) ((u8 *) rec + 0x3C), 0.0f, 0.0f);
                M2C_FIELD(rec, s32 *, 0x10) = (s32) (M2C_FIELD(rec, s32 *, 0x10) | 0x40);
                M2C_FIELD(sub, u8 *, 0x1C) = 0U;
            } else {
                f32 vz = lbl_8029D4E4 * M2C_FIELD(rec, f32 *, 0x64);
                M2C_FIELD(rec, f32 *, 0x38) = (f32) ((lbl_8029D4E4 * M2C_FIELD(rec, f32 *, 0x5C) * dt) + M2C_FIELD(rec, f32 *, 0x38));
                M2C_FIELD(rec, f32 *, 0x40) = (f32) ((vz * dt) + M2C_FIELD(rec, f32 *, 0x40));
                FindNearestNodeAndStoreResult((s32) g_actorManager->field0x1C, (u8 *) rec + 0x38, (f32 *) ((u8 *) rec + 0x3C), vz, lbl_8029D4E4);
                if (*flags & 0x80000000) {
                    u8 count;
                    *flags &= 0x7FFFFFFF;
                    count = M2C_FIELD(st, u8 *, 4) + 1;
                    M2C_FIELD(st, u8 *, 4) = count;
                    if (count < 3U) {
                        SwitchAnimChannel(rec, 0);
                    } else {
                        SwitchAnimChannel(rec, 6);
                        M2C_FIELD(sub, u8 *, 0x1C) = 0x10U;
                    }
                }
            }
            break;
        }
        case 16: {
            void *rec = M2C_FIELD(st, void **, 8);
            if ((M2C_FIELD(g_levelData, void **, 0x294) != NULL) || (M2C_FIELD(g_levelData, s32 *, 4) & 0x800)) {
                M2C_FIELD(rec, f32 *, 0x38) = (f32) M2C_FIELD(st, f32 *, 0x28);
                M2C_FIELD(rec, f32 *, 0x3C) = (f32) M2C_FIELD(st, f32 *, 0x2C);
                M2C_FIELD(rec, f32 *, 0x40) = (f32) M2C_FIELD(st, f32 *, 0x30);
                FindNearestNodeAndStoreResult((s32) g_actorManager->field0x1C, (u8 *) rec + 0x38, (f32 *) ((u8 *) rec + 0x3C), 0.0f, 0.0f);
                M2C_FIELD(rec, s32 *, 0x10) = (s32) (M2C_FIELD(rec, s32 *, 0x10) | 0x40);
                M2C_FIELD(sub, u8 *, 0x1C) = 0U;
            } else if (*M2C_FIELD(rec, s32 **, 0x74) & 0x80000000) {
                M2C_FIELD(rec, s32 *, 0x10) = (s32) (M2C_FIELD(rec, s32 *, 0x10) | 0x40);
                M2C_FIELD(sub, f32 *, 0x34) = (f32) ((lbl_8029D4F0 * fn_80141044()) + lbl_8029D4F4);
                M2C_FIELD(sub, u8 *, 0x1C) = 0xCU;
            }
            break;
        }
        }
    }

    AdvanceAnimTimerAndEvaluate(M2C_FIELD(st, void **, 8), M2C_FIELD(arg0, f32 *, 4));
    M2C_FIELD(st, u8 *, 3) = 0U;
    if ((u8) M2C_FIELD(st, u8 *, 5) != 0) {
        M2C_FIELD(M2C_FIELD(M2C_FIELD(g_levelData, void **, 0x294), void **, 0x74), s8 *, 0x7A) = 8;
    }
    return 0;
}
