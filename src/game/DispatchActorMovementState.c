#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/AdvanceTrackCursor.h"
#include "game/EnsureProbeOffset.h"
#include "game/Scene.h"
#include <dolphin/mtx.h>
#include "game/RenderSlotAnim.h"
#include "game/RotatePoint.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/MTRandomFloat.h"
#include "game/BuildRotationMatrices.h"
#include "game/Vec3NormalizeH.h"
#include "game/StartActorEvent.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/CollectSweepHits.h"
#include "game/SimulateProjectileLanding.h"
#include "game/CalcProjectileRange.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/UpdateHitReactionMovementState.h"
#include "game/PoolNodeList.h"
#include "game/ResolvedCourseHandle.h"
#include "game/SharedConstants.h"
#include "game/PsVec.h"

#include "game/DispatchActorMovementState.h"
extern const f32 lbl_8029CB24;
extern const f32 lbl_8029CB28;
extern const f32 lbl_8029CB2C;
extern const f32 lbl_8029CB30;


/* Still-undecompiled siblings in this dispatch table, OUTSIDE this
 * pass's 4 assigned targets. Real disasm shows several of them invoked
 * with NO explicit register reload before their `bl` (r3/r4/f1 simply
 * carry the switch's own (arg0, arg1, farg0) unchanged) - correlated
 * exactly with which jump-table index is UNIQUE vs SHARED between 2+
 * case labels (shared targets DO get an explicit reload); given the 5
 * already-landed siblings above share this exact (void*, void*, f32)
 * signature regardless of whether their own call sites here reload,
 * the same signature/argument shape is used uniformly below and MWCC's
 * own codegen is left to decide the reload, matching the fact that
 * UpdateCorridorFollowMovementState/UpdateCorridorFollowVariantMovementState/UpdateYWindowMovementState/UpdateYBlendMovementState/UpdateSwingRotationMovementState (already
 * confirmed 3-arg) are ALSO among the "no reload" call sites here. */
#include "game/UpdateCorridorFallbackSearchMovementState.h"
/* a DIFFERENT, materially different ground/ledge-probe subsystem per this pass's own scope note - not chased, only called from here */
#include "game/UpdateGroundLedgeProbeMovementState.h"
#include "game/UpdateCorridorGroundNormalMovementState.h"

#include "game/GetAttachPointPositions.h"
#include "game/fn_8001267C.h"
#include "game/AddPlayerSlotFloatDelta.h"
#include "game/IncrementStickyErrorCounter.h"
#include "game/UpdateGroundProbeMovementState.h"
#include "game/UpdateHoleCompletionMovementState.h"
#include "game/UpdateSwingCorridorMovementState.h"
#include "game/UpdateSwingRotationMovementState.h"
#include "game/UpdateYWindowMovementState.h"
#include "game/UpdateYBlendMovementState.h"
#include "game/UpdateCorridorFollowMovementState.h"
#include "game/UpdateCorridorFollowVariantMovementState.h"
#include "game/AllocSnapshotRingSlot.h"
#include "game/ActorSnapshot.h"
#include "game/UpdateGroundSlideMovementState.h"
#include "game/UpdateSurfaceSlideMovementState.h"
#include "game/UpdateScrollSurfaceMovementState.h"
#include "game/UpdateCorridorFollowDelayedMovementState.h"
#include "game/UpdateCorridorLandingSearchMovementState.h"
#include "game/UpdateTexturedSurfaceRollMovementState.h"
#include "game/UpdateCorridorFollowQuickSoundMovementState.h"
#include "game/UpdateCorridorFollowQuickMovementState.h"
#include "game/fn_8003E3D4.h"
#include "game/SpawnSpark.h"
#include "game/PushSweepEndOutOfNode.h"
#include "game/FindNodeHitBySweep.h"
#include "game/FireActorMovementEvent.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/RefreshCourseBasis.h"
#include "game/FloatSplitUtil.h"
#include "game/DispatchActorHit.h"
#include "game/GetReflectionAngle.h"
#include "game/UnitAxes.h"
#include "game/NormalizeVec3Into.h"
#include "game/TransformAndNormalizeVectors.h"
#include "game/RefineActorGroundY.h"

