#include <dolphin/types.h>
#include "game/game.h"
#include "game/TevStageSetters.h"

/**
 * @note Address: 0x800A51F0
 * @note Size: 0xC0
 *
 * TRUE 100% (auto-integrated via tools/m2c_sweep.py, byte-exact against
 * retail). Called from 12 real, still-unclaimed sites project-wide - a
 * shared render-state setup helper. Confirmed behavior: turns on
 * blending (`MaybeSetRenderOption(0x1B, 1)`, RenderOptionCode 0x1B =
 * `blendEnable`), touches 2 render slots via `MaybeSetSlotOption`
 * (option codes 1/2/4/5 on slot 0, 1/4 on slot 1 - `MaybeSetSlotOption`
 * itself isn't independently decompiled yet, so their exact effect
 * isn't confirmed), then flips TEV stage 0 from disabled-texturing
 * (`SetTevOrder(0, 0xFF, 0xFF, 4)`, `0xFF`=`GX_TEXMAP_NULL`-style
 * sentinel + `SetTexCoordGenCount(0)`) to enabled-texturing
 * (`SetTevOrder(0, 0, 0, 4)` + `SetTexCoordGenCount(1)`), channel 4
 * throughout. Reads as "set up alpha-blended textured drawing" given
 * the call pattern, but the exact purpose stays a `Maybe` until
 * `MaybeSetSlotOption`'s own option codes are confirmed.
 */
void MaybeSetTexturedBlendState(void) {
    MaybeSetRenderOption(0x1B, 1);

    MaybeSetSlotOption(0, 1, 2);
    MaybeSetSlotOption(0, 2, 0);
    MaybeSetSlotOption(0, 4, 2);
    MaybeSetSlotOption(0, 5, 0);
    MaybeSetSlotOption(1, 1, 1);
    MaybeSetSlotOption(1, 4, 1);

    SetTevOrder(0, 0xFF, 0xFF, 4);
    SetTexCoordGenCount(0);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
}

/**
 * @note Address: 0x800A52B0
 * @note Size: 0x28
 *
 * TRUE 100%. A real, tiny wrapper - just enables blending
 * (`MaybeSetRenderOption(0x1B, 1)`) without any of
 * `MaybeSetTexturedBlendState`'s other slot/TEV setup.
 */
void Thunk_800A52B0(void) {
    MaybeSetRenderOption(0x1B, 1);
}

/**
 * @note Address: 0x800A52D8
 * @note Size: 0x28
 *
 * TRUE 100%. Identical body to `Thunk_800A52B0` - a real duplicate
 * (2 distinct call sites presumably wanted their own separate symbol),
 * not a mistake.
 */
void Thunk_800A52D8(void) {
    MaybeSetRenderOption(0x1B, 1);
}
