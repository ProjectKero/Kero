#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/Font.h"
#include "game/RenderPipeline.h"
#include "game/DrawQuad.h"
#include "game/TexObjCache.h"
#include "game/game.h"
#include "game/main.h"
#include "game/TevSlotOption.h"
#include "game/TextureCacheEntry.h"
#include "game/RenderPipelineState.h"
#include "game/StickWiggle.h"
#include "game/DrawStickWigglePrompt.h"
#include "game/DolphinRuntimeState.h"


/* The three frames of the wiggle prompt's animation. */
TexturedRect g_stickWigglePromptRects[3] = {
    { 0, 0, 64, 64, 0, 0, 8192, 8192 },
    { 0, 0, 64, 64, 8192, 0, 16384, 8192 },
    { 0, 0, 64, 64, 0, 8192, 8192, 16384 },
};

/**
 * @note Address: 0x80066AFC
 * @note Size: 0x244
 * @note Match: 100%
 *
 * Draws the C-stick wiggle prompt while the meter is active: the level's
 * texture 10, loaded on first use, as one of three frames picked by bits 3-4
 * of the meter's tick count (frames 1, 0, 1, 2). `entry` is computed before
 * the g_levelData NULL check, as retail does.
 */
void DrawStickWigglePrompt(void) {
    TextureCacheEntry *entry;
    s32 preset;
    StickWiggle *wiggle;

    entry = &g_levelData->textures[10];

    if (g_levelData == NULL) {
        return;
    }
    wiggle = &g_stickWiggle;

    if (wiggle->active == 0) {
        return;
    }

    if (entry->handle == -1) {
        LoadTextureCacheEntry(entry, 0, 0);
    }

    EnableBlendingB();
    BindTexture(NO_TEXTURE);
    SetTexObj(0, GetTexCacheEntryPtr(g_renderState.texObjCache, entry->handle));

    SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
    SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 2);
    SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 2);
    SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    SetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);
    SetChannelParams(0, 0xF, 0, 0, 0, 1);
    SetChannelParams(2, 0xF, 0, 0, 0, 1);
    DisableTexCoordGen(0, 1, 4, 0x3C);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 0);

    switch ((wiggle->wiggleTicks >> 3) & 3) {
    case 0:
        preset = 1;
        break;
    case 1:
        preset = 0;
        break;
    case 2:
        preset = 1;
        break;
    case 3:
        preset = 2;
        break;
    }

    SetTexturedQuadState(1);
    DrawQuadOffsetXY(&g_stickWigglePromptRects[preset], 1, 0x208, 0xC8);
}