/**
 * @note Address: 0x80013024
 * @note Size: 0xE20
 * @note Match: 92.65% (fuzzy)
 *
 * Top-level per-state dispatcher for the actor movement/collision
 * cluster filling this whole 0x800114F4-0x80021000 span: switches on
 * `obj->0x7A` (via `jumptable_80166498`) to one of ~30 movement-state
 * handlers, including the already-landed siblings UpdateCorridorFollowMovementState/
 * UpdateCorridorFollowVariantMovementState/UpdateYWindowMovementState/UpdateYBlendMovementState/UpdateSwingRotationMovementState/UpdateSwingCorridorMovementState/
 * UpdateGroundProbeMovementState/UpdateHoleCompletionMovementState.
 *
 * On entry, if `obj->0x0` bit 0x80 is set, forwards to RestoreActorSnapshot
 * (either with `AllocSnapshotRingSlot()`'s own non-null return as the first arg,
 * or `g_levelData+0x7C0` as a fallback) and, if the level's own course-
 * state (`g_levelData->0x298`) isn't flagged done (bit 0x20000000),
 * derives a local reference/out pair via GetAttachPointPositions(count=3)/
 * ComputeNormalizedDelta and writes 2 chained cross-product axes into that
 * course-state's own 0x50/0x54/0x58 and 0x44/0x48 fields, then returns
 * immediately (never reaching the switch below).
 *
 * Otherwise, dispatches on `obj->0x7A`. Cases 0/4 tick the anim clock
 * and reset a pending "reduce accuracy" flag. Cases 16 and 5 each
 * independently re-derive the same "advance to next corridor node,
 * cross-product-rotate `self->0x44` if the delta clears a threshold,
 * then dispatch on fn_8001267C's own classification" shape (real
 * retail duplication, not shared here either). Case 33 blends `self`'s
 * position toward a fixed target using `self->0x50/0x58`/`self->0x5C/
 * 0x64` weights, then runs the exact same collision-dispatch tail as
 * UpdateSwingRotationMovementState.c's own ending. After the switch, if the level has a
 * hazard sound slot (`g_resolvedCourseHandle.hazardSoundSlot`) and the state is one of
 * 0x11/0x13/0x18/0x1E, accumulates farg0 into `obj->0x11C` and fires
 * `StartActorEvent` once it crosses a threshold; if `obj->0x7A>=7`, checks
 * `ComputeXZDistance` against `kFloatEpsilon` for `AddPlayerSlotFloatDelta`;
 * if this actor owns the level's "active" slot, re-derives the same
 * course-state cross-product axes as the entry block and checks
 * `g_levelData->0x85F0` against several difficulty-scaled Y thresholds
 * to flag a sticky-error counter; finally releases `obj->0x120`'s pool
 * node once the state leaves 0x18/0x19.
 *
 * NonMatching first pass: control flow/field offsets/call arguments
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_800114F4_text.s) and the self-relative
 * `jumptable_80166498` (game/GameStates_2.c).
 */
