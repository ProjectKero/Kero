#ifndef GAME_CHAMPIONINTRO_H
#define GAME_CHAMPIONINTRO_H

#include <dolphin/types.h>
#include "game/GameSystem.h"
#include "game/GameState.h"
#include "game/TextureCacheEntry.h"
#include "game/TexBindingCache.h"
#include "game/Ending.h"

/* LevelData.introBanner (0x68 bytes, Z_Malloc'd): the course intro's
 * textures (from LevelData.introCatalog) and its animation timers. The
 * loading screen uses textures[0] of one too, for n_intro.cat's image. */
typedef struct ChampionIntroBanner {
    TextureCacheEntry textures[4]; /* 0x00: the two name banners' sheet, the strip, the bounce, the scale-in */
    u8 pad30[0x40 - 0x30];
    f32 slideTime;                 /* 0x40: the name banners slide in over 5 frames */
    u8 pad44[0x50 - 0x44];
    f32 bounceTime;                /* 0x50 */
    u8 pad54[0x60 - 0x54];
    f32 namesTime;                 /* 0x60: seconds in the character-names phase; the names draw past frame 20 and the phase ends at frame 33 */
    u8 pad64[0x68 - 0x64];
} ChampionIntroBanner;

s32 UpdateChampionLoadingScreen(LevelData *level, PadSlot *pad, f32 dt);
s32 IsEndingFinished(void);
void DrawChampionLoadingScreen(struct LevelData *level);
void DrawChampionCourseIntro(struct LevelData *level);
s32 UpdateChampionCourseIntro(LevelData *level, PadSlot *pad, f32 dt);

#endif
