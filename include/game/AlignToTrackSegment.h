#ifndef _GAME_ALIGNTOTRACKSEGMENT
#define _GAME_ALIGNTOTRACKSEGMENT

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/CameraMatrices.h"
#include "game/Vec3Math.h"
#include "game/DispatchActorMovementState.h"
#include "game/ActorMovement.h"
#include "game/GetReflectionAngle.h"
#include "game/PsVec.h"
#include "game/TransformPoints.h"
#include "game/ShapeSkinning.h"
#include "game/SharedConstants.h"
#include "game/RenderSlotExtraData.h"
#include "game/MotionSweep.h"


/* The two skeleton points GetAttachPointPositions reports for
 * g_trackSegmentPoints, and `dir`, the normalized direction between them.
 * Once that direction is taken, the points are reused as scratch: `to` for
 * the target direction, `from` for the turn axis. */
typedef struct AttachPointSpan {
    Vec from;
    Vec to;
    Vec dir;
} AttachPointSpan;

/* Turns the actor's orientation basis (actor->rot) by the rotation that
 * takes the direction between its two track-segment attach points onto
 * `span->to` (already filled in by the caller), built in the caller's
 * `rotMtx`. Nothing is turned when that direction is degenerate. */
static inline void TurnActorAttachPointsToward(Actor *actor, Vec *dir, AttachPointSpan *span, Mtx44 rotMtx) {
    if (!(NormalizeVec3(&span->to) < 1e-07f)) {
        CrossVec(dir, &span->to, &span->from);
        NormalizeVec3(&span->from);
        AxisAngleToMtx44(rotMtx, &span->from, GetReflectionAngle(DotVec(dir, &span->to)));
        TransformAndNormalizeVectors(rotMtx, actor->rot, actor->rot, 3);
    }
}

/* Turns the actor toward the direction of the track segment the cursor
 * (track + 0x7E) is on: from the previous node to the cursor's node, the
 * first segment while the cursor is still at the start. */
static inline void AlignActorToTrackSegment(Actor *actor, RenderSlotExtraData *obj) {
    MotionSweep *track = obj->sweep;
    Vec *nodes = (Vec *) track->path->data;
    AttachPointSpan span;
    Mtx44 rotMtx;
    u16 cursor;

    GetAttachPointPositions(actor, 2, g_trackSegmentPoints, &span.from, 0);
    ComputeNormalizedDelta(&span.dir, &span.from, &span.to);

    cursor = track->pathCursor;
    if (cursor == 0) {
        SubVec(&span.to, &nodes[1], &nodes[0]);
    } else {
        Vec *prev = &nodes[cursor - 1];

        SubVec(&span.to, &nodes[cursor], prev);
    }
    TurnActorAttachPointsToward(actor, &span.dir, &span, rotMtx);
}

/* The same turn, but toward the direction the actor has just moved: from
 * where the actor was at the start of this frame (prevPos) to where it is now. */
static inline void AlignActorToMotion(Actor *actor, RenderSlotExtraData *obj) {
    AttachPointSpan span;
    Mtx44 rotMtx;

    GetAttachPointPositions(actor, 2, g_trackSegmentPoints, &span.from, 0);
    ComputeNormalizedDelta(&span.dir, &span.from, &span.to);

    SubVec(&span.to, &actor->pos, &obj->prevPos);
    TurnActorAttachPointsToward(actor, &span.dir, &span, rotMtx);
}

#endif
