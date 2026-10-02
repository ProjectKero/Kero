#include <dolphin/types.h>
#include "game/LevelTransitionParams.h"
#include "game/ResultsScreenContext.h"
#include "game/AwardRandomBonus.h"
#include "game/FindBestTimePlayer.h"
#include "game/GetResultsValue.h"

/**
 * @note Address: 0x8006FB68
 * @note Size: 0xD0
 * @note Match: 100% (fuzzy)
 *
 * Query the results screen's event scripts use: `arg` picks a value out of
 * the results context or the level transition parameters. 0 is the
 * character count minus one; 1 is bit 0 of the flags while in phase 3; 2 and
 * 3 are AwardRandomBonus and FindBestTimePlayer; 4 maps the exit reason (1 -> 1,
 * 7 -> 2, 0 -> 3, else 0); 5 is the winner; 6 is the exit reason itself.
 * Anything else gives 0.
 */
s32 GetResultsValue(s32 arg) {
    ResultsScreenContext *ctx = g_resultsScreenContext;

    switch (arg) {
    case 0:
        return ctx->characterCount - 1;
    case 1:
        if (ctx->phase == 3) {
            return ctx->flags & 1;
        }
        break;
    case 2:
        return AwardRandomBonus();
    case 3:
        return FindBestTimePlayer();
    case 4:
        if (g_levelTransitionParams.exitReason == 1) {
            return 1;
        }
        if (g_levelTransitionParams.exitReason == 7) {
            return 2;
        }
        return g_levelTransitionParams.exitReason == 0 ? 3 : 0;
    case 5:
        return ctx->winner;
    case 6:
        return g_levelTransitionParams.exitReason;
    }
    return 0;
}

/* Zero filler that pads this unit's .data to the next 8-byte boundary. */
#pragma explicit_zero_data on
u8 gap_05_8016C624_data[0x4] = {0};
#pragma explicit_zero_data reset