void DispatchActorMovementState(Actor *arg0, RenderSlotExtraData *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;

    if (*(u32 *) (obj + 0) & 0x80) {
        s32 slot = (s32) AllocSnapshotRingSlot();

        if (slot != 0) {
            RestoreActorSnapshot((ActorSnapshot *) slot, (Actor *) arg0, (RenderSlotExtraData *) arg1);
            *(u32 *) (obj + 0) |= 0x80;
        } else {
            RestoreActorSnapshot((ActorSnapshot *) ((u8 *) g_levelData + 0x7C0), (Actor *) arg0, (RenderSlotExtraData *) arg1);
        }

        {
            u8 *courseState = *(u8 **) ((u8 *) g_levelData + 0x298);

            if (!(*(u32 *) (courseState + 0x10) & 0x20000000)) {
                RefreshCourseBasis((Actor *) arg0, courseState);
            }
        }
        return;
    }

    *(Vec *) (obj + 0xec) = *(Vec *) (self + 0x38);
    *(u32 *) (obj + 0) &= ~0x2000;

    switch (*(u8 *) (obj + 0x7a)) {
    case 0:
    case 4:
        AdvanceAnimTimerAndEvaluate(arg0, farg0);
        RefineActorGroundY(arg0, arg1, (f32 *) (self + 0x38), *(f32 *) (obj + 0x9c));
        if (g_levelData->flags & 0x400) {
            g_levelData->flags &= ~0x400;
        }
        break;

    case 9:
        UpdateCorridorFollowQuickMovementState(arg0, arg1, farg0);
        break;
    case 10:
        UpdateCorridorFollowVariantMovementState(arg0, arg1, farg0);
        break;
    case 11:
        UpdateCorridorFollowMovementState(arg0, arg1, farg0);
        break;
    case 3:
        UpdateCorridorFollowQuickSoundMovementState(arg0, arg1, farg0);
        break;
    case 12:
    case 13:
        UpdateCorridorFallbackSearchMovementState(arg0, arg1, farg0);
        break;
    case 14:
    case 15:
        UpdateCorridorGroundNormalMovementState(arg0, arg1, farg0);
        break;
    case 6:
    case 32:
        UpdateTexturedSurfaceRollMovementState(arg0, arg1, farg0);
        break;
    case 31:
        UpdateHitReactionMovementState(arg0, arg1, farg0);
        break;
    case 25:
        UpdateGroundLedgeProbeMovementState(arg0, arg1, farg0);
        break;

    case 16: {
        u8 *node;
        s32 atEnd;
        Vec pos;

        node = AdvanceTrackCursor((Actor *) arg0, obj, farg0, &atEnd);

        pos = *(Vec *) node;
        *(Vec *) (self + 0x38) = pos;

        {
            Vec vecA;
            Vec vecB;
            Vec delta2;

            GetAttachPointPositions((Actor *) arg0, 2, g_trackSegmentPoints, &vecB, 0);
            ComputeNormalizedDelta(&vecA, &vecB, &delta2);

            SubVec(&delta2, &vecA, &delta2);
            if (!(NormalizeVec3(&delta2) < lbl_8029CB08)) {
                Vec axis;
                f32 angle;

                CrossVec(&vecA, &delta2, &axis);
                NormalizeVec3(&axis);
                angle = GetReflectionAngle(DotVec(&vecA, &delta2));
                {
                    Mtx44 rotMtx;
                    AxisAngleToMtx44(rotMtx, &axis, angle);
                    TransformAndNormalizeVectors(rotMtx, self + 0x44, self + 0x44, 3);
                }
            }
        }

        {
            void *hitOut;
            s32 kind;

            kind = fn_8001267C(arg0, arg1, 4, &pos, &hitOut);
            if (kind == 2 || kind == 3) {
                if (kind == 2 && !(*(u8 *) (*(u8 **) (obj + 0x118) + 0x26) & 2) && (((g_levelData->flags & 0x08000000) ? -1 : g_levelData->pendingEvent) != 0xA) && hitOut != NULL && (*(u32 *) ((u8 *) hitOut + 0x10) & 0x1000)) {
                    FireActorMovementEvent(arg0, 0x12);
                } else {
                    FireActorMovementEvent(arg0, 0x11);
                }

                NormalizeVec3Into(self + 0x5c, obj + 0xf8);
                CrossVec(&g_unitAxes[1], (Vec *) (obj + 0xf8), (Vec *) (self + 0x44));
                *(f32 *) (self + 0x50) = *(f32 *) (&g_unitAxes[1]);
                *(f32 *) (self + 0x54) = g_unitAxes[1].y;
                *(f32 *) (self + 0x58) = g_unitAxes[1].z;
            }
        }
        break;
    }

    case 17:
        UpdateYBlendMovementState(arg0, arg1, farg0);
        break;
    case 18:
        UpdateYWindowMovementState(arg0, arg1, farg0);
        break;
    case 19:
        UpdateSwingRotationMovementState(arg0, arg1, farg0);
        break;
    case 20:
    case 21:
        UpdateSwingCorridorMovementState(arg0, arg1, farg0);
        break;
    case 22:
        UpdateCorridorLandingSearchMovementState(arg0, arg1, farg0);
        break;
    case 23:
        UpdateHoleCompletionMovementState(arg0, arg1, farg0);
        break;

    case 1:
        *(u16 *) (obj + 0x7e) = 0;
        RefineActorGroundY(arg0, arg1, (f32 *) (self + 0x38), *(f32 *) (obj + 0x9c));
        break;

    case 2:
        UpdateCorridorFollowDelayedMovementState(arg0, arg1, farg0);
        break;

    case 5: {
        u8 *track = *(u8 **) (obj + 0x110);
        u16 cursor = *(u16 *) (track + 0x7E);

        if (cursor >= *(u32 *) (obj + 0x2c)) {
            *(Vec *) (self + 0x38) = *(Vec *) (obj + 0x20);
            *(u8 *) (obj + 0x7a) = 8;
            break;
        }

        *(Vec *) (self + 0x38) = *(Vec *) (*(u8 **) (*(u8 **) (track + 0x78) + 0x14) + cursor * 0xC);
        *(u16 *) (track + 0x7E) = cursor + 2;

        {
            Vec vecA;
            Vec vecB;
            Vec delta2;

            GetAttachPointPositions((Actor *) arg0, 2, g_trackSegmentPoints, &vecB, 0);
            ComputeNormalizedDelta(&vecA, &vecB, &delta2);

            TrackSegmentDirection(obj, &delta2);
            if (!(NormalizeVec3(&delta2) < lbl_8029CB08)) {
                Vec axis;
                f32 angle;

                CrossVec(&vecA, &delta2, &axis);
                NormalizeVec3(&axis);
                angle = GetReflectionAngle(DotVec(&vecA, &delta2));
                {
                    Mtx44 rotMtx;
                    AxisAngleToMtx44(rotMtx, &axis, angle);
                    TransformAndNormalizeVectors(rotMtx, self + 0x44, self + 0x44, 3);
                }
            }
        }
        break;
    }

    case 24:
        UpdateScrollSurfaceMovementState(arg0, arg1, farg0);
        break;
    case 26:
    case 29:
        UpdateSurfaceSlideMovementState(arg0, arg1, farg0);
        break;
    case 7:
        AdvanceAnimTimerAndEvaluate(arg0, farg0);
        break;
    case 27:
        UpdateGroundSlideMovementState(arg0, arg1, farg0);
        break;
    case 28:
        UpdateGroundProbeMovementState(arg0, arg1, farg0);
        break;

    case 33: {
        f32 wB, wA;
        Vec moved;

        AdvanceAnimTimerAndEvaluate(arg0, farg0);

        wB = *(f32 *) (obj + 0xa8);
        wA = *(f32 *) (obj + 0xa4);

        ScaleAddVec(&moved, (Vec *) (self + 0x50), wB, (Vec *) (self + 0x38));
        ScaleAddVec(&moved, (Vec *) (self + 0x5c), wA, &moved);
        *(Vec *) (self + 0x38) = moved;

        if (*(u32 *) (obj + 0) & 0x80000000U) {
            FireActorMovementEvent(arg0, *(u8 *) (obj + 0x7b));
        }

        EnsureProbeOffset((Actor *) arg0, obj);

        {
            u8 *hitNode = NULL;
            f32 vecB[3];
            u8 st[0x30];

            AddVec((Vec *) (st + 0x10), (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
            AddVec((Vec *) (st + 0x1c), (Vec *) (obj + 0xec), (Vec *) (obj + 0x104));
            vecB[0] = *(f32 *) (st + 0x1c);
            vecB[1] = *(f32 *) (st + 0x20);
            vecB[2] = *(f32 *) (st + 0x24);

            if (FindNodeHitBySweep((Actor *) arg0, (Actor **) (st + 0x8), (Vec *) (st + 0x1c), (Vec *) (st + 0x10), *(f32 *) (obj + 0x80)) != 0) {
                u8 kind = *(u8 *) ((u8 *) *(void **) (st + 0x8) + 0x16);

                switch (kind) {
                case 12: {
                    s32 r = DispatchActorHit(*(void **) (st + 0x8), self, self + 0x38);
                    u8 sub = *(u8 *) ((u8 *) *(void **) (st + 0x8) + 0x17);
                    if (!((sub == 2 || sub == 0x13) && r == 2)) {
                        hitNode = *(u8 **) (st + 0x8);
                    }
                    break;
                }
                case 4:
                    fn_8003E3D4(*(void **) (st + 0x8), self, self + 0x38);
                    hitNode = *(u8 **) (st + 0x8);
                    break;
                default:
                    hitNode = *(u8 **) (st + 0x8);
                    break;
                }
            }

            if (hitNode != NULL) {
                u8 state = *(u8 *) (obj + 0x7a);
                s32 skip = 0;

                if (state == 8 || state == 7) {
                    skip = 1;
                }

                if (!skip && ((*(u32 *) (hitNode + 0x10) & 0x200104) == 4)) {
                    *(void **) (obj + 4) = hitNode;

                    EnsureProbeOffset((Actor *) arg0, obj);

                    {
                        f32 vecC[3];
                        u8 st2[0x30];
                        AddVec((Vec *) (st2 + 0x10), (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
                        AddVec((Vec *) (st2 + 0x1c), (Vec *) (obj + 0xec), (Vec *) (obj + 0x104));
                        vecC[0] = *(f32 *) (st2 + 0x1c);
                        vecC[1] = *(f32 *) (st2 + 0x20);
                        vecC[2] = *(f32 *) (st2 + 0x24);
                        if (PushSweepEndOutOfNode((Actor *) hitNode, arg0, (Vec *) (st2 + 0x28), (Vec *) (st2 + 0x1c), *(f32 *) (obj + 0x80)) != 0) {
                            SubVec((Vec *) (self + 0x38), (Vec *) (st2 + 0x1c), (Vec *) (obj + 0x104));
                        }
                    }
                }
            }
        }
        break;
    }
    }

    if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
        u8 state = *(u8 *) (obj + 0x7a);
        if (state == 0x11 || state == 0x13 || state == 0x18 || state == 0x1E) {
            f32 accum = *(f32 *) (obj + 0x11c) + farg0;

            f32 whole;

            SplitFloatToFloat(&whole, accum);
            if (whole > *(f32 *) (obj + 0x11c)) {
                s32 idx;

                if (state == 0x18) {
                    idx = 3;
                } else if (state == 0x1E) {
                    idx = 0xA;
                } else {
                    idx = 1;
                }
                StartActorEvent(g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) idx, (s32) whole);
            }
            *(f32 *) (obj + 0x11c) = accum;
        }
    }

    if ((u8) *(u8 *) (obj + 0x7a) >= 7U) {
        Vec delta;
        f32 dist;

        SubVecXZ(&delta, (Vec *) (self + 0x38), (Vec *) (obj + 0xec));
        dist = ComputeXZDistance(&delta.x);

        if (dist > lbl_8029CB08) {
            AddPlayerSlotFloatDelta(0, dist);
            if ((u8) *(u8 *) (obj + 0x7a) == 0x13) {
                AddPlayerSlotFloatDelta(1, dist);
            }
        }
    }

    {
        u8 *activeSlot = (u8 *) g_levelData + *(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0;

        if (*(void **) (activeSlot + 0x24) == arg0) {
            u8 *courseState = *(u8 **) ((u8 *) g_levelData + 0x298);
            s32 nudge = 0;
            u8 diff;

            if (!(*(u32 *) (courseState + 0x10) & 0x20000000)) {
                RefreshCourseBasis((Actor *) arg0, courseState);
            }

            diff = *(u8 *) ((u8 *) g_levelData + 0x85F0);
            switch (diff) {
            case 0x14: {
                u8 state = *(u8 *) (obj + 0x7a);
                if (state != 8 && state != 7 && *(f32 *) (self + 0x3c) < lbl_8029CB24) {
                    IncrementStickyErrorCounter();
                }
                break;
            }
            case 0x15:
            case 0x16:
            case 0x17: {
                u8 state = *(u8 *) (obj + 0x7a);
                if (state != 8 && state != 7 && *(f32 *) (self + 0x3c) < lbl_8029CB28) {
                    IncrementStickyErrorCounter();
                }
                break;
            }
            case 0x18:
            case 0x19:
            case 0x1A:
            case 0x1B:
            case 0x1C:
                if (*(f32 *) (self + 0x3c) < lbl_8029CB2C) {
                    nudge = 1;
                }
                break;
            default:
                if (*(f32 *) (self + 0x3c) < *(f32 *) ((u8 *) g_scene->field0x1C + 0x24) - lbl_8029CB30) {
                    nudge = 1;
                }
                break;
            }

            if (nudge) {
                u8 *am = (u8 *) g_scene->activeView;
                g_levelData->flags |= 0x420;
                if (*(u8 *) (am + 0x2F0) != 4) {
                    *(u8 *) (am + 0x2F0) = 4;
                }
            }

            PushActorSnapshot((Actor *) arg0, (RenderSlotExtraData *) arg1);
        }
    }

    if (*(void **) (obj + 0x120) != NULL) {
        u8 state = *(u8 *) (obj + 0x7a);
        if (state != 0x19 && state != 0x18) {
            ReleasePoolNode(*(void **) (self + 0xC), *(void **) (obj + 0x120));
            *(void **) (obj + 0x120) = NULL;
        }
    }
}
