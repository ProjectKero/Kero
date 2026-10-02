#ifndef GAME_FN_800505F4_H
#define GAME_FN_800505F4_H

#include <dolphin/types.h>
#include "game/SparkPool.h"

/* Steps every live particle of the SparkPool `task` by `dt` seconds (the task
 * function of the sparkle node's light pool): ages it, grows it, advances its
 * color (AddScaledVec4) and grows the pool's bounds to hold it. Returns 0. */
s32 StepSparkPoolParticles(void *task, f32 dt);

#endif
