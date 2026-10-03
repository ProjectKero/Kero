#include <dolphin/types.h>
#include "game/game.h"
#include "game/SetSlotOption.h"
#include "game/MessageChannelParams.h"
#include "game/DrawEngineFlush.h"
#include "game/TevStageSetters.h"
#include "game/SetTevPresetA.h"

/**
 * @note Address: 0x800A5084
 * @note Size: 0xC4
 * @note Match: 100.00% (fuzzy)
 *
 * Same render-state Tev-preset shape as DrawLanguageSelectMenu's
 * own inline setup (game/LanguageSelectMenuDraw.c) and
 * THPGXYuv2RgbSetup (thp/THPDraw.c) - a 3-stage Tev
 * config plus channel 0/2 params, only flushing if `flush` is nonzero.
 */
void SetTevPresetA(s32 flush) {
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
    SetChannelParams(0, 8, 1);
    SetChannelParams(2, 8, 1);
    if (flush != 0) {
        FlushChannelState();
    }
}

/**
 * @note Address: 0x800A5148
 * @note Size: 0xA8
 * @note Match: 100.00% (fuzzy)
 *
 * Same shape as SetTevPresetA above, but only 2 Tev stages and
 * channel params (0, 0) instead of (1, 1).
 */
void SetTevPresetB(s32 flush) {
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    SetChannelParams(0, 8, 0);
    SetChannelParams(2, 8, 0);
    if (flush != 0) {
        FlushChannelState();
    }
}

/**
 * @note Address: 0x800A51F0
 * @note Size: 0xC0
 * @note Match: 100.00% (fuzzy)
 *
 * Called from 12 real, still-unclaimed sites project-wide - a shared
 * render-state setup helper. Turns on blending (`SetRenderOption(0x1B, 1)`,
 * RenderOptionCode 0x1B = `blendEnable`), then installs TEV stage presets on
 * 2 stages via `SetSlotOption` (now independently landed, see
 * game/SetSlotOption.c) - stage 0: color preset 2
 * (`ApplyTevColorPreset` presetId 2, code 1) then a colorIn
 * correction-table remap (code 2, table index 0), same pair for alpha (codes
 * 4/5, presetId 2/table index 0); stage 1: color preset 1 then its own
 * colorIn remap (codes 1/2, table index 1), same for alpha (codes 4/5) - then
 * flips TEV stage 0 from disabled-texturing (`SetTevOrder(0, 0xFF, 0xFF, 4)`,
 * `0xFF`=`GX_TEXMAP_NULL`-style sentinel + `SetTexCoordGenCount(0)`) to
 * enabled-texturing (`SetTevOrder(0, 0, 0, 4)` + `SetTexCoordGenCount(1)`),
 * channel 4 throughout. Reads as "set up alpha-blended textured drawing"
 * given the call pattern; the exact END USE (which real drawing path wants
 * this specific preset combination) stays a `Maybe`.
 */
void SetTexturedBlendState(void) {
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);

    SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 0);
    SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 0);
    SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    SetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);

    SetTevOrder(0, 0xFF, 0xFF, 4);
    SetTexCoordGenCount(0);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
}

/**
 * @note Address: 0x800A52B0
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * A real, tiny wrapper - just enables blending
 * (`SetRenderOption(0x1B, 1)`) without any of
 * `SetTexturedBlendState`'s other slot/TEV setup.
 */
void EnableBlendingA(void) {
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
}

/**
 * @note Address: 0x800A52D8
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Identical body to `EnableBlendingA` - a real duplicate (2 distinct
 * call sites presumably wanted their own separate symbol), not a
 * mistake.
 */
void EnableBlendingB(void) {
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
}
