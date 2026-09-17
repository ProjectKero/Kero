#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <math.h>
#include "m2c_macros.h"
#include "game/GameSystem.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/ComputeNormalizedXZDelta.h"
#include "game/Vec3NormalizeH.h"
#include "game/BuildRotationMatrices.h"
#include "game/RotatePoint.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/PlayUISound.h"
#include "game/GameHeap.h"
#include "game/fn_800224DC.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/ScaleRecord.h"
#include "game/IsScaleRecordFinished.h"
#include "game/fn_80134D70.h"
#include "game/fn_800BCBF8.h"
#include "game/MaybeSetActorExtraDataFields0x114And0x7E.h"
#include "game/MaybeSetSlotModeFlag.h"
#include "game/fn_8001149C.h"
#include "game/ResolvedCourseHandle.h"
#include "game/fn_80010B8C.h"
#include "game/fn_800114F4.h"
#include "game/fn_80021FE8.h"
#include "game/fn_8002226C.h"
#include "game/fn_80022368.h"
#include "game/fn_800BCD38.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern void MaybeSetTargetIdAndFlag(void *ctx, s32 flag);
extern void fn_800111F4(s32 a, s32 b);

/* Same cross-file extern-mismatch situation game/DispatchAttractModeAimReaction.c's own
 * comment already documents for this address - kept in the 3-arg shape
 * this call site's own ground-truth disasm confirms (actor, anim, flag). */
extern void fn_800BCC38(void *actor, void *anim, s32 flag);
extern void fn_800BCF70(void *actor, void *anim, void *posBuf, s32 rank);
/* This cluster's own already-established 0-arg shape (game/DispatchAttractModeAimReaction.c) -
 * a DIFFERENT, 1-arg shape (`fn_8004F678(void *levelData)`) exists at
 * game/UpdateHoleCompletionMovementState.c, a genuine cross-file mismatch not reconciled here,
 * matching this cluster's own established convention of flagging rather
 * than guessing. */
extern void fn_8004F678(void);
/* game/DispatchAttractModeAimReaction.c's own already-established local override - avoids
 * the fragile bare "hidden f1 forward" idiom this address's real
 * `f32 fn_801405CC(void);` header relies on (see include/game/
 * fn_801405CC.h / include/game/GetReflectionAngle.c) by giving the
 * value an explicit f32 parameter, which the ABI places in f1 anyway. */
extern f32 fn_801405CC(f32 x);
extern const f32 kHalfPi;
/* game/DispatchAttractModeAimReaction.c's own already-established real 6-arg shape for this
 * address (s32 first arg, not the f32-first 6-arg family seen at other
 * call sites) - see that file's own extern comment for the full
 * reconciliation writeup. */
extern void InitRumbleChannelPattern(s32 a, s8 b, f32 c, f32 d, f32 e, f32 f);

extern void *g_levelData;
extern u8 lbl_801693F4[];  /* per-"kind" row table, 0x10-byte stride indexed by rec->3 - same table game/DispatchAttractModeAimReaction.c already established */
extern u16 lbl_801647A4[]; /* real array shape unconfirmed - halfword-indexed by anim->0x74->0x78, same table game/DispatchAttractModeAimReaction.c already established */
extern s32 lbl_8029C068;
extern f32 lbl_8029C8C4; /* 0.1f */
extern f32 lbl_8029C8D8; /* 0.0f, see game/LevelStateUpdate.c's own extern comment */
extern f32 lbl_8029C8DC; /* 1.0f, see game/LevelStateUpdate.c's own extern comment - also the meter's own confirmed max bound (lbl_8029C9AC per include/game/GameState.h) */
extern f32 lbl_8029C8E0; /* 1e-7f, near-zero-magnitude epsilon */
extern f32 lbl_8029C900; /* 2.0f */
extern f32 lbl_8029C92C; /* 0.25f - CONFIRMED real "weak/tripping" power threshold, see this function's own top comment */
extern f32 lbl_8029C930; /* 0.125f */
extern f32 lbl_8029C940; /* 0.98f - CONFIRMED real "powered-up" power threshold (normal costume) */
extern f32 lbl_8029C944; /* 0.95f - CONFIRMED real "powered-up" power threshold (ctx->29C == 8 costume variant) */
extern f32 lbl_8029C948; /* 100.0f */
extern f32 lbl_8029C94C; /* 3.0f */
extern f32 lbl_8029C950; /* 0.05f */
extern f32 lbl_8029C954; /* 7650.0f */
extern f32 lbl_8029C958; /* 1939.0f */
extern f32 lbl_8029C95C; /* 255.0f */
extern f32 lbl_8029C960; /* 768.0f */
extern f32 lbl_8029C964; /* 1108.0f */
extern f32 lbl_8029C968; /* 1.75f */
extern f32 lbl_8029C96C; /* -0.7853982f (-pi/4) */
extern f32 lbl_8029C970; /* 0.017453292f (pi/180) */
extern f32 lbl_8029C974; /* 0.9848077f (cos(10 degrees)) - rotation-worthy-angle dot-product gate */
extern f32 lbl_8029C978; /* 0.0625f */
extern f32 lbl_8029C97C; /* 5.0f */

