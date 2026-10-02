#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ActorProbeTail.h"
#pragma inline_max_size(10000)
#pragma inline_max_total_size(100000)
#include "game/BuildRotationMatrices.h"
#include "game/GroundPlane.h"
#include "game/GroundProbe.h"
#include "game/LaunchLedgeMarker.h"
#include "game/OctreeCollision.h"
#include "game/PsVec.h"
#include "game/RenderSlotAnim.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/UnitAxes.h"
#include "game/UpdateGroundSlideMovementState.h"
#include "game/UpdateSwingRotationMovementState.h"
#include "game/Vec3NormalizeH.h"
#include "game/fabsf.h"
#include "game/AbandonGroundMovement.h"
#include "game/RefineActorGroundY.h"
#include "game/FireActorMovementEvent.h"
#include "game/FindFirstGroundHit.h"

/**
 * @note Address: 0x80014928
 * @note Size: 0x8C0
 * @note Match: 94.08% (fuzzy)
 *
 * The movement state of an actor sliding down a slope (movement kind 27), a
 * sibling of UpdateGroundLedgeProbeMovementState. Each frame it advances the
 * velocity by the slope acceleration, damps it by a factor read from the low
 * byte of the ground kind (obj + 0x114), and finds the ground plane under the
 * next position. On a plane it solves the height there (RefineActorGroundY); a
 * vertical hit that FindFirstGroundHit reports as a floor hands the actor to the swing
 * rotation state (event 0x13), anything else re-seats the actor's frame on the
 * plane and recomputes the slope acceleration (gravity less its component
 * along the normal) and the heading. Without ground it marks the kind
 * 0x8000. A rest check (small acceleration and speed, or a stop kind) or
 * leaving the 0x500 ground kind then launches the trail marker (event 0xA)
 * or falls back to AbandonGroundMovement, and the shared probe sweep closes the frame.
 */
void UpdateGroundSlideMovementState(void *arg0, void *arg1, f32 dt) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    Vec pos;
    Vec delta;
    f32 step;
    f32 damp;
    void *found;
    GroundPlane *plane;

    AdvanceAnimTimerAndEvaluate(arg0, dt);

    step = lbl_8029CAD0 * dt;
    ScaleAddVec(&pos, (Vec *) (obj + 0x2C), step, (Vec *) (self + 0x38));
    ScaleAddVec((Vec *) (obj + 0x2C), (Vec *) (obj + 0x6C), step, (Vec *) (obj + 0x2C));
    damp = lbl_8029CB40 * ((f32) (-(s32) (s8) (u8) *(u16 *) (obj + 0x114)) * lbl_8029CB44) + lbl_8029CB1C;
    ScaleVec((Vec *) (obj + 0x2C), (Vec *) (obj + 0x2C), damp);

    found = FindNearestNodeAndCacheResult(g_scene->field0x1C, &pos);
    *(f32 *) (obj + 0x6C) = lbl_8029CAD4;
    *(f32 *) (obj + 0x70) = lbl_8029CAD4;
    *(f32 *) (obj + 0x74) = lbl_8029CAD4;

    plane = found;
    if (plane != NULL) {
        s32 band;

        pos.y = -(plane->d + ((plane->normal.x * pos.x) + (plane->normal.z * pos.z))) / plane->normal.y;
        band = RefineActorGroundY(arg0, arg1, &pos.x, *(f32 *) (obj + 0x9C));

        if (band == 0x10) {
            *(u16 *) (obj + 0x114) = *(u16 *) ((u8 *) g_scene->field0x1C + 0x370);
        } else {
            *(u16 *) (obj + 0x114) = 0;
        }

        if (band & 4) {
            GroundProbe probe;

            probe.pos = pos;
            if (FindFirstGroundHit(&probe) & 2) {
                *(Vec *) (self + 0x38) = pos;
                SubVecXZ(&pos, (Vec *) (self + 0x38), (Vec *) (obj + 0xEC));
                if (NormalizeVec3(&pos) >= lbl_8029CB08) {
                    *(Vec *) (self + 0x5C) = pos;
                    *(Vec *) (self + 0x50) = g_unitAxes[1];
                    CrossVec((Vec *) (self + 0x5C), (Vec *) (self + 0x50), (Vec *) (self + 0x44));
                    NormalizeVec3(self + 0x44);
                }
                FireActorMovementEvent(arg0, 0x13);
                UpdateSwingRotationMovementState(arg0, arg1, dt);
                return;
            }
        }

        *(Vec *) (self + 0x38) = pos;
        *(Vec *) (self + 0x50) = plane->normal;
        CrossVec((Vec *) (self + 0x5C), &plane->normal, (Vec *) (self + 0x44));
        NormalizeVec3(self + 0x44);
        CrossVec((Vec *) (self + 0x50), (Vec *) (self + 0x44), (Vec *) (self + 0x5C));
        NormalizeVec3(self + 0x5C);

        pos.z = lbl_8029CAD4;
        pos.x = lbl_8029CAD4;
        pos.y = lbl_8029CB14;
        {
            /* Dead scratch - retail stores the projection but never reads it back. */
            Vec proj;

            RejectVec((Vec *) (obj + 0x6C), &proj, &pos, (Vec *) (self + 0x50));
        }

        SubVecXZ(&delta, (Vec *) (self + 0x38), (Vec *) (obj + 0xEC));
        if (NormalizeVec3(&delta) > lbl_8029CB08) {
            if (DotVec(&delta, (Vec *) (self + 0x5C)) < lbl_8029CAD4 && *(f32 *) (obj + 0xA4) < lbl_8029CAD4) {
                *(f32 *) (obj + 0xF8) = -delta.x;
                *(f32 *) (obj + 0xFC) = -delta.y;
                *(f32 *) (obj + 0x100) = -delta.z;
            } else {
                *(Vec *) (obj + 0xF8) = delta;
            }
        }
    } else {
        *(u16 *) (obj + 0x114) = 0x8000;
    }

    *(Vec *) (obj + 0xAC) = *(Vec *) (obj + 0x2C);

    if ((*(u16 *) (obj + 0x114) & 0xFF00) != 0x500) {
        Mtx44 mtx;

        /* Retail tests the absolute value of a constant here, so this jitter never fires. */
        if (fabsf(lbl_8029CB48) > lbl_8029CB08) {
            RotYToMtx44(mtx, lbl_8029CB48 * (MTRandomFloat() - lbl_8029CAE8));
            RotatePoint(obj + 0xF8, obj + 0xF8, mtx);
        }
        if (!LaunchLedgeMarker(arg0, obj, lbl_8029CB38, lbl_8029CAE8, lbl_8029CAE4)) {
            AbandonGroundMovement(arg0, arg1);
        }
    } else {
        if ((DotVec((Vec *) (obj + 0x6C), (Vec *) (obj + 0x6C)) < lbl_8029CB08 && DotVec((Vec *) (obj + 0x2C), (Vec *) (obj + 0x2C)) < lbl_8029CB4C)
            || (s8) (u8) *(u16 *) (obj + 0x114) == 0x7F) {
            AbandonGroundMovement(arg0, arg1);
        }
    }

    ActorProbeTail((Actor *) arg0, obj);
}
