#include <dolphin/types.h>
#include "game/LevelTransitionParams.h"
#include "game/LocalizedText.h"
#include "game/MTRandom.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/SeedPreviewTransitionParams.h"

/**
 * @note Address: 0x800767B8
 * @note Size: 0x1DC
 *
 * Randomly seeds g_levelTransitionParams for a preview/practice roll,
 * shaped by `mode`:
 *  - mode 0 or >=7: no-op.
 *  - mode 1-4: exitReason=2, playerCount=mode, a fresh random
 *    courseIndex (0-20), then for each of the `mode` players: a random
 *    id (0-10), a random unk1 (0-3), and a random score (0-99999).
 *  - mode 5/6: exitReason=4/5 (a fixed 2-player variant), playerCount=2,
 *    a hard-coded mirrored holeResults pattern for players 0/1
 *    ([1,0,-1,1] / [-1,0,1,-1] - the exact Match Play "ahead/tied/
 *    behind" mirroring LevelTransitionParams.h's own holeResults comment
 *    describes), a fresh random courseIndex, and a random id for both
 *    players.
 *
 * Only confirmed caller: game/OpRequestScorecardTransition.c.
 *
 * @note Match: 100.00% (fuzzy)
 * own `bge`-range compare tree) plus courseIndex-computation placement
 * closed the dispatch-shape and most scheduling gaps found on first
 * landing (was 80.12%). 15/121 insns remain: a register-role swap
 * (r0 vs r4) inside the mode-5/6 block's own mod-21 computation,
 * confirmed a pure tiebreak after 3 statement-order permutations.
 */
void SeedPreviewTransitionParams(s32 mode) {
    switch (mode) {
    case 1:
    case 2:
    case 3:
    case 4: {
        s32 i;

        g_levelTransitionParams.exitReason = 2;
        g_levelTransitionParams.playerCount = (u8) mode;
        g_levelTransitionParams.courseIndex = (u8) (MTRandom() % 21);

        for (i = 0; i < mode; i++) {
            g_levelTransitionParams.players[i].id = (u8) (MTRandom() % 11);
            g_levelTransitionParams.players[i].unk1 = (u8) (MTRandom() & 3);
            g_levelTransitionParams.players[i].score = (s32) (MTRandom() % 100000);
        }
        break;
    }
    case 5:
    case 6:
        g_levelTransitionParams.exitReason = (mode == 5) ? 4 : 5;
        g_levelTransitionParams.playerCount = 2;
        g_levelTransitionParams.courseIndex = (u8) (MTRandom() % 21);
        g_levelTransitionParams.players[0].holeResults[0] = 1;
        g_levelTransitionParams.players[1].holeResults[0] = -1;
        g_levelTransitionParams.players[0].holeResults[1] = 0;
        g_levelTransitionParams.players[1].holeResults[1] = 0;
        g_levelTransitionParams.players[0].holeResults[2] = -1;
        g_levelTransitionParams.players[1].holeResults[2] = 1;
        g_levelTransitionParams.players[0].holeResults[3] = 1;
        g_levelTransitionParams.players[1].holeResults[3] = -1;
        g_levelTransitionParams.players[0].id = (u8) (MTRandom() % 11);
        g_levelTransitionParams.players[1].id = (u8) (MTRandom() % 11);
        break;
    default:
        break;
    }
}
