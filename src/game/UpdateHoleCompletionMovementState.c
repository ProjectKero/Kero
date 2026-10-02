#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/EnsureProbeOffset.h"
#include "game/InitPadRumbleChannelTable.h"
#include "game/Scene.h"
#include <dolphin/mtx.h>
#include <dolphin/mtx.h>
#include "game/RenderSlotAnim.h"
#include "game/RotatePoint.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/Vec3NormalizeH.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/NormalizeVec3Into.h"
#include "game/ComputeNormalizedXZDelta.h"
#include "game/CollectSweepHits.h"
#include "game/CopySceneSlotView.h"
#include "game/ActivateSceneView.h"
#include "game/ResolvedCourseHandle.h"
#include "game/FireActorMovementEvent.h"
#include "game/OctreeCollision.h"
#include "game/SimulateProjectileLanding.h"
#include "game/SharedConstants.h"
#include "game/PsVec.h"
#include "game/fabsf.h"
#include "game/ActorGroundFrame.h"
#include "game/AdvanceTrackCursor.h"

extern s16 lbl_80169554[]; /* per-hazard marker-callback-index table, indexed by GetCoursePlanetIndex()'s own return - real element count/shape unconfirmed */
extern const f32 lbl_8029CAD8;
extern const f32 lbl_8029CB68;
extern const f32 lbl_8029CB70;

/* Still-undecompiled callees OUTSIDE this pass's own scope - signatures
 * inferred strictly from THIS function's own real disasm at each call
 * site, not independently confirmed against their own bodies. */
#include "game/RefineActorGroundY.h"
#include "game/fn_8004F678.h"
/* SetVec3.h/SetupVec3AddPairedSingle.h - real headers, used directly (was flagged
 * by a scattered-extern scan: local externs here disagreed with both on
 * type AND arg count - see the SetupVec3AddPairedSingle call site's own comment for the
 * real bug this uncovered). */
#include "game/SetVec3.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/SceneCamera.h"
/* StartActorEvent.h - real header (confirmed via other real callers
 * FinishHitReaction.c/ObjectTriggerCheck.c). Ground-truth disasm at both
 * of this file's own call sites (0x80017178/0x800174d0) confirms retail
 * really does pass the `g_resolvedCourseHandle.hazardSoundSlot` s16 value already being read
 * for the surrounding `!= 0` gate as the real 2nd argument, plus a 3rd
 * `(void *) 2` and a 4th `0` - this file's local extern/call sites were
 * missing that 2nd argument entirely (dropping the gate value on the
 * floor instead of forwarding it), a real bug now fixed. */
#include "game/StartActorEvent.h"
/* Real 6-arg signature (game/InitRumbleChannelPattern.h) - this file's own
 * local extern/call sites were missing the real 2nd argument (the channel
 * index, `(s8) *(slot+0x91)` - already being read for the surrounding
 * `>= 0` gate but dropped on the floor instead of forwarded), confirmed
 * via ground-truth disasm at both of this file's own call sites
 * (0x800171e0/0x8001766c: r4 stays live from the `lbz`/`extsb.` gate
 * check straight through to the `bl`), same class of bug as the
 * StartActorEvent call sites above. Fixed. */
#include "game/InitRumbleChannelPattern.h"
#include "game/FindGroundHeight.h"
#include "game/CommitSwingHitReaction.h"
#include "game/AddPlayerSlotCounterDelta.h"
#include "game/GetCoursePlanetIndex.h"
#include "game/fn_8003E3D4.h"
#include "game/PushSweepEndOutOfNode.h"
#include "game/FindNodeHitBySweep.h"
#include "game/DispatchActorHit.h"
#include "game/AbandonGroundMovement.h"
#include "game/UnitAxes.h"

