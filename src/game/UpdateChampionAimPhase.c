#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "m2c_macros.h"
#include "game/GameSystem.h"
#include "game/GameState.h"
#include "game/CopyActorManagerSlotWidget.h"
#include "game/PlayUISound.h"
#include "game/fn_800ABF8C.h"
#include "game/fn_800224DC.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/fn_8003ED64.h"
#include "game/fn_80011418.h"
#include "game/SwitchAnimChannel.h"
#include "game/SetAnimChannelNodeFlag.h"
#include "game/fn_8012F588.h"
#include "game/fn_80040FEC.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/MaybeSetSlotModeFlag.h"
#include "game/fn_80009664.h"
#include "game/fn_8006CCF0.h"
#include "game/GetActorManagerVec3Field.h"
#include "game/fn_800BD6A8.h"
#include "game/fn_800BD73C.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern void MaybeSetTargetIdAndFlag(void *ctx, s32 flag);
/* Real (ctx, marker, pad, dt) 4-arg call shape - same "resolve tail
 * delegate" role this whole aim/turn subsystem shares (compare
 * game/SetupAimTurnState.c's own `fn_80095534(arg0, varR30, arg1, farg0)`
 * call, structurally identical shape/argument order at the analogous
 * call site). Not yet independently decompiled. */
extern void fn_8000B680(void *ctx, s32 index, void *arg2);
extern void fn_800111F4(s32 a, s32 b);
/* Real 1-arg (out-buffer) call shape confirmed via game/fn_80092000.c's
 * own extern comment (ground-truth disasm of the callee itself): reads
 * `g_actorManager->0x40`, and - if non-NULL - copies 3 words from its
 * own +0x78/+0x7C/+0x80 into `out[0]/out[4]/out[8]` and returns TRUE,
 * else returns FALSE. */
/* Real 4-arg call shape - ground-truth disasm at THIS call site shows a
 * live r3 (the marker actor just returned by `fn_800ABF8C(actorManager,
 * 1)` immediately above) as a genuine leading argument, distinct from
 * the 3-arg (dst, src, angle) shape game/SetupAimTurnState.c's own still-
 * unconfirmed call site guesses (that file is itself an uncorrected
 * "NonMatching first pass", not a confirmed-correct cross-check) - kept
 * as this call site's own real, independently re-derived shape rather
 * than copying the sibling's possibly-wrong one. */
extern void fn_800BD990(void *marker, void *dst, void *src, f32 angle);

#include "game/LevelTransitionParams.h"
extern f32 lbl_8029C8D4;
extern f32 lbl_8029C8D8; /* 0.0f */
extern f32 lbl_8029C8DC;
extern f32 lbl_8029C900;
extern f32 lbl_8029C91C;
extern f32 lbl_8029C948;
extern f32 lbl_8029C94C;
extern f32 lbl_8029C980;

