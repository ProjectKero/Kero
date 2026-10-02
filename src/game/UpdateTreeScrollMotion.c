#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/MotionNodeState.h"
#include "game/Scene.h"

extern const f32 lbl_8029D05C; /* 1024.0f */

/**
 * @note Address: 0x80031B24
 * @note Size: 0x190
 *
 * Kind 23 of UpdateMotionNode: scrolls the texture coordinates of every
 * shape under the state's target, like UpdateScrollMotion does for one
 * shape. The shift is worked out once, from the speeds, the frame time and
 * the smallest coordinates of the last step (kept in the state); then each
 * child that is enabled, is not a face mesh and has treeState 3 has every
 * primitive of its shape shifted and flushed from the data cache.
 *
 * NonMatching: register numbering only (and the shared .sdata2 pool).
 */
void UpdateTreeScrollMotion(Actor *node, MotionNodeState *state, f32 dt) {
    Actor *target = (Actor *) state->target;

    if (target != NULL) {
        f32 scale = lbl_8029D05C;
        f32 stepU = scale * (state->u.scroll.speedU * dt);
        f32 stepV = scale * (state->u.scroll.speedV * dt);
        ShapeTable *shapes = g_scene->shapeTable;
        s16 baseU = (s16) (state->u.scroll.minU & 0xFFFFFC00);
        s16 baseV = (s16) (state->u.scroll.minV & 0xFFFFFC00);
        s16 shiftU;
        s16 shiftV;
        Actor *child;

        state->u.scroll.minV = 0x7FFF;
        state->u.scroll.minU = 0x7FFF;
        shiftU = (s16) ((s32) stepU - baseU);
        shiftV = (s16) ((s32) stepV - baseV);

        for (child = target->child; child != NULL; child = child->next) {
            if (!(child->flags & (ACTOR_FLAG_DISABLED | ACTOR_FLAG_FACE | 0x40)) && child->treeState == 3) {
                ShapeRecord *shape = shapes->entries[child->shapeIndex].shape;
                ShapePrimitive *primitive = &shape->firstPrimitive;
                s32 i;

                for (i = 0; i < shape->primitiveCount; i++) {
                    s16 *pair = (s16 *) ((u8 *) primitive->vertices + primitive->vertexCount * 0x14);
                    u16 count = primitive->uvCount;
                    s32 k;

                    for (k = 0; k < count; k++) {
                        s16 u = (s16) (pair[0] + shiftU);
                        s16 v = (s16) (pair[1] + shiftV);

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
                    DCFlushRange((u8 *) primitive->vertices + primitive->vertexCount * 0x14, primitive->uvCount * 4);
                    primitive = (ShapePrimitive *) ((u8 *) primitive + primitive->size);
                }
            }
        }
    }
}
