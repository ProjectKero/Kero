#include <dolphin/types.h>
#include "game/AssignResultsPlaceScaleRecords.h"
#include "game/LevelTransitionParams.h"
#include "game/ResultsScreenContext.h"
#include "game/ScaleRecord.h"
#include "game/SetScaleRecordType.h"

/**
 * @note Address: 0x8006FC38
 * @note Size: 0x2AC
 * @note Match: 83.40% (fuzzy)
 *
 * Sets the four per-player banner records for the results screen. With `show`
 * clear every record goes back to type 0. Otherwise the players are ranked by
 * their time, largest first (ties keep player order), and each player's record
 * takes the type of its place (0xF + place after a level, reasons 1 and 7;
 * 0x11 + place after the others) and is anchored at the place's position, taken
 * from g_resultsPlacePositions (the other reasons start at the row that suits the
 * player count).
 */
void AssignResultsPlaceScaleRecords(s32 show) {
    u8 place[4];
    u8 order[4];
    ResultsScreenContext *ctx;
    s32 i;
    s32 j;
    s32 n;

    if (show != 0) {
        u8 *rank = order;

        order[0] = 0;
        order[1] = 1;
        order[2] = 2;
        order[3] = 3;
        for (i = 0; i < g_levelTransitionParams.playerCount; i++) {
            for (j = i + 1; j < g_levelTransitionParams.playerCount; j++) {
                u8 a = order[i];
                u8 b = order[j];

                if ((u32) g_levelTransitionParams.time[a] < (u32) g_levelTransitionParams.time[b]) {
                    order[i] = b;
                    order[j] = a;
                }
            }
        }
        n = g_levelTransitionParams.playerCount;
        for (i = 0; i < n; i++) {
            place[rank[i]] = i;
        }
        if (g_levelTransitionParams.exitReason == 1 || g_levelTransitionParams.exitReason == 7) {
            ctx = g_resultsScreenContext;
            for (i = 0; i < g_levelTransitionParams.playerCount; i++) {
                SetScaleRecordType(ctx->scaleRecords[i], place[i] + 0xF, 0);
                SetScaleRecordAnchor(ctx->scaleRecords[i], g_resultsPlacePositions[i].x, g_resultsPlacePositions[i].y);
            }
        } else {
            u8 base = kResultsPlaceBase[g_levelTransitionParams.playerCount];

            ctx = g_resultsScreenContext;
            for (i = 0; i < g_levelTransitionParams.playerCount; i++) {
                SetScaleRecordType(ctx->scaleRecords[i], place[i] + 0x11, 0);
                SetScaleRecordAnchor(ctx->scaleRecords[i], g_resultsPlacePositions[i + base].x, g_resultsPlacePositions[i + base].y);
            }
        }
        return;
    }
    ctx = g_resultsScreenContext;
    for (i = 0; i < 4; i++) {
        SetScaleRecordType(ctx->scaleRecords[i], 0, 0);
    }
}