/**
 * @note Address: 0x8000AC44
 * @note Size: 0xA34
 * @note Match: 79.63%
 *
 * `lbl_80164760+0x14`'s own state 1 - Champion mode's real "AIM" phase:
 * the state that resets the throw-power meter and lets the active
 * player steer the aim reticle before arming the meter (state 2,
 * `UpdateChampionPowerPhase`, game/UpdateChampionPowerPhase.c) and finally freezing it (state 3,
 * `UpdateChampionSwingPhase`) - see include/game/GameState.h's own
 * `GAME_STATE_ATTRACT_MODE` enum comment for the full cross-state
 * writeup.
 *
 * On the first call for this state (`ctx->2 == 0`): same first-frame
 * targeting-reticle/aim-trail setup this whole aim/turn subsystem
 * shares (`fn_8000B680`/`MaybeSetTargetIdAndFlag`/`fn_800224DC`/
 * `SetAnimChannelNodeFlag` - matching game/SetupLevelStateTurn.c's own identical claim/
 * dismiss block, including its `rec->3 == 0xA` extra reticle-kind
 * toggle - and `fn_800ABF8C`/`SetupVec3AddPairedSingle`/`fn_800BDAA8` for the aim
 * trail, matching game/SetupAimTurnState.c's own shape), THE REAL "RESET THE
 * METER" WRITE - `ctx->468 = 0.0f` (the same live 0.0-1.0 power-bar
 * position `UpdateSlotModeIntegrator`'s own `case 3` oscillates every frame,
 * independent of this state's own logic) - and fades the meter widget
 * IN via `MaybeSetSlotModeFlag(ctx+0x460, 1)` (the same already-landed
 * helper `UpdateChampionPowerPhase`'s own first-frame block also calls, with the
 * same `1` "show" argument).
 *
 * Every frame: a "pause requested" early-out (any pad's `trg` bit
 * 0x1000 while `g_levelTransitionParams[0] != 7` immediately plays UI
 * sound 0x180 and advances to state 5 - not present in any of this
 * cluster's other sibling states, genuinely new to this one), then
 * dispatches on the pad's remapped confirm/cancel/aim-shift mask
 * (0x100/0x200/0x800, with the same control-scheme-2 raw-trigger-bit
 * remap this subsystem's siblings share): 0x200 either releases the
 * reticle back to the "hover" marker (`ctx+0x460` fade-out) and returns
 * to state 0, or (if already hovering) falls into the same "release"
 * block 0x100 uses; 0x800 shifts the aim marker forward one waypoint
 * (`fn_800BD990`, UI sound 0x185); 0x100 either releases the reticle
 * back to hover (same block as above) or, if already hovering, THE
 * REAL "CONFIRM AIM" PRESS - advances to state 2; 0x400 is the
 * "message pending" check this cluster's siblings all share
 * (`MaybePlayUISound(0x17C)` vs `fn_8006CCF0`, returning 7).
 *
 * After the mask dispatch: reads the active player's own raw D-pad
 * tilt bytes (control-scheme 1 uses `pad->prevStickX/Y`, else
 * `pad->prevSubstickX/Y` - same convention as game/fn_80092000.c's own
 * `dx`/`dy` selection), releases the reticle back to the "drag" marker
 * if the hover marker was tilted, then either updates a rotation angle
 * (`marker->2F0 == 3`, same `marker->374` clamp idiom as every sibling
 * in this cluster) or blends a candidate aim-position (real Gekko
 * paired-single `ps_madds0` tilt-blend, hand-transcribed from disasm -
 * m2c cannot decode `ps_madds0`/`ps_add`/`ps_sub`) toward the marker's
 * own 0x18/0x20 and 0xC/0x14 waypoint fields, then adds the marker's
 * CURRENT position and - if a real hole/target reference point exists
 * (`GetActorManagerVec3Field`) - only commits the new position when its distance
 * from that reference point stays under a threshold (`lbl_8029C948`);
 * with no reference point, the new position always commits. This
 * distance gate (clamping the steered position against the real
 * target) is genuinely different from game/fn_80092000.c's own
 * analogous tail block (which adds the reference point INTO the
 * accumulator rather than gating a separately-computed current-
 * position candidate against it) - not reconciled with that file,
 * kept as this function's own real confirmed shape.
 *
 * Finishes by delegating to `fn_80009664` (this cluster's own "hold to
 * steer" resolve-tail delegate, structural sibling of the already-
 * landed `fn_80095534`/`fn_800907C0`), recomputing the marker's own
 * distance from its resolved-course target (`ComputeDistance3D`,
 * stored to `ctx->484`), and the same claim/dismiss target-lock toggle
 * block (with the `rec->3 == 0xA` extra reticle-kind step) run once
 * more whenever that distance crosses `lbl_8029C980`/`lbl_8029C900`.
 *
 * Confirmed via m2c (build/GKREB2/asm/auto_01_8000AC44_text.s) plus
 * full ground-truth disasm cross-check: fixed 4 call-argument chains
 * m2c's own raw output dropped or undercounted (`fn_800111F4`'s real
 * first `s32` argument at all 3 call sites, `SetupVec3AddPairedSingle`'s real
 * leading actor-pointer argument, `fn_80011418`'s real 2nd argument,
 * and `fn_800BD990`'s real leading marker-pointer argument - the last
 * cross-checked directly against this call site's own register
 * liveness, not copied from a sibling file's own possibly-incomplete
 * guess), and hand-transcribed all 4 real paired-single blocks
 * (2 `ps_madds0` tilt-blend islands, a `ps_add` position-accumulate,
 * a `ps_sub` distance-delta - all sharing the established project
 * idiom of `register f32` locals + a real `asm{}` island, each
 * constant's pointer scoped tightly around its own island per this
 * project's established branch+multi-constant transcription rule).
 * Real struct shapes for `ctx`/the per-slot player record/the marker
 * actor kept as raw offset casts, matching every other sibling in this
 * cluster - not independently confirmed. NonMatching first pass - not
 * chased to byte parity given this function's size.
 */
