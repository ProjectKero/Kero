#ifndef _GAME_ENSUREPROBEOFFSET
#define _GAME_ENSUREPROBEOFFSET

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"
#include "game/RenderSlotExtraData.h"

/* Fills the extra data's world-space probe offset the first time a state
 * needs it: the midpoint of the model's first record's bounds (min at +0,
 * max at +0x10), rotated by the actor's local-to-world matrix. */
static inline void EnsureProbeOffset(Actor *actor, RenderSlotExtraData *obj) {
    if (!(obj->flags & 0x2000)) {
        u8 *bounds;
        Mtx44 mtx;
        obj->flags |= 0x2000;
        bounds = *(u8 **) obj->link->recordTable[0];
        MidpointVec(&obj->probeOffset, (Vec *) bounds, (Vec *) (bounds + 0x10));
        BuildNodeLocalToWorldMtx(mtx, actor);
        RotatePoint(&obj->probeOffset, &obj->probeOffset, mtx);
    }
}


#endif
