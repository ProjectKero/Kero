#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <math.h>
#include "m2c_macros.h"
#include "game/GameSystem.h"
#include "game/GameHeap.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/ComputeNormalizedXZDelta.h"
#include "game/Vec3NormalizeH.h"
#include "game/SinCosPoly.h"
#include "game/BuildRotationMatrices.h"
#include "game/RotatePoint.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/PlayUISound.h"
#include "game/fn_800224DC.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/ScaleRecord.h"
#include "game/IsScaleRecordFinished.h"
#include "game/fn_80134D70.h"
#include "game/fn_800BCBF8.h"
#include "game/AddPlayerSlotCounterDelta.h"
#include "game/MaybeSetActorExtraDataFields0x114And0x7E.h"
#include "game/MaybeSetSlotModeFlag.h"
#include "game/fn_8001149C.h"
#include "game/fn_80010B8C.h"
#include "game/fn_800114F4.h"
#include "game/fn_80021FE8.h"
#include "game/fn_8002226C.h"
#include "game/fn_80022368.h"
#include "game/fn_800BCD38.h"
#include "game/ResolvedCourseHandle.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern void MaybeSetTargetIdAndFlag(void *ctx, s32 flag);
extern void fn_800111F4(s32 a, s32 b);

/* 3 call sites in this function all agree on this shape (void* actor,
 * void* anim, s32 flag) - confirmed via THIS file's own ground-truth
 * disasm at every call site. Note: game/UpdateGroundProbeMovementState.c declares a
 * DIFFERENT extern for the same address, `(s32 a, void *actor,
 * s32 zero)` - a genuine unresolved cross-file extern mismatch (same
 * class as game/UpdateAttractModeDialogPhase.c's own documented fn_800BC6D0 case), not
 * reconciled here, flagged honestly rather than guessed. */
extern void fn_800BCC38(void *actor, void *anim, s32 flag);
extern void fn_800BCF70(void *actor, void *anim, void *posBuf, s32 rank);
extern void fn_8004F678(void);
/* 2 real declared shapes exist elsewhere for this address:
 * game/UpdateHoleCompletionMovementState.c's own `(s32 a, f32 b, f32 c, f32 d, f32 e)` (no s8,
 * 5 args) vs game/UpdateYWindowMovementState.c/game/UpdateYBlendMovementState.c/game/UpdateCorridorFollowMovementState.c's
 * own `(f32 a, s8 b, f32 c, f32 d, f32 e, f32 f)` (6 args, f32 first).
 * THIS file's own 2 call sites both load the 1st arg via `lwz` (a GPR,
 * integer load) from `lbl_8029C068` - itself declared `extern s32` in
 * every sibling of this cluster - so the real shape at THIS call site is
 * closer to the 6-arg family's ARGUMENT COUNT but with an s32 (not f32)
 * first parameter; not reconciled against either existing declaration,
 * flagged honestly per this cluster's own established convention. */
extern void InitRumbleChannelPattern(s32 a, s8 b, f32 c, f32 d, f32 e, f32 f);
/* fn_801405A4 (game/GetReflectionAngle.c) is `kHalfPi - fn_801405CC(x)` -
 * see game/OpDispatchLevelDataField.c's own established writeup for the
 * exact mechanism and why calling fn_801405CC directly with an explicit
 * `dot` argument is preferred over retail's own fragile "hidden f1
 * forward" bare fn_801405A4() idiom (real ground-truth disasm at THIS
 * call site confirms it's the same idiom - `fmr f1, f28` right before the
 * call, no other register carries `dot` across it). */
extern f32 fn_801405CC(f32 x);
extern const f32 kHalfPi;

