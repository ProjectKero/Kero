#include <dolphin/types.h>
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/FindProjectileGroundHits.h"
#include "game/IndexedElementArray.h"
#include "game/NormalizeVec3Into.h"
#include "game/OctreeCollision.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"
#include "game/ScanMaxActorHeight.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/UnitAxes.h"
#include "game/Vec3NormalizeH.h"

/**
 * @note Address: 0x80041610
 * @note Size: 0x388
 * @note Match: 99.03% (fuzzy)
 *
 * The arc starts at the sweep's origin with the heading tipped up by `angle`
 * (about the horizontal axis across it) at `speed`. Each step moves it by
 * its velocity, bends the velocity by gravity and the sideways acceleration,
 * and records the point. The first step the velocity points down marks the
 * apex. A step whose segment meets the world (CollectLeavesInBox) and ends at or
 * below the ground there (FindClosestGroundPlane) is a hit: its index is stored, and
 * once the apex has passed the march ends, otherwise it goes on from the
 * step's start. A step below the world's floor ends it with a negative
 * count.
 *
 * NonMatching: float register numbering (the sideways acceleration and the
 * fall limit sit one register apart) and the hit count's register.
 */
s32 FindProjectileGroundHits(MotionSweep *sweep, void *unused, u16 *hitSteps) {
    Vec vel;
    Vec accel;
    Vec pos;
    Vec next;
    Vec axis;
    Vec side;
    f32 floorHeight;
    AlignedMtx44 mtx;
    OctreeRoot *world;
    OctreeNode *leaf;
    s32 hits;
    s32 stored;
    s32 step;
    f32 zero;
    f32 minFall;
    f32 height;

    if (sweep->path != NULL) {
        sweep->path->count = 0;
    }
    pos = sweep->origin;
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
    world = g_scene->field0x1C;
    floorHeight = ScanMaxActorHeight();
    height = floorHeight;
    if (world->node.min.y > height) {
        world->node.min.y = height;
    }

    sweep->apexStep = -1;
    minFall = kArcTerminalVelocity;
    stored = hits = 0;
    sweep->touchedNodes = NULL;
    step = 0;
    zero = lbl_8029D27C;
    sweep->pathCount = sweep->landed = sweep->contactCount = 0;
    while (TRUE) {
        if (sweep->path != NULL) {
            Vec *slot;

            if (step < (s32) sweep->path->count) {
                slot = GetIndexedElement(sweep->path, step);
            } else {
                slot = PushIndexedElement(sweep->path);
            }
            if (slot != NULL) {
                *slot = pos;
            }
        }
        ScaleAddVec(&next, &vel, kArcStep, &pos);
        ScaleAddVec(&vel, &accel, kArcStep, &vel);
        if (vel.y < minFall) {
            vel.y = minFall;
        }
        if (vel.y < zero && sweep->apexStep == -1) {
            sweep->apexStep = step;
        }

        leaf = CollectLeavesInBox(world, &pos, &next);
        if (leaf != NULL && FindClosestGroundPlane(world, leaf, &next, &floorHeight) && next.y <= floorHeight) {
            hits++;
            sweep->landed = 1;
            hitSteps[stored++] = step;
            if (sweep->apexStep >= 0) {
                if (sweep->path != NULL) {
                    sweep->pathCount = sweep->path->count;
                }
                return hits;
            }
        } else {
            if (next.y < world->node.min.y) {
                if (sweep->path != NULL) {
                    sweep->pathCount = sweep->path->count;
                }
                return -hits;
            }
            pos = next;
        }
        step++;
    }
}
