#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/Message.h"
#include "game/TevStageSetters.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuad.h"
#include "game/TexObjCache.h"
#include "game/MessageChannelParams.h"
#include "game/game.h"
#include "game/SetSlotOption.h"
#include "game/SetTevPresetA.h"
#include "game/DrawEngineFlush.h"
#include "game/TextureCacheEntry.h"
#include "game/RenderPipelineState.h"
#include "game/ConfigState.h"
#include "game/DrawLevelTickQuad.h"
#include "game/DolphinRuntimeState.h"


/* TexturedRect[3]: disasm at 0x80066D00-0x80066D20 confirms this table is
 * indexed by `slwi r5, r29, 4` (index*0x10) added to the table base, then
 * passed to DrawQuadOffsetXY - a dynamically-indexed sibling of this file's
 * many other TexturedRect atlas tables.
 */
TexturedRect g_levelTickQuadRects[3] = {
    { 0, 0, 64, 64, 0, 0, 8192, 8192 },
    { 0, 0, 64, 64, 8192, 0, 16384, 8192 },
    { 0, 0, 64, 64, 0, 8192, 8192, 16384 },
};

/**
 * @note Address: 0x80066AFC
 * @note Size: 0x244
 * @note Match: 100% (fuzzy)
 *
 * Called once per frame from `UpdateLevelState` with no arguments. A
 * no-op unless `g_levelData` is set and `g_configState.active` is
 * nonzero. Ensures `g_levelData+0x500`'s own `+4` texture handle is
 * initialized via `LoadTextureCacheEntry` if still `-1`, binds it via
 * `SetTexObj`/`GetTexCacheEntryPtr` (reading the shared texture-cache
 * base pointer out of `g_renderState`'s own `+0x116C` field), sets up a
 * fixed alpha-blended, unlit, non-Z-tested TEV/blend render state, then
 * draws one of 3 pre-built `TexturedRect`s (`g_levelTickQuadRects`) selected by
 * `g_configState.flags`'s own bits 3-4 (a 2-bit `preset` code remapped
 * 0->1, 1->0, 2->1, 3->2) via `DrawQuadOffsetXY`. `entry =
 * g_levelData + 0x500` is computed BEFORE the `g_levelData == NULL`
 * early-return check (a harmless instruction-scheduling artifact, not
 * a logic difference) - do not move it after the check.
 */
void DrawLevelTickQuad(void) {
    TextureCacheEntry *entry;
    s32 preset;
    ConfigState *cfg;

    entry = &g_levelData->textures[10];

    if (g_levelData == NULL) {
        return;
    }
    cfg = &g_configState;

    if (cfg->active == 0) {
        return;
    }

    if (entry->handle == -1) {
        LoadTextureCacheEntry(entry, 0, 0);
    }

    EnableBlendingB();
    BindTextTexture(-1);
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

    switch ((cfg->flags >> 3) & 3) {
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

    SetTevPresetB(1);
    DrawQuadOffsetXY(&g_levelTickQuadRects[preset], 1, 0x208, 0xC8);
}