extern f32 kRoundDataField0x3CZero; /* 0.0f, see game/LevelStateStrokePlay.c's own extern comment */
extern u8 lbl_801693F4[];  /* per-"kind" row table, 0x10-byte stride indexed by rec->3, real shape unconfirmed */
extern u16 lbl_801647A4[]; /* real array shape unconfirmed - halfword-indexed by anim->0x74->0x78 */
extern s32 lbl_8029C068;
extern f32 lbl_8029E9FC;
extern f32 lbl_8029E9D8;
extern f32 lbl_8029E9F4;
extern f32 lbl_8029E9E4;
extern f32 lbl_8029EA10;
extern f32 lbl_8029EA18;
extern f32 lbl_8029EA38;
extern f32 lbl_8029EA3C;
extern f32 lbl_8029EA40;
extern f32 lbl_8029EA44;
extern f32 lbl_8029EA48;
extern f32 lbl_8029EA4C;
extern f32 lbl_8029EA50;
extern f32 lbl_8029EA54;
extern f32 lbl_8029EA58;
extern f32 lbl_8029EA5C;
extern f32 lbl_8029EA60;
extern f32 lbl_8029EA64;
extern f32 lbl_8029EA68;
extern f32 lbl_8029EA6C;

/**
 * @note Address: 0x80095BFC
 * @note Size: 0x944
 * @note Match: 82.6%
 *
 * `lbl_8016E77C[3]` - Attract Mode's own dispatch-table slot 3, called as
 * `(ctx, pad, dt)` like every sibling entry (`pad` unused, matching
 * game/UpdateAttractModeRetryPhase.c's own dead-2nd-arg shape - real prologue confirms r4
 * is never touched). By far the largest of this table's remaining entries,
 * and structurally different from every other slot: it hosts its OWN
 * internal 31-entry (0-30) jump table (`jumptable_8016E7D0`, already a
 * landed data object in game/sweep_data/sweep_data_8016A5F8.c) dispatching
 * on the CURRENTLY-THROWN target's own animation-state byte
 * (`anim->0x74->0x7A`) - i.e. this is the per-frame "flight/landing
 * reaction" step for whichever actor is being aimed/thrown at, not a
 * generic UI sub-state. Every one of the jump table's 31 real target
 * offsets was independently cross-checked against this file's own
 * `switch` case-label placement (including all 5 cases sharing one target,
 * `0x7F4`, and the 4 cases sharing `0x87C`) before trusting it - a
 * completely clean match, further confirming both the table and this
 * function's own control-flow reconstruction.
 *
 * On first entry for this sub-state (`ctx->2 == 0`): snapshots the active
 * target's own `anim` record fields (0x38-0x64, a position/orientation
 * block) into `ctx->780-0x7AC`, re-arms the aim-trail render actor
 * (`SetupVec3AddPairedSingle`, `actor->0x2F0 = 4`), then picks one of 4 outcome
 * "kinds" (0/2/4/6, each with its own sound-event id 0x12E-0x130) based on
 * whether `ctx->4`'s low bit is set, whether `ctx->468` (the charged power
 * value) is still below a threshold, or whether BOTH `ctx->300 >=
 * ctx->304` (target already resolved) AND `ctx->468` has cleared a 2nd,
 * costume-dependent (`ctx->29C == 8`) threshold - the last 2 comparisons
 * compile as `fcmpo`+`cror eq,gt,eq` real `>=` tests, not the `==`
 * equality m2c's own raw output renders them as (cross-checked directly
 * against disasm, same combined-condition-bits idiom this project has hit
 * before). Each kind forwards a per-child "target lock" state
 * (`fn_8002226C`/`fn_80021FE8`/`fn_80022368`) and looks up a per-kind
 * sound-event id from a small `lbl_801693F4` row table before calling
 * `MaybeSetActorExtraDataFields0x114And0x7E`/`MaybeInvokeMarkerCallbackB`.
 *
 * Every subsequent call recomputes the target's own on-screen distance
 * (`ComputeDistance3D` against a hand-transcribed paired-single delta of
 * `ctx->2DC/2E0/2E4/2E8` vs `anim->38/3C/40/44`, m2c can't decode
 * `psq_l`/`ps_sub`) into the CURRENT active player's own `+0x80` field,
 * then runs a small state machine gated by bits of `ctx->4`:
 *  - bit 0x20 ("trail sound armed"): plays a one-shot UI sound
 *    (`0x13C`) and a hit-reaction cue (`fn_80134D70`) once, then bails
 *    out to case 4 (`return 4`, ending this dispatch slot) once either a
 *    timer or `IsScaleRecordFinished(ctx->85F4)` reports done.
 *  - bit 0x200 clears itself once the target's own animation state
 *    leaves a specific range (4-6).
 *  - bit 0x80000000 clears once `anim->47D` is 0.
 *  - bit 0x400 gates a "camera shake" ease (`actor->33C`) toward
 *    `ctx->8614` - the threshold check is a real `fabsf(...)` compile
 *    (`ps_abs`, m2c can't decode), not the raw `>` m2c's output shows.
 *
 * The 31-way switch on `anim->74->7A` (the target's own animation-
 * controller state byte) then reacts per-state: case 1 arms the spline-
 * cache buffer and plays a near-miss/hit sound depending on `ctx->4`'s
 * own 0x80/0x100 bits (both `InitRumbleChannelPattern` calls pass a
 * literal `9`/`0` for their 3rd/4th args, not m2c's guessed `NULL`/
 * `ctx->0xF`); all 3 `MaybeInvokeMarkerCallbackB` calls in this function
 * (this case's 2, plus the earlier kind-dispatch one above) pass a real
 * 3rd argument (20.0f, confirmed via ground-truth disasm at each call
 * site) - see game/InvokeMarkerCallbackA.c for why this is a real,
 * threaded parameter and not dead/garbage despite the callee's own
 * transparent-forwarding body; case 6 (in-flight) blends 2 trail-fade
 * timers, then - if still below a rotation-worthy angle threshold - takes
 * a real 3D dot product of the target's own normalized XZ delta against a
 * direction vector (`ComputeNormalizedXZDelta`+`fn_80140E6C`, a genuine
 * `PS_DOT_FOLD3`-shaped paired-single fold, see include/game/PSMathAsm.h)
 * and, if still below a 2nd threshold, computes an axis via a real 3D
 * cross product (hand-transcribed VERBATIM as inline asm rather than
 * hand-derived into an equivalent C formula, per this project's own
 * established ps_* policy - the `ps_merge10`/`ps_muls0`/`ps_msub`/
 * `ps_merge11`/`ps_merge01`/`ps_neg` swizzle chain was independently
 * decoded by hand to confirm it IS a standard cross product before
 * transcribing, but the C written here is the literal instruction
 * sequence, not the derived formula) before calling
 * `AxisAngleToMtx44`/`RotatePoint` to swing `actor`'s own position around
 * `anim`'s origin. Cases 8/10/20/21/25 share one `fn_800BCC38` call;
 * cases 14/15/16/17 share one `fn_800BCD38` call; case 13 ranks the
 * target's spline-cache position (`fn_8001149C`/`fn_800114F4`/
 * `fn_800BCF70` - the REAL 2-arg `fn_8001149C(anim, 0x14)` call, not
 * m2c's spurious 2 extra stack-buffer-construction words it misread as
 * call arguments); case 30 re-arms the 0x02000000 shake-ease bit; cases 0
 * and 4 both `return 4` (end this dispatch slot); every other case
 * (2/3/5/7/9/11/12/18/22/23/26/27/28/29) falls through to the shared
 * `return -1` (stay) tail.
 *
 * Given the size and internal jump-table dispatch, this is very likely
 * the real per-target-"kind" AIM/FLIGHT-REACTION resolve step for this
 * cluster (reacting to the target actor's own animation-driven flight/
 * landing state), not the "unmotivated shots"/power-bar mechanism itself
 * - no auto-moving power-bar timer or button-stop capture was found
 * anywhere in this function, consistent with every other slot in this
 * table (see include/game/GameState.h's own GAME_STATE_ATTRACT_MODE enum
 * comment).
 *
 * Confirmed via m2c (build/GKREB2/asm/auto_01_80095BFC_text.s, run
 * together with the jump table's own object,
 * build/GKREB2/asm/game/sweep_data/sweep_data_8016A5F8.s, to resolve the
 * `bctr` jump-table cross-object reference) plus full ground-truth disasm
 * cross-check of every M2C_ERROR spot (the cror combine, 1 fabsf gate, 2
 * paired-single delta/ComputeDistance3D islands, the dot-product fold,
 * and the cross-product axis block) and every callee whose real arg
 * count/type disagreed with m2c's own guess (11 real call-argument fixes
 * total, cross-checked against this project's own already-confirmed
 * headers where one existed). `ctx`/`rec`/`anim`/`actor`'s own real
 * struct shapes kept as raw M2C_FIELD offset casts, not independently
 * confirmed - matching this cluster's own established convention.
 * NonMatching first pass - not chased to byte parity given the size of
 * this function, per this project's own established convention for this
 * dispatch-table cluster (see e.g. game/SetupAimTurnState.c/game/SetupBallisticPowerTurnState.c/
 * game/fn_80092000.c's own top comments). UPDATED 2026-09-10: fixed a
 * real `lbl_80262718` extern-type bug (stray `void *` instead of the real
 * `u8[0x3C0]` array), same bug found and fixed across 5 files this pass -
 * see game/MaybeUpdateCourseSelectHintSubmenu.c for the full writeup.
 * 82.24% -> 82.29% fuzzy; not chased further.
 */
