#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/GameSystem.h"
#include "game/AccumulateStickWiggle.h"
#include "game/DolphinRuntimeState.h"
#include "game/StickWiggle.h"


/**
 * @note Address: 0x80066D40
 * @note Size: 0xD8
 * @note Match: 100%
 *
 * Called once per frame from UpdateLevelState as `AccumulateStickWiggle(0,
 * 1, g_levelData)`; `a` is unread. Counts `ticks` frames, then adds the
 * frame's C-stick movement (the absolute X and Y deltas) on the active
 * player's pad to the wiggle amount while the meter is active. A CPU player
 * has no pad: it gains a fixed 0x49 a frame, but only in game state 0x10.
 */
void AccumulateStickWiggle(s32 a, s32 ticks, LevelData *level) {
    StickWiggle *wiggle = &g_stickWiggle;
    s32 activeSlot;
    PadSlot *pad;

    if (level == NULL) {
        return;
    }

    wiggle->wiggleTicks += ticks;

    activeSlot = level->playerStates[level->activePlayer].padSlotIndex;
    if (activeSlot < 0) {
        if (g_gameStateIndex != 0x10) {
            return;
        }
        wiggle->wiggleAmount += 0x49;
        return;
    }

    /* Real retail re-reads the global here rather than reusing `level`
     * (both hold the same value at every real call site, but this is
     * confirmed via disasm, not a guess). */
    pad = g_levelData->pads[activeSlot];
    if (pad == NULL) {
        return;
    }

    if (wiggle->active != 0) {
        s32 dx = pad->prevSubstickX - wiggle->lastCStickX;
        s32 dy = pad->prevSubstickY - wiggle->lastCStickY;
        if (dx < 0) {
            dx = -dx;
        }
        if (dy < 0) {
            dy = -dy;
        }
        wiggle->wiggleAmount += dx + dy;
    }

    wiggle->lastCStickX = pad->prevSubstickX;
    wiggle->lastCStickY = pad->prevSubstickY;
}
