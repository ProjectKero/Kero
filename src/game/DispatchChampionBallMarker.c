#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "m2c_macros.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/TransformPoint.h"
#include "game/fn_800224DC.h"
#include "game/fn_80041A14.h"
#include "game/fn_80134D70.h"
#include "game/fn_80141044.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/Vec3NormalizeH.h"
#include "game/Fmodf.h"
#include "game/MaybeSetRenderSlotFlags2.h"
#include "game/fn_80042AE8.h"
#include "game/fn_80032C58.h"
#include "game/fn_80042794.h"
#include "game/fn_8004281C.h"
#include "game/fn_8004298C.h"
#include "game/ActorManager.h"
#include "game/MaybeAppendActorHistoryEntry.h"
#include "game/MotionTrailBuffer.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* MaybeInvokeMarkerCallbackB's real body (game/InvokeMarkerCallbackA.c,
 * True 100%) is confirmed 2-arg (s32 flags16, void *pos) - ignores a 3rd
 * argument entirely. This call site's own real disasm still sets up a
 * real f32 3rd argument (lbl_8029D514/lbl_8029D528) before the `bl`, so
 * the wider local extern is the correct match here, not the real 2-arg
 * header (include/game/InvokeMarkerCallbackA.h). */
extern void MaybeInvokeMarkerCallbackB(s32 code, void *pos, f32 arg2);
/* MaybeSetActorExtraDataShortField0x28's real body (game/
 * SetActorExtraDataShortField0x28.c, True 100%) returns void - it's a
 * pure 2-field store, never sets up a real return value. This still-
 * NonMatching function's case-7 handler reads r3 after the call as a
 * `void *` and returns it further up the call chain, matching this
 * function's own current (unfinished, 77.8% fuzzy) disasm shape; kept
 * local rather than switching to the real void-returning header, which
 * would make that line a compile error. Not yet independently
 * reverified against retail bytes for this specific residual. */
extern void *MaybeSetActorExtraDataShortField0x28(void *ctx, s32 value);
/* fn_8002F588's real body (game/ReleaseActorPoolNode.c, True 100%)
 * returns void - same phantom-return-register class as this file's own
 * MaybeSetActorExtraDataShortField0x28 (see that extern's own comment
 * above): case-3's `result = (f32 *) fn_8002F588(...)` reads r3 as a
 * leftover value and can return it further up this function's own call
 * chain. Kept local rather than switching to a real void-returning
 * header (none exists yet for this still-undecompiled function
 * anyway). Not yet independently reverified against retail bytes for
 * this specific residual. */
extern void *fn_8002F588(void *ctx);
/* Not yet decompiled (still an auto blob) - real 3-arg call shape
 * (dst, out, src) confirmed at this function's own case-0 call site;
 * a 2nd call site (case 6) only has 2 live registers at the real call -
 * the 3rd argument's register is unconfirmed/possibly dead there,
 * passed as NULL (known non-byte-exact residual). */
/* real 2-arg signature confirmed via ground-truth disasm at this call site (game/FloatSplitUtil.c) - x is fn_80141044()'s own return value, passed through implicitly (f1 never reloaded between the two `bl`s) */
/* Not yet decompiled (still an auto blob) - real 4-arg call shape
 * confirmed at this function's own case-6 call site. */
extern void fn_80022108(void *ctx, s32 a, f32 b, f32 c);

extern void *g_levelData;
extern MotionTrailBuffer g_motionTrailBuffer;
extern f32 lbl_8029D500;
extern f32 lbl_8029D504; /* 0.0f */
extern f32 lbl_8029D508;
extern f32 lbl_8029D50C;
extern f32 lbl_8029D510;
extern f32 lbl_8029D514;
extern f32 lbl_8029D518;
extern f32 lbl_8029D51C;
extern f32 lbl_8029D520;
extern f32 lbl_8029D524;
extern f32 lbl_8029D528;
extern f32 lbl_8029D52C;
extern f32 lbl_8029D530;
extern f32 lbl_8029D534;
static f32 lbl_80168888[7] = { 0.10000001f, 0.20000002f, 0.3f, 0.6f, 4.0f, 4.066667f, 4.8f };

