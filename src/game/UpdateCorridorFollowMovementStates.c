#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/EnsureProbeOffset.h"
#include "game/ActorProbeTail.h"
#include "game/AdvanceTrackCursor.h"
#include "game/AlignToTrackSegment.h"
#pragma inline_max_size(10000)
#pragma inline_max_total_size(100000)
#include "game/FloorBoundAt.h"
#include "game/InitPadRumbleChannelTable.h"
#include "game/FindFirstGroundHit.h"
#include "game/RefineActorGroundY.h"
#include "game/Scene.h"
#include "game/RenderSlotAnim.h"
#include "game/FireActorMovementEvent.h"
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
#include "game/GetStickWorldDirection.h"
#include "game/fn_8003E3D4.h"
#include "game/fn_8004F6A4.h"
#include "game/PushSweepEndOutOfNode.h"
#include "game/FindNodeHitBySweep.h"
#include "game/ResolvedCourseHandle.h"
#include "game/SharedConstants.h"
#include "game/PsVec.h"
#include <dolphin/mtx.h>
#include "game/TransformAndNormalizeVectors.h"
#include "game/FindGroundHeightWithOctree.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/DispatchActorHit.h"


#include "game/DispatchActorMovementState.h"

/* Still-undecompiled callees OUTSIDE this pass's assigned address range
 * (all well below 0x80011000) - left as evidenced externs rather than
 * chased transitively, per this pass's own scope. Signatures below are
 * inferred strictly from THIS function's own real disasm at each call
 * site (registers actually populated immediately before each `bl`), not
 * independently confirmed against FindFirstGroundHit/FindNodeHitBySweep/PushSweepEndOutOfNode's
 * own bodies. */

/* FindFirstGroundHit: `out` is a pointer into the MIDDLE of a caller-
 * owned scratch record - confirmed via disasm because the SAME physical
 * stack bytes get read at both NEGATIVE and POSITIVE offsets relative to
 * different calls' own `out` argument in this very function (see the
 * `st` scratch frame below, modeled as one flat buffer rather than
 * several named locals specifically to preserve that real aliasing).
 * Returns a 0-4 band code that the caller uses to pick one of the
 * fields `out` wrote. Real canonical signature is 3-arg (game/
 * FindFirstGroundHit.h); 2nd param genuinely unread, filled with 0 at these
 * 2-arg-only call sites. */

/* FindNodeHitBySweep/PushSweepEndOutOfNode: both take 4 pointer args (GPR r3-r6) then one
 * float, the sweep threshold (f1). Neither reads f2/f3 on entry (each
 * loads them fresh before first use). PushSweepEndOutOfNode additionally takes a
 * leading node pointer (the hit result from a prior FindNodeHitBySweep call)
 * ahead of `self`. */

#include "game/InitRumbleChannelPattern.h"

/* UpdateCorridorFallbackSearchMovementState now has a real confirmed header
 * (game/UpdateCorridorFallbackSearchMovementState.h, f32 return - the
 * function itself has since been landed in
 * game/GroundProbeAndHitReactionMovementStates.c) - was a stale local
 * void-return extern here, harmless since both call sites below discard
 * the result, now uses the real header instead. */
#include "game/UpdateCorridorFallbackSearchMovementState.h"

