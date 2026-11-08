#ifndef GAME_DIRTCLODEXTRADATA_H
#define GAME_DIRTCLODEXTRADATA_H

#include <dolphin/types.h>
#include "game/AnimBlendState.h"

/* DirtClodExtraData.state */
typedef enum DirtClodState {
    DIRT_CLOD_STATE_IDLE = 0, /* waits for a level player, then picks AWAY or NEAR */
    DIRT_CLOD_STATE_AWAY = 1, /* the player is away; when it comes near the clod puffs dust */
    DIRT_CLOD_STATE_NEAR = 2  /* the player is near; AWAY again when it leaves */
} DirtClodState;

/* Actor.extraData of a Dirt Clod (ACTOR_CODE_DIRT_CLOD, Ribbetopia): a stationary lump
 * of dirt that puffs dust when the frog comes near and awards nothing. */
typedef struct DirtClodExtraData {
    AnimBlendState anim;
    s16 dustTexture;        /* 0x1C: the texture of InitDirtClod's `dustSource`, or NO_TEXTURE (dust preset 6 instead of 8) */
    u8 state;               /* 0x1E: a DirtClodState */
    u8 pad1F[5];
} DirtClodExtraData;

#endif
