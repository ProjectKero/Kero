#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/MotionNodeState.h"

/**
 * @note Address: 0x80031FD0
 * @note Size: 0x178
 *
 * Kind 15 of UpdateMotionNode: scrolls a texture's coordinates. Each step
 * shifts every (u, v) pair of the target's current set by the speed times
 * the frame time (in 1024ths), less the multiples of 1024 already at the
 * smallest u and v of the last step, keeps those new smallest values in the
 * state and flushes the pairs from the data cache.
 *
 * NonMatching: first cut; the loads and stores of the state's smallest
 * coordinates schedule differently from retail's.
 */
void UpdateScrollMotion(CollisionNode *node, MotionNodeState *state, f32 dt) {
    ScrollTarget *target = state->u.scroll.target;

    if (target != NULL) {
        u16 blockCount = target->blockCount;
        ScrollBlock *block = &target->block;
        f32 scale = 1024.0f;
        s32 i;

        for (i = 0; i < blockCount; i++) {
            f32 stepU = scale * (state->u.scroll.speedU * dt);
            f32 stepV = scale * (state->u.scroll.speedV * dt);
            s16 baseU = (s16) (state->u.scroll.minU & 0xFFFFFC00);
            s16 baseV = (s16) (state->u.scroll.minV & 0xFFFFFC00);
            s16 *pair = (s16 *) ((u8 *) block + block->set * 0x14 + 0x30);
            u16 count = block->entryCount;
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
            DCFlushRange((u8 *) block + block->set * 0x14 + 0x30, block->entryCount * 4);
        }
    }
}