s32 UpdateChampionAimPhase(void *ctx_, PadSlot *pad, void *table, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    void *actorManager = g_actorManager;
    void *rec = ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0) + 0x14;
    void *marker;

    if ((u8) M2C_FIELD(ctx, u8 *, 2) == 0) {
        void *channel = M2C_FIELD(rec, void **, 0x10);
        void *rec2;
        s32 childA;
        void *childB;

        fn_800111F4(M2C_FIELD(rec, s32 *, 4), 1);
        if ((u32) M2C_FIELD(rec, u32 *, 8) != 0U) {
            fn_800111F4(M2C_FIELD(rec, s32 *, 8), 1);
        }
        if ((u32) M2C_FIELD(rec, u32 *, 0xC) != 0U) {
            fn_800111F4(M2C_FIELD(rec, s32 *, 0xC), 1);
        }

        rec2 = ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0) + 0x14;
        childA = M2C_FIELD(rec2, s32 *, 0x10);
        childB = M2C_FIELD(rec2, void **, 0x14);

        if (!(M2C_FIELD(ctx, s32 *, 4) & 1)) {
            fn_8000B680(rec2, childA, childB);
            M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) & 0xDFFFFFBF);
            MaybeSetTargetIdAndFlag(childB, 0);
            fn_800224DC(childA, 1);
            if ((u8) M2C_FIELD(rec2, u8 *, 3) == 0xA) {
                SetAnimChannelNodeFlag(M2C_FIELD(rec2, void **, 4), 5, 1);
                SetAnimChannelNodeFlag(M2C_FIELD(rec2, void **, 8), 5, 0);
            }
        } else {
            fn_8000B680(rec2, childA, NULL);
            M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) | 0x20000000 | 0x40);
            fn_800224DC(childA, 1);
            SwitchAnimChannel((void *) (s32) childA, 0);
            if ((u8) M2C_FIELD(rec2, u8 *, 3) == 0xA) {
                SetAnimChannelNodeFlag(M2C_FIELD(rec2, void **, 4), 5, 0);
                SetAnimChannelNodeFlag(M2C_FIELD(rec2, void **, 8), 5, 1);
            }
        }

        M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) | 0xC0000000);
        M2C_FIELD(ctx, f32 *, 0x468) = (f32) lbl_8029C8D8;
        MaybeSetSlotModeFlag(ctx + 0x460, 1);

        {
            void *aimSlot = fn_800ABF8C(actorManager, 0);
            void *fieldPtr = M2C_FIELD(ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0), void **, 0x24);
            SetupVec3AddPairedSingle(aimSlot, fieldPtr, lbl_8029C8D8, lbl_8029C8DC, lbl_8029C8D8);
            fn_800BDAA8(aimSlot, ctx + 0x324, 0);
        }
        CopyActorManagerSlotWidget(actorManager, 2, 0);

        if ((u32) M2C_FIELD(ctx, u32 *, 0x378) == 0U) {
            M2C_FIELD(ctx, void **, 0x378) = fn_8012F588(0xC, 0x100, 0x40);
        }
        if (fn_80040FEC(ctx + 0x300, ctx + 0x354, 1) != 0) {
            fn_8003ED64(ctx + 0x300);
        }

        fn_80011418(channel, M2C_FIELD(channel, void **, 0x74));
        CopyActorManagerSlotWidget(actorManager, 1, 0);

        M2C_FIELD(ctx, f32 *, 0x388) = (f32) lbl_8029C8D8;
        M2C_FIELD(ctx, f32 *, 0x70C) = (f32) lbl_8029C8D8;
        M2C_FIELD(ctx, u8 *, 2) = (u8) (M2C_FIELD(ctx, u8 *, 2) + 1);
    }

    if (pad == NULL) {
        s32 flags;
        M2C_FIELD(ctx, f32 *, 0x70C) = (f32) (M2C_FIELD(ctx, f32 *, 0x70C) + dt);
        flags = M2C_FIELD(ctx, s32 *, 4);
        if (!(flags & 0x1000) && (M2C_FIELD(ctx, f32 *, 0x70C) > lbl_8029C94C)) {
            return 2;
        }
        if ((flags & 0x1000) && (flags & 0x2000)) {
            if (fn_80040FEC(ctx + 0x300, ctx + 0x354, 1) != 0) {
                fn_8003ED64(ctx + 0x300);
            }
            M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) & 0xFFFFDFFF);
        }
        return -1;
    }

    marker = ((ActorManager *) actorManager)->primaryWidget;

    if ((g_levelTransitionParams.exitReason != 7) && (pad->trg & 0x1000)) {
        MaybePlayUISound(0x180);
        return 5;
    }

    {
        u32 mask = pad->trg;
        u8 playerOff = M2C_FIELD(ctx, u8 *, 0xE) * 0xA0;

        if (((PlayerRecord *) (ctx + playerOff))->controlScheme == 2) {
            if (mask & 0x40) {
                mask |= 0x100;
            }
            if (mask & 0x20) {
                mask |= 0x200;
            }
        }

        if (mask & 0x200) {
            if (marker != (u8 *) actorManager + 0x410) {
                MaybeSetSlotModeFlag(ctx + 0x460, 0);
                return 0;
            }
            goto reset_marker;
        }
        if (mask & 0x800) {
            if (marker != (u8 *) actorManager + 0x410) {
                if (marker == (u8 *) actorManager + 0x70) {
                    CopyActorManagerSlotWidget(actorManager, 2, 0);
                    fn_800ABF8C(actorManager, 2);
                    fn_800BD73C(ctx + 0x300, 0);
                }
                marker = fn_800ABF8C(actorManager, 1);
                fn_800BD990(marker, ctx + 0x354, ctx + 0x324, M2C_FIELD(ctx, f32 *, 0x8600));
                MaybePlayUISound(0x185);
                M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) & 0x7FFFFFFF);
            } else {
                goto reset_marker;
            }
            goto tilt_check;
        }
        if (mask & 0x100) {
            if (marker != (u8 *) actorManager + 0x70) {
            reset_marker : {
                void *newMarker = fn_800ABF8C(actorManager, 0);
                marker = newMarker;
                fn_800BDAA8(newMarker, ctx + 0x324, 0);
                memcpy((u8 *) actorManager + 0x7B0, marker, 0x3A0);
                MaybeSetSlotModeFlag(ctx + 0x460, 1);
                M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) | 0x80000000);
                goto tilt_check;
            }
            }
            return 2;
        }
        if (mask & 0x400) {
            if ((u8) M2C_FIELD(ctx + playerOff, u8 *, 0x8B) > 5U) {
                MaybePlayUISound(0x17C);
                goto tilt_check;
            }
            fn_8006CCF0(ctx + 0x808);
            return 7;
        }
    }

