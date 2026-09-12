#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/fn_8006DEA4.h"
#include "game/fn_8012D7E0.h"
#include "game/SetTevPresetA.h"
#include "game/DrawEngineFlush.h"
#include "game/GetTexCacheEntryPtr.h"
#include "game/game.h"
#include "game/MaybeSetSlotOption.h"
#include "game/MessageChannelParams.h"
#include "game/TevStageSetters.h"
#include "game/RenderPipelineState.h"
#include "game/Message.h"
#include "game/fn_800A4ED8.h"

extern u8 lbl_80263DA8[0x10];
extern u8 lbl_8029A810[0x1420];
extern TexturedRect lbl_8016C348[3];

/**
 * @note Address: 0x8006DEA4
 * @note Size: 0x328
 *
 * Called once per frame from LevelStateUpdate.c/LevelStateUpdateStrokePlay.c/
 * LevelStateUpdateAttractMode.c's own shared draw-path tail, right after
 * fn_80066AFC and before the pending-message-formatting block
 * (fn_8000D988/fn_8000DA6C). Entirely gated on `lbl_80263DA8[0]` (reset to 0
 * by MaybeResetConfigStateByte2, game/fn_8006E288.c) - draws nothing while
 * that flag is clear.
 *
 * Binds a text-cache texture (via the message-channel-params texCacheBase
 * pointer, `((RenderState *) lbl_8029A810)->texCacheBase`, the same base
 * game/DrawEngineFlush.c's fn_80130614/game/DrawItemListSetup.c's
 * fn_8013148C read) keyed on `g_levelData + 0x4F4`'s own +0x4 handle,
 * lazily materializing it via fn_8012D7E0 the first time that handle is -1.
 * Sets up a fixed additive-blend/no-depth-test/no-alpha-test TEV state
 * (2 texture channels, `MaybeSetChannelParams` slots 0/2), then draws 1-5
 * quads from the 3-entry `lbl_8016C348` TexturedRect table (index 0 always,
 * index 2 repeated up to 3 more times, then index 1 once more) via
 * the still-undecompiled `fn_800A4ED8` - the quad count is
 * `5 - lbl_80263DA8[1]`, i.e. more of `lbl_80263DA8`'s own state means
 * FEWER quads drawn. Real semantic of `lbl_80263DA8`/what this HUD element
 * represents (a streak/combo meter is the leading guess, given the sibling
 * `fn_8006E288`'s own "clamped distance between 2 s32 fields" reading of
 * the same struct) is NOT confirmed, so the `fn_` name is kept rather than
 * guessing - see game/fn_8006E288.c's own top comment for what else is
 * known about this struct.
 *
 * Confirmed via m2c + ground-truth disasm
 * (build/GKREB2/asm/auto_01_8006DEA4_text.s) - every field offset/call arg/
 * branch matches. TRUE 100% (2026-09-10): rawdiff-verified IDENTICAL,
 * 96.26% -> 100%. The only real bug was reading `lbl_80263DA8[0]` and
 * `lbl_80263DA8[1]` as 2 separate global-array accesses far apart in the
 * function (many `bl`s in between) - retail materializes the array's base
 * address once into a callee-saved register and holds it live across the
 * whole gap. Introducing an explicit `u8 *state = lbl_80263DA8;` local
 * used for both reads reproduced that exactly (0/202 instruction
 * mismatches, 808 bytes both sides).
 */
void fn_8006DEA4(void) {
    u8 *ctx = (u8 *) g_levelData + 0x4F4;
    u8 *state = lbl_80263DA8;
    s32 quadCount;

    if (state[0] != 0) {
        if (*(s32 *) (ctx + 4) == -1) {
            fn_8012D7E0(ctx, 0, 0);
        }
        Thunk_800A52D8();
        BindTextTexture(-1);
        fn_801305D8(0, (u32) GetTexCacheEntryPtr(((RenderState *) lbl_8029A810)->texCacheBase, *(s32 *) (ctx + 4)));
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0U);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0U);
        MaybeSetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 4);
        MaybeSetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 2);
        MaybeSetSlotOption(0, SLOT_OPTION_REMAP_COLOR_CPREV_APREV, 0);
        MaybeSetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 2);
        MaybeSetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 2);
        MaybeSetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
        MaybeSetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);
        MaybeSetChannelParams(0, 0xF, 0, 0, 0, 1);
        MaybeSetChannelParams(2, 0xF, 0, 0, 0, 1);
        DisableTexCoordGen(0, 1, 4, 0x3C);
        SetTevOrder(0, 0, 0, 4);
        SetTexCoordGenCount(1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1U);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4U);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5U);
        SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 0U);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0U);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 0U);
        quadCount = 5 - state[1];
        MaybeSetTevPresetB(1);

        fn_800A4ED8(&lbl_8016C348[0], 1, 0x248, 0xC8, 0x248, 0x150, 0x208, 0xC8, 0x208, 0x150);
        if (quadCount > 1) {
            fn_800A4ED8(&lbl_8016C348[2], 1, 0x239, 0xD1, 0x239, 0xF1, 0x219, 0xD1, 0x219, 0xF1);
        }
        if (quadCount > 2) {
            fn_800A4ED8(&lbl_8016C348[2], 1, 0x239, 0xE7, 0x239, 0x107, 0x219, 0xE7, 0x219, 0x107);
        }
        if (quadCount > 3) {
            fn_800A4ED8(&lbl_8016C348[2], 1, 0x239, 0xFD, 0x239, 0x11D, 0x219, 0xFD, 0x219, 0x11D);
        }
        if (quadCount > 4) {
            fn_800A4ED8(&lbl_8016C348[1], 1, 0x23D, 0x11B, 0x23D, 0x143, 0x215, 0x11B, 0x215, 0x143);
        }
    }
}