/**
 * @note Address: 0x8004C3F4
 * @note Size: 0x888
 * @note Match: 82%
 *
 * Real Champion mode ball/marker sub-state dispatcher (`temp_r30 =
 * arg1->0x74`, dispatching on `temp_r30->0x20`, a 0-8 "phase" byte
 * driving a spline/homing-marker sequence toward the active player).
 * Each phase advances a timer field (`temp_r30->0x24`) against
 * thresholds in `lbl_80168888[]`, transitioning to the next phase and
 * (phases 0/6) computing a 3-component delta vector between 2 actor
 * position fields via a hand-transcribed Gekko paired-single subtract
 * (m2c cannot decode `ps_sub`) feeding `fn_8004281C`/`fn_80140E6C`/
 * `ComputeDistance3D`/`ComputeXZDistance`. `fn_80134D70` is called
 * whenever the target actor's own +0x44 record has its 0x800000 flag
 * set, forwarding the same phase-transition code as a "kind" parameter.
 *
 * Confirmed via m2c (build/GKREB2/asm/auto_01_8004C2B4_text.s) plus
 * ground-truth disasm of the 4 paired-single delta blocks. NonMatching
 * first pass - real struct shapes for `temp_r30`/the actor record kept
 * as raw M2C_FIELD offset casts, not independently confirmed; not
 * chased to byte parity given this function's size.
 *
 * UPDATED 2026-09-10: fixed a real K&R-style short-call bug found via
 * scan_scattered_externs.py + ground-truth disasm (`bl 0x80141044`
 * immediately followed by `lfs f2,lbl_8029D534(r2)` then
 * `bl 0x80141700`/Fmodf, with f1 never reloaded in between): m2c's raw
 * output called `fn_80141044()` and discarded its result, then called
 * `Fmodf(lbl_8029D534)` with only 1 visible argument - Fmodf's real
 * signature is 2-arg (game/FloatSplitUtil.c), and fn_80141044()'s
 * return value was the missing 1st argument, silently surviving in f1
 * across the dead call. Fixed to `Fmodf(fn_80141044(), lbl_8029D534)`.
 * Also corrected this doc comment's own stale Size (was 0x274, copied
 * from an unrelated function at some point - real size confirmed 0x888
 * via config/GKREB2/symbols.txt, matching this function's own
 * report.json total_code of 2184 bytes).
 *
 * UPDATED 2026-09-16: g_motionTrailBuffer's real struct (include/game/
 * MotionTrailBuffer.h) is now known - replaced every raw M2C_FIELD
 * offset cast against it with real field access, and fixed 2 real bugs
 * this exposed (both confirmed via ground-truth disasm):
 * - Case 0's `doTransition` block used to walk the `entryTimes`/
 *   `entryKinds` array pair with 2 raw pointer cursors incrementing by 8
 *   bytes each iteration; retail increments them by their own natural
 *   4-byte/2-byte strides (0x8004C624-0x8004C640) - now a single `for`
 *   loop indexing both arrays by `i`.
 * - Case 7's loop used to walk `ptrEntries`/`floatEntries` with a cursor
 *   incrementing by 0x10 bytes per iteration; retail increments by their
 *   shared 4-byte natural stride (0x8004C47C-0x8004C498) - now a single
 *   `for` loop indexing both arrays by `i`.
 * Also renamed every call site's target from the stale placeholder
 * `fn_8002F544` to the now-decompiled `MaybeAppendActorHistoryEntry`
 * (game/MaybeAppendActorHistoryEntry.c) - this file's own local extern
 * already had the real (actor, kind, b, c) argument order, so no
 * argument reordering was needed here, only the rename (contrast game/
 * fn_80035650.c and game/ActorEventHandlerCluster_8002C040.c, whose own
 * call sites DID have arguments 3/4 swapped and needed reordering too).
 */
