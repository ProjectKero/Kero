#include "game/Actor.h"
#include <dolphin/types.h>
#include "game/GameState.h"
#include <dolphin/mtx.h>
#include "m2c_macros.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/TransformPoint.h"
#include "game/FireActorMovementEvent.h"
#include "game/CalcProjectileRange.h"
#include "game/StartActorEvent.h"
#include "game/MTRandomFloat.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/Vec3NormalizeH.h"
#include "game/Fmodf.h"
#include "game/SetRenderSlotFlags2.h"
#include "game/RandomSign.h"
#include "game/fn_80032C58.h"
#include "game/CopyMtx34ToVecRows.h"
#include "game/fn_8004281C.h"
#include "game/EvaluateEasingCurve.h"
#include "game/Scene.h"
#include "game/AppendActorHistoryEntry.h"
#include "game/MotionTrailBuffer.h"
#include "game/AimCurveExtraData.h"
#include "game/ResetWalkerForLaunch.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

#include "game/SetActorExtraDataShortField0x28.h"
#include "game/TickAimCurve.h"
#include "game/ReleaseActorPoolNode.h"
#include "game/MathConstants.h"
/* Not yet decompiled (still an auto blob) - real 3-arg call shape
 * (dst, out, src) confirmed at this function's own case-0 call site;
 * a 2nd call site (case 6) only has 2 live registers at the real call -
 * the 3rd argument's register is unconfirmed/possibly dead there,
 * passed as NULL (known non-byte-exact residual). */
/* real 2-arg signature confirmed via ground-truth disasm at this call site (game/FloatSplitUtil.c) - x is MTRandomFloat()'s own return value, passed through implicitly (f1 never reloaded between the two `bl`s) */

extern MotionTrailBuffer g_motionTrailBuffer;
extern const f32 lbl_8029D504; /* 0.0f */
static f32 lbl_80168888[7] = { 0.10000001f, 0.20000002f, 0.3f, 0.6f, 4.0f, 4.066667f, 4.8f };

/**
 * @note Address: 0x8004C3F4
 * @note Size: 0x888
 * @note Match: 88.74% (fuzzy)
 *
 * The aiming curve's per-frame update (Champion mode's rainbow spline that ends in a target decal where the frog will land), a sub-state dispatcher (`temp_r30 =
 * arg1->0x74`, dispatching on `temp_r30->0x20`, a 0-8 "phase" byte
 * driving a spline/homing-marker sequence toward the active player).
 * Each phase advances a timer field (`temp_r30->0x24`) against
 * thresholds in `lbl_80168888[]`, transitioning to the next phase and
 * (phases 0/6) computing a 3-component delta vector between 2 actor
 * position fields via a hand-transcribed Gekko paired-single subtract
 * (m2c cannot decode `ps_sub`) feeding `BuildBasisFromDirection`/`NormalizeVec3`/
 * `ComputeDistance3D`/`ComputeXZDistance`. `StartActorEvent` is called
 * whenever the target actor's own +0x44 record has its 0x800000 flag
 * set, forwarding the same phase-transition code as a "kind" parameter.
 *
 * NonMatching, 544 real diffs. Real struct shapes for `temp_r30`/the
 * actor record kept as raw M2C_FIELD offset casts, not independently
 * confirmed; not chased to byte parity given this function's size.
 * `Fmodf(MTRandomFloat(), 0.2f)` - the 1st argument is
 * `MTRandomFloat()`'s return value, not dropped; Fmodf's real signature
 * is 2-arg (game/FloatSplitUtil.c). Case 0's `doTransition` block and
 * case 7's loop both index `g_motionTrailBuffer`'s (include/game/
 * MotionTrailBuffer.h) parallel arrays by a shared `i` rather than
 * separate byte-stride cursors, matching each array's own real
 * (different) element stride.
 */
