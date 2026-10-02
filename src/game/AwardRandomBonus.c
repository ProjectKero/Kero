#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/LevelTransitionParams.h"
#include "game/MTRandom.h"
#include "game/ResultsScreenContext.h"
#include "game/AwardRandomBonus.h"

#define MAX_SCORE 999999

extern u8 lbl_8029BD40[8]; /* bonus points of each of the five categories */

/**
 * @note Address: 0x8006F794
 * @note Size: 0x26C
 * @note Match: 87.79% (fuzzy)
 *
 * Awards a random bonus. Finds the player leading each of the five
 * per-player stats (two floats and three shorts, strictly greater than the
 * previous leader; ties go to the first player), picks a random category
 * that has a leader, and adds that category's bonus points to the leader's
 * score and time, capped at 999999. The leader's new time is written as
 * reversed decimal digits into the results screen's bonusDigits. Returns
 * (leader << 16) + category, or 0 when no category has a leader.
 *
 * NonMatching: register numbering, plus retail does not fold the first
 * loop's `i < playerCount` test away (it compares the counter each entry).
 */
s32 AwardRandomBonus(void) {
    s32 leader[5];
    f32 bestB = kFloatZero;
    s32 bestD = 0;
    s32 found = 0;
    s32 i = 0;
    f32 bestA = bestB;
    s32 bestC = bestD;
    s32 bestE = 0;
    s32 j;
    s32 category;
    s32 winner;
    s32 bonus;
    s32 value;
    u8 *digit;

    leader[4] = -1;
    leader[3] = -1;
    leader[2] = -1;
    leader[1] = -1;
    leader[0] = -1;
    for (; i < g_levelTransitionParams.playerCount; i++) {
        if (bestA < g_levelTransitionParams.players[i].floatA) {
            bestA = g_levelTransitionParams.players[i].floatA;
            leader[0] = i;
            found |= 1;
        }
        if (bestB < g_levelTransitionParams.players[i].floatB) {
            bestB = g_levelTransitionParams.players[i].floatB;
            leader[1] = i;
            found |= 2;
        }
        if (bestC < g_levelTransitionParams.players[i].shortA) {
            leader[2] = i;
            bestC = g_levelTransitionParams.players[i].shortA;
            found |= 4;
        }
        if (bestD < g_levelTransitionParams.players[i].shortB) {
            leader[3] = i;
            bestD = g_levelTransitionParams.players[i].shortB;
            found |= 8;
        }
        if (bestE < g_levelTransitionParams.players[i].shortC) {
            leader[4] = i;
            bestE = g_levelTransitionParams.players[i].shortC;
            found |= 0x10;
        }
    }
    if (found != 0) {
        for (;;) {
            category = MTRandomSmall() % 5;
            winner = leader[category];
            if (winner < 0) {
                continue;
            }
            for (j = 0; j < g_levelTransitionParams.playerCount; j++) {
                if (g_levelTransitionParams.rank[j] != g_levelTransitionParams.players[winner].id) {
                    continue;
                }
            bonus = lbl_8029BD40[category];
            g_levelTransitionParams.players[winner].score += bonus;
            if ((u32) g_levelTransitionParams.players[winner].score > MAX_SCORE) {
                g_levelTransitionParams.players[winner].score = MAX_SCORE;
            }
            g_levelTransitionParams.time[j] += bonus;
            if ((u32) g_levelTransitionParams.time[j] > MAX_SCORE) {
                g_levelTransitionParams.time[j] = MAX_SCORE;
            }
            value = g_levelTransitionParams.time[j];
            digit = g_resultsScreenContext->bonusDigits[j];
            do {
                *digit++ = value % 10;
                value /= 10;
            } while (value > 0);
            *digit = 0xFF;
            return (j << 16) + category;
            }
        }
    }
    return 0;
}