/**
 * @note Address: 0x80020134
 * @note Size: 0x740
 * @note Match: 93.75% (fuzzy)
 *
 * One of a cluster of near-identical per-actor "follow a corridor of
 * waypoint nodes" movement-state handlers occupying this whole
 * previously-unclaimed 0x800114F4-0x80021000 span (siblings include
 * UpdateYBlendMovementState, UpdateYWindowMovementState, UpdateSwingRotationMovementState, UpdateCorridorFollowVariantMovementState, etc - all share
 * the same FindFirstGroundHit "classify against a movement band" call, the
 * same `arg1->0x104` BuildNodeLocalToWorldMtx+RotatePoint dance, and the
 * same FindNodeHitBySweep/PushSweepEndOutOfNode collision-dispatch tail). `arg0` is the
 * actor being moved, `arg1` a per-actor movement record (flags @0x0,
 * cached position @0x38/0x3c/0x40, corridor cursor @0x7e, target anchor
 * @0xec/0xf0/0xf4, rotated offset @0x104/0x108/0x10c, spawned-marker
 * list head @0x110), `farg0` the frame delta time.
 *
 * Ticks the keyframe/anim clock (AdvanceAnimTimerAndEvaluate), then uses FindFirstGroundHit
 * twice to classify the actor's cached X position against the level's
 * current movement band; if either call rejects it (return 0, or the
 * band record's own node doesn't have flag bit 0x1000 set) or the
 * classified boundary is below the actor's cached Y, forwards entirely
 * to UpdateCorridorFallbackSearchMovementState instead. Otherwise walks `arg1`'s own corridor-node
 * array (via its `+0x78` track descriptor's count/array fields) one
 * step per call, using its own `+0x7e` cursor: at the last node, spawns
 * a fade-out "trail marker" record (SimulateProjectileLanding/CollectSweepHits, same
 * record shape as game/DrawChampionAimRibbon.c's own trail-ribbon spawn) and
 * signals a state advance; otherwise re-derives a "remaining distance"
 * unit vector (NormalizeVec3) and a `lbl_8029CAE4/dt`-scaled delta into
 * `arg1->0xac/0xb0/0xb4`, then dispatches the corresponding collision
 * probe (FindNodeHitBySweep, with a second PushSweepEndOutOfNode refinement against any
 * hit node) that rotates `arg1->0x104` into world space first.
 *
 * `FindFirstGroundHit`'s own `out` argument is a pointer into the MIDDLE of a
 * caller-owned record - confirmed because the SAME physical stack words
 * are read at both a NEGATIVE offset (relative to the first call's own
 * `out`) and a POSITIVE offset (relative to the second call's `out`) a
 * few instructions later. Modeled here as one flat `st` scratch buffer
 * addressed by literal stack offset (matching retail's own layout
 * exactly) rather than inventing separate named locals, since the real
 * struct shape isn't independently confirmed and a named split would
 * either lose or fabricate that aliasing.
 *
 * NonMatching first pass: every field offset, branch, and call argument
 * (including the register-resident float args to FindNodeHitBySweep/
 * PushSweepEndOutOfNode) cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_800114F4_text.s).
 */
void UpdateCorridorFollowMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    u8 st[0x40];
    GroundProbe probe;
    GroundProbe floorProbe;
    GroundProbe landingProbe;
    s32 band;
    f32 bound;

    AdvanceAnimTimerAndEvaluate(arg0, farg0);

    probe.pos = *(Vec *) (self + 0x38);
    band = FindFirstGroundHit(&probe);
    if (band == 0 || !(probe.platformNode->flags & 0x1000)) {
        goto fallback;
    }

    bound = FloorBoundAt(&floorProbe, (Vec *) (self + 0x38));

    if (bound < *(f32 *) (self + 0x3c)) {
        goto fallback;
    }

    {
        s32 atEnd;
        u8 *node = AdvanceTrackCursor((Actor *) arg0, obj, farg0, &atEnd);

        *(Vec *) (self + 0x38) = *(Vec *) node;

        if (atEnd) {
            /* Both sub-paths below fall through into the SAME "build and
             * spawn the trail marker" tail (real disasm: the counter>4
             * path's FireActorMovementEvent(0xE) is immediately followed by an
             * unconditional branch INTO the MTRandomFloat/marker-build
             * code, not a separate exit) - only the extra 0x14D/0xF4
             * events and the GetStickWorldDirection-vs-RotYToMtx44 reflect step are
             * skipped when the counter overflows. */
            u8 counter = *(u8 *) (obj + 0x7e) + 1;
            Mtx44 rotMtx;
            f32 angle;
            MotionSweep *marker;

            *(u8 *) (obj + 0x7e) = counter;

            if (counter > 4U) {
                *(s32 *) ((u8 *) g_levelData + 4) &= 0xFBFFFFFF;
                *(s32 *) ((u8 *) g_levelData + 4) |= 0x20;
                PlaySfxAtPositionB(0x118, self + 0x38, 100.0f);
                FireActorMovementEvent(arg0, 0xE);
            } else {
                s32 vecOut[3];

                PlaySfxAtPositionB(0x14D, self + 0x38, 100.0f);
                PlaySfxAtPositionB(0xF4, self + 0x38, 100.0f);
                *(s32 *) ((u8 *) g_levelData + 4) |= 0x04000000;
                fn_8004F6A4(self + 0x38, arg0, g_levelData, lbl_8029CB78);

                if (GetStickWorldDirection((Vec *) vecOut) != 0) {
                    *(s32 *) (obj + 0xf8) = vecOut[0];
                    *(s32 *) (obj + 0xfc) = vecOut[1];
                    *(s32 *) (obj + 0x100) = vecOut[2];
                } else {
                    RotYToMtx44(rotMtx, lbl_8029CB7C * (MTRandomFloat() - lbl_8029CAE8));
                    RotatePoint(obj + 0xf8, obj + 0xf8, rotMtx);
                }
            }

            bound = FloorBoundAt(&landingProbe, (Vec *) (self + 0x38));
            if (*(f32 *) (self + 0x3c) < bound) {
                *(f32 *) (self + 0x3c) = bound;
            }

            angle = MTRandomFloat();
            marker = *(MotionSweep **) (obj + 0x110);
            marker->angle = lbl_8029CB38;
            marker->speed = CalcProjectileSpeed(lbl_8029CAD0 + angle, lbl_8029CB38, *(f32 *) (obj + 0x18));
            marker->anchor = *(Vec *) (obj + 0xf8);
            marker->origin = *(Vec *) (self + 0x38);
            marker->sideAccel = lbl_8029CAD4;

            if (SimulateProjectileLanding(marker, &marker->landing, 0) != 0) {
                CollectSweepHits(marker);
                marker->unk7E = 0;

                FireActorMovementEvent(arg0, 0xB);
                if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                    StartActorEvent(g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 8, 0);
                }
                {
                    u8 *slot = (u8 *) g_levelData + (*(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0);
                    s8 idx = *(s8 *) (slot + 0x91);
                    if (idx >= 0) {
                        InitRumbleChannelPattern(g_padRumbleChannels, idx, lbl_8029CB64, lbl_8029CB80, lbl_8029CB6C, lbl_8029CAD4);
                    }
                }
            }
        } else {
            ActorProbeTail((Actor *) arg0, obj);
        }
    }

    return;

