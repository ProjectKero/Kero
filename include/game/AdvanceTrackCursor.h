#ifndef _GAME_ADVANCETRACKCURSOR
#define _GAME_ADVANCETRACKCURSOR

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/PsVec.h"
#include "game/Vec3Math.h"
#include "game/SharedConstants.h"
#include "game/RenderSlotExtraData.h"
#include "game/MotionSweep.h"


/* Steps the sweep's path cursor (eight points per call) and returns the
 * path point it lands on; `*atEnd` is set when the cursor is already past
 * the last point (the last point is returned). Stepping also: promotes bit
 * 4 of the flags to bit 1 once the point is at or below the actor's height,
 * points unkF8 at the point when it is far enough away in the XZ plane,
 * and sets the velocity to reach the point from prevPos in `dt` seconds. */
static inline Vec *AdvanceTrackCursor(Actor *actor, RenderSlotExtraData *obj, f32 dt, s32 *atEnd) {
    u16 cursor;
    s32 count;
    Vec *nodes;
    IndexedElementArray *desc;
    MotionSweep *track;
    Vec *node;

    track = obj->sweep;
    desc = track->path;
    count = desc->count;
    nodes = (Vec *) desc->data;
    cursor = track->pathCursor;
    *atEnd = 0;
    if ((s32) cursor >= count) {
        *atEnd = 1;
        node = &nodes[count - 1];
    } else {
        track->pathCursor = cursor + 8;
        node = &nodes[cursor];
        if (obj->flags & RENDER_SLOT_RISING) {
            if (node->y <= actor->pos.y) {
                obj->flags = (obj->flags & ~RENDER_SLOT_RISING) | RENDER_SLOT_FALLING;
            }
        }
        {
            Vec delta;
            SubVecXZ(&delta, node, &obj->prevPos);
            if (NormalizeVec3(&delta) > 1e-07f) {
                obj->unkF8 = delta;
            }
        }
        SubScaleVec(&obj->velocity, node, &obj->prevPos, 1.0f / dt);
    }
    return node;
}

/* AdvanceTrackCursor with the roles of its results swapped: returns whether
 * the cursor was already past the last point and stores the point in
 * `*nodeOut`. Retail inlines both forms; the register each result gets
 * follows which one is returned. */
static inline s32 AdvanceTrackCursorAtVia(Actor *actor, RenderSlotExtraData *obj, f32 dt, Vec **nodeOut, Vec *delta) {
    u16 cursor;
    s32 count;
    Vec *nodes;
    IndexedElementArray *desc;
    MotionSweep *track;
    Vec *node;
    s32 atEnd;

    track = obj->sweep;
    desc = track->path;
    count = desc->count;
    nodes = (Vec *) desc->data;
    cursor = track->pathCursor;
    atEnd = 0;
    if ((s32) cursor >= count) {
        atEnd = 1;
        node = &nodes[count - 1];
    } else {
        track->pathCursor = cursor + 8;
        node = &nodes[cursor];
        if (obj->flags & RENDER_SLOT_RISING) {
            if (node->y <= actor->pos.y) {
                obj->flags = (obj->flags & ~RENDER_SLOT_RISING) | RENDER_SLOT_FALLING;
            }
        }
        SubVecXZ(delta, node, &obj->prevPos);
        if (NormalizeVec3(delta) > 1e-07f) {
            obj->unkF8 = *delta;
        }
        SubScaleVec(&obj->velocity, node, &obj->prevPos, 1.0f / dt);
    }
    *nodeOut = node;
    return atEnd;
}

/* AdvanceTrackCursorAtVia with its own scratch vector. Callers that pass
 * their own get retail's stack layout. */
static inline s32 AdvanceTrackCursorAt(Actor *actor, RenderSlotExtraData *obj, f32 dt, Vec **nodeOut) {
    Vec delta;

    return AdvanceTrackCursorAtVia(actor, obj, dt, nodeOut, &delta);
}

/* The direction of the track segment the cursor is on: from the previous
 * node to the node at the cursor (the first segment while the cursor is
 * still at the start). */
static inline void TrackSegmentDirection(RenderSlotExtraData *obj, Vec *out) {
    MotionSweep *track = obj->sweep;
    Vec *nodes = (Vec *) track->path->data;
    u16 cursor = track->pathCursor;
    if (cursor == 0) {
        SubVec(out, &nodes[1], &nodes[0]);
    } else {
        SubVec(out, &nodes[cursor], &nodes[cursor - 1]);
    }
}


#endif
