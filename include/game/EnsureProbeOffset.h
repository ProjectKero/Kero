#ifndef _GAME_ENSUREPROBEOFFSET
#define _GAME_ENSUREPROBEOFFSET

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/ModelNodeDraw.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"
#include "game/RenderSlotExtraData.h"

/* Fills the extra data's world-space probe offset the first time a state
 * needs it: the midpoint of the model's first record's bounds (min at +0,
 * max at +0x10), rotated by the actor's local-to-world matrix. */
static inline void EnsureProbeOffset(Actor *actor, RenderSlotExtraData *obj) {
    if (!(obj->flags & RENDER_SLOT_PROBE_OFFSET)) {
        ShapeRecord *shape;
        Mtx44 mtx;
        obj->flags |= RENDER_SLOT_PROBE_OFFSET;
        shape = obj->link->recordTable[0];
        MidpointVec(&obj->probeOffset, &shape->min, &shape->max);
        BuildNodeLocalToWorldMtx(mtx, actor);
        RotatePoint(&obj->probeOffset, &obj->probeOffset, mtx);
    }
}


#endif
