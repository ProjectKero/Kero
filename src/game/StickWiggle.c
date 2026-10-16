#include <dolphin/types.h>
#include <string.h>
#include "game/StickWiggle.h"
#include "game/DolphinRuntimeState.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"

StickWiggle g_stickWiggle;

s8 g_stickWigglePadSlot = -1;

/**
 * @note Address: 0x80066F10
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Clears the meter (its first 0x14 bytes; the padding is left alone).
 */
void ClearStickWiggle(void) {
    memset(&g_stickWiggle, 0, 0x14);
}

/**
 * @note Address: 0x80066EA8
 * @note Size: 0x68
 * @note Match: 100%
 *
 * Starts the meter with goal `goal`. A CPU player (no pad slot) starts
 * partway there instead, at its accuracy percentage of the goal.
 */
void StartStickWiggle(s32 unused, s32 goal) {
    StickWiggle *wiggle = &g_stickWiggle;
    LevelData *level;

    wiggle->active = 1;
    wiggle->wiggleAmount = 0;
    wiggle->wiggleGoal = goal;
    wiggle->wiggleTicks = 0;
    wiggle->wiggleStage = 0;

    level = g_levelData;
    if (level->playerStates[level->activePlayer].padSlotIndex != -1) {
        return;
    }
    wiggle->wiggleAmount = (goal * level->playerStates[level->activePlayer].cpuAccuracy) / 100;
}

/**
 * @note Address: 0x80066E98
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Returns how far the wiggle has got.
 */
s32 GetStickWiggleAmount(s32 padSlot) {
    return g_stickWiggle.wiggleAmount;
}

/**
 * @note Address: 0x80066E64
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Returns whether the meter is active and its amount has reached the goal.
 */
s32 IsStickWiggleGoalReached(s32 padSlot) {
    s32 a;
    s32 b;

    if (g_stickWiggle.active == 0) {
        return 0;
    }
    a = g_stickWiggle.wiggleAmount;
    b = g_stickWiggle.wiggleGoal;
    return a >= b;
}

/**
 * @note Address: 0x80066E54
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Stops the meter.
 */
void StopStickWiggle(s32 padSlot) {
    g_stickWiggle.active = 0;
}

/**
 * @note Address: 0x80066E44
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Returns the stage the struggling actor last set.
 */
s32 GetStickWiggleStage(s32 padSlot) {
    return g_stickWiggle.wiggleStage;
}

/**
 * @note Address: 0x80066E34
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Sets the stage, for script to read back.
 */
void SetStickWiggleStage(s32 padSlot, s32 stage) {
    g_stickWiggle.wiggleStage = stage;
}

/**
 * @note Address: 0x80066E18
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * Fills the meter to its goal while it is active.
 */
void CompleteStickWiggle(s32 padSlot) {
    if (g_stickWiggle.active != 0) {
        g_stickWiggle.wiggleAmount = g_stickWiggle.wiggleGoal;
    }
}
