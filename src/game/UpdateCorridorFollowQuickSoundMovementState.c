#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/ActorProbeTail.h"
#include "game/AdvanceTrackCursor.h"
#include "game/AlignToTrackSegment.h"
#pragma inline_max_size(10000)
#pragma inline_max_total_size(100000)
#include "game/PsVec.h"
#include "game/RenderSlotAnim.h"
#include "game/Scene.h"
#include "game/FireActorMovementEvent.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/FindGroundHeightWithOctree.h"
#include "game/RefineActorGroundY.h"
#include "game/UpdateCorridorFollowQuickSoundMovementState.h"


/**
 * @note Address: 0x8001FA6C
 * @note Size: 0x6C8
 * @note Match: 88.09% (fuzzy)
 *
 * The corridor-follow movement state used past frame 0xD8 (obj->0xB8), the
 * sibling of UpdateCorridorFollowQuickMovementState that plays one of two entry sounds (0x14A/0x14B,
 * by the movement kind in obj->0x78). Past the threshold it re-seeks the
 * track cursor on the first frame, walks the track one step, turns the
 * heading onto the motion, hands off to event 0xC from 0xE9 on,
 * and then lets the ground classifier (FindGroundHeightWithOctree) decide: result 5 starts
 * the landing event 0x17 at the classifier's hit position, any other
 * non-negative result lifts the actor to the height it found. Before the
 * threshold it blends the position along the basis vector and creeps the
 * cursor forward while the next node is closer. Both paths end in the shared
 * probe sweep.
 */
void UpdateCorridorFollowQuickSoundMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;

    AdvanceAnimTimerAndEvaluate(arg0, farg0);

    if ((u32) *(u32 *) (obj + 0xB8) >= 0xD8U) {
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

            PlaySfxAtPositionB((*(u16 *) (obj + 0x78) == 7) + 0x14A, self + 0x38, lbl_8029CB0C);
        }

        {
            s32 atEnd;
            u8 *node = AdvanceTrackCursor((Actor *) arg0, obj, farg0, &atEnd);

            *(Vec *) (self + 0x38) = *(Vec *) node;
            AlignActorToMotion((Actor *) arg0, obj);
        }

        if ((u32) *(u32 *) (obj + 0xB8) >= 0xE9U) {
            FireActorMovementEvent(arg0, 0xC);
        }

        {
            f32 hit[3];
            s32 result = FindGroundHeightWithOctree(self, obj, hit, NULL);

            if (result == 5) {
                *(Vec *) (obj + 0x60) = *lbl_8029C088;
                *(s32 *) (obj + 4) = 0;
                FireActorMovementEvent(arg0, 0x17);
            } else if (result >= 0) {
                *(f32 *) (self + 0x3c) = hit[0] + *(f32 *) (obj + 0x9c);
            }
        }
    } else {
        ScaleAddVec((Vec *) (self + 0x38), (Vec *) (self + 0x5c), *(f32 *) (obj + 0xa4), (Vec *) (self + 0x38));
        RefineActorGroundY(arg0, arg1, (f32 *) (self + 0x38), *(f32 *) (obj + 0x9c));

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
    }

    ActorProbeTail((Actor *) arg0, obj);
}
