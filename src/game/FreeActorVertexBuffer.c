#include <stddef.h>

#include "doom/z_zone.h"
#include "game/RenderSlotExtraData.h"
#include "game/FreeActorVertexBuffer.h"
#include "game/Actor.h"

/**
 * @note Address: 0x8012C3E0
 * @note Size: 0x48
 * @note Match: 100%
 *
 * Drops a render slot's model and frees its vertex buffer, if it has one.
 */
void FreeActorVertexBuffer(Actor *actor) {
    RenderSlotExtraData *obj = actor->extraData;

    obj->link = NULL;
    if (obj->vertexBuffer != NULL) {
        Z_Free(obj->vertexBuffer);
        obj->vertexBuffer = NULL;
    }
}
