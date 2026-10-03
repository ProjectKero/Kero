#include <dolphin/types.h>
#include "game/GetLevelTickDelta.h"
#include "game/ResetLevelTickBlob.h"


/**
 * @note Address: 0x8006E37C
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Argument (`value`) is dead. Starts g_levelTickState: enabled, 4
 * remaining, unmarked, all tick counts 0.
 */
void ResetLevelTickBlob(s32 value) {
    g_levelTickState.enabled = 1;
    g_levelTickState.remaining = 4;
    g_levelTickState.marked = 0;
    g_levelTickState.ticks = 0;
    g_levelTickState.markTicks = 0;
    g_levelTickState.refTicks = 0;
}