f32 *DispatchChampionBallMarker(f32 *arg0, void *arg1) {
    void *temp_r30 = M2C_FIELD(arg1, void **, 0x74);
    u16 phase;

    M2C_FIELD(temp_r30, f32 *, 0x24) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x24) + arg0[1]);
    phase = M2C_FIELD(temp_r30, u16 *, 0x20);

    switch (phase) {
    case 7: {
        if (g_motionTrailBuffer.ptrCount != 0) {
            s32 i;

            fn_8002F588(M2C_FIELD(temp_r30, void **, 0x38));
            for (i = 0; i < (s32) g_motionTrailBuffer.ptrCount; i++) {
                void *entryPtr = g_motionTrailBuffer.ptrEntries[i];
                MaybeAppendActorHistoryEntry(M2C_FIELD(temp_r30, void **, 0x38), M2C_FIELD(entryPtr, u16 *, 0x14), 0, g_motionTrailBuffer.floatEntries[i]);
            }
            {
                void *result = MaybeSetActorExtraDataShortField0x28(M2C_FIELD(temp_r30, void **, 0x38), -1);
                M2C_FIELD(temp_r30, u16 *, 0x20) = 8U;
                M2C_FIELD(arg1, s32 *, 0x10) = (s32) (M2C_FIELD(arg1, s32 *, 0x10) | 4);
                return (f32 *) result;
            }
        }
        M2C_FIELD(temp_r30, u16 *, 0x20) = 0U;
        return (f32 *) &g_motionTrailBuffer;
    }
    case 8: {
        void *levelData = g_levelData;
        if (M2C_FIELD(levelData, void **, 0x294) != NULL) {
            u16 flags;
            fn_8002F588(M2C_FIELD(temp_r30, void **, 0x38));
            flags = M2C_FIELD(temp_r30, u16 *, 0x40) & 0xFE01;
            M2C_FIELD(temp_r30, u16 *, 0x40) = flags;
            M2C_FIELD(temp_r30, u16 *, 0x20) = 0U;
            return (f32 *) (s32) flags;
        }
        return arg0;
    }
    default:
        return arg0;
    case 0: {
        void *levelData = g_levelData;
        void *actor;
        s32 doTransition;

        M2C_FIELD(temp_r30, f32 *, 0x24) = (f32) lbl_8029D504;
        actor = M2C_FIELD(levelData, void **, 0x294);
        if (actor == NULL) {
            M2C_FIELD(temp_r30, u16 *, 0x20) = 7U;
            return (f32 *) levelData;
        }

        if (M2C_FIELD(levelData, s32 *, 4) & 0x820) {
            doTransition = 0;
        } else {
            void *anim = M2C_FIELD(actor, void **, 0x74);
            if (M2C_FIELD(anim, s32 *, 0) & 0x80) {
                doTransition = 0;
            } else if ((u8) M2C_FIELD(anim, u8 *, 0x7A) == 6) {
                if (M2C_FIELD(anim, f32 *, 0x10) < lbl_8029D508) {
                    doTransition = 0;
                } else {
                    f32 pt[3];
                    Mtx44 mtx;
                    f32 dx, dz;

                    pt[0] = lbl_8029D504;
                    pt[1] = lbl_8029D504;
                    pt[2] = lbl_8029D50C;
                    BuildNodeLocalToWorldMtx(mtx, M2C_FIELD(temp_r30, void **, 0x44));
                    TransformPoint(pt, pt, mtx);
                    dx = pt[0] - M2C_FIELD(actor, f32 *, 0x38);
                    dz = pt[2] - M2C_FIELD(actor, f32 *, 0x40);
                    if (((dz * dz) + (dx * dx)) < lbl_8029D510) {
                        M2C_FIELD(temp_r30, void **, 0x1C) = actor;
                        doTransition = 1;
                    } else {
                        doTransition = 0;
                    }
                }
            } else {
                doTransition = 0;
            }
        }

        if (doTransition) {
            void *src2 = M2C_FIELD(temp_r30, void **, 0x48);
            void *dst = (u8 *) temp_r30 + 0x28;
            f32 outMtx[3];
            void *dst2;
            void *actorLink, *actorLink2, *slot44;

            M2C_FIELD(temp_r30, u16 *, 0x20) = 1U;
            fn_8002F588(M2C_FIELD(temp_r30, void **, 0x38));
            fn_8002F588(M2C_FIELD(temp_r30, void **, 0x3C));
            {
                s32 i;
                for (i = 0; i < (s32) g_motionTrailBuffer.entryCount; i++) {
                    MaybeAppendActorHistoryEntry(M2C_FIELD(temp_r30, void **, 0x38), g_motionTrailBuffer.entryKinds[i], 0, g_motionTrailBuffer.entryTimes[i]);
                }
            }
            MaybeAppendActorHistoryEntry(M2C_FIELD(temp_r30, void **, 0x3C), g_motionTrailBuffer.pairKindA, 0, lbl_8029D500);
            MaybeAppendActorHistoryEntry(M2C_FIELD(temp_r30, void **, 0x3C), g_motionTrailBuffer.pairKindB, 0, lbl_8029D500);
            MaybeAppendActorHistoryEntry(M2C_FIELD(temp_r30, void **, 0x3C), g_motionTrailBuffer.pairKindADup, 0, lbl_8029D504);
            MaybeSetActorExtraDataShortField0x28(M2C_FIELD(temp_r30, void **, 0x38), 1);
            MaybeSetActorExtraDataShortField0x28(M2C_FIELD(temp_r30, void **, 0x3C), 1);

            /* Real Gekko paired-single delta subtract into `dst` (m2c
             * cannot decode ps_sub) - subtracts the 2 source records'
             * own 0x38/0x3C/0x40/0x44 position fields, hand-transcribed
             * directly from disasm. */
            {
                register f32 ps_a0, ps_a1, ps_b0, ps_b1;
                register f32 *pA = (f32 *) ((u8 *) actor + 0x38);
                register f32 *pB = (f32 *) ((u8 *) src2 + 0x38);
                register f32 *pDst = (f32 *) dst;
#ifdef __MWERKS__ // clang-format off
                ASM {
                    psq_l    ps_a0, 0(pA), 0, 0
                    psq_l    ps_b0, 0(pB), 0, 0
                    psq_l    ps_a1, 8(pA), 0, 0
                    psq_l    ps_b1, 8(pB), 0, 0
                    ps_sub   ps_a0, ps_a0, ps_b0
                    ps_sub   ps_a1, ps_a1, ps_b1
                    psq_st   ps_a0, 0(pDst), 0, 0
                    psq_st   ps_a1, 8(pDst), 0, 0
                }
#endif // clang-format on
            }

            fn_8004281C(dst, outMtx, src2);
            fn_80042794((u8 *) src2 + 0x44, outMtx);
            slot44 = src2;
            M2C_FIELD(slot44, s32 *, 0x10) = (s32) (M2C_FIELD(slot44, s32 *, 0x10) | 0x08000000);
            M2C_FIELD(temp_r30, f32 *, 0x34) = (f32) (ComputeDistance3D((f32 *) dst) / g_motionTrailBuffer.distanceScale);
            fn_800224DC((s32) actor, 8);
            actorLink = M2C_FIELD(M2C_FIELD(temp_r30, void **, 0x4C), void **, 0x74);
            M2C_FIELD(actorLink, u16 *, 0x56) = (u16) (M2C_FIELD(actorLink, u16 *, 0x56) & 0xFFFE);
            actorLink2 = M2C_FIELD(M2C_FIELD(temp_r30, void **, 0x50), void **, 0x74);
            M2C_FIELD(actorLink2, u16 *, 0x2E) = (u16) (M2C_FIELD(actorLink2, u16 *, 0x2E) & 0xFFFE);
            dst2 = M2C_FIELD(temp_r30, void **, 0x44);
            if (M2C_FIELD(dst2, s32 *, 0x10) & 0x800000) {
                fn_80134D70((s32) g_actorManager->eventRecords, M2C_FIELD(dst2, s16 *, 0x18), NULL, 1);
            }
            MaybeInvokeMarkerCallbackB(0x10B, (u8 *) arg1 + 0x38, lbl_8029D514);
            return NULL; /* real: falls through to shared epilogue, exact return value unconfirmed */
        }
        return arg0;
    }
    case 1: {
        void *anim = M2C_FIELD(M2C_FIELD(temp_r30, void **, 0x3C), void **, 0x74);
        M2C_FIELD(anim, f32 *, 0x18) = (f32) lbl_8029D518;
        if (M2C_FIELD(temp_r30, f32 *, 0x24) > lbl_80168888[1]) {
            M2C_FIELD(temp_r30, u16 *, 0x20) = 2U;
            return lbl_80168888;
        }
        return arg0;
    }
    case 2: {
        f32 t = M2C_FIELD(temp_r30, f32 *, 0x24);
        void *anim = M2C_FIELD(M2C_FIELD(temp_r30, void **, 0x3C), void **, 0x74);
        f32 result;
        void *dst2;

        if (t > lbl_80168888[2]) {
            M2C_FIELD(temp_r30, u16 *, 0x40) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x40) | 1);
            M2C_FIELD(temp_r30, u16 *, 0x20) = 3U;
            dst2 = M2C_FIELD(temp_r30, void **, 0x44);
            if (M2C_FIELD(dst2, s32 *, 0x10) & 0x800000) {
                fn_80134D70((s32) g_actorManager->eventRecords, M2C_FIELD(dst2, s16 *, 0x18), NULL, 2);
            }
            return arg0;
        }
        result = fn_8004298C(1, (t - lbl_80168888[1]) / (lbl_80168888[2] - lbl_80168888[1]), lbl_8029D51C, lbl_80168888[1]);
        M2C_FIELD(anim, f32 *, 0x18) = (f32) (result * M2C_FIELD(temp_r30, f32 *, 0x34));
        return (f32 *) M2C_BITWISE(s32, result);
    }
    case 3: {
        f32 t = M2C_FIELD(temp_r30, f32 *, 0x24);
        void *anim = M2C_FIELD(M2C_FIELD(temp_r30, void **, 0x3C), void **, 0x74);
        void *dst2;

        if (t > lbl_80168888[3]) {
            f32 *result;
            M2C_FIELD(anim, f32 *, 0x18) = (f32) lbl_8029D504;
            result = (f32 *) fn_8002F588(M2C_FIELD(temp_r30, void **, 0x3C));
            dst2 = M2C_FIELD(temp_r30, void **, 0x44);
            if (M2C_FIELD(dst2, s32 *, 0x10) & 0x800000) {
                result = (f32 *) fn_80134D70((s32) g_actorManager->eventRecords, M2C_FIELD(dst2, s16 *, 0x18), NULL, 3);
            }
            M2C_FIELD(temp_r30, u16 *, 0x20) = 4U;
            return result;
        }
        M2C_FIELD(anim, f32 *, 0x18) = (f32) (fn_8004298C(1, lbl_8029D51C - ((t - lbl_80168888[2]) / (lbl_80168888[3] - lbl_80168888[2])), lbl_8029D51C, lbl_80168888[2]) * M2C_FIELD(temp_r30, f32 *, 0x34));
        return M2C_FIELD(temp_r30, f32 **, 0x1C);
    }
    case 4: {
        f32 t = M2C_FIELD(temp_r30, f32 *, 0x24);
        u16 flags40;
        void *dst2;

        if (t > lbl_80168888[4]) {
            void *slot1C = M2C_FIELD(temp_r30, void **, 0x1C);
            void *slot48 = M2C_FIELD(temp_r30, void **, 0x48);
            f32 *result;

            M2C_FIELD(slot1C, f32 *, 0x38) = (f32) M2C_FIELD(slot48, f32 *, 0x38);
            M2C_FIELD(slot1C, f32 *, 0x3C) = (f32) M2C_FIELD(slot48, f32 *, 0x3C);
            M2C_FIELD(slot1C, f32 *, 0x40) = (f32) M2C_FIELD(slot48, f32 *, 0x40);
            M2C_FIELD(temp_r30, u16 *, 0x20) = 5U;
            MaybeInvokeMarkerCallbackB(0x10D, (u8 *) M2C_FIELD(temp_r30, void **, 0x44) + 0x38, lbl_8029D514);
            result = arg0;
            dst2 = M2C_FIELD(temp_r30, void **, 0x44);
            if (M2C_FIELD(dst2, s32 *, 0x10) & 0x800000) {
                result = (f32 *) fn_80134D70((s32) g_actorManager->eventRecords, M2C_FIELD(dst2, s16 *, 0x18), NULL, 9);
            }
            return result;
        }

        flags40 = M2C_FIELD(temp_r30, u16 *, 0x40);
        if (!(flags40 & 0x100) && (t == lbl_8029D51C)) {
            M2C_FIELD(temp_r30, u16 *, 0x40) = (u16) (flags40 | 0x100);
            dst2 = M2C_FIELD(temp_r30, void **, 0x44);
            if (M2C_FIELD(dst2, s32 *, 0x10) & 0x800000) {
                return (f32 *) fn_80134D70((s32) g_actorManager->eventRecords, M2C_FIELD(dst2, s16 *, 0x18), NULL, 6);
            }
            return (f32 *) (s32) flags40;
        }
        if (!(flags40 & 0x80) && (t == lbl_8029D520)) {
            M2C_FIELD(temp_r30, u16 *, 0x40) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x40) | 0x80);
            dst2 = M2C_FIELD(temp_r30, void **, 0x44);
            if (M2C_FIELD(dst2, s32 *, 0x10) & 0x800000) {
                return (f32 *) fn_80134D70((s32) g_actorManager->eventRecords, M2C_FIELD(dst2, s16 *, 0x18), NULL, 7);
            }
            return (f32 *) (s32) flags40;
        }
        if (!(flags40 & 0x40) && (t == lbl_8029D524)) {
            M2C_FIELD(temp_r30, u16 *, 0x40) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x40) | 0x40);
            dst2 = M2C_FIELD(temp_r30, void **, 0x44);
            if (M2C_FIELD(dst2, s32 *, 0x10) & 0x800000) {
                return (f32 *) fn_80134D70((s32) g_actorManager->eventRecords, M2C_FIELD(dst2, s16 *, 0x18), NULL, 8);
            }
        }
        return (f32 *) (s32) M2C_FIELD(temp_r30, u16 *, 0x40);
    }
    case 5: {
        if (M2C_FIELD(temp_r30, f32 *, 0x24) > lbl_80168888[5]) {
            MaybeInvokeMarkerCallbackB(0x10D, (u8 *) M2C_FIELD(temp_r30, void **, 0x44) + 0x38, lbl_8029D528);
            M2C_FIELD(temp_r30, u16 *, 0x20) = 6U;
            return arg0;
        }
        return lbl_80168888;
    }
    case 6: {
        f32 *result = lbl_80168888;

        if ((M2C_FIELD(temp_r30, u16 *, 0x40) & 1) && (M2C_FIELD(temp_r30, f32 *, 0x24) > lbl_8029D52C)) {
            void *slot1C = M2C_FIELD(temp_r30, void **, 0x1C);
            void *anim = M2C_FIELD(slot1C, void **, 0x74);
            void *markerRec = M2C_FIELD(anim, void **, 0x110);
            void *slot48 = M2C_FIELD(temp_r30, void **, 0x48);
            void *dst2;
            f32 dirBuf[4];
            f32 xzBuf[4];
            f32 dirNorm;

            M2C_FIELD(arg1, s32 *, 0x10) = (s32) (M2C_FIELD(arg1, s32 *, 0x10) & 0xFFFFFFFB);

            /* Real delta-into-normalize idiom, same class as the case-0
             * block above: subtract 2 records' 0x38/0x3C/0x40/0x44
             * fields into a local buffer, hand-transcribed via
             * paired-single ps_sub (m2c cannot decode it), then
             * normalize the first 3 floats in place via fn_80140E6C. */
            {
                register f32 ps_a0, ps_a1, ps_b0, ps_b1;
                register f32 *pA = (f32 *) ((u8 *) temp_r30 + 0x54);
                register f32 *pB = (f32 *) ((u8 *) slot48 + 0x38);
                register f32 *pDst = dirBuf;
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
            }
            fn_80140E6C(dirBuf);
            dirNorm = dirBuf[0];
            M2C_FIELD(markerRec, f32 *, 0x24) = dirNorm;
            M2C_FIELD(markerRec, f32 *, 0x28) = (f32) lbl_8029D504;
            M2C_FIELD(markerRec, f32 *, 0x2C) = dirBuf[2];
            fn_8004281C((u8 *) markerRec + 0x24, xzBuf, (void *) (s32) dirNorm);
            fn_80042794((u8 *) slot1C + 0x44, xzBuf);

            /* Same delta pattern feeding ComputeXZDistance instead of
             * fn_80140E6C. */
            {
                register f32 ps_a0, ps_a1, ps_b0, ps_b1;
                register f32 *pA = (f32 *) ((u8 *) temp_r30 + 0x54);
                register f32 *pB = (f32 *) ((u8 *) slot48 + 0x38);
                register f32 *pDst = xzBuf;
#ifdef __MWERKS__ // clang-format off
                ASM {
                    psq_l    ps_a0, 0(pA), 1, 0
                    psq_l    ps_b0, 0(pB), 1, 0
                    psq_l    ps_a1, 8(pA), 1, 0
                    psq_l    ps_b1, 8(pB), 1, 0
                    ps_sub   ps_a0, ps_a0, ps_b0
                    ps_sub   ps_a1, ps_a1, ps_b1
                    psq_st   ps_a0, 0(pDst), 0, 0
                    psq_st   ps_a1, 8(pDst), 1, 0
                }
#endif // clang-format on
            }
            {
                f32 dist = ComputeXZDistance(xzBuf);
                /* Real disasm only sets f2/f3 for this call (no f1
                 * load) - the confirmed 3-float-arg header (see
                 * game/SetupLevelStateTurn.c) means f1 carries a genuinely
                 * dead/unconfirmed leftover value here; 0.0f is a
                 * placeholder, a known non-byte-exact residual. */
                f32 speed = fn_80041A14(0.0f, lbl_8029D530, M2C_FIELD(anim, f32 *, 0x18));
                f32 rand = (f32) fn_80042AE8();
                (void) dist;
                fn_80022108(slot1C, 0, (Fmodf(fn_80141044(), lbl_8029D534) * rand) + speed, lbl_8029D530);
            }
            M2C_FIELD(temp_r30, void **, 0x1C) = NULL;
            dst2 = M2C_FIELD(temp_r30, void **, 0x44);
            if (M2C_FIELD(dst2, s32 *, 0x10) & 0x800000) {
                fn_80134D70((s32) g_actorManager->eventRecords, M2C_FIELD(dst2, s16 *, 0x18), NULL, 4);
            }
            M2C_FIELD(temp_r30, u16 *, 0x40) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x40) & 0xFFFE);
        }

        result = lbl_80168888;
        if (M2C_FIELD(temp_r30, f32 *, 0x24) > lbl_80168888[6]) {
            void *dst2;
            MaybeSetRenderSlotFlags2(M2C_FIELD(temp_r30, void **, 0x4C), 1);
            result = (f32 *) fn_80032C58(M2C_FIELD(temp_r30, void **, 0x50), 1);
            dst2 = M2C_FIELD(temp_r30, void **, 0x44);
            if (M2C_FIELD(dst2, s32 *, 0x10) & 0x800000) {
                result = (f32 *) fn_80134D70((s32) g_actorManager->eventRecords, M2C_FIELD(dst2, s16 *, 0x18), NULL, 5);
            }
            M2C_FIELD(temp_r30, u16 *, 0x20) = 7U;
        }
        return result;
    }
    }
}
