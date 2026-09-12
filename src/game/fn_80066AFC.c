#include <dolphin/types.h>
#include "game/Message.h"
#include "game/TevStageSetters.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuad.h"
#include "game/GetTexCacheEntryPtr.h"
#include "game/MessageChannelParams.h"
#include "game/game.h"
#include "game/MaybeSetSlotOption.h"
#include "game/SetTevPresetA.h"
#include "game/DrawEngineFlush.h"
#include "game/fn_8012D7E0.h"
#include "game/RenderPipelineState.h"
#include "game/fn_80066AFC.h"

extern void *g_levelData;
extern u8 lbl_80263D90[0x18]; /* real config-state blob - see game/GetConfigStateWord0x4.c/SetConfigStateWord.c */
extern u8 lbl_8029A810[0x1420]; /* real shared message/UI GX-state blob - see game/MessageChannelParams.c */
extern TexturedRect lbl_8016BBF0[3]; /* see game/sweep_data/sweep_data_8016A5F8.c */

/**
 * @note Address: 0x80066AFC
 * @note Size: 0x244
 *
 * Called once per frame from `UpdateLevelState` with no arguments. A
 * no-op unless `g_levelData` is set and `lbl_80263D90`'s own offset-0
 * flag byte is nonzero. Ensures `g_levelData+0x500`'s own `+4` texture
 * handle is initialized via `fn_8012D7E0` if still `-1`, binds it via
 * `fn_801305D8`/`GetTexCacheEntryPtr` (reading the shared texture-cache
 * base pointer out of `lbl_8029A810`'s own `+0x116C` field), sets up a
 * fixed alpha-blended, unlit, non-Z-tested TEV/blend render state, then
 * draws one of 3 pre-built `TexturedRect`s (`lbl_8016BBF0`) selected by
 * `lbl_80263D90`'s own `+0xC` field's bits 3-4 (a 2-bit `preset` code
 * remapped 0->1, 1->0, 2->1, 3->2) via `DrawQuadOffsetXY`.
 *
 * TRUE 100% (raw_bytes_match confirmed byte-identical, cross-checked
 * against objdiff-cli - not just a rounded report.json percentage).
 * Found via decomp-permuter: retail computes `entry = g_levelData +
 * 0x500` BEFORE the `g_levelData == NULL` early-return check, not
 * after it - a real instruction-scheduling choice (the computation has
 * no side effects and doesn't depend on the branch, so MWCC hoisted it
 * above the branch), not a logic difference (`entry` is still never
 * read before that same check would have already returned).
 */
void fn_80066AFC(void) {
    u8 *cfg;
    u8 *entry;
    s32 preset;

    entry = (u8 *) g_levelData + 0x500;

    if (g_levelData == NULL) {
        return;
    }
    cfg = lbl_80263D90;

    if (cfg[0] == 0) {
        return;
    }

    if (*(s32 *) (entry + 4) == -1) {
        fn_8012D7E0(entry, 0, 0);
    }

    Thunk_800A52D8();
    BindTextTexture(-1);
    fn_801305D8(0, (u32) GetTexCacheEntryPtr(*(void **) (lbl_8029A810 + 0x116C), *(s32 *) (entry + 4)));

    SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
    MaybeSetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    MaybeSetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 2);
    MaybeSetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 2);
    MaybeSetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 2);
    MaybeSetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    MaybeSetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);
    MaybeSetChannelParams(0, 0xF, 0, 0, 0, 1);
    MaybeSetChannelParams(2, 0xF, 0, 0, 0, 1);
    DisableTexCoordGen(0, 1, 4, 0x3C);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 0);

    switch ((*(u32 *) (cfg + 0xC) >> 3) & 3) {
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

    MaybeSetTevPresetB(1);
    DrawQuadOffsetXY(&lbl_8016BBF0[preset], 1, 0x208, 0xC8);
}