fallback:
    UpdateCorridorFallbackSearchMovementState(arg0, arg1, farg0);
}

/* GetAttachPointPositions: real output-struct shape unconfirmed (out of this pass's
 * scope) - `vecA`/`vecB` below are the Vec slots retail's cross/dot
 * math reads. */
#include "game/GetAttachPointPositions.h"
#include "game/GetReflectionAngle.h"

/**
 * @note Address: 0x80020874
 * @note Size: 0x704
 * @note Match: 86.69% (fuzzy)
 *
 * Sibling of UpdateCorridorFollowMovementState (same "follow a corridor of waypoint nodes"
 * cluster filling this whole 0x800114F4-0x80021000 span) - shares its
 * exact collision-dispatch tail (the `arg1->0x0` bit-0x2000 gate,
 * midpoint+BuildNodeLocalToWorldMtx+RotatePoint dance, and
 * FindNodeHitBySweep/PushSweepEndOutOfNode dispatch) verbatim.
 *
 * Branches on `arg1->0xb8` (a frame/phase counter): below 0x50c, blends
 * the actor's own cached position with 2 weighted vectors
 * (`self->0x50.../0x5c...` scaled by `obj->0xa4`/`obj->0xa8`) via
 * RefineActorGroundY, then re-scans forward from the corridor cursor for the
 * closest node (bounded by a `bdnz` bounded search) and advances the
 * cursor if it improved. At/above 0x50c: if flag bit 0x800 is set,
 * scans forward from the cursor for the last node whose Y is still
 * within `lbl_8029CAD4` of self's own Y (tracking the closest
 * non-qualifying one as a fallback), storing the result back as the
 * new cursor; then does the SAME "advance to the next corridor node,
 * normalize the remaining delta, scale by `lbl_8029CAE4/dt`" step as
 * UpdateCorridorFollowMovementState's own corridor-advance block. Also computes (via
 * GetAttachPointPositions/ComputeNormalizedDelta, both out of this pass's scope) a
 * rotation axis as the cross product of 2 opaque outputs, and if
 * its dot with the corridor delta clears `lbl_8029CB08`, builds a
 * rotation matrix from that axis (AxisAngleToMtx44) and applies it to
 * `self->0x44` (TransformAndNormalizeVectors) - real purpose of this
 * cross-product/rotation step not independently confirmed.
 *
 * NonMatching first pass: control flow/field offsets/call arguments
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_80020874_text.s).
 *
 * Was missing a whole branch (found via disasm re-check): once
 * `obj->0xb8 >= 0x580` (a THIRD threshold above the `>= 0x50c` one
 * already handled), calls `FireActorMovementEvent(self, 0xc)` then
 * `FindGroundHeightWithOctree(self, obj, &localVec, 0)` - if it returns 5, copies
 * the hit position `*lbl_8029C088` into `obj->0x60`, clears
 * `obj->0x4`, and dispatches event 0x17; if it returns >=0 (but not
 * 5), sets `self->0x3c = localVec[0] + obj->0x9c`. Retail falls
 * through from this block straight into the SAME blend code the
 * `< 0x50c` case uses (not a separate branch) - restructured the
 * `if/else` into 2 independent `if`s (`>= 0x50c` for the existing
 * content, `< 0x580` for the blend) to reproduce that fallthrough.
 * 65.04%->71.47% fuzzy.
 */
