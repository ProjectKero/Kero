#include <dolphin/types.h>
#include "game/GetTimingPressError.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/DrawTimingCountdown.h"
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"
#include "game/SetTevPresetA.h"
#include "game/RenderPipeline.h"
#include "game/game.h"
#include "game/main.h"
#include "game/TevSlotOption.h"
#include "game/RenderPipelineState.h"
#include "game/Message.h"
#include "game/DrawQuadAtCorners.h"


/* TexturedRect[3]: disasm at 0x8006E070-0x8006E188 loads this table with a
 * clean 0x10-byte stride (0,0x10,0x20) and passes each entry to
 * DrawQuadAtPoints, an undecompiled sibling of DrawQuadAtCorners/
 * DrawColoredQuadAtCorners (0x800A4CAC/0x800A4FA8, same TexturedRect*
 * first-arg convention).
 */
TexturedRect g_timingCountdownRects[0x3] = {
    { 0, 0, 136, 64, 0, 0, 8704, 16384 },
    { 0, 0, 40, 40, 8704, 6144, 11264, 16384 },
    { 0, 0, 32, 32, 11264, 8192, 13312, 16384 },
};

/**
 * @note Address: 0x8006DEA4
 * @note Size: 0x328
 * @note Match: 100% (fuzzy)
 *
 * Called once per frame from LevelStateUpdate.c/LevelStateUpdateStrokePlay.c/
 * LevelStateUpdateAttractMode.c's own shared draw-path tail, right after
 * DrawLevelTickQuad and before the pending-message-formatting block
 * (DrawFormattedLevelMessage/DrawIndexedLevelBox). Entirely gated on `g_timingCountdown.enabled` (reset to 0
 * by StopTimingCountdown, game/GetTimingPressError.c) - draws nothing while
 * that flag is clear.
 *
 * Binds a texObjCache texture keyed on `g_levelData + 0x4F4`'s own +0x4
 * index,
 * lazily materializing it via LoadTextureCacheEntry the first time that handle is -1.
 * Sets up a fixed additive-blend/no-depth-test/no-alpha-test TEV state
 * (2 texture channels, `SetChannelParams` slots 0/2), then draws 1-5
 * quads from the 3-entry `g_timingCountdownRects` TexturedRect table (index 0 always,
 * index 2 repeated up to 3 more times, then index 1 once more) via
 * `DrawQuadAtPoints` - the quad count is
 * `5 - g_timingCountdown.remaining`, i.e. more of `g_timingCountdown`'s own state means
 * FEWER quads drawn. Real semantic of `g_timingCountdown`/what this HUD element
 * represents (a streak/combo meter is the leading guess, given the sibling
 * `GetTimingPressError`'s own "clamped distance between 2 s32 fields" reading of
 * the same struct) is NOT confirmed, so the `fn_` name is kept rather than
 * guessing - see game/GetTimingPressError.c's own top comment for what else is
 * known about this struct.
 *
 * `g_timingCountdown`'s base address is cached once into `state` and used
 * for both the [0] and [1] reads, matching retail's own register
 * allocation across the many `bl`s between them - do not re-derive it
 * separately at each site.
 */
void DrawTimingCountdown(void) {
    TextureCacheEntry *tex = &g_levelData->textures[9];
    TimingCountdown *state = &g_timingCountdown;
    s32 quadCount;

    if (state->enabled != 0) {
        if (tex->handle == -1) {
            LoadTextureCacheEntry(tex, 0, 0);
        }
        EnableBlendingB();
        BindTextTexture(-1);
        SetTexObj(0, GetTexCacheEntryPtr(g_renderState.texObjCache, tex->handle));
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0U);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0U);
        SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 4);
        SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 2);
        SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_CPREV_APREV, 0);
        SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 2);
        SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 2);
        SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
        SetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);
        SetChannelParams(0, 0xF, 0, 0, 0, 1);
        SetChannelParams(2, 0xF, 0, 0, 0, 1);
        DisableTexCoordGen(0, 1, 4, 0x3C);
        SetTevOrder(0, 0, 0, 4);
        SetTexCoordGenCount(1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1U);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4U);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5U);
        SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 0U);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0U);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 0U);
        quadCount = 5 - state->remaining;
        SetTevPresetB(1);

        DrawQuadAtPoints(&g_timingCountdownRects[0], 1, 0x248, 0xC8, 0x248, 0x150, 0x208, 0xC8, 0x208, 0x150);
        if (quadCount > 1) {
            DrawQuadAtPoints(&g_timingCountdownRects[2], 1, 0x239, 0xD1, 0x239, 0xF1, 0x219, 0xD1, 0x219, 0xF1);
        }
        if (quadCount > 2) {
            DrawQuadAtPoints(&g_timingCountdownRects[2], 1, 0x239, 0xE7, 0x239, 0x107, 0x219, 0xE7, 0x219, 0x107);
        }
        if (quadCount > 3) {
            DrawQuadAtPoints(&g_timingCountdownRects[2], 1, 0x239, 0xFD, 0x239, 0x11D, 0x219, 0xFD, 0x219, 0x11D);
        }
        if (quadCount > 4) {
            DrawQuadAtPoints(&g_timingCountdownRects[1], 1, 0x23D, 0x11B, 0x23D, 0x143, 0x215, 0x11B, 0x215, 0x143);
        }
    }
}