/**
 * @note Address: 0x80016ADC
 * @note Size: 0x1844
 * @note Match: 85.59% (fuzzy)
 *
 * Sibling of UpdateCorridorFollowMovementState/UpdateCorridorFollowVariantMovementState/UpdateSwingRotationMovementState/UpdateGroundProbeMovementState/
 * UpdateSwingCorridorMovementState (same actor movement/collision cluster) - shares their
 * exact collision-dispatch tail verbatim.
 *
 * On entry, if `obj->0x0` bit 0x800 is set, resets the slide/velocity
 * fields (`obj->0x6C.../0x74`, `obj->0x2C.../0x34`) and, if the level
 * is in course-select mode (`g_levelData->0 == 3`), fires a UI-camera
 * pan effect (CopySceneSlotView/ActivateSceneView/SetVec3/SetupVec3AddPairedSingle/
 * SetSceneCameraLookAt). If bit 0x80000000 is set (a "final hole" state), adopts
 * the cached or freshly-queried ground node's normal into `arg0->0x50/
 * 0x54/0x58` (via SeatActorOnGroundNode / SeatActorOnCachedGround), dispatches on the
 * resulting duration bucket (`arg1->0x114`) to either fire a hazard
 * marker callback + FireActorMovementEvent event 6, or AbandonGroundMovement, and returns.
 *
 * Otherwise (the main per-frame path): if none of bits 0x1A are set,
 * advances the corridor cursor exactly like UpdateCorridorFollowVariantMovementState's own corridor-
 * advance block, normalizes the remaining delta into `arg1->0xF8...`,
 * and on cursor completion either finishes the hole (course-clear UI:
 * StartActorEvent/AddPlayerSlotCounterDelta/PlaySfxAtPositionB/
 * InitRumbleChannelPattern/fn_8004F678) or runs the shared collision-dispatch tail.
 * Then branches on `arg1->0xB8` (a frame/phase counter): below 0x425,
 * blends toward the cached target unless bit 0x10 is set, then runs
 * the shared tail; at/above it, if bit 2 isn't set, either (bit 8 clear)
 * spawns a splash/impact hit-reaction node (SimulateProjectileLanding/CollectSweepHits)
 * gated on the delta's dot sign, or (bit 8 set) re-scans the corridor
 * for the next node and runs a SECOND collision-dispatch tail variant,
 * or (bits 0x10/no-hit-node) calls RefineActorGroundY and forwards to
 * CommitSwingHitReaction or adopts the resulting ground normal. Finally, if bit 2
 * isn't set, classifies the shot via FindGroundHeight (0 = still short unless
 * `g_scene->0x1C->0x364` reads a fixed "hole sunk" marker value;
 * 3/4 = sunk, adopting the hit node on 3) and sets bit 2 once resolved.
 *
 * NonMatching: control flow/field offsets/call arguments cross-checked
 * against ground-truth disasm (build/GKREB2/asm/auto_01_80014928_text.s).
 *
 * REAL BUGS found and fixed 2026-09-10 (fresh rawdiff - "first pass"
 * had never actually been checked against retail bytes): 64.12% ->
 * 67.50% fuzzy from 3 real fixes:
 *  1) `g_levelData->0` (the course-select-mode dispatch byte) was read
 *     as `s32` in 2 places; retail's own `lbz`/`cmpwi` (not `cmplwi`)
 *     confirm it's `s8`, matching the surrounding actor struct's other
 *     narrow-field conventions.
 *  2) The `other == NULL` "no impact partner" fallback wrongly zeroed
 *     `delta`; ground truth shows a real blend (`obj->0x60 * lbl_8029CAD0
 *     + self->0x38`, via ScaleAddVec)
 *     - and the `other != NULL` branch was ALSO missing a 2nd pass of
 *     the exact same blend applied to `ComputeNormalizedXZDelta`'s own
 *     result (`delta = delta * lbl_8029CAD0 + self->0x38` again, not a
 *     one-shot normalize). `SetVec3`'s 3rd argument was also
 *     missing a `lbl_8029CADC +` bias on `delta.y`.
 *  3) The `g_levelData->0 == 3` "final hole" branch (`arg0->0x80000000`)
 *     had an entirely unimplemented block - ground truth disasm shows a
 *     real straight-line 0x30-byte (Mtx44-sized) word copy from
 *     `g_scene->0xC` into `ActivateSceneView(g_scene, 0)`'s
 *     return value (a per-slot UI course-clear stat copy), previously
 *     left as an empty `{}` with a "out of independent scope" comment
 *     that was simply wrong - it's very much in scope, just not
 *     reverse-engineered yet at the time that comment was written.
 *
 * The ground-node / cached-record normal adoption goes through the shared
 * ActorGroundFrame helpers (retail's inlined sequence), which cross the real
 * node normal rather than the old tangent. Remaining gap: register allocation
 * and per-call-site scheduling.
 */
void UpdateHoleCompletionMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    f32 pos0[3];

    if (*(u32 *) (obj + 0) & 0x800) {
        *(u32 *) (obj + 0) &= ~0x481A;
        *(f32 *) (obj + 0x6c) = lbl_8029CAD4;
        *(f32 *) (obj + 0x70) = lbl_8029CB14 * *(f32 *) (obj + 0x18);
        *(f32 *) (obj + 0x74) = lbl_8029CAD4;
        *(f32 *) (obj + 0x2c) = lbl_8029CAD4;
        *(f32 *) (obj + 0x30) = lbl_8029CAD4;
        *(f32 *) (obj + 0x34) = lbl_8029CAD4;

        if (*(s8 *) g_levelData == 3) {
            u8 *other = *(u8 **) (obj + 4);
            Vec delta;
            SceneView *fx;

            if (other == NULL) {
                ScaleAddVec(&delta, (Vec *) (obj + 0x60), lbl_8029CAD0, (Vec *) (self + 0x38));
            } else {
                ComputeNormalizedXZDelta(&delta, (Vec *) (other + 0x38), (Vec *) (self + 0x38));
                ScaleAddVec(&delta, &delta, lbl_8029CAD0, (Vec *) (self + 0x38));
            }

            {
                Scene *scene = g_scene;

                CopySceneSlotView(scene, 2, 0);
                fx = ActivateSceneView(scene, 2);
            }
            /* Real bug fixed via ground-truth disasm at 0x80016c50: retail
             * passes (fx, arg0, ...) - r3 is ActivateSceneView's just-returned
             * value (fx), NOT the original arg0, and r4 (arg0, still live
             * in the callee-saved r30 from this function's own prologue)
             * is a real 2nd `srcVec` pointer argument that was missing
             * entirely - matches SetupVec3AddPairedSingle's real 5-arg header, used
             * identically at every OTHER call site in the project. */
            SetupVec3AddPairedSingle(fx, arg0, lbl_8029CAD4, lbl_8029CAD8, lbl_8029CAD4);
            SetVec3(&fx->camera.eye.x, delta.x, lbl_8029CADC + delta.y, delta.z);
            SetSceneCameraLookAt(&fx->camera, &fx->camera.eye, (Vec *) (self + 0x38), &g_unitAxes[1]);
            *(u8 *) ((u8 *) fx + 0x2f0) = 4;
        }
    }

    if (*(u32 *) (obj + 0) & 0x80000000U) {
        u8 *hit;
        s32 kind;

        if (*(s8 *) g_levelData == 3) {
            u8 *src = (u8 *) g_scene->activeView;
            u8 *dst = (u8 *) ActivateSceneView(g_scene, 0);

            *(Vec *) (dst + 0x0) = *(Vec *) (src + 0x0);
            *(s32 *) (dst + 0xc) = *(s32 *) (src + 0xc);
            *(s32 *) (dst + 0x10) = *(s32 *) (src + 0x10);
            *(s32 *) (dst + 0x14) = *(s32 *) (src + 0x14);
            *(s32 *) (dst + 0x18) = *(s32 *) (src + 0x18);
            *(s32 *) (dst + 0x1c) = *(s32 *) (src + 0x1c);
            *(s32 *) (dst + 0x20) = *(s32 *) (src + 0x20);
            *(s32 *) (dst + 0x24) = *(s32 *) (src + 0x24);
            *(s32 *) (dst + 0x28) = *(s32 *) (src + 0x28);
            *(s32 *) (dst + 0x2c) = *(s32 *) (src + 0x2c);
        }

        hit = *(u8 **) (obj + 8);
        if (hit == NULL) {
            u8 *fresh = FindNearestNodeAndCacheResult(g_scene->field0x1C, self + 0x38);
            if (fresh != NULL) {
                SeatActorOnGroundNode((Actor *) arg0, (Vec *) fresh);
                kind = 1;
            } else {
                kind = 0;
            }
        } else {
            SeatActorOnCachedGround((Actor *) arg0, (Actor *) hit);
            kind = 2;
        }

        if (kind == 1) {
            *(u16 *) (obj + 0x114) = *(u16 *) ((u8 *) g_scene->field0x1C + 0x370);
            if (*(u16 *) (obj + 0x114) == 0x8000) {
                if (!(g_levelData->flags & 0x20)) {
                    PlaySfxAtPositionB(0x118, self + 0x38, 100.0f);
                    g_levelData->flags |= 0x20;
                }
                FireActorMovementEvent(arg0, 6);
                return;
            }
        }
        AbandonGroundMovement(arg0, arg1);
        return;
    }

    if (!(*(u32 *) (obj + 0) & 0x1A)) {
        u8 *node;
        s32 atEnd;

        node = AdvanceTrackCursor((Actor *) arg0, obj, farg0, &atEnd);

        pos0[0] = *(f32 *) (node + 0);
        pos0[1] = *(f32 *) (node + 4);
        pos0[2] = *(f32 *) (node + 8);

        if (!atEnd) {
            void *tree = g_scene->field0x1C;
            OctreeNode *list = CollectLeavesInBox(tree, (Vec *) (self + 0x38), (Vec *) pos0);
            if (list != NULL) {
                f32 planeY;
                Vec *plane = FindNearestFaceInLeaves(tree, list, pos0, &planeY);

                if (plane != NULL && planeY < lbl_8029CAD4) {
                    ScaleAddVec((Vec *) pos0, plane, -planeY, (Vec *) pos0);
                }
            }
            goto tail_common;
        }

        if (*(void **) (obj + 4) == NULL) {
            *(u32 *) (obj + 0) |= 0x10;

            if (!(g_levelData->flags & 0x820)) {
                if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                    StartActorEvent(g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 2, 0);
                }
                AddPlayerSlotCounterDelta(2, 1);
            }

            {
                s16 markerIdx = lbl_80169554[GetCoursePlanetIndex()];
                if (markerIdx >= 0) {
                    PlaySfxAtPositionB((u16) markerIdx, self + 0x38, 100.0f);
                }
            }

            {
                u8 *slot = (u8 *) g_levelData + *(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0;
                s8 idx = (s8) *(u8 *) (slot + 0x91);
                if (idx >= 0) {
                    InitRumbleChannelPattern(g_padRumbleChannels, idx, lbl_8029CB64, lbl_8029CB68, lbl_8029CB6C, lbl_8029CAD4);
                }
            }

            g_levelData->flags &= ~0x4000000;
            fn_8004F678();

            EnsureProbeOffset((Actor *) arg0, obj);
            {
                f32 vecB[3];
                u8 st[0x30];
                AddVec((Vec *) (st + 0x10), (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
                AddVec((Vec *) (st + 0x1c), (Vec *) (obj + 0xec), (Vec *) (obj + 0x104));
                vecB[0] = *(f32 *) (st + 0x1c);
                vecB[1] = *(f32 *) (st + 0x20);
                vecB[2] = *(f32 *) (st + 0x24);

                if (FindNodeHitBySweep((Actor *) arg0, (Actor **) (st + 0x8), (Vec *) (st + 0x1c), (Vec *) (st + 0x10), *(f32 *) (obj + 0x80)) != 0) {
                    u8 hkind = *(u8 *) (*(u8 **) (st + 8) + 0x16);
                    if (hkind == 12) {
                        DispatchActorHit(*(void **) (st + 0x8), self, st + 0x10);
                    } else if (hkind == 4) {
                        fn_8003E3D4(*(void **) (st + 0x8), self, st + 0x10);
                    }
                }

                {
                    u8 state = *(u8 *) (obj + 0x7a);
                    if (state == 8 || state == 7) {
                        *(f32 *) (self + 0x38) = pos0[0];
                        *(f32 *) (self + 0x3c) = pos0[1];
                        *(f32 *) (self + 0x40) = pos0[2];
                        return;
                    }
                }
            }
            goto tail_common;
        }

    tail_common:
        if (*(void **) (obj + 4) != NULL) {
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
                    u8 hkind = *(u8 *) (*(u8 **) (st + 8) + 0x16);
                    if (hkind == 12) {
                        s32 r = DispatchActorHit(*(void **) (st + 0x8), self, st + 0x10);
                        u8 sub = *(u8 *) (*(u8 **) (st + 8) + 0x17);
                        if (!((sub == 2 || sub == 0x13) && r == 2)) {
                            hitNode = *(u8 **) (st + 8);
                        }
                    } else if (hkind == 4) {
                        fn_8003E3D4(*(void **) (st + 0x8), self, st + 0x10);
                        hitNode = *(u8 **) (st + 8);
                    } else {
                        hitNode = *(u8 **) (st + 8);
                    }
                }

                if (hitNode != NULL) {
                    if (!(g_levelData->flags & 0x820)) {
                        if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                            StartActorEvent(g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 2, 0);
                        }
                        AddPlayerSlotCounterDelta(2, 1);
                    }
                    {
                        s16 markerIdx = lbl_80169554[GetCoursePlanetIndex()];
                        if (markerIdx >= 0) {
                            PlaySfxAtPositionB((u16) markerIdx, self + 0x38, 100.0f);
                        }
                    }

                    {
                        u8 state = *(u8 *) (obj + 0x7a);
                        if (state == 8 || state == 7) {
                            *(f32 *) (self + 0x38) = pos0[0];
                            *(f32 *) (self + 0x3c) = pos0[1];
                            *(f32 *) (self + 0x40) = pos0[2];
                            return;
                        }
                    }

                    *(u32 *) (obj + 0) |= 0x10;

                    EnsureProbeOffset((Actor *) arg0, obj);

                    {
                        f32 vecC[3];
                        u8 st2[0x30];
                        AddVec((Vec *) (st2 + 0x10), (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
                        AddVec((Vec *) (st2 + 0x1c), (Vec *) (obj + 0xec), (Vec *) (obj + 0x104));
                        vecC[0] = *(f32 *) (st2 + 0x1c);
                        vecC[1] = *(f32 *) (st2 + 0x20);
                        vecC[2] = *(f32 *) (st2 + 0x24);
                        if (PushSweepEndOutOfNode(*(void **) (obj + 4), arg0, (Vec *) (st2 + 0x28), (Vec *) (st2 + 0x1c), *(f32 *) (obj + 0x80)) != 0) {
                            SubVec((Vec *) (self + 0x38), (Vec *) (st2 + 0x1c), (Vec *) (obj + 0x104));
                        }
                    }

                    {
                        u8 *slot = (u8 *) g_levelData + *(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0;
                        s8 idx = (s8) *(u8 *) (slot + 0x91);
                        if (idx >= 0) {
                            InitRumbleChannelPattern(g_padRumbleChannels, idx, lbl_8029CB64, lbl_8029CB68, lbl_8029CB6C, lbl_8029CAD4);
                        }
                    }
                    g_levelData->flags &= ~0x4000000;
                    fn_8004F678();
                }
            }
        }

        *(f32 *) (self + 0x38) = pos0[0];
        *(f32 *) (self + 0x3c) = pos0[1];
        *(f32 *) (self + 0x40) = pos0[2];
    }

    if ((u32) *(u32 *) (obj + 0xb8) < 0x425U) {
        AdvanceAnimTimerAndEvaluate(arg0, farg0);

        if (!(*(u32 *) (obj + 0) & 0x10)) {
            ScaleAddVec((Vec *) (self + 0x38), (Vec *) (self + 0x5c), *(f32 *) (obj + 0xa4), (Vec *) (self + 0x38));
        }

        EnsureProbeOffset((Actor *) arg0, obj);

        {
            f32 vecB[3];
            u8 st[0x30];
            AddVec((Vec *) (st + 0x10), (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
            AddVec((Vec *) (st + 0x1c), (Vec *) (obj + 0xec), (Vec *) (obj + 0x104));
            vecB[0] = *(f32 *) (st + 0x1c);
            vecB[1] = *(f32 *) (st + 0x20);
            vecB[2] = *(f32 *) (st + 0x24);

            if (FindNodeHitBySweep((Actor *) arg0, (Actor **) (st + 0x8), (Vec *) (st + 0x1c), (Vec *) (st + 0x10), *(f32 *) (obj + 0x80)) != 0) {
                u8 hkind = *(u8 *) (*(u8 **) (st + 8) + 0x16);
                s32 skip = 0;
                if (hkind == 12) {
                    s32 r = DispatchActorHit(*(void **) (st + 0x8), self, self + 0x38);
                    u8 sub = *(u8 *) (*(u8 **) (st + 8) + 0x17);
                    if ((sub == 2 || sub == 0x13) && r == 2) {
                        skip = 1;
                    }
                } else if (hkind == 4) {
                    fn_8003E3D4(*(void **) (st + 0x8), self, self + 0x38);
                }
                if (!skip) {
                    u8 state = *(u8 *) (obj + 0x7a);
                    if (state == 8 || state == 7) {
                        return;
                    }
                }
            }
        }
    } else if (!(*(u32 *) (obj + 0) & 2)) {
        if (!(*(u32 *) (obj + 0) & 8)) {
            if (*(void **) (obj + 4) == NULL || (*(u32 *) (obj + 0) & 0x10)) {
                f32 dot;
                f32 nudge[3];
                MotionSweep *marker;

                {
                    Vec *tangent = (Vec *) (self + 0x5c);

                    if (fabsf(*(f32 *) (self + 0x60)) > lbl_8029CB70) {
                        tangent = (Vec *) (self + 0x50);
                    }
                    dot = DotVec((Vec *) (obj + 0xf8), tangent);
                }
                if (dot < lbl_8029CAD4) {
                    nudge[0] = *(f32 *) (obj + 0xf8);
                    nudge[1] = lbl_8029CAD4;
                    nudge[2] = *(f32 *) (obj + 0x100);
                } else {
                    nudge[0] = -*(f32 *) (obj + 0xf8);
                    nudge[1] = lbl_8029CAD4;
                    nudge[2] = -*(f32 *) (obj + 0x100);
                }

                marker = *(MotionSweep **) (obj + 0x110);
                marker->angle = lbl_8029CAD4;
                marker->sideAccel = lbl_8029CAD4;
                NormalizeVec3Into(&marker->anchor, nudge);
                marker->origin = *(Vec *) (self + 0x38);
                marker->speed = lbl_8029CAE4;
                *(Vec *) (obj + 0xf8) = marker->anchor;
                *(Vec *) (obj + 0xec) = *(Vec *) (self + 0x38);

                if (SimulateProjectileLanding(marker, &marker->landing, 1) != 0) {
                    CollectSweepHits(marker);
                    marker->unk7E = 0;
                } else {
                    AbandonGroundMovement(arg0, arg1);
                    return;
                }
            }

            *(u32 *) (obj + 0) |= 0x10000008;
            *(u32 *) (obj + 0xb8) = 0x53F;
        }

        {
            u8 *track = *(u8 **) (obj + 0x110);
            u8 *arr = *(u8 **) (track + 0x78);
            u16 cursor = *(u16 *) (track + 0x7e);
            u8 *node;
            s32 atEnd = 0;

            if ((s32) cursor >= *(s32 *) (arr + 8)) {
                atEnd = 1;
                node = *(u8 **) (arr + 0x14) + (*(s32 *) (arr + 8) - 1) * 0xC;
            } else {
                *(u16 *) (track + 0x7e) = cursor + 8;
                node = *(u8 **) (arr + 0x14) + cursor * 0xC;

                if (*(u32 *) (obj + 0) & 4) {
                    if (*(f32 *) (node + 4) == *(f32 *) (self + 0x3c)) {
                        *(u32 *) (obj + 0) = (*(u32 *) (obj + 0) & ~4) | 1;
                    }
                }

                {
                    Vec delta;
                    SubVec(&delta, (Vec *) node, (Vec *) (self + 0x38));
                    if (NormalizeVec3(&delta) > lbl_8029CB08) {
                        *(f32 *) (obj + 0xf8) = delta.x;
                        *(f32 *) (obj + 0xfc) = delta.y;
                        *(f32 *) (obj + 0x100) = delta.z;
                    }
                }
            }

            pos0[0] = *(f32 *) (node + 0);
            pos0[1] = *(f32 *) (node + 4);
            pos0[2] = *(f32 *) (node + 8);

            if (!atEnd) {
                if ((u32) *(u32 *) (obj + 0xb8) < 0x960U) {
                    AdvanceAnimTimerAndEvaluate(arg0, farg0);
                    if ((u32) *(u32 *) (obj + 0xb8) > 0x960U) {
                        *(u32 *) (obj + 0xb8) = 0x960;
                    }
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
                        u8 hkind = *(u8 *) (*(u8 **) (st + 8) + 0x16);
                        if (hkind == 12) {
                            s32 r = DispatchActorHit(*(void **) (st + 0x8), self, st + 0x10);
                            u8 sub = *(u8 *) (*(u8 **) (st + 8) + 0x17);
                            if (!((sub == 2 || sub == 0x13) && r == 2)) {
                                hitNode = *(u8 **) (st + 8);
                            }
                        } else if (hkind == 4) {
                            fn_8003E3D4(*(void **) (st + 0x8), self, st + 0x10);
                            hitNode = *(u8 **) (st + 8);
                        } else {
                            hitNode = *(u8 **) (st + 8);
                        }
                    }

                    if (hitNode != NULL) {
                        u8 state = *(u8 *) (obj + 0x7a);
                        if (state == 8 || state == 7) {
                            *(f32 *) (self + 0x38) = pos0[0];
                            *(f32 *) (self + 0x3c) = pos0[1];
                            *(f32 *) (self + 0x40) = pos0[2];
                            return;
                        }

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

                *(f32 *) (self + 0x38) = pos0[0];
                *(f32 *) (self + 0x3c) = pos0[1];
                *(f32 *) (self + 0x40) = pos0[2];
            } else {
                AdvanceAnimTimerAndEvaluate(arg0, farg0);
                {
                    f32 out[3];
                    s32 r = RefineActorGroundY(arg0, arg1, out, *(f32 *) (obj + 0x9c));
                    if (r == 0x10) {
                        *(u16 *) (obj + 0x114) = *(u16 *) ((u8 *) g_scene->field0x1C + 0x370);
                    } else {
                        *(u16 *) (obj + 0x114) = 0;
                    }
                    if (r & 4) {
                        CommitSwingHitReaction(arg0, arg1, farg0);
                    } else {
                        u8 *hit = *(u8 **) (obj + 8);
                        if (hit == NULL) {
                            u8 *fresh = FindNearestNodeAndCacheResult(g_scene->field0x1C, self + 0x38);
                            if (fresh != NULL) {
                                SeatActorOnGroundNode((Actor *) arg0, (Vec *) fresh);
                            }
                        } else {
                            SeatActorOnCachedGround((Actor *) arg0, (Actor *) hit);
                        }
                    }
                }
            }
        }
    } else {
        AdvanceAnimTimerAndEvaluate(arg0, farg0);
        {
            f32 out[3];
            s32 r = RefineActorGroundY(arg0, arg1, out, *(f32 *) (obj + 0x9c));
            if (r == 0x10) {
                *(u16 *) (obj + 0x114) = *(u16 *) ((u8 *) g_scene->field0x1C + 0x370);
            } else {
                *(u16 *) (obj + 0x114) = 0;
            }
            if (r & 4) {
                CommitSwingHitReaction(arg0, arg1, farg0);
            } else {
                u8 *hit = *(u8 **) (obj + 8);
                if (hit == NULL) {
                    u8 *fresh = FindNearestNodeAndCacheResult(g_scene->field0x1C, self + 0x38);
                    if (fresh != NULL) {
                        SeatActorOnGroundNode((Actor *) arg0, (Vec *) fresh);
                    }
                } else {
                    SeatActorOnCachedGround((Actor *) arg0, (Actor *) hit);
                }
            }
        }
    }

    if (!(*(u32 *) (obj + 0) & 2)) {
        void *hitOut;
        s32 kind = FindGroundHeight(arg0, arg1, &hitOut);
        switch (kind) {
        case 0:
            if (*(f32 *) ((u8 *) g_scene->field0x1C + 0x364) == lbl_8029CB74) {
                *(u32 *) (obj + 0) |= 2;
                return;
            }
            break;
        case 3:
            *(void **) (obj + 8) = hitOut;
            /* fallthrough */
        case 4:
            *(u32 *) (obj + 0) |= 2;
            break;
        default:
            break;
        }
    }
}