/**
 * @note Address: 0x8000A10C
 * @note Size: 0xA00
 * @note Match: 85.11%
 *
 * `lbl_80164760+0x14`'s own state 3 - Champion mode's real "SWING" phase,
 * called through the same `LevelSubStateFn` shape as every sibling slot in
 * this table (`(ctx, pad, table, dt)`, see game/LevelStateUpdate.c's own
 * typedef) - `pad`/`table` are genuinely dead here (never touched by the
 * real prologue), but `dt` IS live (`fmr f28, f1` at function entry,
 * consumed later by the trail-fade-in timer in the `arg0->4 & 0x20` block).
 *
 * CONFIRMS THE OUTCOME-RESOLUTION THEORY: on first entry for this
 * sub-state (`ctx->2 == 0`), after snapshotting the target's own `anim`
 * position/orientation block (`anim->38-64`) into `ctx->780-0x7AC` and
 * re-arming the aim-trail render actor (`SetupVec3AddPairedSingle(actor, anim, 0.0f,
 * 1.0f, 0.0f)`, `actor->2F0 = 4`, plus a new `anim->74->0x114 = 0` reset
 * not present in the sibling slot below), the CAPTURED POWER VALUE
 * (`ctx->468`, the same 0.0-1.0 meter `UpdateChampionPowerPhase`/`UpdateSlotModeIntegrator` arm and
 * drive) is resolved into one of 4 outcome "kinds" via real, confirmed
 * disasm-verified thresholds:
 *  - `ctx->4 & 1` set (a full-power/instant-confirm flag from an earlier
 *    state): kind 6, sound event 0x12E, `fn_8002226C`.
 *  - else `ctx->468 < 0.25` (`lbl_8029C92C`): kind 4, sound event 0x12F,
 *    `fn_80021FE8` - THE REAL "TRIPPING/WEAK" OUTCOME the user described.
 *  - else `ctx->300 >= ctx->304` AND `ctx->468 >= 0.98` (`lbl_8029C940`,
 *    or `0.95`/`lbl_8029C944` when `ctx->29C == 8`, a costume-dependent
 *    variant): kind 0, sound event 0x130, `ctx->468` clamped to `1.0`,
 *    `ctx->4 |= 0x100`, `fn_80022368` - THE REAL "POWERED-UP" OUTCOME.
 *  - else (0.25 <= power < threshold, or the `ctx->300`/`ctx->304` gate
 *    fails): kind 2, sound event 0x12E, `fn_80022368` - a real "default/
 *    mid-power" outcome distinct from both extremes.
 * Both `>=` comparisons compile as `fcmpo`+`cror eq,gt,eq` (the same
 * combined-condition-bits idiom this project has hit many times before,
 * cross-checked directly against disasm at 0x8000A2E8/0x8000A2F4 - NOT
 * the `==` m2c's own raw output renders them as). Each kind forwards the
 * per-child "target lock" state (`fn_8002226C`/`fn_80021FE8`/
 * `fn_80022368`), looks up a per-kind sound-event id from the SAME
 * `lbl_801693F4` row table `DispatchAttractModeAimReaction` uses, and calls
 * `MaybeSetActorExtraDataFields0x114And0x7E`/`MaybeInvokeMarkerCallbackB`.
 * Every `MaybeInvokeMarkerCallbackB` call in this function passes a real
 * 3rd argument (100.0f, confirmed via ground-truth disasm at each call
 * site) - see game/InvokeMarkerCallbackA.c for why this is a real,
 * threaded parameter and not dead/garbage despite the callee's own
 * transparent-forwarding body.
 *
 * Every subsequent frame recomputes the target's own on-screen distance
 * (`ComputeDistance3D` against a hand-transcribed paired-single delta of
 * `ctx->2DC/2E0/2E4/2E8` vs `anim->38/3C/40/44` - the SAME idiom and SAME
 * field offsets as game/DispatchAttractModeAimReaction.c's own identical block) into the
 * active player's own `+0x80` field, then runs the SAME per-`ctx->4`-bit
 * state machine as that sibling (trail-sound-armed 0x20 bit incl. a
 * `fn_80134D70` hit-reaction cue and a NEW inline `g_levelData`-relative
 * `+0x9A` u16 hit-counter increment/clamp this slot has that the sibling
 * doesn't - it calls `AddPlayerSlotCounterDelta` there instead, a genuine
 * per-mode difference, not an error; animation-range 0x200 bit; 0x80000000
 * bit; 0x400/shake-ease 0x02000000 bit gated by a real `fabsf()` compile
 * m2c can't decode, `ps_abs`).
 *
 * The 31-way switch on `anim->74->7A` (jump table `jumptable_80164908`,
 * game/sweep_data/sweep_data_80164714.c) is - case-grouping, target
 * offsets, and callees - a byte-for-byte structural TWIN of
 * game/DispatchAttractModeAimReaction.c's own internal switch (same 5-way group at
 * `0x858`/cases 8,10,20,21,25; same 4-way group at `0x8E0`/cases
 * 14-17; same 2-way group at `0x83C`/cases 19,24; same case-1/6/13/30/
 * 0+4 shapes) - strong independent confirmation this per-target-"kind"
 * flight/landing-reaction dispatch is a SHARED mechanism between Champion
 * and Attract Mode's own per-turn clusters, not two coincidentally-similar
 * functions. One real, confirmed structural difference from the sibling:
 * case 6's rotation block gates on a NEW near-zero-delta-magnitude check
 * (`ComputeNormalizedXZDelta`'s own real-but-`void`-declared `f1` side
 * return, captured via a targeted 2-instruction asm island rather than
 * the sibling's always-full dot-product path) - when `actor` is already
 * essentially coincident with `anim`'s own position, this slot snaps
 * `actor` forward along `anim`'s own facing direction instead of
 * attempting a degenerate (near-zero-axis) rotation; case 14-17 also sets
 * an extra `0x20000000|0x40` flag pair on up to 4 related record pointers
 * (`rec->4`/`rec->8`/`rec->C`/`rec->14`'s own `+0x10` field) the sibling's
 * analogous case does not touch - both differences cross-checked directly
 * against ground-truth disasm, not guessed.
 *
 * Confirmed via m2c (build/GKREB2/asm/auto_01_800086E4_text.s, run
 * together with the jump table's own object,
 * build/GKREB2/asm/game/sweep_data/sweep_data_80164714.s, to resolve the
 * `bctr` jump-table cross-object reference) plus full ground-truth disasm
 * cross-check of every M2C_ERROR spot (both `cror` combines, 1 fabsf gate,
 * 3 paired-single delta/ComputeDistance3D-shaped islands, the dot-product
 * fold, the cross-product axis block) and every callee whose real arg
 * count/type disagreed with m2c's own guess, cross-checked against this
 * project's own already-confirmed headers where one existed (10+ real
 * call-argument fixes total). `ctx`/`rec`/`anim`/`actor`'s own real struct
 * shapes kept as raw M2C_FIELD offset casts, not independently confirmed -
 * matching this cluster's own established convention. NonMatching first
 * pass - not chased to byte parity given the size of this function, per
 * this project's own established convention for this dispatch-table
 * cluster. UPDATED 2026-09-10: fixed a real `lbl_80262718` extern-type
 * bug (stray `void *` instead of the real `u8[0x3C0]` array), same bug
 * found and fixed across 5 files this pass - see
 * game/MaybeUpdateCourseSelectHintSubmenu.c for the full writeup. 84.13%
 * -> 84.61% fuzzy; not chased further.
 */