tilt_check : {
    s8 tiltX, tiltY;

    if (((PlayerRecord *) ctx)[M2C_FIELD(ctx, u8 *, 0xE)].controlScheme == 1) {
        tiltX = pad->prevStickX;
        tiltY = pad->prevStickY;
    } else {
        tiltX = pad->prevSubstickX;
        tiltY = pad->prevSubstickY;
    }

    if ((marker == (u8 *) actorManager + 0x70) && (((f32) tiltX != lbl_8029C8D8) || ((f32) tiltY != lbl_8029C8D8))) {
        memcpy((u8 *) actorManager + 0x7B0, marker, 0x3A0);
        marker = fn_800ABF8C(actorManager, 2);
        fn_800BD73C(ctx + 0x300, 0);
        fn_800BD6A8(marker, ctx + 0x300);
        MaybeSetSlotModeFlag(ctx + 0x460, 0);
    }

    if ((u8) M2C_FIELD(marker, u8 *, 0x2F0) == 3) {
        if ((f32) tiltY != lbl_8029C8D8) {
            M2C_FIELD(marker, f32 *, 0x374) = (f32) (M2C_FIELD(marker, f32 *, 0x374) + ((lbl_8029C900 * ((f32) tiltY * dt)) / lbl_8029C8D4));
            if (M2C_FIELD(marker, f32 *, 0x374) > lbl_8029C8DC) {
                M2C_FIELD(marker, f32 *, 0x374) = (f32) lbl_8029C8DC;
            }
            if (M2C_FIELD(marker, f32 *, 0x374) < lbl_8029C8D8) {
                M2C_FIELD(marker, f32 *, 0x374) = (f32) lbl_8029C8D8;
            }
            fn_800BD6A8(marker, ctx + 0x300);
        }
    } else {
        f32 candidate[3];
        BOOL anyTilt = FALSE;

        candidate[0] = lbl_8029C8D8;
        candidate[1] = lbl_8029C8D8;
        candidate[2] = lbl_8029C8D8;

        /* Real Gekko paired-single madds0 tilt-blend, hand-transcribed
         * from disasm (m2c cannot decode ps_madds0) - blends the
         * marker's own [0x18,0x20]/[0xC,0x14] float pairs into
         * `candidate` (initially 0,0,0) by a scale factor k derived
         * from the signed tilt byte, dt, and 3 shared constants -
         * same k formula as game/SetupAimTurnState.c's own equivalent
         * blocks (`lbl_8029C91C`/`lbl_8029C900`/`lbl_8029C8D4` here
         * playing the same roles as that file's own `lbl_8029E9EC`/
         * `lbl_8029E9E4`/`lbl_8029EA0C`). */
        if ((f32) tiltY != lbl_8029C8D8) {
            register f32 ps_k, ps_tmp1, ps_tmp2, ps_c1, ps_c2, ps_c3;
            register f32 *pC1 = &lbl_8029C91C;
            register f32 *pC2 = &lbl_8029C900;
            register f32 *pC3 = &lbl_8029C8D4;
            register f32 tiltF = (f32) tiltY;
            register f32 dtF = dt;
            register f32 *p18 = (f32 *) ((u8 *) marker + 0x18);
            register f32 *p20 = (f32 *) ((u8 *) marker + 0x20);
            register f32 *p0 = &candidate[0];
            register f32 *p2 = &candidate[2];
#ifdef __MWERKS__ // clang-format off
            ASM {
                lfs      ps_c1, 0(pC1)
                lfs      ps_c2, 0(pC2)
                lfs      ps_c3, 0(pC3)
                fmuls    ps_k, tiltF, dtF
                fmuls    ps_k, ps_c1, ps_k
                fmuls    ps_k, ps_c2, ps_k
                fdivs    ps_k, ps_k, ps_c3
                psq_l    ps_tmp1, 0(p18), 0, 0
                psq_l    ps_tmp2, 0(p20), 1, 0
                psq_l    ps_c1, 0(p0), 0, 0
                psq_l    ps_c2, 0(p2), 1, 0
                ps_madds0 ps_tmp1, ps_tmp1, ps_k, ps_c1
                ps_madds0 ps_tmp2, ps_tmp2, ps_k, ps_c2
                psq_st   ps_tmp1, 0(p0), 0, 0
                psq_st   ps_tmp2, 0(p2), 1, 0
            }
#endif // clang-format on
            anyTilt = TRUE;
        }
        if ((f32) tiltX != lbl_8029C8D8) {
            register f32 ps_k, ps_tmp1, ps_tmp2, ps_c1, ps_c2, ps_c3;
            register f32 *pC1 = &lbl_8029C91C;
            register f32 *pC2 = &lbl_8029C900;
            register f32 *pC3 = &lbl_8029C8D4;
            register f32 tiltF = (f32) tiltX;
            register f32 dtF = dt;
            register f32 *pC = (f32 *) ((u8 *) marker + 0xC);
            register f32 *p14 = (f32 *) ((u8 *) marker + 0x14);
            register f32 *p0 = &candidate[0];
            register f32 *p2 = &candidate[2];
#ifdef __MWERKS__ // clang-format off
            ASM {
                lfs      ps_c1, 0(pC1)
                lfs      ps_c2, 0(pC2)
                lfs      ps_c3, 0(pC3)
                fmuls    ps_k, tiltF, dtF
                fmuls    ps_k, ps_c1, ps_k
                fmuls    ps_k, ps_c2, ps_k
                fdivs    ps_k, ps_k, ps_c3
                psq_l    ps_tmp1, 0(pC), 0, 0
                psq_l    ps_tmp2, 0(p14), 1, 0
                psq_l    ps_c1, 0(p0), 0, 0
                psq_l    ps_c2, 0(p2), 1, 0
                ps_madds0 ps_tmp1, ps_tmp1, ps_k, ps_c1
                ps_madds0 ps_tmp2, ps_tmp2, ps_k, ps_c2
                psq_st   ps_tmp1, 0(p0), 0, 0
                psq_st   ps_tmp2, 0(p2), 1, 0
            }
#endif // clang-format on
            anyTilt = TRUE;
        }

        if (anyTilt) {
            f32 refPoint[3];

            /* candidate = marker's own current position + the tilt
             * blend above - hand-transcribed real Gekko ps_add (m2c
             * cannot decode it). */
            {
                register f32 ps_a0, ps_a1, ps_b0, ps_b1;
                register f32 *pA = candidate;
                register f32 *pB = (f32 *) marker;
                register f32 *pDst = candidate;
#ifdef __MWERKS__ // clang-format off
                ASM {
                    psq_l    ps_a0, 0(pA), 0, 0
                    psq_l    ps_b0, 0(pB), 0, 0
                    psq_l    ps_a1, 8(pA), 1, 0
                    psq_l    ps_b1, 8(pB), 1, 0
                    ps_add   ps_a0, ps_a0, ps_b0
                    ps_add   ps_a1, ps_a1, ps_b1
                    psq_st   ps_a0, 0(pDst), 0, 0
                    psq_st   ps_a1, 8(pDst), 1, 0
                }
#endif // clang-format on
            }

            if (GetActorManagerVec3Field(refPoint) != 0) {
                f32 delta[3];
                register f32 ps_a0, ps_a1, ps_b0, ps_b1;
                register f32 *pA = candidate;
                register f32 *pB = refPoint;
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
                if (ComputeDistance3D(delta) < lbl_8029C948) {
                    M2C_FIELD(marker, f32 *, 0) = candidate[0];
                    M2C_FIELD(marker, f32 *, 4) = candidate[1];
                    M2C_FIELD(marker, f32 *, 8) = candidate[2];
                }
            } else {
                M2C_FIELD(marker, f32 *, 0) = candidate[0];
                M2C_FIELD(marker, f32 *, 4) = candidate[1];
                M2C_FIELD(marker, f32 *, 8) = candidate[2];
            }
        }
    }

    fn_80009664(ctx, marker, pad, dt);

    {
        f32 delta[3];
        void *fieldPtr = M2C_FIELD(ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0), void **, 0x24);
        register f32 ps_a0, ps_a1, ps_b0, ps_b1;
        register f32 *pA = (f32 *) (ctx + 0x354);
        register f32 *pB = (f32 *) ((u8 *) fieldPtr + 0x38);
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
        M2C_FIELD(ctx, f32 *, 0x484) = ComputeDistance3D(delta);
    }

    if (M2C_FIELD(ctx, f32 *, 0x300) > M2C_FIELD(ctx, f32 *, 0x304)) {
        M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) | 2);
    } else {
        M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) & 0xFFFFFFFD);
    }

    {
        s32 flags = M2C_FIELD(ctx, s32 *, 4);
        if (flags & 1) {
            if (M2C_FIELD(ctx, f32 *, 0x484) > lbl_8029C980) {
                void *rec3 = ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0) + 0x14;
                s32 childA2;
                void *childB2;
                M2C_FIELD(ctx, s32 *, 4) = (s32) (flags & 0xFFFFFFFE);
                childA2 = M2C_FIELD(rec3, s32 *, 0x10);
                childB2 = M2C_FIELD(rec3, void **, 0x14);
                if (!(M2C_FIELD(ctx, s32 *, 4) & 1)) {
                    fn_8000B680(rec3, childA2, childB2);
                    M2C_FIELD(childB2, s32 *, 0x10) = (s32) (M2C_FIELD(childB2, s32 *, 0x10) & 0xDFFFFFBF);
                    MaybeSetTargetIdAndFlag(childB2, 0);
                    fn_800224DC(childA2, 1);
                    if ((u8) M2C_FIELD(rec3, u8 *, 3) == 0xA) {
                        SetAnimChannelNodeFlag(M2C_FIELD(rec3, void **, 4), 5, 1);
                        SetAnimChannelNodeFlag(M2C_FIELD(rec3, void **, 8), 5, 0);
                    }
                } else {
                    fn_8000B680(rec3, childA2, NULL);
                    M2C_FIELD(childB2, s32 *, 0x10) = (s32) (M2C_FIELD(childB2, s32 *, 0x10) | 0x20000000 | 0x40);
                    fn_800224DC(childA2, 1);
                    SwitchAnimChannel((void *) (s32) childA2, 0);
                    if ((u8) M2C_FIELD(rec3, u8 *, 3) == 0xA) {
                        SetAnimChannelNodeFlag(M2C_FIELD(rec3, void **, 4), 5, 0);
                        SetAnimChannelNodeFlag(M2C_FIELD(rec3, void **, 8), 5, 1);
                    }
                }
            }
        } else if (M2C_FIELD(ctx, f32 *, 0x484) < lbl_8029C900) {
            void *rec4 = ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0) + 0x14;
            s32 childA3;
            void *childB3;
            M2C_FIELD(ctx, s32 *, 4) = (s32) (flags | 1);
            childA3 = M2C_FIELD(rec4, s32 *, 0x10);
            childB3 = M2C_FIELD(rec4, void **, 0x14);
            if (!(M2C_FIELD(ctx, s32 *, 4) & 1)) {
                fn_8000B680(rec4, childA3, childB3);
                M2C_FIELD(childB3, s32 *, 0x10) = (s32) (M2C_FIELD(childB3, s32 *, 0x10) & 0xDFFFFFBF);
                MaybeSetTargetIdAndFlag(childB3, 0);
                fn_800224DC(childA3, 1);
                if ((u8) M2C_FIELD(rec4, u8 *, 3) == 0xA) {
                    SetAnimChannelNodeFlag(M2C_FIELD(rec4, void **, 4), 5, 1);
                    SetAnimChannelNodeFlag(M2C_FIELD(rec4, void **, 8), 5, 0);
                }
            } else {
                fn_8000B680(rec4, childA3, NULL);
                M2C_FIELD(childB3, s32 *, 0x10) = (s32) (M2C_FIELD(childB3, s32 *, 0x10) | 0x20000000 | 0x40);
                fn_800224DC(childA3, 1);
                SwitchAnimChannel((void *) (s32) childA3, 0);
                if ((u8) M2C_FIELD(rec4, u8 *, 3) == 0xA) {
                    SetAnimChannelNodeFlag(M2C_FIELD(rec4, void **, 4), 5, 0);
                    SetAnimChannelNodeFlag(M2C_FIELD(rec4, void **, 8), 5, 1);
                }
            }
        }
    }

    return -1;
}
}
