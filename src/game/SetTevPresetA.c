#include <dolphin/types.h>
#include "game/game.h"
#include "game/MaybeSetSlotOption.h"
#include "game/MessageChannelParams.h"
#include "game/DrawEngineFlush.h"
#include "game/TevStageSetters.h"
#include "game/SetTevPresetA.h"

/**
 * @note Address: 0x800A5084
 * @note Size: 0xC4
 * @note Match: 100%
 *
 * Same render-state Tev-preset shape as MaybeDrawLanguageSelectMenu's
 * own inline setup (game/LanguageSelectMenuDraw.c) and
 * MaybeInitTevSlotPresets (game/TevSlotPresets.c) - a 3-stage Tev
 * config plus channel 0/2 params, only flushing if `flush` is nonzero.
 */
void MaybeSetTevPresetA(s32 flush) {
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);
    SetChannelParams(0, 8, 1);
    SetChannelParams(2, 8, 1);
    if (flush != 0) {
        MaybeFlushChannelState();
    }
}

/**
 * @note Address: 0x800A5148
 * @note Size: 0xA8
 * @note Match: 100%
 *
 * Same shape as MaybeSetTevPresetA above, but only 2 Tev stages and
 * channel params (0, 0) instead of (1, 1).
 */
void MaybeSetTevPresetB(s32 flush) {
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    SetChannelParams(0, 8, 0);
    SetChannelParams(2, 8, 0);
    if (flush != 0) {
        MaybeFlushChannelState();
    }
}

/**
 * @note Address: 0x800A51F0
 * @note Size: 0xC0
 * @note Match: 100%
 *
 * TRUE 100% (auto-integrated via tools/m2c_sweep.py, byte-exact against
 * retail). Called from 12 real, still-unclaimed sites project-wide - a
 * shared render-state setup helper. Confirmed behavior: turns on
 * blending (`SetRenderOption(0x1B, 1)`, RenderOptionCode 0x1B =
 * `blendEnable`), then installs TEV stage presets on 2 stages via
 * `MaybeSetSlotOption` (now independently landed, see
 * game/MaybeSetSlotOption.c) - stage 0: color preset 2
 * (`MaybeApplyTevColorPreset` presetId 2, code 1) then a colorIn
 * correction-table remap (code 2, table index 0), same pair for alpha
 * (codes 4/5, presetId 2/table index 0); stage 1: color preset 1 then
 * its own colorIn remap (codes 1/2, table index 1), same for alpha
 * (codes 4/5) - then flips
 * TEV stage 0 from disabled-texturing (`SetTevOrder(0, 0xFF, 0xFF, 4)`,
 * `0xFF`=`GX_TEXMAP_NULL`-style sentinel + `SetTexCoordGenCount(0)`) to
 * enabled-texturing (`SetTevOrder(0, 0, 0, 4)` + `SetTexCoordGenCount(1)`),
 * channel 4 throughout. Reads as "set up alpha-blended textured
 * drawing" given the call pattern; the exact END USE (which real
 * drawing path wants this specific preset combination) stays a `Maybe`.
 */
void MaybeSetTexturedBlendState(void) {
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);

    MaybeSetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    MaybeSetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 0);
    MaybeSetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 2);
    MaybeSetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 0);
    MaybeSetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    MaybeSetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);

    SetTevOrder(0, 0xFF, 0xFF, 4);
    SetTexCoordGenCount(0);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
}

/**
 * @note Address: 0x800A52B0
 * @note Size: 0x28
 * @note Match: 100%
 *
 * A real, tiny wrapper - just enables blending
 * (`SetRenderOption(0x1B, 1)`) without any of
 * `MaybeSetTexturedBlendState`'s other slot/TEV setup.
 */
void MaybeEnableBlendingA(void) {
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
}

/**
 * @note Address: 0x800A52D8
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Identical body to `MaybeEnableBlendingA` - a real duplicate (2 distinct
 * call sites presumably wanted their own separate symbol), not a
 * mistake.
 */
void MaybeEnableBlendingB(void) {
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
}
