#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ActorProbeTail.h"
#pragma inline_max_size(10000)
#pragma inline_max_total_size(100000)
#include "game/BuildRotationMatrices.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/GameState.h"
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
#include "game/UpdateSurfaceSlideMovementState.h"
#include "game/UpdateSwingRotationMovementState.h"
#include "game/Vec3NormalizeH.h"
#include "game/fabsf.h"
#include "game/AbandonGroundMovement.h"
#include "game/RefineActorGroundY.h"
#include "game/FireActorMovementEvent.h"
#include "game/FindFirstGroundHit.h"

/**
 * @note Address: 0x800151E8
 * @note Size: 0xA88
 * @note Match: 95.05% (fuzzy)
 *
 * The slope slide of movement kinds 26 and 29, the same ground follow as
 * UpdateGroundSlideMovementState: advance and damp the velocity, find the
 * plane under the next position, re-seat the frame on it (or hand over to the
 * swing rotation state on a floor hit, or mark the kind 0x8000 without
 * ground) and recompute the slope acceleration. What differs is the ending.
 * Kind 26 launches the trail marker (event 0xA) unless the ground kind is
 * already 0x300; kind 29, unless it is already 0x700, fires event 0x1C on a
 * 0x400 surface and otherwise launches the marker with a spread scaled by how
 * fast the actor is moving (capped at 1). Otherwise a rest check falls back to
 * AbandonGroundMovement. The probe sweep closes the frame, except for a kind-0x13 level
 * while the record's byte at +0x7B is 0x17.
 */
void UpdateSurfaceSlideMovementState(void *arg0, void *arg1, f32 dt) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    Vec pos;
    Vec delta;
    f32 step;
    f32 damp;
    void *found;
    GroundPlane *plane;
    u8 kind;
    s32 surface;

    AdvanceAnimTimerAndEvaluate(arg0, dt);

    step = lbl_8029CAD0 * dt;
    ScaleAddVec(&pos, (Vec *) (obj + 0x2C), step, (Vec *) (self + 0x38));
    step = step / *(f32 *) (obj + 0x18);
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

        if (DotVec((Vec *) (self + 0x50), &g_unitAxes[1]) <= lbl_8029CB10) {
            /* Dead scratch - retail stores the projection but never reads it back. */
            Vec proj;

            pos.z = lbl_8029CAD4;
            pos.x = lbl_8029CAD4;
            pos.y = lbl_8029CB14 * *(f32 *) (obj + 0x18);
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

    kind = obj[0x7A];
    surface = *(u16 *) (obj + 0x114) & 0xFF00;
    if (kind == 0x1A && surface != 0x300) {
        Mtx44 mtx;

        /* Retail tests the absolute value of a constant here, so this jitter never fires. */
        if (fabsf(lbl_8029CAD4) > lbl_8029CB08) {
            RotYToMtx44(mtx, lbl_8029CAD4 * (MTRandomFloat() - lbl_8029CAE8));
            RotatePoint(obj + 0xF8, obj + 0xF8, mtx);
        }
        if (!LaunchLedgeMarker(arg0, obj, lbl_8029CB38, lbl_8029CAE8, lbl_8029CAE4)) {
            AbandonGroundMovement(arg0, arg1);
        }
    } else if (kind == 0x1D && surface != 0x700) {
        if (surface == 0x400) {
            FireActorMovementEvent(arg0, 0x1C);
        } else {
            f32 speed = ComputeDistance3D((f32 *) (obj + 0x2C)) / lbl_8029CB34;
            Mtx44 mtx;

            if (speed > lbl_8029CAE4) {
                speed = lbl_8029CAE4;
            }
            if (fabsf(lbl_8029CAD4) > lbl_8029CB08) {
                RotYToMtx44(mtx, lbl_8029CAD4 * (MTRandomFloat() - lbl_8029CAE8));
                RotatePoint(obj + 0xF8, obj + 0xF8, mtx);
            }
            if (!LaunchLedgeMarker(arg0, obj, lbl_8029CB38, lbl_8029CAD0 * speed, lbl_8029CAE4)) {
                AbandonGroundMovement(arg0, arg1);
            }
        }
    } else {
        f32 accelSq = DotVec((Vec *) (obj + 0x6C), (Vec *) (obj + 0x6C));
        f32 speedSq = DotVec((Vec *) (obj + 0x2C), (Vec *) (obj + 0x2C));

        if ((accelSq < lbl_8029CB08 && speedSq < lbl_8029CB3C) || (s8) (u8) *(u16 *) (obj + 0x114) == 0x7F) {
            AbandonGroundMovement(arg0, arg1);
        }
    }

    if ((s32) *(u8 *) ((u8 *) g_levelData + 0x85F0) != 0x13 || obj[0x7B] != 0x17) {
        ActorProbeTail((Actor *) arg0, obj);
    }
}
