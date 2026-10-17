#ifndef GAME_GADGETPLAYERRANGE_H
#define GAME_GADGETPLAYERRANGE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/CarryExtraData.h"
#include "game/GameState.h"
#include "game/SharedConstants.h"

/* Whether the level's player can grab `actor`: allowed by the level flags, a
 * kind-6 carriable and within range on the ground plane. */
static inline BOOL IsPlayerInGadgetRange(Actor *player, Actor *actor) {
    CarriedExtraData *playerExtra;
    f32 dx;
    f32 dz;

    if (player != NULL) {
        if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
            return FALSE;
        }
        playerExtra = (CarriedExtraData *) player->extraData;
        if (playerExtra->flags & 0x80) {
            return FALSE;
        }
        if (playerExtra->kind == 6) {
            dx = player->pos.x;
            dz = player->pos.z;
            dx -= actor->pos.x;
            dz -= actor->pos.z;
            dx *= dx;
            dx += dz * dz;
            if (dx <= 4.0f) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

#endif
