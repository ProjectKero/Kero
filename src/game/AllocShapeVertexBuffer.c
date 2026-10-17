#include <dolphin/types.h>
#include <string.h>

#include "doom/z_zone.h"
#include "game/ParseResourceBlobAndComputeBounds.h"
#include "game/AllocShapeVertexBuffer.h"
#include "game/ShapeRecord.h"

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
