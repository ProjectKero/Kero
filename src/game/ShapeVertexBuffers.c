#include "game/ActorPool.h"
#include "game/SetActorPoolShapeTable.h"
#include <dolphin/types.h>
#include "game/RebaseShapeTextureIds.h"
#include "game/ShapeRecord.h"
#include <string.h>
#include "doom/z_zone.h"
#include "game/ParseResourceBlobAndComputeBounds.h"
#include "game/AllocShapeVertexBuffer.h"
#include <stddef.h>
#include "game/RenderSlotExtraData.h"
#include "game/FreeActorVertexBuffer.h"
#include "game/Actor.h"
#include "game/SetAnimChannelNodeFlag.h"

/**
 * @note Address: 0x8012C524
 * @note Size: 0x8
 * @note Match: 100%
 *
 * Records the scene's shape table in the actor pool's header (InitScene).
 */
void SetActorPoolShapeTable(ActorPool *pool, struct ShapeTable *shapeTable) {
    pool->shapeTable = shapeTable;
}

/**
 * @note Address: 0x8012C4F0
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Adds `firstTexBindingIndex` to the texture id of each of `shape`'s
 * primitives, rebasing a loaded model's ids onto the texBindingCache
 * entries it registered.
 */
void RebaseShapeTextureIds(ShapeRecord *shape, u16 firstTexBindingIndex) {
    s32 i = 0;
    ShapePrimitive *prim = &shape->firstPrimitive;

    while (i < shape->primitiveCount) {
        prim->textureId += firstTexBindingIndex;
        i++;
        prim = (ShapePrimitive *) ((u8 *) prim + prim->size);
    }
}

/**
 * @note Address: 0x8012C428
 * @note Size: 0xC8
 * @note Match: 100%
 *
 * Allocates a zeroed buffer of 0x14 bytes per vertex of every
 * SHAPE_PRIMITIVE_NEEDS_VERTEX_BUFFER primitive in `model`'s enabled
 * shapes, for a render slot's RenderSlotExtraData.vertexBuffer (freed by
 * FreeActorVertexBuffer). Returns NULL when there are no such vertices or the
 * allocation fails.
 */
void *AllocShapeVertexBuffer(ParsedBlobHeader *model) {
    s32 i;
    s32 vertexCount = 0;
    void *buffer = NULL;

    for (i = 0; i < model->recordCount; i++) {
        ShapeRecord *shape = model->recordTable[i];

        if (!(shape->flags & SHAPE_RECORD_DISABLED)) {
            ShapePrimitive *prim = &shape->firstPrimitive;
            s32 j;

            for (j = 0; j < shape->primitiveCount; j++) {
                if (prim->flags & SHAPE_PRIMITIVE_NEEDS_VERTEX_BUFFER) {
                    vertexCount += prim->vertexCount;
                }
                prim = (ShapePrimitive *) ((u8 *) prim + prim->size);
            }
        }
    }

    if (vertexCount > 0) {
        s32 size = vertexCount * 0x14;

        buffer = Z_Malloc(size);
        if (buffer != NULL) {
            memset(buffer, 0, size);
        }
    }
    return buffer;
}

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

/**
 * @note Address: 0x8012C390
 * @note Size: 0x50
 * @note Match: 100%
 *
 * Shows or hides shape `index` of render slot `actor`'s model by clearing
 * or setting its SHAPE_RECORD_HIDDEN flag. Returns the shape, or NULL if
 * `index` is out of range. Callers pair it on two models to move a part
 * (shape 5) from one to the other, which is what `visible` is read as;
 * the flag's effect on drawing is not yet traced.
 */
ShapeRecord *SetAnimChannelNodeFlag(Actor *actor, s32 index, BOOL visible) {
    RenderSlotExtraData *extraData = actor->extraData;
    ParsedBlobHeader *model = extraData->link;
    ShapeRecord *shape;

    if (index < model->recordCount) {
        shape = model->recordTable[index];
        if (visible) {
            shape->flags &= ~SHAPE_RECORD_HIDDEN;
        } else {
            shape->flags |= SHAPE_RECORD_HIDDEN;
        }
    } else {
        shape = NULL;
    }
    return shape;
}
