#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/MTRandomFloat.h"
#include "game/MotionNodeState.h"
#include "game/ScatterTreeTextureOffsets.h"
#include "game/Scene.h"

/**
 * @note Address: 0x80031980
 * @note Size: 0x1A4
 *
 * Shifts the texture coordinates of every shape under the target of the
 * scroll motion held by `motionNode` (the same children UpdateTreeScrollMotion
 * scrolls) by a random amount: up to `rangeU` of a texture along u and up to
 * `rangeV` along v, drawn afresh for each primitive. The smallest new
 * coordinates are kept in the state, and the changed pairs flushed.
 *
 * NonMatching: register numbering only (and the shared .sdata2 pool).
 */
void ScatterTreeTextureOffsets(CollisionNode *motionNode, f32 rangeU, f32 rangeV) {
    MotionNodeState *state = (MotionNodeState *) motionNode->extraData;
    CollisionNode *target = (CollisionNode *) state->target;

    if (target != NULL) {
        CollisionNode *child = target->child;
        ShapeTable *shapes = g_scene->shapeTable;

        for (; child != NULL; child = child->next) {
            if (!(child->flags & (COLLISION_NODE_FLAG_DISABLED | COLLISION_NODE_FLAG_FACE | 0x40)) && child->treeState == 3) {
                ShapeRecord *shape = shapes->entries[child->shapeIndex].shape;
                ShapePrimitive *primitive = &shape->firstPrimitive;
                f32 scale = 1024.0f;
                s32 i;

                for (i = 0; i < shape->primitiveCount; i++) {
                    u16 count = primitive->uvCount;
                    s16 *pair = (s16 *) ((u8 *) primitive->vertices + primitive->vertexCount * 0x14);
                    s16 shiftU = (s16) (scale * (rangeU * MTRandomFloat()));
                    f32 shiftVValue = rangeV * MTRandomFloat();
                    s32 k;

                    state->u.scroll.minV = 0x7FFF;
                    state->u.scroll.minU = 0x7FFF;
                    for (k = 0; k < count; k++) {
                        s16 u = (s16) (pair[0] + shiftU);
                        s16 v = (s16) (pair[1] + (s16) (scale * shiftVValue));

                        if (state->u.scroll.minU > u) {
                            state->u.scroll.minU = u;
                        }
                        if (state->u.scroll.minV > v) {
                            state->u.scroll.minV = v;
                        }
                        pair[0] = u;
                        pair[1] = v;
                        pair += 2;
                    }
                    DCFlushRange((u8 *) primitive->vertices + primitive->vertexCount * 0x14, count * 4);
                    primitive = (ShapePrimitive *) ((u8 *) primitive + primitive->size);
                }
            }
        }
    }
}
