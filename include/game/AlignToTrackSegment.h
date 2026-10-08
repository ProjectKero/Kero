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
#include "game/RenderSlotExtraData.h"
#include "game/MotionSweep.h"


/* The two skeleton points GetAttachPointPositions reports for
 * g_trackSegmentPoints. Once their direction is taken, the pair is reused
 * as scratch: `to` for the target direction, `from` for the turn axis. */
typedef struct AttachPointPair {
    Vec from;
    Vec to;
} AttachPointPair;

/* Turns the actor's orientation basis (actor->rot) by the rotation that
 * takes the direction between its two track-segment attach points onto
 * `pair->to` (already filled in by the caller). Nothing is turned when that
 * direction is degenerate. */
static inline void TurnActorAttachPointsToward(Actor *actor, Vec *dir, AttachPointPair *pair) {
    if (!(NormalizeVec3(&pair->to) < 1e-07f)) {
        Mtx44 rotMtx;

        CrossVec(dir, &pair->to, &pair->from);
        NormalizeVec3(&pair->from);
        AxisAngleToMtx44(rotMtx, &pair->from, GetReflectionAngle(DotVec(dir, &pair->to)));
        TransformAndNormalizeVectors(rotMtx, actor->rot, actor->rot, 3);
    }
}

/* Turns the actor toward the direction of the track segment the cursor
 * (track + 0x7E) is on: from the previous node to the cursor's node, the
 * first segment while the cursor is still at the start. */
static inline void AlignActorToTrackSegment(Actor *actor, RenderSlotExtraData *obj) {
    MotionSweep *track = obj->sweep;
    Vec *nodes = (Vec *) track->path->data;
    Vec dir;
    AttachPointPair pair;
    u16 cursor;

    GetAttachPointPositions(actor, 2, g_trackSegmentPoints, &pair.from, 0);
    ComputeNormalizedDelta(&dir, &pair.from, &pair.to);

    cursor = track->pathCursor;
    if (cursor == 0) {
        SubVec(&pair.to, &nodes[1], &nodes[0]);
    } else {
        SubVec(&pair.to, &nodes[cursor], &nodes[cursor - 1]);
    }
    TurnActorAttachPointsToward(actor, &dir, &pair);
}

/* The same turn, but toward the direction the actor has just moved: from
 * where the actor was at the start of this frame (prevPos) to where it is now. */
static inline void AlignActorToMotion(Actor *actor, RenderSlotExtraData *obj) {
    Vec dir;
    AttachPointPair pair;

    GetAttachPointPositions(actor, 2, g_trackSegmentPoints, &pair.from, 0);
    ComputeNormalizedDelta(&dir, &pair.from, &pair.to);

    SubVec(&pair.to, &actor->pos, &obj->prevPos);
    TurnActorAttachPointsToward(actor, &dir, &pair);
}

#endif
