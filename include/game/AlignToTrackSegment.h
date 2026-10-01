#ifndef _GAME_ALIGNTOTRACKSEGMENT
#define _GAME_ALIGNTOTRACKSEGMENT

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/BuildRotationMatrices.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/DispatchActorMovementState.h"
#include "game/GetReflectionAngle.h"
#include "game/PsVec.h"
#include "game/TransformAndNormalizeVectors.h"
#include "game/Vec3NormalizeH.h"
#include "game/GetAttachPointPositions.h"
#include "game/SharedConstants.h"


/* Turns the actor's orientation basis (actor + 0x44) by the rotation that
 * takes the node pair GetAttachPointPositions reports (via ComputeNormalizedDelta) onto
 * the direction of the track segment the cursor (track + 0x7E) is on: from
 * the previous node to the cursor's node, the first segment while the
 * cursor is still at the start. Nothing is turned when that direction is
 * degenerate. */
static inline void AlignActorToTrackSegment(Actor *actor, u8 *obj) {
    u8 *track = *(u8 **) (obj + 0x110);
    u8 *nodes = *(u8 **) (*(u8 **) (track + 0x78) + 0x14);
    Vec vecA;
    Vec vecB;
    Vec delta;
    u16 cursor;

    GetAttachPointPositions(actor, 2, g_trackSegmentPoints, &vecB, 0);
    ComputeNormalizedDelta(&vecA, &vecB, &delta);

    cursor = *(u16 *) (track + 0x7E);
    if (cursor == 0) {
        SubVec(&delta, (Vec *) (nodes + 0xC), (Vec *) nodes);
    } else {
        SubVec(&delta, (Vec *) (nodes + cursor * 0xC), (Vec *) (nodes + (cursor - 1) * 0xC));
    }

    if (!(NormalizeVec3(&delta) < lbl_8029CB08)) {
        Mtx44 rotMtx;

        CrossVec(&vecA, &delta, &vecB);
        NormalizeVec3(&vecB);
        AxisAngleToMtx44(rotMtx, &vecB, GetReflectionAngle(DotVec(&vecA, &delta)));
        TransformAndNormalizeVectors(rotMtx, (u8 *) actor + 0x44, (u8 *) actor + 0x44, 3);
    }
}

/* The same turn, but toward the direction the actor has just moved: from
 * the previous anchor (obj + 0xEC) to the actor's position. */
static inline void AlignActorToMotion(Actor *actor, u8 *obj) {
    Vec vecA;
    Vec vecB;
    Vec delta;

    GetAttachPointPositions(actor, 2, g_trackSegmentPoints, &vecB, 0);
    ComputeNormalizedDelta(&vecA, &vecB, &delta);

    SubVec(&delta, (Vec *) ((u8 *) actor + 0x38), (Vec *) (obj + 0xEC));
    if (!(NormalizeVec3(&delta) < lbl_8029CB08)) {
        Mtx44 rotMtx;

        CrossVec(&vecA, &delta, &vecB);
        NormalizeVec3(&vecB);
        AxisAngleToMtx44(rotMtx, &vecB, GetReflectionAngle(DotVec(&vecA, &delta)));
        TransformAndNormalizeVectors(rotMtx, (u8 *) actor + 0x44, (u8 *) actor + 0x44, 3);
    }
}

#endif
