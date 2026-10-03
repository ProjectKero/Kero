#ifndef _GAME_PICKNEXTUNFINISHEDPLAYER
#define _GAME_PICKNEXTUNFINISHEDPLAYER

#include <dolphin/types.h>
#include "game/GameState.h"

/* The next player after the active one that has not finished, wrapping
 * round (and flagging the wrap in ctx[0x77A]); 0 when everyone has. Stroke
 * play's SetupStrokePlayTurnState and attract mode's
 * SetupBallisticPowerTurnState both pick the next turn's player with it. */
static inline s32 PickNextUnfinishedPlayer(u8 *ctx) {
    LevelData *lv = (LevelData *) ctx;
    s32 i;
    s32 next;
    s32 current = lv->activePlayer;

    if (lv->playerCount > 1) {
        next = current + 1;
        ctx[0x77A] = 0;
        for (i = 0; i < lv->playerCount; i++) {
            if (next >= lv->playerCount) {
                next -= lv->playerCount;
                ctx[0x77A] = 1;
            }
            if (lv->playerStates[next].finished == 0) {
                return next;
            }
            next++;
        }
    } else {
        ctx[0x77A] = 1;
    }
    return 0;
}

#endif