void UpdateCorridorFollowVariantMovementState(void *arg0, void *arg1, f32 farg0) {
    /* RefineActorGroundY's real confirmed canonical signature (game/RefineActorGroundY.h)
     * is 4-arg - this call site's own posZ/posX extras were a stale,
     * never-disasm-verified over-guess (this project's established
     * m2c live-register over-guessing bug class), dropped here. */
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;

    AdvanceAnimTimerAndEvaluate(arg0, farg0);

    if ((u32) *(u32 *) (obj + 0xB8) >= 0x50CU) {
        if (*(s32 *) (obj + 0) & 0x800) {
            u8 *track = *(u8 **) (obj + 0x110);
            u8 *trackDesc = *(u8 **) (track + 0x78);
            s32 idx = *(u16 *) (track + 0x7e);
            u8 *node = *(u8 **) (trackDesc + 0x14) + idx * 0xC;
            s32 bestIdx = -1;
            f32 bestDist = lbl_8029CAE0;
            f32 y = *(f32 *) (self + 0x3c);
            f32 bound;

            *(s32 *) (obj + 0) &= ~0x800;

            while ((bound = *(f32 *) (node + 4) - y) < lbl_8029CAD4) {
                if (bound >= bestDist) {
                    bestIdx = idx;
                    bestDist = bound;
                }
                idx += 4;
                node += 0x30;
                if (idx >= (s32) *(u16 *) (track + 0x80)) {
                    if (bestIdx >= 0) {
                        idx = bestIdx;
                    }
                    break;
                }
            }
            *(u16 *) (track + 0x7e) = (u16) idx;
        }

        {
            s32 atEnd;
            u8 *node = AdvanceTrackCursor((Actor *) arg0, obj, farg0, &atEnd);

            *(Vec *) (self + 0x38) = *(Vec *) node;

            AlignActorToTrackSegment((Actor *) arg0, obj);
        }

        if (*(u32 *) (obj + 0xB8) >= 0x580U) {
            f32 hit[3];
            s32 result;

            FireActorMovementEvent((Actor *) self, 0xc);
            result = FindGroundHeightWithOctree(self, obj, hit, NULL);

            if (result == 5) {
                *(Vec *) (obj + 0x60) = *lbl_8029C088;
                *(s32 *) (obj + 4) = 0;
                FireActorMovementEvent((Actor *) self, 0x17);
            } else if (result >= 0) {
                *(f32 *) (self + 0x3c) = hit[0] + *(f32 *) (obj + 0x9c);
            }
        }
    }
    if (*(u32 *) (obj + 0xB8) < 0x580U) {
        ScaleAddVec((Vec *) (self + 0x38), (Vec *) (self + 0x5c), *(f32 *) (obj + 0xa4), (Vec *) (self + 0x38));
        ScaleAddVec((Vec *) (self + 0x38), (Vec *) (self + 0x50), *(f32 *) (obj + 0xa8), (Vec *) (self + 0x38));
        RefineActorGroundY(arg0, arg1, (f32 *) (self + 0x38), *(f32 *) (obj + 0x9c));
    }

    /* Shared by both branches above (retail falls straight through from
     * the arg1->0xb8<0x50c path into this same code, not a duplicate):
     * a `bdnz`-bounded search comparing SELF's own XZ position against
     * `arrBase[0]` (the corridor array's FIRST entry) REPEATEDLY -
     * confirmed via disasm the candidate pointer is never advanced
     * per-iteration, only the counted index is, so this can only ever
     * improve on its first iteration (once distSq stops improving
     * against that same fixed entry, the loop exits immediately). */
    {
        u8 *track = *(u8 **) (obj + 0x110);
        u16 cursor = *(u16 *) (track + 0x7e);
        u16 count = *(u16 *) (track + 0x80);
        u8 *cand = *(u8 **) (*(u8 **) (track + 0x78) + 0x14);
        s32 idx = cursor;

        if (cursor < count) {
            f32 best = lbl_8029CB04;
            s32 remain = count - cursor;

            do {
                f32 dx = *(f32 *) (cand + 0) - *(f32 *) (self + 0x38);
                f32 dz = *(f32 *) (cand + 8) - *(f32 *) (self + 0x40);
                f32 distSq = dx * dx + dz * dz;

                if (distSq >= best) {
                    break;
                }
                best = distSq;
                idx++;
                remain--;
            } while (remain != 0);
        }

        idx--;
        if (idx > (s32) *(u16 *) (track + 0x7e)) {
            *(u16 *) (track + 0x7e) = (u16) idx;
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

                AddVec((Vec *) (st + 0x28), (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
                {
                    Vec vecC;

                    AddVec(&vecC, (Vec *) (obj + 0xec), (Vec *) (obj + 0x104));
                    if (PushSweepEndOutOfNode((Actor *) hitNode, arg0, &vecC, (Vec *) (st + 0x28), *(f32 *) (obj + 0x80)) != 0) {
                        SubVec((Vec *) (self + 0x38), (Vec *) (st + 0x28), (Vec *) (obj + 0x104));
                    }
                }

                FireActorMovementEvent(arg0, 0x17);
            }
        }
    }
}
