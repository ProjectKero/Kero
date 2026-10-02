#include <dolphin/types.h>
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/GameState.h"
#include "game/IndexedElementArray.h"
#include "game/LerpVec3.h"
#include "game/NormalizeVec3Into.h"
#include "game/OctreeCollision.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"
#include "game/ScanMaxActorHeight.h"
#include "game/Scene.h"
#include "game/SegmentHitsPlane.h"
#include "game/SharedConstants.h"
#include "game/SimulateProjectileLanding.h"
#include "game/UnitAxes.h"
#include "game/Vec3NormalizeH.h"
#include "game/fabsf.h"

/**
 * @note Address: 0x80040FEC
 * @note Size: 0x624
 * @note Match: 99.06% (fuzzy)
 *
 * Launches the arc as FindProjectileGroundHits does (heading tipped up by
 * `angle`, `speed`, gravity and the sideways acceleration), plus the extra
 * acceleration when asked, and marches it in steps of 1/120 s. A step whose
 * segment ends at or below the ground of a leaf it meets is a landing: when
 * the path is kept, the earlier points of the path (up to four back) must
 * not already have crossed the ground plane there (SegmentHitsPlane), else
 * the segment is tested against the leaf's faces (SegmentHitsLeafFaces) for the
 * exact point. A step below the world's floor lands too, at the point
 * between the step's ends that is level with the ground under its start
 * (LerpVec3 by the two heights above and below it).
 *
 * NonMatching: register numbering (retail keeps the plane, the delta's address
 * and the crossing flag in registers of their own, two more saved registers).
 */
s32 SimulateProjectileLanding(MotionSweep *sweep, Vec *landing, BOOL useExtraAccel) {
    Vec vel;
    Vec accel;
    Vec cur;
    Vec next;
    Vec prev;
    Vec axis;
    Vec side;
    Vec hitPoint;
    Vec delta;
    f32 dist;
    f32 floorHeight;
    AlignedMtx44 mtx;
    OctreeRoot *world;
    Plane *plane;
    OctreeNode *leaf;
    s32 step;
    f32 zero;
    f32 minFall;
    f32 height;

    if (sweep->path != NULL) {
        sweep->path->count = 0;
    }
    cur = sweep->origin;
    prev = sweep->origin;
    NormalizeVec3Into(&vel, &sweep->anchor);
    side.x = sweep->anchor.z;
    side.y = lbl_8029D27C;
    side.z = -sweep->anchor.x;
    NormalizeVec3(&side);
    ScaleVec(&side, &side, sweep->sideAccel);
    CrossVec(&g_unitAxes[1], &vel, &axis);
    AxisAngleToMtx44(mtx.m, &axis, sweep->angle);
    RotatePoint(&vel, &vel, mtx.m);
    ScaleVec(&vel, &vel, sweep->speed);
    accel.x = side.x;
    accel.y = kArcGravity * sweep->gravityScale;
    accel.z = side.z;
    if (useExtraAccel) {
        s32 mode;

        if (g_levelData->flags & 0x08000000) {
            mode = -1;
        } else {
            mode = g_levelData->pendingEvent;
        }
        if (mode != 0x10) {
            ScaleAddVec(&accel, &sweep->extraAccel, sweep->gravityScale * sweep->unk14, &accel);
        }
    }
    world = g_scene->field0x1C;
    floorHeight = ScanMaxActorHeight();
    height = floorHeight;
    if (world->node.min.y > height) {
        world->node.min.y = height;
    }

    sweep->apexStep = -1;
    plane = &world->cachedPlane;
    minFall = kArcTerminalVelocity;
    step = 0;
    sweep->touchedNodes = NULL;
    zero = lbl_8029D27C;
    sweep->contactCount = 0;
    sweep->landed = 0;
    sweep->pathCount = 0;
    while (TRUE) {
        if (sweep->path != NULL) {
            Vec *slot;

            if (step < (s32) sweep->path->count) {
                slot = GetIndexedElement(sweep->path, step);
            } else {
                slot = PushIndexedElement(sweep->path);
            }
            if (slot != NULL) {
                *slot = cur;
            }
        }
        ScaleAddVec(&next, &vel, kArcStepFine, &cur);
        ScaleAddVec(&vel, &accel, kArcStepFine, &vel);
        if (vel.y < minFall) {
            vel.y = minFall;
        }
        if (vel.y < zero && sweep->apexStep == -1) {
            sweep->apexStep = step;
        }

        if (!(next.y < world->node.min.y)) {
            leaf = CollectLeavesInBox(world, &prev, &next);
            if (leaf == NULL) {
                goto advance;
            }
            if (!(FindClosestGroundPlane(world, leaf, &next, &floorHeight) && next.y <= floorHeight)) {
                goto faces;
            }
            if (sweep->path != NULL) {
                s8 crossed = 0;
                s32 j;

                for (j = 0; j < step && j < 4; j++) {
                    Vec *point = GetIndexedElement(sweep->path, step - j);

                    if (point != NULL) {
                        SubVec(&delta, &next, point);
                        if (SegmentHitsPlane(plane, point, &delta, NULL)) {
                            crossed = 1;
                            break;
                        }
                    }
                }
                if (!crossed) {
                    goto faces;
                }
            }
            sweep->landingNormal = plane->normal;
            sweep->landed = 1;
        }
        if (FindNearestNodeAndStoreResult(world, &cur, &dist)) {
            f32 above = fabsf(dist - cur.y);
            f32 below = fabsf(floorHeight - next.y);

            LerpVec3(landing, &cur, &next, above / (above + below));
        } else {
            *landing = cur;
        }
        if (sweep->path != NULL) {
            Vec *slot;

            if (step + 1 < (s32) sweep->path->count) {
                slot = GetIndexedElement(sweep->path, step + 1);
            } else {
                slot = PushIndexedElement(sweep->path);
            }
            if (slot != NULL) {
                *slot = *landing;
            }
        }
        if (sweep->path != NULL) {
            sweep->pathCount = sweep->path->count;
        }
        return 1;
    faces:
        if (SegmentHitsLeafFaces(world, leaf, &cur, &next, &hitPoint)) {
            sweep->landingNormal = plane->normal;
            sweep->landed = 1;
            *landing = hitPoint;
            if (sweep->path != NULL) {
                Vec *slot;

                if (step + 1 < (s32) sweep->path->count) {
                    slot = GetIndexedElement(sweep->path, step + 1);
                } else {
                    slot = PushIndexedElement(sweep->path);
                }
                if (slot != NULL) {
                    *slot = *landing;
                }
            }
            if (sweep->path != NULL) {
                sweep->pathCount = sweep->path->count;
            }
            return 1;
        }
    advance:
        step++;
        prev = cur;
        cur = next;
    }
}
