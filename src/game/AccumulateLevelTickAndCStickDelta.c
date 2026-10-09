#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/GameSystem.h"
#include "game/GameSystem_2.h"
#include "game/AccumulateLevelTickAndCStickDelta.h"
#include "game/DolphinRuntimeState.h"


/**
 * @note Address: 0x80066D40
 * @note Size: 0xD8
 * @note Match: 100.00% (fuzzy)
 *
 * Called once per frame from `UpdateLevelState` as `AccumulateLevelTickAndCStickDelta(0, 1,
 * g_levelData)` whenever no message is pending. `a` (r3) is dead - real
 * retail overwrites it immediately without reading it. Always
 * accumulates `b` into `g_configState`'s own `+0xC` field (the same
 * running tick `DrawLevelTickQuad` later reads bits 3-4 of to pick a rotating
 * render preset).
 *
 * Looks up the active player's padSlotIndex. If there's no active pad slot
 * (-1): only when `g_gameStateIndex == 0x10` does it also bump
 * `g_configState`'s own `+4` field by a fixed `0x49`.
 *
 * Otherwise, fetches that slot's PadSlot from level->pads and - only when
 * `g_configState`'s own offset-0 flag is set - accumulates the
 * frame-to-frame absolute delta of the C-stick position
 * (`PadSlot::prevSubstickX/Y`) into that same `+4` field: a running
 * "total C-stick movement" counter. Always stores the current
 * `prevSubstickX/Y` into `g_configState`'s own `+2`/`+3` bytes for the
 * next frame's delta, regardless of whether the flag was set.
 */
void AccumulateLevelTickAndCStickDelta(s32 a, s32 b, LevelData *level) {
    ConfigState *cfg = &g_configState;
    s32 activeSlot;
    PadSlot *pad;

    if (level == NULL) {
        return;
    }

    cfg->flags += b;

    activeSlot = level->playerStates[level->activePlayer].padSlotIndex;
    if (activeSlot < 0) {
        if (g_gameStateIndex != 0x10) {
            return;
        }
        cfg->threshold += 0x49;
        return;
    }

    /* Real retail re-reads the global here rather than reusing `level`
     * (both hold the same value at every real call site, but this is
     * confirmed via disasm, not a guess). */
    pad = g_levelData->pads[activeSlot];
    if (pad == NULL) {
        return;
    }

    if (cfg->active != 0) {
        s32 dx = (s8) pad->prevSubstickX - (s8) cfg->pad1[1];
        s32 dy = (s8) pad->prevSubstickY - (s8) cfg->pad1[2];
        if (dx < 0) {
            dx = -dx;
        }
        if (dy < 0) {
            dy = -dy;
        }
        cfg->threshold += dx + dy;
    }

    cfg->pad1[1] = pad->prevSubstickX;
    cfg->pad1[2] = pad->prevSubstickY;
}