void TickAimCurve(ActorTick *arg0, Actor *arg1) {
    AimCurveExtraData *mark = arg1->extraData;
    u16 phase;

    mark->timer = (f32) (mark->timer + arg0->dt);
    phase = mark->phase;

    switch (phase) {
    case 7: {
        if (g_motionTrailBuffer.ptrCount != 0) {
            s32 i;

            fn_8002F588(mark->trailA);
            for (i = 0; i < (s32) g_motionTrailBuffer.ptrCount; i++) {
                Actor *entry = g_motionTrailBuffer.actorEntries[i];
                AppendActorHistoryEntry(mark->trailA, entry->param2, 0, g_motionTrailBuffer.floatEntries[i]);
            }
            SetActorExtraDataShortField0x28(mark->trailA, -1);
            mark->phase = 8U;
            M2C_FIELD(arg1, s32 *, 0x10) = (s32) (M2C_FIELD(arg1, s32 *, 0x10) | 4);
            return;
        }
        mark->phase = 0U;
        return;
    }
    case 8: {
        void *levelData = g_levelData;
        if (M2C_FIELD(levelData, void **, 0x294) != NULL) {
            u16 flags;
            fn_8002F588(mark->trailA);
            flags = mark->flags & 0xFE01;
            mark->flags = flags;
            mark->phase = 0U;
            return;
        }
        return;
    }
    default:
        return;
    case 0: {
        void *levelData = g_levelData;
        void *actor;
        s32 doTransition;

        mark->timer = (f32) lbl_8029D504;
        actor = M2C_FIELD(levelData, void **, 0x294);
        if (actor == NULL) {
            mark->phase = 7U;
            return;
        }

        if (M2C_FIELD(levelData, s32 *, 4) & 0x820) {
            doTransition = 0;
        } else {
            void *anim = M2C_FIELD(actor, void **, 0x74);
            if (M2C_FIELD(anim, s32 *, 0) & 0x80) {
                doTransition = 0;
            } else if ((u8) M2C_FIELD(anim, u8 *, 0x7A) == 6) {
                if (M2C_FIELD(anim, f32 *, 0x10) < 0.03f) {
                    doTransition = 0;
                } else {
                    f32 pt[3];
                    Mtx44 mtx;
                    f32 dx, dz;

                    pt[0] = lbl_8029D504;
                    pt[1] = lbl_8029D504;
                    pt[2] = 3.2f;
                    BuildNodeLocalToWorldMtx(mtx, mark->curve);
                    TransformPoint(pt, pt, mtx);
                    dx = pt[0] - M2C_FIELD(actor, f32 *, 0x38);
                    dz = pt[2] - M2C_FIELD(actor, f32 *, 0x40);
                    if (((dz * dz) + (dx * dx)) < 2.25f) {
                        mark->target = actor;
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
            void *src2 = mark->landing;
            void *dst = &mark->toLanding;
            f32 outMtx[3];
            void *dst2;
            void *actorLink, *actorLink2, *slot44;

            mark->phase = 1U;
            fn_8002F588(mark->trailA);
            fn_8002F588(mark->trailB);
            {
                s32 i;
                for (i = 0; i < (s32) g_motionTrailBuffer.entryCount; i++) {
                    AppendActorHistoryEntry(mark->trailA, g_motionTrailBuffer.entryKinds[i], 0, g_motionTrailBuffer.entryTimes[i]);
                }
            }
            AppendActorHistoryEntry(mark->trailB, g_motionTrailBuffer.pairKindA, 0, 0.5f);
            AppendActorHistoryEntry(mark->trailB, g_motionTrailBuffer.pairKindB, 0, 0.5f);
            AppendActorHistoryEntry(mark->trailB, g_motionTrailBuffer.pairKindADup, 0, lbl_8029D504);
            SetActorExtraDataShortField0x28(mark->trailA, 1);
            SetActorExtraDataShortField0x28(mark->trailB, 1);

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

            BuildBasisFromDirection(dst, outMtx);
            CopyMtx34ToVecRows((u8 *) src2 + 0x44, outMtx);
            slot44 = src2;
            M2C_FIELD(slot44, s32 *, 0x10) = (s32) (M2C_FIELD(slot44, s32 *, 0x10) | 0x08000000);
            mark->flightTime = (f32) (ComputeDistance3D((f32 *) dst) / g_motionTrailBuffer.distanceScale);
            FireActorMovementEvent(actor, 8);
            actorLink = mark->rainbow->extraData;
            M2C_FIELD(actorLink, u16 *, 0x56) = (u16) (M2C_FIELD(actorLink, u16 *, 0x56) & 0xFFFE);
            actorLink2 = mark->targetDecal->extraData;
            M2C_FIELD(actorLink2, u16 *, 0x2E) = (u16) (M2C_FIELD(actorLink2, u16 *, 0x2E) & 0xFFFE);
            dst2 = mark->curve;
            if (M2C_FIELD(dst2, s32 *, 0x10) & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, M2C_FIELD(dst2, s16 *, 0x18), NULL, 1);
            }
            PlaySfxAtPositionB(0x10B, (u8 *) arg1 + 0x38, 100.0f);
            return;
        }
        return;
    }
    case 1: {
        void *anim = mark->trailB->extraData;
        M2C_FIELD(anim, f32 *, 0x18) = (f32) 1e-05f;
        if (mark->timer > lbl_80168888[1]) {
            mark->phase = 2U;
            return;
        }
        return;
    }
    case 2: {
        f32 t = mark->timer;
        void *anim = mark->trailB->extraData;
        f32 result;
        void *dst2;

        if (t > lbl_80168888[2]) {
            mark->flags = (u16) (mark->flags | 1);
            mark->phase = 3U;
            dst2 = mark->curve;
            if (M2C_FIELD(dst2, s32 *, 0x10) & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, M2C_FIELD(dst2, s16 *, 0x18), NULL, 2);
            }
            return;
        }
        result = EvaluateEasingCurve(1, (t - lbl_80168888[1]) / (lbl_80168888[2] - lbl_80168888[1]), 1.0f);
        M2C_FIELD(anim, f32 *, 0x18) = (f32) (result * mark->flightTime);
        return;
    }
    case 3: {
        f32 t = mark->timer;
        void *anim = mark->trailB->extraData;
        void *dst2;

        if (t > lbl_80168888[3]) {
            M2C_FIELD(anim, f32 *, 0x18) = (f32) lbl_8029D504;
            fn_8002F588(mark->trailB);
            dst2 = mark->curve;
            if (M2C_FIELD(dst2, s32 *, 0x10) & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, M2C_FIELD(dst2, s16 *, 0x18), NULL, 3);
            }
            mark->phase = 4U;
            return;
        }
        {
            f32 ease = EvaluateEasingCurve(1, 1.0f - ((t - lbl_80168888[2]) / (lbl_80168888[3] - lbl_80168888[2])), 1.0f);

            ScaleAddVec(&mark->target->pos, &mark->toLanding, ease,
                        &mark->landing->pos);
            M2C_FIELD(anim, f32 *, 0x18) = (f32) (ease * mark->flightTime);
        }
        return;
    }
    case 4: {
        f32 t = mark->timer;
        u16 flags40;
        void *dst2;

        if (t > lbl_80168888[4]) {
            void *slot1C = mark->target;
            void *slot48 = mark->landing;

            M2C_FIELD(slot1C, f32 *, 0x38) = (f32) M2C_FIELD(slot48, f32 *, 0x38);
            M2C_FIELD(slot1C, f32 *, 0x3C) = (f32) M2C_FIELD(slot48, f32 *, 0x3C);
            M2C_FIELD(slot1C, f32 *, 0x40) = (f32) M2C_FIELD(slot48, f32 *, 0x40);
            mark->phase = 5U;
            PlaySfxAtPositionB(0x10D, &mark->curve->pos, 100.0f);
            dst2 = mark->curve;
            if (M2C_FIELD(dst2, s32 *, 0x10) & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, M2C_FIELD(dst2, s16 *, 0x18), NULL, 9);
            }
            return;
        }

        flags40 = mark->flags;
        if (!(flags40 & 0x100) && (t == 1.0f)) {
            mark->flags = (u16) (flags40 | 0x100);
            dst2 = mark->curve;
            if (M2C_FIELD(dst2, s32 *, 0x10) & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, M2C_FIELD(dst2, s16 *, 0x18), NULL, 6);
            return;
            }
            return;
        }
        if (!(flags40 & 0x80) && (t == 2.0f)) {
            mark->flags = (u16) (mark->flags | 0x80);
            dst2 = mark->curve;
            if (M2C_FIELD(dst2, s32 *, 0x10) & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, M2C_FIELD(dst2, s16 *, 0x18), NULL, 7);
            return;
            }
            return;
        }
        if (!(flags40 & 0x40) && (t == 3.0f)) {
            mark->flags = (u16) (mark->flags | 0x40);
            dst2 = mark->curve;
            if (M2C_FIELD(dst2, s32 *, 0x10) & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, M2C_FIELD(dst2, s16 *, 0x18), NULL, 8);
            return;
            }
        }
        return;
    }
    case 5: {
        if (mark->timer > lbl_80168888[5]) {
            PlaySfxAtPositionB(0x10D, &mark->curve->pos, 20.0f);
            mark->phase = 6U;
            return;
        }
        return;
    }
    case 6: {
        if ((mark->flags & 1) && (mark->timer > 4.4f)) {
            void *slot1C = mark->target;
            void *anim = M2C_FIELD(slot1C, void **, 0x74);
            void *markerRec = M2C_FIELD(anim, void **, 0x110);
            void *slot48 = mark->landing;
            void *dst2;
            Vec dirBuf;
            Vec xzBuf;
            f32 dirNorm;

            M2C_FIELD(arg1, s32 *, 0x10) = (s32) (M2C_FIELD(arg1, s32 *, 0x10) & 0xFFFFFFFB);

            /* Real delta-into-normalize idiom, same class as the case-0
             * block above: subtract 2 records' 0x38/0x3C/0x40/0x44
             * fields into a local buffer, hand-transcribed via
             * paired-single ps_sub (m2c cannot decode it), then
             * normalize the first 3 floats in place via NormalizeVec3. */
            SubVec(&dirBuf, &mark->aimPoint, (Vec *) ((u8 *) slot48 + 0x38));
            NormalizeVec3(&dirBuf.x);
            dirNorm = dirBuf.x;
            M2C_FIELD(markerRec, f32 *, 0x24) = dirNorm;
            M2C_FIELD(markerRec, f32 *, 0x28) = (f32) lbl_8029D504;
            M2C_FIELD(markerRec, f32 *, 0x2C) = dirBuf.z;
            BuildBasisFromDirection((u8 *) markerRec + 0x24, &xzBuf.x);
            CopyMtx34ToVecRows((u8 *) slot1C + 0x44, &xzBuf.x);

            /* Same delta pattern feeding ComputeXZDistance instead of
             * NormalizeVec3. */
            SubVecXZ(&xzBuf, &mark->aimPoint, (Vec *) ((u8 *) slot48 + 0x38));
            {
                f32 dist = ComputeXZDistance(&xzBuf.x);
                /* Real disasm only sets f2/f3 for this call (no f1
                 * load) - the confirmed 3-float-arg header (see
                 * game/SetupLevelStateTurn.c) means f1 carries a genuinely
                 * dead/unconfirmed leftover value here; 0.0f is a
                 * placeholder, a known non-byte-exact residual. */
                f32 speed = CalcProjectileSpeed(0.0f, -(PI_F / 4.0f), M2C_FIELD(anim, f32 *, 0x18));
                f32 rand = (f32) RandomSign();
                ResetWalkerForLaunch((Actor *) slot1C, 0, (Fmodf(MTRandomFloat(), 0.2f) * rand) + speed, -(PI_F / 4.0f));
            }
            mark->target = NULL;
            dst2 = mark->curve;
            if (M2C_FIELD(dst2, s32 *, 0x10) & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, M2C_FIELD(dst2, s16 *, 0x18), NULL, 4);
            }
            mark->flags = (u16) (mark->flags & 0xFFFE);
        }

        if (mark->timer > lbl_80168888[6]) {
            void *dst2;
            SetRenderSlotFlags2(mark->rainbow, 1);
            fn_80032C58(mark->targetDecal, 1);
            dst2 = mark->curve;
            if (M2C_FIELD(dst2, s32 *, 0x10) & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, M2C_FIELD(dst2, s16 *, 0x18), NULL, 5);
            }
            mark->phase = 7U;
        }
        return;
    }
    }
}
