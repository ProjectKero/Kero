#ifndef GAME_FADESTATE_H
#define GAME_FADESTATE_H

#include <dolphin/types.h>
#include "game/TextureCacheEntry.h"
#include "game/TexBindingCache.h"

/* FadeState.flags */
#define FADE_STATE_FLAG_STARTED 1 /* the fade has started and is in use */

/**
 * Secondary UI fade/"grow" state, g_fadeState (storage in
 * game/DolphinRuntimeState.c). Advanced by UpdateFadeState, set up
 * by InitFadeState, drawn by DrawFadeState. Its 0x40 bytes end
 * exactly where g_screenFadeOverlay begins; UpdateFrontEndState relies on
 * that adjacency, so keep the two declared back to back.
 *
 * Kept separate from ScreenFadeOverlay: InitFadeState also
 * initializes an unrelated pad-rumble record with this same field layout,
 * and no helper takes both globals.
 */
typedef struct FadeState {
    u8 phase;       /* +0x00 - 0 idle; 1 = scaleStart to scaleEnd, else reversed */
    u8 easing;      /* +0x01 - 0 linear, 1 smoothstep, 2/3 sine in/out */
    u8 wipePath;    /* +0x02 - how the wipe center moves (DrawFadeState) */
    u8 flags;       /* +0x03 - bit 0 = started/in-use */
    f32 elapsed;    /* +0x04 */
    f32 duration;   /* +0x08 */
    f32 scaleStart; /* +0x0C */
    f32 scaleEnd;   /* +0x10 */
    f32 posAccum;   /* +0x14 */
    f32 rate;       /* +0x18 */
    f32 pathScale;  /* +0x1C */
    f32 pathRate;   /* +0x20 */
    u8 pad24[0x10]; /* +0x24 */
    TextureCacheEntry *texEntry; /* +0x34 */
    u8 pad38[4];    /* +0x38 */
    f32 level;      /* +0x3C - quad z */
} FadeState;

extern FadeState g_fadeState;

void DrawFadeState(FadeState *fadeState);
void UpdateFadeState(FadeState *fadeState, f32 dt);
void SetFadeWipeTexture(FadeState *fadeState, TextureCacheEntry *entry);
void SetFadeStateEasing(FadeState *fadeState, s8 easing);
void InitFadeState(FadeState *fadeState, s32 phase, f32 duration, f32 level, f32 scaleStart, f32 scaleEnd);

#endif
