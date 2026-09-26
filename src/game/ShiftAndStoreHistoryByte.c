#include <dolphin/types.h>
#include "game/ResultsScreenContext.h"


/**
 * @note Address: 0x8006FF98
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Shifts g_resultsScreenContext's own +0x0 byte into +0x1 (a 1-deep "previous
 * value" history slot), stores the new value's low byte into +0x0, and
 * resets +0x2 to 0 (a counter/timer, real purpose unconfirmed).
 */
void ShiftAndStoreHistoryByte(s32 value) {
    ResultsScreenContext *ctx = g_resultsScreenContext;

    ctx->prevPhase = ctx->phase;
    ctx->phase = (u8) value;
    ctx->phaseEntered = 0;
}
