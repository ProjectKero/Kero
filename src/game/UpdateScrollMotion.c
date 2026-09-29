#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/MotionNodeState.h"

/**
 * @note Address: 0x80031FD0
 * @note Size: 0x178
 *
 * Kind 15 of UpdateMotionNode: scrolls the texture coordinates of a shape.
 * Each step shifts every (u, v) pair of the shape's first primitive by the
 * speed times the frame time (in 1024ths), less the multiples of 1024
 * already at the smallest u and v of the last step, keeps those new
 * smallest values in the state and flushes the pairs from the data cache.
 * It repeats that once per primitive the shape has, always on the first
 * one (retail never steps on to the next).
 *
 * NonMatching: retail converts the shifts to s16 after the two stores that
 * reset the smallest coordinates; this converts them before.
 */
void UpdateScrollMotion(CollisionNode *node, MotionNodeState *state, f32 dt) {
    ShapeRecord *shape = state->u.scroll.target;

    if (shape != NULL) {
        u16 primitiveCount = shape->primitiveCount;
        ShapePrimitive *primitive = &shape->firstPrimitive;
        f32 scale = 1024.0f;
        s32 i;

        for (i = 0; i < primitiveCount; i++) {
            f32 stepU = scale * (state->u.scroll.speedU * dt);
            f32 stepV = scale * (state->u.scroll.speedV * dt);
            s16 baseU = (s16) (state->u.scroll.minU & 0xFFFFFC00);
            s16 baseV = (s16) (state->u.scroll.minV & 0xFFFFFC00);
            s16 *pair = (s16 *) ((u8 *) primitive->vertices + primitive->vertexCount * 0x14);
            u16 count = primitive->uvCount;
            s16 shiftU;
            s16 shiftV;
            s32 k;

            state->u.scroll.minV = 0x7FFF;
            state->u.scroll.minU = 0x7FFF;
            shiftU = (s16) ((s32) stepU - baseU);
            shiftV = (s16) ((s32) stepV - baseV);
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
        }
    }
}