s32 DispatchAttractModeAimReaction(void *arg0, PadSlot *pad, f32 dt) {
    void *actorManager = g_actorManager;
    void *actor = ((ActorManager *) actorManager)->primaryWidget;
    void *rec = (u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0) + 0x14;
    void *anim = M2C_FIELD(rec, void **, 0x10);
    void *child1 = M2C_FIELD(rec, void **, 0x4);
    void *childB = M2C_FIELD(rec, void **, 0x14);

    if ((u8) M2C_FIELD(arg0, u8 *, 2) == 0) {
        s32 kind;
        u16 soundEvent;

        M2C_FIELD(arg0, s32 *, 0x780) = (s32) M2C_FIELD(anim, s32 *, 0x38);
        M2C_FIELD(arg0, s32 *, 0x784) = (s32) M2C_FIELD(anim, s32 *, 0x3C);
        M2C_FIELD(arg0, s32 *, 0x788) = (s32) M2C_FIELD(anim, s32 *, 0x40);
        M2C_FIELD(arg0, s32 *, 0x78C) = (s32) M2C_FIELD(anim, s32 *, 0x44);
        M2C_FIELD(arg0, s32 *, 0x790) = (s32) M2C_FIELD(anim, s32 *, 0x48);
        M2C_FIELD(arg0, s32 *, 0x794) = (s32) M2C_FIELD(anim, s32 *, 0x4C);
        M2C_FIELD(arg0, s32 *, 0x798) = (s32) M2C_FIELD(anim, s32 *, 0x50);
        M2C_FIELD(arg0, s32 *, 0x79C) = (s32) M2C_FIELD(anim, s32 *, 0x54);
        M2C_FIELD(arg0, s32 *, 0x7A0) = (s32) M2C_FIELD(anim, s32 *, 0x58);
        /* Real disasm shows a plain lwz/stw here (a raw bitwise word
         * copy), not lfs/stfs, even though 0x5C/0x64 are real f32 fields
         * elsewhere in this file (see the dot-product block below) - an
         * f32-typed M2C_FIELD copy compiles to the wrong (FPU) instruction
         * pair for this specific snapshot operation. */
        M2C_FIELD(arg0, s32 *, 0x7A4) = (s32) M2C_FIELD(anim, s32 *, 0x5C);
        M2C_FIELD(arg0, s32 *, 0x7A8) = (s32) M2C_FIELD(anim, s32 *, 0x60);
        M2C_FIELD(arg0, s32 *, 0x7AC) = (s32) M2C_FIELD(anim, s32 *, 0x64);
        SetupVec3AddPairedSingle(actor, anim, kRoundDataField0x3CZero, lbl_8029E9F4, kRoundDataField0x3CZero);
        M2C_FIELD(actor, u8 *, 0x2F0) = 4U;

        if (M2C_FIELD(arg0, s32 *, 4) & 1) {
            fn_800111F4(M2C_FIELD(rec, s32 *, 4), 5);
            if ((u32) M2C_FIELD(rec, u32 *, 8) != 0U) {
                fn_800111F4((s32) M2C_FIELD(rec, u32 *, 8), 5);
            }
            if ((u32) M2C_FIELD(rec, u32 *, 0xC) != 0U) {
                fn_800111F4((s32) M2C_FIELD(rec, u32 *, 0xC), 5);
            }
            kind = 6;
            fn_8002226C(anim, (u8 *) arg0 + 0x300, (u8 *) arg0 + 0x460);
            soundEvent = 0x12E;
        } else if (M2C_FIELD(arg0, f32 *, 0x468) < lbl_8029EA10) {
            M2C_FIELD(arg0, s32 *, 4) |= 0x80;
            fn_800111F4(M2C_FIELD(rec, s32 *, 4), 4);
            if ((u32) M2C_FIELD(rec, u32 *, 8) != 0U) {
                fn_800111F4((s32) M2C_FIELD(rec, u32 *, 8), 4);
            }
            if ((u32) M2C_FIELD(rec, u32 *, 0xC) != 0U) {
                fn_800111F4((s32) M2C_FIELD(rec, u32 *, 0xC), 4);
            }
            kind = 4;
            fn_80021FE8(anim, (u8 *) arg0 + 0x300);
            soundEvent = 0x12F;
        } else {
            f32 threshold = lbl_8029EA38;
            if ((s32) M2C_FIELD(arg0, s32 *, 0x29C) == 8) {
                threshold = lbl_8029EA3C;
            }

            /* Real `>=` comparisons - both compile as `fcmpo`+
             * `cror eq,gt,eq`, m2c's own raw output mis-renders this
             * combined-bits idiom as `==`. */
            if ((M2C_FIELD(arg0, f32 *, 0x300) >= M2C_FIELD(arg0, f32 *, 0x304)) &&
                (M2C_FIELD(arg0, f32 *, 0x468) >= threshold)) {
                M2C_FIELD(arg0, f32 *, 0x468) = (f32) lbl_8029E9F4;
                M2C_FIELD(arg0, s32 *, 4) |= 0x100;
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
            fn_80022368(anim, (u8 *) arg0 + 0x300, (u8 *) arg0 + 0x460);
        }

        {
            u8 *row = (u8 *) lbl_801693F4 + (M2C_FIELD(rec, u8 *, 3) * 0x10);
            s32 kindOff = kind * 2;
            MaybeSetActorExtraDataFields0x114And0x7E(child1, *(s16 *) (row + kindOff), (s8) * (s16 *) (row + kindOff + 2));
        }
        MaybeInvokeMarkerCallbackB(soundEvent, (u8 *) child1 + 0x38, 20.0f);
        M2C_FIELD(arg0, s32 *, 4) &= 0xFFFFFFE3;
        M2C_FIELD(arg0, s8 *, 0x779) = 0;
        M2C_FIELD(arg0, u8 *, 2) = (u8) (M2C_FIELD(arg0, u8 *, 2) + 1);
    }

    {
        /* Real Gekko paired-single delta subtract, hand-transcribed from
         * disasm (m2c cannot decode psq_l/ps_sub) - same 4-float delta
         * idiom already established at this cluster's sibling slots
         * (game/SetupAimTurnState.c/game/SetupBallisticPowerTurnState.c/game/fn_80092000.c's own
         * ComputeDistance3D blocks). */
        f32 delta[4];
        register f32 ps_a0, ps_a1, ps_b0, ps_b1;
        register f32 *pA = (f32 *) ((u8 *) arg0 + 0x2DC);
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
        *(f32 *) ((u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0) + 0x80) = ComputeDistance3D(delta);
    }

    if (M2C_FIELD(arg0, s32 *, 4) & 0x20) {
        if ((u8) M2C_FIELD(arg0, u8 *, 0x778) != 3) {
            M2C_FIELD(arg0, u8 *, 0x778) = 3U;
            M2C_FIELD(arg0, f32 *, 0x8608) = (f32) kRoundDataField0x3CZero;
            MaybePlayUISound(0x13C);
            if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                fn_80134D70((s32) g_actorManager->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 9, 0);
            }
        }
        if (((u8) M2C_FIELD(M2C_FIELD(anim, void **, 0x74), u8 *, 0x7A) != 6) &&
            (((M2C_FIELD(arg0, f32 *, 0x8608) = (f32) (M2C_FIELD(arg0, f32 *, 0x8608) + dt)), (M2C_FIELD(arg0, f32 *, 0x8608) > lbl_8029EA40)) ||
             (IsScaleRecordFinished(M2C_FIELD(arg0, ScaleRecord **, 0x85F4)) != 0))) {
            fn_8004F678();
            return 4;
        }
    }

    if (M2C_FIELD(arg0, s32 *, 4) & 0x200) {
        u8 animState = M2C_FIELD(M2C_FIELD(anim, void **, 0x74), u8 *, 0x7A);
        if (!((s32) animState < 4 || ((s32) animState >= 5 && (s32) animState < 7))) {
            M2C_FIELD(arg0, s32 *, 4) &= 0xFFFFFDFF;
        }
    }

    {
        s32 flags = M2C_FIELD(arg0, s32 *, 4);
        if ((flags & 0x80000000) && ((s32) M2C_FIELD(anim, s8 *, 0x47D) == 0)) {
            M2C_FIELD(arg0, s32 *, 4) = (s32) (flags & 0x7FFFFFFF);
        }
    }

    {
        s32 flags = M2C_FIELD(arg0, s32 *, 4);
        if (!(flags & 0x400)) {
            if ((flags & 0x02000000) && ((u8) M2C_FIELD(M2C_FIELD(anim, void **, 0x74), u8 *, 0x7A) != 0x1E)) {
                f32 prev = M2C_FIELD(actor, f32 *, 0x33C);
                /* Real fabsf() gate - m2c cannot decode `ps_abs`, its raw
                 * output rendered this as a plain (wrong) `>` comparison
                 * missing the absolute value entirely. */
                f32 diff = M2C_FIELD(arg0, f32 *, 0x8614) - prev;
                if (fabsf(diff) > lbl_8029EA44) {
                    M2C_FIELD(actor, f32 *, 0x33C) = (f32) ((lbl_8029EA18 * diff) + prev);
                } else {
                    M2C_FIELD(arg0, s32 *, 4) &= 0xFDFFFFFF;
                }
            }

            {
                u8 animState = M2C_FIELD(M2C_FIELD(anim, void **, 0x74), u8 *, 0x7A);
                if (animState <= 0x1E) {
                    switch (animState) {
                    case 1:
                        if (fn_80010B8C(child1) == 1) {
                            M2C_FIELD(arg0, void **, 0x7B0) = GameHeapAlloc(0x1000U);
                            M2C_FIELD(arg0, u8 *, 0x802) = 0;
                            M2C_FIELD(arg0, u8 *, 0x800) = 0;
                            M2C_FIELD(arg0, void **, 0x294) = anim;
                            MaybeSetTargetIdAndFlag(childB, 1);
                            if (M2C_FIELD(arg0, s32 *, 4) & 1) {
                                fn_800224DC((s32) anim, 3);
                                MaybeInvokeMarkerCallbackB(0x144U, (u8 *) childB + 0x38, 20.0f);
                                if ((s8) M2C_FIELD(rec, s8 *, 0x7D) >= 0) {
                                    InitRumbleChannelPattern(lbl_8029C068, (s8) M2C_FIELD(rec, s8 *, 0x7D), lbl_8029EA48, lbl_8029EA4C, lbl_8029EA50, kRoundDataField0x3CZero);
                                }
                            } else {
                                fn_800224DC((s32) anim, 2);
                                MaybeInvokeMarkerCallbackB(lbl_801647A4[M2C_FIELD(M2C_FIELD(anim, void **, 0x74), u16 *, 0x78)], (u8 *) childB + 0x38, 20.0f);
                                if ((s8) M2C_FIELD(rec, s8 *, 0x7D) >= 0) {
                                    s32 flags2 = M2C_FIELD(arg0, s32 *, 4);
                                    if (flags2 & 0x80) {
                                        InitRumbleChannelPattern(lbl_8029C068, (s8) M2C_FIELD(rec, s8 *, 0x7D), lbl_8029EA48, lbl_8029EA4C, lbl_8029EA50, kRoundDataField0x3CZero);
                                    } else if (flags2 & 0x100) {
                                        InitRumbleChannelPattern(lbl_8029C068, (s8) M2C_FIELD(rec, s8 *, 0x7D), lbl_8029EA48, lbl_8029EA54, lbl_8029EA50, kRoundDataField0x3CZero);
                                    } else {
                                        InitRumbleChannelPattern(lbl_8029C068, (s8) M2C_FIELD(rec, s8 *, 0x7D), lbl_8029EA48, lbl_8029EA58, lbl_8029EA50, kRoundDataField0x3CZero);
                                    }
                                }
                            }
                            MaybeSetSlotModeFlag((u8 *) arg0 + 0x460, 0);
                        }
                        return -1;

                    case 6:
                        if ((u8) M2C_FIELD(actor, u8 *, 0x2F0) != 1) {
                            fn_800BCC38(actor, anim, 1);
                        } else {
                            s32 flags3 = M2C_FIELD(arg0, s32 *, 4);
                            if (flags3 & 0x20) {
                                if ((u8) M2C_FIELD(arg0, u8 *, 0x778) != 3) {
                                    M2C_FIELD(arg0, u8 *, 0x778) = 3U;
                                    AddPlayerSlotCounterDelta(1, 1);
                                    MaybePlayUISound(0x13C);
                                }
                            } else {
                                if (!(flags3 & 0x200)) {
                                    M2C_FIELD(arg0, s32 *, 4) = (s32) (flags3 | 0x200);
                                    M2C_FIELD(arg0, f32 *, 0x8610) = (f32) kRoundDataField0x3CZero;
                                } else {
                                    f32 t = M2C_FIELD(arg0, f32 *, 0x8610);
                                    if (t < lbl_8029E9F4) {
                                        t = (lbl_8029E9E4 * dt) + t;
                                        if (t > lbl_8029E9F4) {
                                            t = lbl_8029E9F4;
                                        }
                                        M2C_FIELD(arg0, f32 *, 0x8610) = t;
                                    }
                                }
                                {
                                    f32 trailFade1 = M2C_FIELD(actor, f32 *, 0x33C);
                                    if (trailFade1 > lbl_8029E9F4) {
                                        M2C_FIELD(actor, f32 *, 0x33C) = (f32) (trailFade1 - lbl_8029E9FC);
                                    }
                                }
                                {
                                    f32 trailFade2 = M2C_FIELD(actor, f32 *, 0x334);
                                    if (trailFade2 > lbl_8029EA5C) {
                                        M2C_FIELD(actor, f32 *, 0x334) = (f32) (trailFade2 - lbl_8029EA60);
                                    }
                                }

                                {
                                    /* Real 3D delta/normalize (dot-product
                                     * gate) then, if still within a
                                     * rotation-worthy angle, a real axis-
                                     * angle rotation of `actor` around
                                     * `anim`'s own origin. Hand-transcribed
                                     * from disasm (m2c cannot decode any
                                     * of the ps_* instructions below). */
                                    f32 delta[3];
                                    f32 dir[3];
                                    f32 dot;
                                    register f32 ps_dot, ps_madd, ps_mulXY, ps_single;
                                    register f32 *pDir = dir;
                                    register f32 *pDelta = delta;

                                    ComputeNormalizedXZDelta(delta, (u8 *) anim + 0x38, actor);
                                    dir[0] = M2C_FIELD(anim, f32 *, 0x5C);
                                    dir[1] = kRoundDataField0x3CZero;
                                    dir[2] = M2C_FIELD(anim, f32 *, 0x64);
                                    fn_80140E6C(dir);

                                    /* Real 3D dot product via the shared
                                     * paired-single "horizontal dot-fold"
                                     * idiom (see include/game/PSMathAsm.h)
                                     * - not using the shared macro directly
                                     * since retail interleaves an unrelated
                                     * threshold-constant load between the
                                     * mul and madd here (same documented
                                     * class as that header's other non-
                                     * adjacent call sites). */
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

                                    if (dot < lbl_8029EA64) {
                                        /* Real 3D cross product `axis =
                                         * cross(delta, dir)`, stored back
                                         * into `delta`, hand-transcribed
                                         * VERBATIM as inline asm rather
                                         * than hand-derived into an
                                         * equivalent C cross-product
                                         * expression - per this project's
                                         * own established ps_* policy
                                         * (independently confirmed by hand
                                         * to be a real cross product before
                                         * transcribing, see this file's own
                                         * top comment). */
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
                                            AxisAngleToMtx44(rotMtx, delta, (kHalfPi - fn_801405CC(dot)) * lbl_8029EA68);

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
                                                register f32 ps_c0, ps_c1, ps_d0, ps_d1;
                                                register f32 *pC = (f32 *) actor;
                                                register f32 *pD = (f32 *) ((u8 *) anim + 0x38);
                                                register f32 *pOut = rotDelta;
#ifdef __MWERKS__ // clang-format off
                                                ASM {
                                                    psq_l    ps_c0, 0(pC), 0, 0
                                                    psq_l    ps_d0, 0(pD), 0, 0
                                                    psq_l    ps_c1, 8(pC), 1, 0
                                                    psq_l    ps_d1, 8(pD), 1, 0
                                                    ps_sub   ps_c0, ps_c0, ps_d0
                                                    ps_sub   ps_c1, ps_c1, ps_d1
                                                    psq_st   ps_c0, 0(pOut), 0, 0
                                                    psq_st   ps_c1, 8(pOut), 1, 0
                                                }
#endif // clang-format on
                                                RotatePoint(rotDelta, rotDelta, rotMtx);
                                                {
                                                    register f32 ps_e0, ps_e1, ps_f0, ps_f1;
                                                    register f32 *pE = (f32 *) ((u8 *) anim + 0x38);
                                                    register f32 *pF = rotDelta;
                                                    register f32 *pOut2 = (f32 *) actor;
#ifdef __MWERKS__ // clang-format off
                                                    ASM {
                                                        psq_l    ps_e0, 0(pE), 0, 0
                                                        psq_l    ps_f0, 0(pF), 0, 0
                                                        psq_l    ps_e1, 8(pE), 1, 0
                                                        psq_l    ps_f1, 8(pF), 1, 0
                                                        ps_add   ps_e0, ps_e0, ps_f0
                                                        ps_add   ps_e1, ps_e1, ps_f1
                                                        psq_st   ps_e0, 0(pOut2), 0, 0
                                                        psq_st   ps_e1, 8(pOut2), 1, 0
                                                    }
#endif // clang-format on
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
                        s32 flags4 = M2C_FIELD(arg0, s32 *, 4);
                        if (!(flags4 & 4)) {
                            M2C_FIELD(arg0, s32 *, 4) = (s32) (flags4 | 4);
                            fn_800BCC38(actor, anim, 1);
                        }
                        return -1;
                    }

                    case 13: {
                        s32 flags5 = M2C_FIELD(arg0, s32 *, 4);
                        if (!(flags5 & 0x10)) {
                            f32 pos[3];
                            s32 rank;
                            pos[0] = M2C_FIELD(anim, f32 *, 0x38);
                            pos[1] = M2C_FIELD(anim, f32 *, 0x3C);
                            pos[2] = M2C_FIELD(anim, f32 *, 0x40);
                            M2C_FIELD(arg0, s32 *, 4) = (s32) (flags5 | 0x10);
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
                        s32 flags6 = M2C_FIELD(arg0, s32 *, 4);
                        if (!(flags6 & 8)) {
                            M2C_FIELD(arg0, s32 *, 4) = (s32) ((flags6 & 0xFFFFFFFB) | 8);
                            fn_800BCD38(actor, anim);
                        }
                        return -1;
                    }

                    case 30:
                        if ((u8) M2C_FIELD(actor, u8 *, 0x2F0) != 1) {
                            fn_800BCC38(actor, anim, 1);
                        }
                        {
                            s32 flags7 = M2C_FIELD(arg0, s32 *, 4);
                            if (!(flags7 & 0x02000000)) {
                                M2C_FIELD(arg0, s32 *, 4) = (s32) (flags7 | 0x02000000);
                                M2C_FIELD(arg0, f32 *, 0x8614) = (f32) M2C_FIELD(actor, f32 *, 0x33C);
                            }
                        }
                        {
                            f32 shakeAngle = M2C_FIELD(actor, f32 *, 0x33C);
                            if (shakeAngle < lbl_8029EA6C) {
                                M2C_FIELD(actor, f32 *, 0x33C) = (f32) (shakeAngle + lbl_8029E9FC);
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
    }

    return -1;
}
