#ifndef _GAME_ADVANCETRACKCURSOR
#define _GAME_ADVANCETRACKCURSOR

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/PsVec.h"
#include "game/Vec3NormalizeH.h"

extern const f32 lbl_8029CB08;
extern const f32 lbl_8029CAE4;

/* Steps the movement record's track cursor (the marker at obj+0x110 walks
 * the track's node array eight indices per call) and returns the node it
 * lands on; `*atEnd` is set when the cursor is already past the last node
 * (the last node is returned). Stepping also: promotes bit 4 of the flags to
 * bit 1 once the node is at or below the actor's height, points the heading
 * (obj+0xF8) at the node when it is far enough away in the XZ plane, and
 * stores the velocity to the node (obj+0xAC) scaled so it is reached in
 * `dt` seconds. */
static inline u8 *AdvanceTrackCursor(Actor *actor, u8 *obj, f32 dt, s32 *atEnd) {
    u8 *self = (u8 *) actor;
    u8 *track = *(u8 **) (obj + 0x110);
    u8 *desc = *(u8 **) (track + 0x78);
    u16 cursor = *(u16 *) (track + 0x7E);
    s32 count = *(s32 *) (desc + 8);
    u8 *nodes = *(u8 **) (desc + 0x14);
    u8 *node;

    *atEnd = 0;
    if ((s32) cursor >= count) {
        *atEnd = 1;
        node = nodes + (count - 1) * 0xC;
    } else {
        *(u16 *) (track + 0x7E) = (u16) (cursor + 8);
        node = nodes + cursor * 0xC;

        if (*(s32 *) (obj + 0) & 4) {
            if (*(f32 *) (node + 4) <= *(f32 *) (self + 0x3C)) {
                *(s32 *) (obj + 0) = (*(s32 *) (obj + 0) & ~4) | 1;
            }
        }

        {
            Vec delta;

            SubVecXZ(&delta, (Vec *) node, (Vec *) (obj + 0xEC));
            if (NormalizeVec3(&delta) > lbl_8029CB08) {
                *(Vec *) (obj + 0xF8) = delta;
            }
        }

        SubScaleVec((Vec *) (obj + 0xAC), (Vec *) node, (Vec *) (obj + 0xEC), lbl_8029CAE4 / dt);
    }
    return node;
}

/* The direction of the track segment the cursor is on: from the previous
 * node to the node at the cursor (the first segment while the cursor is
 * still at the start). */
static inline void TrackSegmentDirection(u8 *obj, Vec *out) {
    u8 *track = *(u8 **) (obj + 0x110);
    u8 *nodes = *(u8 **) (*(u8 **) (track + 0x78) + 0x14);
    u16 cursor = *(u16 *) (track + 0x7E);

    if (cursor == 0) {
        SubVec(out, (Vec *) (nodes + 0xC), (Vec *) nodes);
    } else {
        SubVec(out, (Vec *) (nodes + cursor * 0xC), (Vec *) (nodes + (cursor - 1) * 0xC));
    }
}

#endif
