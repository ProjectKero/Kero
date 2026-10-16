#ifndef GAME_DIRTCLODEXTRADATA_H
#define GAME_DIRTCLODEXTRADATA_H

#include <dolphin/types.h>
#include "game/AnimBlendState.h"

/* Actor.extraData of a Dirt Clod (code 0x3C, Ribbetopia): a stationary lump
 * of dirt that puffs dust when the frog comes near and awards nothing. */
typedef struct DirtClodExtraData {
    AnimBlendState anim;
    s16 dustTexture;        /* 0x1C: the texture of InitDirtClod's `dustSource`, or NO_TEXTURE (dust preset 6 instead of 8) */
    u8 state;               /* 0x1E: 0 idle, 1 player away, 2 player near */
    u8 pad1F[5];
} DirtClodExtraData;

#endif
