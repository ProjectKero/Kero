#include <dolphin/types.h>

#include "game/LevelTransitionParams.h"
#include "game/SeedPreviewTransitionParams.h"
#include "game/RandomAndFloatSplitUtils.h"

/**
 * @note Address: 0x800767B8
 * @note Size: 0x1DC
 * @note Match: 100%
 *
 * Randomly seeds g_levelTransitionParams for a preview/practice roll,
 * shaped by `mode`:
 *  - mode 0 or >=7: no-op.
 *  - mode 1-4: exitReason=LEVEL_MODE_VS_STROKE_PLAY, playerCount=mode, a fresh random
 *    courseIndex (0-20), then for each of the `mode` players: a random
 *    id (0-10), a random unused1 (0-3), and a random score (0-99999).
 *  - mode 5/6: exitReason=LEVEL_MODE_VS_MATCH_PLAY/LEVEL_MODE_VS_SUDDEN_DEATH (a fixed 2-player variant), playerCount=2,
 *    a hard-coded mirrored holeResults pattern for players 0/1
 *    ([1,0,-1,1] / [-1,0,1,-1] - the Match Play "ahead/tied/behind"
 *    values described in LevelTransitionParams.h), a fresh random
 *    courseIndex, and a random id for both players.
 *
 * Called by OpRequestScorecardTransition.
 */
void SeedPreviewTransitionParams(s32 mode) {
    switch (mode) {
    case 1:
    case 2:
    case 3:
    case 4: {
        s32 i;

        g_levelTransitionParams.exitReason = LEVEL_MODE_VS_STROKE_PLAY;
        g_levelTransitionParams.playerCount = mode;
        g_levelTransitionParams.courseIndex = (MTRandom() % 21);

        for (i = 0; i < mode; i++) {
            g_levelTransitionParams.players[i].id = (MTRandom() % 11);
            g_levelTransitionParams.players[i].unused1 = (MTRandom() & 3);
            g_levelTransitionParams.players[i].score = (MTRandom() % 100000);
        }
        break;
    }
    case 5:
    case 6:
        g_levelTransitionParams.exitReason = (mode == 5) ? (s32) LEVEL_MODE_VS_MATCH_PLAY : (s32) LEVEL_MODE_VS_SUDDEN_DEATH;
        g_levelTransitionParams.playerCount = 2;
        g_levelTransitionParams.courseIndex = (MTRandom() % 21);
        g_levelTransitionParams.players[0].holeResults[0] = 1;
        g_levelTransitionParams.players[1].holeResults[0] = -1;
        g_levelTransitionParams.players[0].holeResults[1] = 0;
        g_levelTransitionParams.players[1].holeResults[1] = 0;
        g_levelTransitionParams.players[0].holeResults[2] = -1;
        g_levelTransitionParams.players[1].holeResults[2] = 1;
        g_levelTransitionParams.players[0].holeResults[3] = 1;
        g_levelTransitionParams.players[1].holeResults[3] = -1;
        g_levelTransitionParams.players[0].id = (MTRandom() % 11);
        g_levelTransitionParams.players[1].id = (MTRandom() % 11);
        break;
    default:
        break;
    }
}
