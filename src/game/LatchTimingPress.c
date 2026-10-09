#include <dolphin/types.h>
#include "game/GetTimingPressError.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/GameSystem.h"
#include <dolphin/pad.h>
#include "game/LatchTimingPress.h"
#include "game/DrawTimingCountdown.h"


/**
 * @note Address: 0x8006E1CC
 * @note Size: 0xBC
 * @note Match: 98.62% (fuzzy)
 *
 * Called as `LatchTimingPress(0, 1, level)` right after
 * `AccumulateLevelTickAndCStickDelta(0, 1, level)` by the three per-frame
 * level updates; `a` is unused.
 *
 * Does nothing without a level or while `g_timingCountdown` is disabled.
 * Adds `b` to its tick count, then, once (`marked` latches): for a
 * computer player (no pad) records cpuAccuracy percent of 90 ticks as the
 * mark; for a human player records the current tick count the first frame
 * the pad holds A.
 *
 * NonMatching: the signed `/ 100` must be done in int before the u32
 * store (dividing as u32 gives mulhwu/srwi), `g_timingCountdown` is
 * materialised after the NULL check, and the two early returns are
 * separate `if`s. What remains is register numbering: retail keeps the
 * tick state in r7 and the new count in r6, the reverse of ours.
 */
void LatchTimingPress(s32 a, s32 b, LevelData *level) {
    u32 accum;
    TimingCountdown *p;
    s32 idx;
    PadSlot *pad;

    if (level == NULL) {
        return;
    }
    p = &g_timingCountdown;
    if (p->enabled == 0) {
        return;
    }
    accum = p->ticks + b;
    p->ticks = accum;

    idx = level->playerStates[level->activePlayer].padSlotIndex;
    if (idx < 0) {
        if (p->marked == 0) {
            p->marked = 1;
            p->markTicks = (u32) ((level->playerStates[level->activePlayer].cpuAccuracy * 0x5A) / 100);
        }
    } else {
        pad = g_levelData->pads[idx];
        if (pad != NULL && p->marked == 0 && (pad->held & PAD_BUTTON_A)) {
            p->markTicks = accum;
            p->marked = 1;
        }
    }
}
