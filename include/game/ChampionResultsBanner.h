#ifndef _GAME_CHAMPIONRESULTSBANNER
#define _GAME_CHAMPIONRESULTSBANNER

#include <dolphin/types.h>
#include "game/GameSystem.h"
#include "game/GameState.h"
#include "game/TextureCacheEntry.h"

/* LevelData.bannerTexCache (0x68 bytes, Z_Malloc'd): the results banner's
 * textures and its animation timers. The loading screen uses textures[0]
 * of one too. */
typedef struct ChampionBanner {
    TextureCacheEntry textures[4]; /* 0x00: the two name banners' sheet, the strip, the bounce, the scale-in */
    u8 pad30[0x40 - 0x30];
    f32 slideTime;                 /* 0x40: the name banners slide in over 5 frames */
    u8 pad44[0x50 - 0x44];
    f32 bounceTime;                /* 0x50 */
    u8 pad54[0x60 - 0x54];
    f32 field60;                   /* 0x60 */
    u8 pad64[0x68 - 0x64];
} ChampionBanner;

s32 TeardownChampionTexBindingCache(LevelData *level, PadSlot *pad, f32 dt);

#endif
