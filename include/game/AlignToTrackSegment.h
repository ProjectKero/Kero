#ifndef _GAME_ALIGNTOTRACKSEGMENT
#define _GAME_ALIGNTOTRACKSEGMENT

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/CameraMatrices.h"
#include "game/Vec3Math.h"
#include "game/TrigPoly.h"
#include "game/PsVec.h"
#include "game/Mtx44.h"
#include "game/ShapeSkinning.h"
#include "game/ModelExtraData.h"
#include "game/MotionSweep.h"

/* The pair of attach points {3, 4} that mark the track segment an actor follows. */
extern u16 g_trackSegmentPoints[2];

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
 * takes the direction between its two track-segment attach points onto the
 * direction of the track segment the cursor (track + 0x7E) is on: from the
 * previous node to the cursor's node, the first segment while the cursor is
 * still at the start. Returns FALSE, turning nothing, when that segment is
 * degenerate. */
static inline BOOL AlignActorToTrackSegment(Actor *actor, ModelExtraData *obj) {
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
    if (NormalizeVec3(&span.to) < 1e-07f) {
        return FALSE;
    }
    CrossVec(&span.dir, &span.to, &span.from);
    NormalizeVec3(&span.from);
    AxisAngleToMtx44(rotMtx, &span.from, ArcCosPoly(DotVec(&span.dir, &span.to)));
    TransformAndNormalizeVectors(rotMtx, actor->rot, actor->rot, 3);
    return TRUE;
}

/* The same turn, but toward the direction the actor has just moved: from
 * where the actor was at the start of this frame (prevPos) to where it is now.
 * Returns FALSE, turning nothing, when the actor has not moved. */
static inline BOOL AlignActorToMotion(Actor *actor, ModelExtraData *obj) {
    AttachPointSpan span;
    Mtx44 rotMtx;

    GetAttachPointPositions(actor, 2, g_trackSegmentPoints, &span.from, 0);
    ComputeNormalizedDelta(&span.dir, &span.from, &span.to);

    SubVec(&span.to, &actor->pos, &obj->prevPos);
    if (NormalizeVec3(&span.to) < 1e-07f) {
        return FALSE;
    }
    CrossVec(&span.dir, &span.to, &span.from);
    NormalizeVec3(&span.from);
    AxisAngleToMtx44(rotMtx, &span.from, ArcCosPoly(DotVec(&span.dir, &span.to)));
    TransformAndNormalizeVectors(rotMtx, actor->rot, actor->rot, 3);
    return TRUE;
}

#endif