s32 UpdateChampionSwingPhase(void *ctx_, PadSlot *pad, void *table, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    void *actor = g_actorManager->primaryWidget;
    void *rec = ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0) + 0x14;
    void *anim = M2C_FIELD(rec, void **, 0x10);
    void *child1 = M2C_FIELD(rec, void **, 0x4);
    void *childB = M2C_FIELD(rec, void **, 0x14);

    if ((u8) M2C_FIELD(ctx, u8 *, 2) == 0) {
        s32 kind;
        u16 soundEvent;

        M2C_FIELD(ctx, s32 *, 0x780) = (s32) M2C_FIELD(anim, s32 *, 0x38);
        M2C_FIELD(ctx, s32 *, 0x784) = (s32) M2C_FIELD(anim, s32 *, 0x3C);
        M2C_FIELD(ctx, s32 *, 0x788) = (s32) M2C_FIELD(anim, s32 *, 0x40);
        M2C_FIELD(ctx, s32 *, 0x78C) = (s32) M2C_FIELD(anim, s32 *, 0x44);
        M2C_FIELD(ctx, s32 *, 0x790) = (s32) M2C_FIELD(anim, s32 *, 0x48);
        M2C_FIELD(ctx, s32 *, 0x794) = (s32) M2C_FIELD(anim, s32 *, 0x4C);
        M2C_FIELD(ctx, s32 *, 0x798) = (s32) M2C_FIELD(anim, s32 *, 0x50);
        M2C_FIELD(ctx, s32 *, 0x79C) = (s32) M2C_FIELD(anim, s32 *, 0x54);
        M2C_FIELD(ctx, s32 *, 0x7A0) = (s32) M2C_FIELD(anim, s32 *, 0x58);
        /* Real disasm shows a plain lwz/stw here, not lfs/stfs, matching
         * game/DispatchAttractModeAimReaction.c's own identical snapshot block. */
        M2C_FIELD(ctx, s32 *, 0x7A4) = (s32) M2C_FIELD(anim, s32 *, 0x5C);
        M2C_FIELD(ctx, s32 *, 0x7A8) = (s32) M2C_FIELD(anim, s32 *, 0x60);
        M2C_FIELD(ctx, s32 *, 0x7AC) = (s32) M2C_FIELD(anim, s32 *, 0x64);

        /* NOT present in game/DispatchAttractModeAimReaction.c's own analogous block - a
         * real, confirmed extra reset on this slot only. */
        M2C_FIELD(M2C_FIELD(anim, void **, 0x74), u16 *, 0x114) = 0;

        SetupVec3AddPairedSingle(actor, anim, lbl_8029C8D8, lbl_8029C8DC, lbl_8029C8D8);
        M2C_FIELD(actor, u8 *, 0x2F0) = 4U;

        if (M2C_FIELD(ctx, s32 *, 4) & 1) {
            fn_800111F4(M2C_FIELD(rec, s32 *, 4), 5);
            if ((u32) M2C_FIELD(rec, u32 *, 8) != 0U) {
                fn_800111F4((s32) M2C_FIELD(rec, u32 *, 8), 5);
            }
            if ((u32) M2C_FIELD(rec, u32 *, 0xC) != 0U) {
                fn_800111F4((s32) M2C_FIELD(rec, u32 *, 0xC), 5);
            }
            kind = 6;
            fn_8002226C(anim, ctx + 0x300, ctx + 0x460);
            soundEvent = 0x12E;
        } else if (M2C_FIELD(ctx, f32 *, 0x468) < lbl_8029C92C) {
            /* THE REAL "TRIPPING/WEAK" POWER THRESHOLD: power < 0.25. */
            M2C_FIELD(ctx, s32 *, 4) |= 0x80;
            fn_800111F4(M2C_FIELD(rec, s32 *, 4), 4);
            if ((u32) M2C_FIELD(rec, u32 *, 8) != 0U) {
                fn_800111F4((s32) M2C_FIELD(rec, u32 *, 8), 4);
            }
            if ((u32) M2C_FIELD(rec, u32 *, 0xC) != 0U) {
                fn_800111F4((s32) M2C_FIELD(rec, u32 *, 0xC), 4);
            }
            kind = 4;
            fn_80021FE8(anim, ctx + 0x300);
            soundEvent = 0x12F;
        } else {
            f32 threshold = lbl_8029C940;
            if ((s32) M2C_FIELD(ctx, s32 *, 0x29C) == 8) {
                threshold = lbl_8029C944;
            }

            /* Real `>=` comparisons - both compile as `fcmpo`+
             * `cror eq,gt,eq` (confirmed at 0x8000A2E8/0x8000A2F4), m2c's
             * own raw output mis-renders this combined-bits idiom as
             * `==`. */
            if ((M2C_FIELD(ctx, f32 *, 0x300) >= M2C_FIELD(ctx, f32 *, 0x304)) &&
                (M2C_FIELD(ctx, f32 *, 0x468) >= threshold)) {
                /* THE REAL "POWERED-UP" POWER THRESHOLD: power >= 0.98
                 * (or >= 0.95 for the ctx->29C == 8 costume variant). */
                M2C_FIELD(ctx, f32 *, 0x468) = (f32) lbl_8029C8DC;
                M2C_FIELD(ctx, s32 *, 4) |= 0x100;
                fn_800111F4(M2C_FIELD(rec, s32 *, 4), 3);
                if ((u32) M2C_FIELD(rec, u32 *, 8) != 0U) {
                    fn_800111F4((s32) M2C_FIELD(rec, u32 *, 8), 3);
                }
                if ((u32) M2C_FIELD(rec, u32 *, 0xC) != 0U) {
                    fn_800111F4((s32) M2C_FIELD(rec, u32 *, 0xC), 3);
                }
                kind = 0;
                soundEvent = 0x130;
            } else {
                fn_800111F4(M2C_FIELD(rec, s32 *, 4), 2);
                if ((u32) M2C_FIELD(rec, u32 *, 8) != 0U) {
                    fn_800111F4((s32) M2C_FIELD(rec, u32 *, 8), 2);
                }
                if ((u32) M2C_FIELD(rec, u32 *, 0xC) != 0U) {
                    fn_800111F4((s32) M2C_FIELD(rec, u32 *, 0xC), 2);
                }
                kind = 2;
                soundEvent = 0x12E;
            }
            fn_80022368(anim, ctx + 0x300, ctx + 0x460);
        }

        {
            u8 *row = (u8 *) lbl_801693F4 + (M2C_FIELD(rec, u8 *, 3) * 0x10);
            s32 kindOff = kind * 2;
            MaybeSetActorExtraDataFields0x114And0x7E(child1, *(s16 *) (row + kindOff), (s8) * (s16 *) (row + kindOff + 2));
        }
        MaybeInvokeMarkerCallbackB(soundEvent, (u8 *) child1 + 0x38, 100.0f);
        M2C_FIELD(ctx, s32 *, 4) &= 0xFFFFFFE3;
        M2C_FIELD(ctx, s8 *, 0x779) = 0;
        M2C_FIELD(ctx, u8 *, 2) = (u8) (M2C_FIELD(ctx, u8 *, 2) + 1);
    }

    {
        /* Real Gekko paired-single delta subtract, hand-transcribed from
         * disasm (m2c cannot decode psq_l/ps_sub) - the SAME 4-float
         * delta idiom, SAME field offsets, as game/DispatchAttractModeAimReaction.c's own
         * identical block. */
        f32 delta[4];
        register f32 ps_a0, ps_a1, ps_b0, ps_b1;
        register f32 *pA = (f32 *) (ctx + 0x2DC);
        register f32 *pB = (f32 *) ((u8 *) anim + 0x38);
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
        *(f32 *) (ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0) + 0x80) = ComputeDistance3D(delta);
    }

    if (M2C_FIELD(ctx, s32 *, 4) & 0x20) {
        if ((u8) M2C_FIELD(ctx, u8 *, 0x778) != 3) {
            M2C_FIELD(ctx, u8 *, 0x778) = 3U;
            M2C_FIELD(ctx, f32 *, 0x8608) = (f32) lbl_8029C8D8;
            MaybePlayUISound(0x13C);
            if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                fn_80134D70((s32) g_actorManager->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 9, 0);
            }
        }
        if (((u8) M2C_FIELD(M2C_FIELD(anim, void **, 0x74), u8 *, 0x7A) != 6) &&
            (((M2C_FIELD(ctx, f32 *, 0x8608) = (f32) (M2C_FIELD(ctx, f32 *, 0x8608) + dt)), (M2C_FIELD(ctx, f32 *, 0x8608) > lbl_8029C94C)) ||
             (IsScaleRecordFinished(M2C_FIELD(ctx, ScaleRecord **, 0x85F4)) != 0))) {
            fn_8004F678();
            return 4;
        }
    }

    if (M2C_FIELD(ctx, s32 *, 4) & 0x200) {
        u8 animState = M2C_FIELD(M2C_FIELD(anim, void **, 0x74), u8 *, 0x7A);
        if (!((s32) animState < 4 || ((s32) animState >= 5 && (s32) animState < 7))) {
            M2C_FIELD(ctx, s32 *, 4) &= 0xFFFFFDFF;
        }
    }

    {
        s32 flags = M2C_FIELD(ctx, s32 *, 4);
        if ((flags & 0x80000000) && ((s32) M2C_FIELD(anim, s8 *, 0x47D) == 0)) {
            M2C_FIELD(ctx, s32 *, 4) = (s32) (flags & 0x7FFFFFFF);
        }
    }

    {
        s32 flags = M2C_FIELD(ctx, s32 *, 4);
        if (!(flags & 0x400)) {
            if ((flags & 0x02000000) && ((u8) M2C_FIELD(M2C_FIELD(anim, void **, 0x74), u8 *, 0x7A) != 0x1E)) {
                f32 prev = M2C_FIELD(actor, f32 *, 0x33C);
                /* Real fabsf() gate - m2c cannot decode `ps_abs`, its raw
                 * output rendered this as a plain (wrong) `>` comparison
                 * missing the absolute value entirely. */
                f32 diff = M2C_FIELD(ctx, f32 *, 0x8614) - prev;
                if (fabsf(diff) > lbl_8029C950) {
                    M2C_FIELD(actor, f32 *, 0x33C) = (f32) ((lbl_8029C930 * diff) + prev);
                } else {
                    M2C_FIELD(ctx, s32 *, 4) &= 0xFDFFFFFF;
                }
            }

            {
                u8 animState = M2C_FIELD(M2C_FIELD(anim, void **, 0x74), u8 *, 0x7A);
                switch (animState) {
                case 1:
                    if (fn_80010B8C(child1) == 1) {
                        M2C_FIELD(ctx, void **, 0x7B0) = GameHeapAlloc(0x1000U);
                        M2C_FIELD(ctx, u8 *, 0x802) = 0;
                        M2C_FIELD(ctx, u8 *, 0x800) = 0;
                        M2C_FIELD(ctx, void **, 0x294) = anim;
                        MaybeSetTargetIdAndFlag(childB, 1);
                        if (M2C_FIELD(ctx, s32 *, 4) & 1) {
                            fn_800224DC((s32) anim, 3);
                            MaybeInvokeMarkerCallbackB(0x144U, (u8 *) childB + 0x38, 100.0f);
                            if ((s8) M2C_FIELD(rec, s8 *, 0x7D) >= 0) {
                                InitRumbleChannelPattern(lbl_8029C068, (s8) M2C_FIELD(rec, s8 *, 0x7D), lbl_8029C954, lbl_8029C958, lbl_8029C95C, lbl_8029C8D8);
                            }
                        } else {
                            fn_800224DC((s32) anim, 2);
                            MaybeInvokeMarkerCallbackB(lbl_801647A4[M2C_FIELD(M2C_FIELD(anim, void **, 0x74), u16 *, 0x78)], (u8 *) childB + 0x38, 100.0f);
                            if ((s8) M2C_FIELD(rec, s8 *, 0x7D) >= 0) {
                                s32 flags2 = M2C_FIELD(ctx, s32 *, 4);
                                if (flags2 & 0x80) {
                                    InitRumbleChannelPattern(lbl_8029C068, (s8) M2C_FIELD(rec, s8 *, 0x7D), lbl_8029C954, lbl_8029C958, lbl_8029C95C, lbl_8029C8D8);
                                } else if (flags2 & 0x100) {
                                    InitRumbleChannelPattern(lbl_8029C068, (s8) M2C_FIELD(rec, s8 *, 0x7D), lbl_8029C954, lbl_8029C960, lbl_8029C95C, lbl_8029C8D8);
                                } else {
                                    InitRumbleChannelPattern(lbl_8029C068, (s8) M2C_FIELD(rec, s8 *, 0x7D), lbl_8029C954, lbl_8029C964, lbl_8029C95C, lbl_8029C8D8);
                                }
                            }
                        }
                        MaybeSetSlotModeFlag(ctx + 0x460, 0);
                    }
                    return -1;

                case 6:
                    if ((u8) M2C_FIELD(actor, u8 *, 0x2F0) != 1) {
                        fn_800BCC38(actor, anim, 1);
                    } else {
                        s32 flags3 = M2C_FIELD(ctx, s32 *, 4);
                        if (flags3 & 0x20) {
                            if ((u8) M2C_FIELD(ctx, u8 *, 0x778) != 3) {
                                M2C_FIELD(ctx, u8 *, 0x778) = 3U;
                                {
                                    /* Real disasm re-reads `g_levelData`
                                     * fresh from its own global (rather
                                     * than reusing `ctx`, even though
                                     * `ctx == g_levelData` at runtime -
                                     * see game/LevelStateUpdate.c) to
                                     * increment/clamp a per-active-slot
                                     * u16 hit counter at +0x9A. NOT the
                                     * same as game/DispatchAttractModeAimReaction.c's own
                                     * analogous `AddPlayerSlotCounterDelta
                                     * (1, 1)` call - a genuine per-mode
                                     * difference. */
                                    u8 *slot = (u8 *) g_levelData + (M2C_FIELD((void *) g_levelData, u8 *, 0xE) * 0xA0) + 0x14;
                                    s32 hitCount = (s32) M2C_FIELD(slot, s16 *, 0x9A) + 1;
                                    if (hitCount <= 0xFFFF) {
                                        M2C_FIELD(slot, u16 *, 0x9A) = (u16) hitCount;
                                    }
                                }
                                MaybePlayUISound(0x13C);
                            }
                        } else {
                            if (!(flags3 & 0x200)) {
                                M2C_FIELD(ctx, s32 *, 4) = (s32) (flags3 | 0x200);
                                M2C_FIELD(ctx, f32 *, 0x8610) = (f32) lbl_8029C8D8;
                            } else {
                                f32 t = M2C_FIELD(ctx, f32 *, 0x8610);
                                if (t < lbl_8029C8DC) {
                                    t = (lbl_8029C900 * dt) + t;
                                    if (t > lbl_8029C8DC) {
                                        t = lbl_8029C8DC;
                                    }
                                    M2C_FIELD(ctx, f32 *, 0x8610) = t;
                                }
                            }
                            {
                                f32 trailFade1 = M2C_FIELD(actor, f32 *, 0x33C);
                                if (trailFade1 > lbl_8029C968) {
                                    M2C_FIELD(actor, f32 *, 0x33C) = (f32) (trailFade1 - lbl_8029C8C4);
                                }
                            }
                            {
                                f32 trailFade2 = M2C_FIELD(actor, f32 *, 0x334);
                                if (trailFade2 > lbl_8029C96C) {
                                    M2C_FIELD(actor, f32 *, 0x334) = (f32) (trailFade2 - lbl_8029C970);
                                }
                            }

                            {
                                /* Real 3D delta/normalize (dot-product
                                 * gate) then, if still within a rotation-
                                 * worthy angle, a real axis-angle rotation
                                 * of `actor` around `anim`'s own origin -
                                 * the SAME shape as game/DispatchAttractModeAimReaction.c's
                                 * own analogous block, but gated FIRST by
                                 * a near-zero-delta-magnitude check not
                                 * present there (see this file's own top
                                 * comment). Hand-transcribed from disasm
                                 * (m2c cannot decode any of the ps_*
                                 * instructions below). */
                                f32 delta[3];
                                f32 dir[3];
                                register f32 mag;

                                dir[0] = M2C_FIELD(anim, f32 *, 0x5C);
                                dir[1] = lbl_8029C8D8;
                                dir[2] = M2C_FIELD(anim, f32 *, 0x64);
                                fn_80140E6C(dir);

                                /* ComputeNormalizedXZDelta is genuinely
                                 * `void`-returning (see its own header/
                                 * body), but retail's caller here reads
                                 * its last-computed magnitude straight out
                                 * of f1 immediately afterward - a real ABI
                                 * side-channel, not an m2c artifact
                                 * (confirmed at 0x8000A840-0x8000A848).
                                 * Captured via a targeted 2-instruction asm
                                 * island rather than a fabricated non-void
                                 * return type. */
                                ComputeNormalizedXZDelta(delta, (u8 *) anim + 0x38, actor);
#ifdef __MWERKS__ // clang-format off
                                ASM {
                                    fmr mag, f1
                                }
#endif // clang-format on

                                if (mag <= lbl_8029C8E0) {
                                    /* Near-zero delta magnitude (actor
                                     * already essentially coincident with
                                     * anim's own position) - snap actor
                                     * forward along anim's own normalized
                                     * facing direction instead of
                                     * attempting a degenerate rotation. */
                                    register f32 ps_c0, ps_c1, ps_d0, ps_d1;
                                    register f32 *pC = dir;
                                    register f32 *pD = (f32 *) ((u8 *) anim + 0x38);
                                    register f32 *pOut = (f32 *) actor;
#ifdef __MWERKS__ // clang-format off
                                    ASM {
                                        psq_l    ps_c0, 0(pC), 0, 0
                                        psq_l    ps_d0, 0(pD), 0, 0
                                        psq_l    ps_c1, 8(pC), 1, 0
                                        psq_l    ps_d1, 8(pD), 1, 0
                                        ps_add   ps_c0, ps_c0, ps_d0
                                        ps_add   ps_c1, ps_c1, ps_d1
                                        psq_st   ps_c0, 0(pOut), 0, 0
                                        psq_st   ps_c1, 8(pOut), 1, 0
                                    }
#endif // clang-format on
                                } else {
                                    register f32 ps_dot, ps_madd, ps_mulXY, ps_single;
                                    register f32 *pDir = dir;
                                    register f32 *pDelta = delta;
                                    f32 dot;

                                    /* Real 3D dot product via the shared
                                     * paired-single "horizontal dot-fold"
                                     * idiom (see include/game/PSMathAsm.h)
                                     * - not using the shared macro directly
                                     * since retail interleaves an unrelated
                                     * load between the mul and madd here,
                                     * the same documented class as that
                                     * header's other non-adjacent call
                                     * sites. */
#ifdef __MWERKS__ // clang-format off
                                    ASM {
                                        psq_l    ps_mulXY, 0(pDir), 0, 0
                                        psq_l    ps_dot, 0(pDelta), 0, 0
                                        psq_l    ps_madd, 0x8(pDelta), 1, 0
                                        ps_mul   ps_dot, ps_dot, ps_mulXY
                                        psq_l    ps_single, 0x8(pDir), 1, 0
                                        ps_madd  ps_madd, ps_madd, ps_single, ps_dot
                                        ps_sum0  ps_dot, ps_madd, ps_dot, ps_dot
                                    }
#endif // clang-format on
                                    dot = ps_dot;

                                    if (dot < lbl_8029C974) {
                                        /* Real 3D cross product `axis =
                                         * cross(delta, dir)`, stored back
                                         * into `delta`, hand-transcribed
                                         * VERBATIM as inline asm - the SAME
                                         * swizzle chain as
                                         * game/DispatchAttractModeAimReaction.c's own
                                         * identical cross-product block. */
                                        register f32 ps_dirXY, ps_dirSwap, ps_deltaXY, ps_deltaZ, ps_dirZ, ps_mA, ps_mB, ps_axisX, ps_axisYZ;
#ifdef __MWERKS__ // clang-format off
                                        ASM {
                                            psq_l      ps_dirXY, 0(pDir), 0, 0
                                            lfs        ps_deltaZ, 0x8(pDelta)
                                            ps_merge10 ps_dirSwap, ps_dirXY, ps_dirXY
                                            psq_l      ps_deltaXY, 0(pDelta), 0, 0
                                            ps_mul     ps_mA, ps_dirXY, ps_deltaZ
                                            lfs        ps_dirZ, 0x8(pDir)
                                            ps_muls0   ps_mB, ps_dirXY, ps_deltaXY
                                            ps_msub    ps_mA, ps_deltaXY, ps_dirZ, ps_mA
                                            ps_msub    ps_axisYZ, ps_deltaXY, ps_dirSwap, ps_mB
                                            ps_merge11 ps_axisX, ps_mA, ps_mA
                                            ps_merge01 ps_axisYZ, ps_mA, ps_axisYZ
                                            psq_st     ps_axisX, 0(pDelta), 1, 0
                                            ps_neg     ps_axisYZ, ps_axisYZ
                                            psq_st     ps_axisYZ, 0x4(pDelta), 0, 0
                                        }
#endif // clang-format on

                                        fn_80140E6C(delta);
                                        {
                                            Mtx44 rotMtx;
                                            AxisAngleToMtx44(rotMtx, delta, (kHalfPi - fn_801405CC(dot)) * lbl_8029C978);

                                            {
                                                /* Real Gekko paired-single
                                                 * delta subtract feeding
                                                 * RotatePoint, then a
                                                 * matching add writing the
                                                 * rotated offset back onto
                                                 * `actor`'s own position -
                                                 * same 4-float delta idiom
                                                 * as this file's own
                                                 * ComputeDistance3D block
                                                 * above. */
                                                f32 rotDelta[4];
                                                register f32 ps_e0, ps_e1, ps_f0, ps_f1;
                                                register f32 *pE = (f32 *) actor;
                                                register f32 *pF = (f32 *) ((u8 *) anim + 0x38);
                                                register f32 *pOut = rotDelta;
#ifdef __MWERKS__ // clang-format off
                                                ASM {
                                                    psq_l    ps_e0, 0(pE), 0, 0
                                                    psq_l    ps_f0, 0(pF), 0, 0
                                                    psq_l    ps_e1, 8(pE), 1, 0
                                                    psq_l    ps_f1, 8(pF), 1, 0
                                                    ps_sub   ps_e0, ps_e0, ps_f0
                                                    ps_sub   ps_e1, ps_e1, ps_f1
                                                    psq_st   ps_e0, 0(pOut), 0, 0
                                                    psq_st   ps_e1, 8(pOut), 1, 0
                                                }
#endif // clang-format on
                                                RotatePoint(rotDelta, rotDelta, rotMtx);
                                                {
                                                    register f32 ps_g0, ps_g1, ps_h0, ps_h1;
                                                    register f32 *pG = (f32 *) ((u8 *) anim + 0x38);
                                                    register f32 *pH = rotDelta;
                                                    register f32 *pOut2 = (f32 *) actor;
#ifdef __MWERKS__ // clang-format off
                                                    ASM {
                                                        psq_l    ps_g0, 0(pG), 0, 0
                                                        psq_l    ps_h0, 0(pH), 0, 0
                                                        psq_l    ps_g1, 8(pG), 1, 0
                                                        psq_l    ps_h1, 8(pH), 1, 0
                                                        ps_add   ps_g0, ps_g0, ps_h0
                                                        ps_add   ps_g1, ps_g1, ps_h1
                                                        psq_st   ps_g0, 0(pOut2), 0, 0
                                                        psq_st   ps_g1, 8(pOut2), 1, 0
                                                    }
#endif // clang-format on
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    return -1;

                case 19:
                case 24:
                    if ((u8) M2C_FIELD(actor, u8 *, 0x2F0) != 0x11) {
                        fn_800BCBF8((s32) actor, (s32) anim);
                    }
                    return -1;

                case 8:
                case 10:
                case 20:
                case 21:
                case 25: {
                    s32 flags4 = M2C_FIELD(ctx, s32 *, 4);
                    if (!(flags4 & 4)) {
                        M2C_FIELD(ctx, s32 *, 4) = (s32) (flags4 | 4);
                        fn_800BCC38(actor, anim, 1);
                    }
                    return -1;
                }

                case 13: {
                    s32 flags5 = M2C_FIELD(ctx, s32 *, 4);
                    if (!(flags5 & 0x10)) {
                        f32 pos[3];
                        s32 rank;
                        pos[0] = M2C_FIELD(anim, f32 *, 0x38);
                        pos[1] = M2C_FIELD(anim, f32 *, 0x3C);
                        pos[2] = M2C_FIELD(anim, f32 *, 0x40);
                        M2C_FIELD(ctx, s32 *, 4) = (s32) (flags5 | 0x10);
                        rank = fn_8001149C(anim, 0x14);
                        if (rank > 0) {
                            fn_800114F4(anim, rank);
                            fn_800BCF70(actor, anim, pos, -1);
                        }
                    }
                    return -1;
                }

                case 14:
                case 15:
                case 16:
                case 17: {
                    s32 flags6 = M2C_FIELD(ctx, s32 *, 4);
                    if (!(flags6 & 8)) {
                        M2C_FIELD(ctx, s32 *, 4) = (s32) ((flags6 & 0xFFFFFFFB) | 8);
                        fn_800BCD38(actor, anim);
                        /* NOT present in game/DispatchAttractModeAimReaction.c's own
                         * analogous case - a real, confirmed extra flag
                         * pair set on up to 4 related record pointers'
                         * own `+0x10` field. */
                        M2C_FIELD(child1, s32 *, 0x10) |= 0x20000000 | 0x40;
                        M2C_FIELD(childB, s32 *, 0x10) |= 0x20000000 | 0x40;
                        if (M2C_FIELD(rec, void **, 8) != NULL) {
                            M2C_FIELD(M2C_FIELD(rec, void **, 8), s32 *, 0x10) |= 0x20000000 | 0x40;
                        }
                        if (M2C_FIELD(rec, void **, 0xC) != NULL) {
                            M2C_FIELD(M2C_FIELD(rec, void **, 0xC), s32 *, 0x10) |= 0x20000000 | 0x40;
                        }
                    }
                    return -1;
                }

                case 30:
                    if ((u8) M2C_FIELD(actor, u8 *, 0x2F0) != 1) {
                        fn_800BCC38(actor, anim, 1);
                    }
                    {
                        s32 flags7 = M2C_FIELD(ctx, s32 *, 4);
                        if (!(flags7 & 0x02000000)) {
                            M2C_FIELD(ctx, s32 *, 4) = (s32) (flags7 | 0x02000000);
                            M2C_FIELD(ctx, f32 *, 0x8614) = (f32) M2C_FIELD(actor, f32 *, 0x33C);
                        }
                    }
                    {
                        f32 shakeAngle = M2C_FIELD(actor, f32 *, 0x33C);
                        if (shakeAngle < lbl_8029C97C) {
                            M2C_FIELD(actor, f32 *, 0x33C) = (f32) (shakeAngle + lbl_8029C8C4);
                        }
                    }
                    return -1;

                case 0:
                case 4:
                    return 4;
                }
            }
        }
    }

    return -1;
}
