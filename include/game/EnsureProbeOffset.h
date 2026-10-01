#ifndef _GAME_ENSUREPROBEOFFSET
#define _GAME_ENSUREPROBEOFFSET

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"

/* Fills the movement record's world-space probe offset (obj+0x104) the
 * first time a state needs it: the midpoint of the track node's first
 * bounding pair, rotated by the actor's local-to-world matrix. obj+0xD0
 * points at the track, whose +4 field points at the pointer to the node's
 * bounds (the node's min at +0, max at +0x10). */
static inline void EnsureProbeOffset(Actor *actor, u8 *obj) {
    if (!(*(u32 *) (obj + 0) & 0x2000)) {
        u8 *bounds;
        Mtx44 mtx;

        *(u32 *) (obj + 0) |= 0x2000;
        bounds = **(u8 ***) (*(u8 **) (obj + 0xD0) + 4);
        MidpointVec((Vec *) (obj + 0x104), (Vec *) bounds, (Vec *) (bounds + 0x10));
        BuildNodeLocalToWorldMtx(mtx, actor);
        RotatePoint(obj + 0x104, obj + 0x104, mtx);
    }
}

#endif
