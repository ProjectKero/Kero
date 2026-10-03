#include <dolphin/types.h>
#include "main.h"
#include "game/Scene.h"
#include "game/Actor.h"
#include "game/UpdateVsArenaState.h"
#include "game/UpdateVsArenaSetupState.h"
#include "game/RenderPipelineState.h"
#include "game/DrawGradientQuad.h"
#include "game/SetTevPresetA.h"
#include "game/Message.h"
#include "game/DrawOffsetQuad.h"
#include "game/ScreenFadeOverlay.h"
#include "game/FadeState.h"
#include <string.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/PlayUISound.h"
#include "game/MTRandom.h"
#include "game/TickChampionSceneFrame.h"
#include "game/FadeUpPicwickOverlay.h"
#include "game/MTRandomFloat.h"
#include "m2c_macros.h"
#include "game/TickApproachIntegratorWidget.h"
#include "game/GetNextPadSlot.h"
#include "game/GetPrevPadSlot.h"
#include "game/GetConnectedPadSlot.h"
#include "game/SharedConstants.h"

#include "game/DrawVsArenaItemShop.h"
#include "game/DrawVsArenaRulesetSelect.h"
#include "game/DrawVsArenaPlayerRows.h"
#include "game/DrawVsArenaPlayerSlots.h"
#include "game/DrawVsArenaCharacterAndFrogSelect.h"
#include "game/DolphinRuntimeState.h"
#include <dolphin/pad.h>
#include "game/DrawColoredQuadAtCorners.h"
#include "game/DrawMultilineText.h"
#include "game/DrawQuad.h"
#include "game/LanguageStringTables.h"
#include "game/VsArenaIcon.h"
#include "game/DrawVsArenaPromptBar.h"

#include "game/VsArenaTables.h"
#include "game/VsArenaSlotGrid.h"
#include "game/ExitVsArenaState.h"
#include "game/ResetScene.h"
#include "doom/z_zone.h"

#include "game/LevelTransitionParams.h"
#include "game/SaveSlotState.h"
#include "game/StateAssetTable.h"
#include "game/DvdReadMode.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/LoadStateScene.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/game.h"
#include "game/FadeColors.h"
#include "game/Color4f.h"


u8 lbl_802502B0[80] = {
    0x00, 0x01, 0x02, 0x03, 0x03, 0x04, 0x04, 0x05,
    0x05, 0x06, 0x06, 0x07, 0x07, 0x08, 0x08, 0x09,
    0x09, 0x0A, 0x0D, 0x0E, 0x01, 0x02, 0x03, 0x05,
    0x05, 0x07, 0x07, 0x09, 0x09, 0x0B, 0x0B, 0x0D,
    0x0D, 0x0F, 0x0F, 0x11, 0x11, 0x12, 0x13, 0x00,
    0x03, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x01,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x01, 0x03, 0x05,
    0x02, 0x04, 0x01, 0x00, 0x03, 0x05, 0x02, 0x04,
    0x00, 0x01, 0x07, 0x09, 0x02, 0x04, 0x00, 0x00,
};

VsArenaSlotPos lbl_80250300[22] = {
    { 0x005E, 0x00BA }, { 0x00C4, 0x00BA }, { 0x012A, 0x00BA }, { 0x0190, 0x00BA },
    { 0x01F6, 0x00BA }, { 0x005E, 0x00E5 }, { 0x00C4, 0x00E5 }, { 0x012A, 0x00E5 },
    { 0x0190, 0x00E5 }, { 0x01F6, 0x00E5 }, { 0x005E, 0x0110 }, { 0x00C4, 0x0110 },
    { 0x012A, 0x0110 }, { 0x0190, 0x0110 }, { 0x01F6, 0x0110 }, { 0x005E, 0x013B },
    { 0x00C4, 0x013B }, { 0x011B, 0x006A }, { 0x0158, 0x006A }, { 0x0195, 0x006A },
    { 0x01D2, 0x006A }, { 0x020F, 0x006A },
};

TexturedRect lbl_80250358[57] = {
    { 0, 0, 32, 56, 0, 0, 4096, 7168 },
    { 0, 0, 32, 8, 0, 7168, 4096, 8192 },
    { 0, 0, 32, 32, 0, 8192, 4096, 12288 },
    { 0, 0, 8, 56, 4096, 0, 5120, 7168 },
    { 0, 0, 8, 8, 4096, 7168, 5120, 8192 },
    { 0, 0, 8, 32, 4096, 8192, 5120, 12288 },
    { 0, 0, 32, 56, 5120, 0, 9216, 7168 },
    { 0, 0, 32, 8, 5120, 7168, 9216, 8192 },
    { 0, 0, 32, 32, 5120, 8192, 9216, 12288 },
    { 0, 0, 64, 32, 4096, 12288, 12288, 16384 },
    { 0, 0, 32, 32, 12288, 3072, 16384, 7168 },
    { 0, 0, 32, 32, 12288, 7168, 16384, 11264 },
    { 0, 0, 24, 24, 9216, 0, 12288, 3072 },
    { 0, 0, 24, 24, 9216, 3072, 12288, 6144 },
    { 0, 0, 24, 24, 9216, 6144, 12288, 9216 },
    { 0, 0, 24, 24, 9216, 9216, 12288, 12288 },
    { 0, 0, 32, 24, 12288, 0, 16384, 3072 },
    { 0, 0, 96, 32, 0, 12288, 12288, 16384 },
    { 0, 0, 160, 160, 0, 0, 5120, 5120 },
    { 0, 0, 160, 160, 5120, 0, 10240, 5120 },
    { 0, 0, 160, 160, 10240, 0, 15360, 5120 },
    { 0, 0, 160, 160, 0, 5120, 5120, 10240 },
    { 0, 0, 160, 160, 5120, 5120, 10240, 10240 },
    { 0, 0, 160, 160, 10240, 5120, 15360, 10240 },
    { 0, 0, 160, 160, 0, 10240, 5120, 15360 },
    { 0, 0, 160, 160, 5120, 10240, 10240, 15360 },
    { 0, 0, 160, 160, 10240, 10240, 15360, 15360 },
    { 0, 0, 160, 160, 0, 0, 5120, 5120 },
    { 0, 0, 160, 160, 5120, 0, 10240, 5120 },
    { 0, 0, 160, 160, 10240, 0, 15360, 5120 },
    { 0, 0, 160, 160, 0, 5120, 5120, 10240 },
    { 0, 0, 160, 160, 5120, 5120, 10240, 10240 },
    { 0, 0, 160, 160, 10240, 5120, 15360, 10240 },
    { 0, 0, 160, 160, 0, 10240, 5120, 15360 },
    { 0, 0, 160, 160, 5120, 10240, 10240, 15360 },
    { 0, 0, 160, 160, 10240, 10240, 15360, 15360 },
    { 0, 0, 160, 160, 0, 0, 5120, 10240 },
    { 0, 0, 160, 160, 5120, 0, 10240, 10240 },
    { 0, 0, 64, 64, 10240, 0, 12288, 4096 },
    { 0, 0, 64, 64, 12288, 0, 14336, 4096 },
    { 0, 0, 64, 64, 14336, 0, 16384, 4096 },
    { 0, 0, 64, 64, 10240, 4096, 12288, 8192 },
    { 0, 0, 64, 64, 12288, 4096, 14336, 8192 },
    { 0, 0, 64, 64, 14336, 4096, 16384, 8192 },
    { 0, 0, 64, 64, 0, 10240, 2048, 14336 },
    { 0, 0, 64, 64, 2048, 10240, 4096, 14336 },
    { 0, 0, 64, 64, 4096, 10240, 6144, 14336 },
    { 0, 0, 64, 64, 6144, 10240, 8192, 14336 },
    { 0, 0, 64, 64, 8192, 10240, 10240, 14336 },
    { 0, 0, 64, 64, 14336, 8192, 16384, 12288 },
    { 0, 0, 64, 64, 10240, 12288, 12288, 16384 },
    { 0, 0, 64, 64, 10240, 8192, 12288, 12288 },
    { 0, 0, 64, 64, 12288, 8192, 14336, 12288 },
    { 320, 0, 0, 0, 271, 367, 0, 0 },
    { 223, 319, 415, 0, 175, 271, 367, 463 },
    { 320, 0, 0, 0, 245, 397, 0, 0 },
    { 169, 320, 473, 0, 93, 245, 397, 549 },
};

TexturedRect lbl_802506E8[46] = {
    { 159, 69, 479, 125, 4864, 2560, 15104, 4352 },
    { 0, 0, 16, 16, 1024, 14592, 1536, 15104 },
    { 0, 0, 16, 32, 1024, 13568, 1536, 14592 },
    { 0, 0, 32, 32, 1536, 13568, 2560, 14592 },
    { 0, 0, 32, 16, 1536, 14592, 2560, 15104 },
    { 0, 0, 32, 32, 1536, 15104, 2560, 16128 },
    { 0, 0, 16, 32, 1024, 15104, 1536, 16128 },
    { 0, 0, 32, 32, 0, 15104, 1024, 16128 },
    { 0, 0, 32, 16, 0, 14592, 1024, 15104 },
    { 0, 0, 32, 32, 0, 13568, 1024, 14592 },
    { 0, 0, 176, 48, 4864, 5888, 10496, 7424 },
    { 0, 0, 224, 48, 4864, 7424, 12032, 8960 },
    { 0, 0, 200, 48, 4864, 4352, 11264, 5888 },
    { 0, 0, 112, 32, 4864, 8960, 8448, 9984 },
    { 0, 0, 112, 32, 8448, 8960, 12032, 9984 },
    { 0, 0, 112, 32, 4864, 9984, 8448, 11008 },
    { 0, 0, 112, 32, 8448, 9984, 12032, 11008 },
    { 0, 0, 40, 48, 11264, 4352, 12544, 5888 },
    { 0, 0, 40, 48, 12544, 4352, 13824, 5888 },
    { 0, 0, 40, 48, 13824, 4352, 15104, 5888 },
    { 0, 0, 40, 48, 15104, 4352, 16384, 5888 },
    { 0, 0, 88, 72, 0, 11264, 2816, 13568 },
    { 0, 0, 88, 72, 2816, 11264, 5632, 13568 },
    { 0, 0, 88, 72, 5632, 11264, 8448, 13568 },
    { 0, 0, 88, 72, 8448, 11264, 11264, 13568 },
    { 0, 0, 88, 72, 8448, 11264, 11264, 13568 },
    { 0, 0, 88, 72, 11264, 11264, 14080, 13568 },
    { 0, 0, 88, 72, 2816, 11264, 5632, 13568 },
    { 120, 70, 520, 110, 0, 0, 12800, 1280 },
    { 0, 0, 56, 40, 12800, 0, 14592, 1280 },
    { 0, 0, 56, 40, 14592, 0, 16384, 1280 },
    { 0, 0, 56, 40, 12032, 9984, 13824, 11264 },
    { 0, 0, 56, 40, 13824, 9984, 15616, 11264 },
    { 0, 0, 40, 24, 15104, 1280, 16384, 2048 },
    { 0, 0, 40, 24, 15104, 2048, 16384, 2816 },
    { 84, 35, 556, 75, 0, 1280, 15104, 2560 },
    { 0, 0, 152, 272, 0, 2560, 4864, 11264 },
    { 0, 0, 64, 64, 12032, 5888, 14080, 7936 },
    { 0, 0, 64, 64, 14080, 5888, 16128, 7936 },
    { 0, 0, 64, 64, 12032, 7936, 14080, 9984 },
    { 0, 0, 64, 64, 14080, 7936, 16128, 9984 },
    { 0, 0, 64, 64, 14080, 7936, 16128, 9984 },
    { 0, 0, 80, 64, 2560, 13568, 5120, 15616 },
    { 0, 0, 64, 64, 14080, 5888, 16128, 7936 },
    { 0, 0, 24, 40, 10496, 5888, 11264, 7168 },
    { 0, 0, 24, 40, 11264, 5888, 12032, 7168 },
};

TexturedRect lbl_802509C8[59] = {
    { 0, 0, 128, 64, 7424, 0, 11520, 2048 },
    { 0, 0, 96, 32, 5376, 11520, 8448, 12544 },
    { 0, 0, 176, 48, 0, 0, 5632, 1536 },
    { 0, 0, 224, 48, 0, 1536, 7168, 3072 },
    { 0, 0, 304, 40, 0, 12544, 9728, 13824 },
    { 0, 0, 384, 88, 2304, 8704, 14592, 11520 },
    { 208, 421, 432, 453, 2304, 6912, 9472, 7936 },
    { 0, 0, 200, 56, 9984, 12032, 16384, 13824 },
    { 0, 0, 32, 32, 2304, 11520, 3328, 12544 },
    { 0, 0, 32, 32, 3328, 11520, 4352, 12544 },
    { 0, 0, 32, 32, 4352, 11520, 5376, 12544 },
    { 0, 0, 72, 248, 0, 4608, 2304, 12544 },
    { 0, 0, 16, 24, 2304, 7936, 2816, 8704 },
    { 0, 0, 16, 24, 2816, 7936, 3328, 8704 },
    { 0, 0, 16, 24, 3328, 7936, 3840, 8704 },
    { 0, 0, 16, 24, 3840, 7936, 4352, 8704 },
    { 0, 0, 16, 24, 4352, 7936, 4864, 8704 },
    { 0, 0, 16, 24, 4864, 7936, 5376, 8704 },
    { 0, 0, 16, 24, 5376, 7936, 5888, 8704 },
    { 0, 0, 16, 24, 5888, 7936, 6400, 8704 },
    { 0, 0, 16, 24, 6400, 7936, 6912, 8704 },
    { 0, 0, 16, 24, 6912, 7936, 7424, 8704 },
    { 0, 0, 48, 56, 14848, 8704, 16384, 10496 },
    { 0, 0, 224, 80, 0, 13824, 7168, 16384 },
    { 0, 0, 8, 80, 2304, 13824, 2560, 16384 },
    { 0, 0, 144, 80, 7168, 13824, 11776, 16384 },
    { 0, 0, 144, 80, 11776, 13824, 16384, 16384 },
    { 0, 0, 32, 24, 1024, 3840, 2048, 4608 },
    { 0, 0, 32, 24, 1024, 3072, 2048, 3840 },
    { 0, 0, 32, 24, 10496, 5632, 11520, 6400 },
    { 0, 0, 32, 24, 0, 3072, 1024, 3840 },
    { 0, 0, 32, 24, 10496, 4864, 11520, 5632 },
    { 0, 0, 32, 24, 0, 3840, 1024, 4608 },
    { 0, 0, 32, 24, 10496, 6400, 11520, 7168 },
    { 0, 0, 32, 24, 10496, 6400, 11520, 7168 },
    { 0, 0, 32, 24, 10496, 7168, 11520, 7936 },
    { 0, 0, 32, 24, 10496, 7168, 11520, 7936 },
    { 0, 0, 512, 248, 0, 0, 16384, 15872 },
    { 0, 0, 48, 48, 0, 0, 1536, 6144 },
    { 0, 0, 48, 48, 1536, 0, 3072, 6144 },
    { 0, 0, 48, 48, 3072, 0, 4608, 6144 },
    { 0, 0, 48, 48, 4608, 0, 6144, 6144 },
    { 0, 0, 48, 48, 6144, 0, 7680, 6144 },
    { 0, 0, 48, 48, 7680, 0, 9216, 6144 },
    { 0, 0, 48, 48, 9216, 0, 10752, 6144 },
    { 0, 0, 48, 48, 10752, 0, 12288, 6144 },
    { 0, 0, 48, 48, 12288, 0, 13824, 6144 },
    { 0, 0, 48, 48, 0, 6144, 1536, 12288 },
    { 0, 0, 48, 48, 1536, 6144, 3072, 12288 },
    { 0, 0, 48, 48, 3072, 6144, 4608, 12288 },
    { 0, 0, 48, 48, 4608, 6144, 6144, 12288 },
    { 0, 0, 48, 48, 6144, 6144, 7680, 12288 },
    { 0, 0, 48, 48, 7680, 6144, 9216, 12288 },
    { 0, 0, 48, 48, 9216, 6144, 10752, 12288 },
    { 0, 0, 48, 48, 10752, 6144, 12288, 12288 },
    { 0, 0, 48, 48, 12288, 6144, 13824, 12288 },
    { 0, 0, 48, 48, 13824, 0, 15360, 6144 },
    { 0, 0, 48, 48, 13824, 6144, 15360, 12288 },
    { 0, 150, 0, 230, 0, 310, 0, 390 },
};

/**
 * @note Address: 0x800C07FC
 * @note Size: 0x1D0
 * @note Match: 94.96% (fuzzy)
 *
 * GAME_STATE_VS_ARENA (20)'s real `update` handler - see game/
 * GameStates.c's own dispatch-table entry. Forwards (state,
 * catchUpFrames) unchanged to UpdateVsArenaSetupState (the player-setup
 * wizard's own state-machine tick, see that function's own doc comment)
 * every call, unconditionally.
 *
 * The remaining per-frame DRAW only runs when g_frameUpdateSuspended is
 * zero - same "hide/suppress this frame's own draw" gate every other
 * GAME_STATE_*'s own `update` checks (see game/ShopStateUpdate.c's own
 * comment). Draws a solid fullscreen gradient overlay quad, rebinds the
 * active player's own render-slot portrait texture (g_actorTable[5], the
 * same table[idx+1].a addressing idiom as game/DrawVsArenaItemShop.c's own
 * GetRenderSlotIcon/game/UpdateGashaponState.c - here using slot
 * index 5, not Gashapon's 4), then a 9-row x 6-column scrolling tiled
 * background (54 quads from a single source tile, lbl_802509C8[0],
 * offset by a running per-tile position derived from `state`'s own
 * bgScrollCounter byte - real semantics confirmed via include/game/
 * UpdateVsArenaSetupState.h: "incremented once per catch-up-frame
 * iteration").
 *
 * Then, per the real per-tab `active` gate byte UpdateVsArenaSetupState.h's
 * own tabGlow[8] field documents (see that field's own comment - found
 * and named via THIS function's own disasm), conditionally calls each of
 * the 8 tabs' own per-frame update: tabs 0-3 forward to 4 still-unclaimed
 * 1-arg siblings (fn_800C2FC0/fn_800C3314/fn_800C3668/fn_800C3A08), tabs
 * 4-7 forward to DrawVsArenaItemShop(state, 0..3) - the real per-player GET READY
 * tab updater (DrawVsArenaItemShop's own signature already confirmed via game/
 * DrawVsArenaItemShop.c).
 *
 * Finishes with the same shared "flush the screen-fade overlay/fade-state
 * struct" tail game/UpdateGashaponState.c's own tail uses (g_screenFadeOverlay/
 * g_fadeState's own dirty-byte-gated DrawScreenFadeOverlay/DrawFadeState calls),
 * though notably WITHOUT that function's own leading SetRenderOption(
 * Z_COMPARE_ENABLE)/SetTextRenderState() pair first - confirmed via
 * disasm, not an oversight (this function's own tab-update calls above
 * end directly into the fade checks with no such calls between them).
 *
 * NonMatching, 15/118 real word diffs (elfutil.py raw_bytes_match),
 * same compiled size as retail (464 bytes, 0x1D0). All 15 are a single
 * register-tiebreak class: retail assigns r30/r27/r28/r29 to
 * shape/dyAccum/col/row respectively, this compile assigns r29/r29/r27/r28
 * to the same 4 roles (with `shape` and the loop's dy-accumulator both
 * landing on r29, a real 2-way register reuse retail doesn't do) -
 * scoping the render-slot lookup into its own nested block (matching
 * game/UpdateGashaponState.c's own precedent) had zero effect.
 * Same documented "not reliably hand-fixable, permuter target" class as
 * this project's other small state-handler register residuals - not
 * chased further here.
 */
void UpdateVsArenaState(s32 catchUpFrames) {
    VsArenaSetupState *state = g_vsArenaSetupState;

    UpdateVsArenaSetupState(state, catchUpFrames);

    if (g_frameUpdateSuspended == 0) {
        ShapeRecord *shape;
        s32 row, col;
        u8 b;
        s32 dx, dy;

        ResetRenderState();
        SetTextRenderState();
        DrawFullscreenGradientQuad(0xA1D8E1FF, 0x33A5CBFF);

        {
            Actor *slot = g_actorTable[5];

            shape = g_scene->shapeTable->entries[slot->param2].shape;
        }

        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);
        SetTevPresetB(1);

        row = 0;
        do {
            col = 0;
            do {
                b = state->bgScrollCounter;
                dx = (b & 0x7F) + (col - 1) * 128;
                dy = row * 0x40 - (b & 0x3F);
                DrawQuadOffsetXY(&lbl_802509C8[0], 1, dx, dy);
                col += 1;
            } while (col < 6);
            row += 1;
        } while (row < 9);

        if (state->tabGlow[0].active != 0) {
            DrawVsArenaRulesetSelect(state);
        }
        if (state->tabGlow[1].active != 0) {
            DrawVsArenaPlayerRows(state);
        }
        if (state->tabGlow[2].active != 0) {
            DrawVsArenaPlayerSlots(state);
        }
        if (state->tabGlow[3].active != 0) {
            DrawVsArenaCharacterAndFrogSelect(state);
        }
        if (state->tabGlow[4].active != 0) {
            DrawVsArenaItemShop(state, 0);
        }
        if (state->tabGlow[5].active != 0) {
            DrawVsArenaItemShop(state, 1);
        }
        if (state->tabGlow[6].active != 0) {
            DrawVsArenaItemShop(state, 2);
        }
        if (state->tabGlow[7].active != 0) {
            DrawVsArenaItemShop(state, 3);
        }

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            DrawScreenFadeOverlay(&g_screenFadeOverlay);
        }
        if (g_fadeState.phase != 0) {
            DrawFadeState(&g_fadeState);
        }
        RestoreRenderState();
        FinishFrameCopy();
    }
}

/* still-unclaimed neighbor functions living in the same auto blob as this
 * one - real confirmed call-site signatures only, not decompiled here per
 * this project's "don't rabbit-hole into the whole dependency tree" scope. */
/* cycles a player's assigned controller/COM port one way (ASSIGN PLAYERS) */
/* cycles a player's assigned controller/COM port the other way (ASSIGN PLAYERS) */
/* state's own cached PadSlot for playerIndex (NULL if playerIndex > 3) */
/* decrement-and-floor-clamp a fade counter, mirrors game/FadeUpPicwickOverlay.c */
/* confirmed real signature, see game/TickChannelApproachValues.c: nudges approach[0] toward approach[1] by approach[2] each tick until within approach[3] */

/**
 * @note Address: 0x800C09CC
 * @note Size: 0x24B4
 * @note Match: 84.28% (fuzzy)
 *
 * Real body behind GAME_STATE_VS_ARENA's UpdateVsArenaState (game/
 * GameStates.c, still undecompiled - presumably just forwards here with a
 * computed catch-up frame count). Runs VS Mode's player-setup wizard:
 * ENTRY -> ASSIGN PLAYERS -> SELECT A CHARACTER AND FROG -> GET READY (per
 * player) -> gameplay. See game/UpdateVsArenaSetupState.h for the full
 * description and the VsArenaSetupState/VsArenaWidget layout.
 *
 * RELATIONSHIP TO GAME_STATE_VS_SETUP (13) RESOLVED 2026-09-05 - see
 * include/game/UpdateVsSetupWizard.h's own comment for the full
 * evidence chain. Short version: these are sequential stages of one VS Mode
 * session, not duplicates. State 13's wizard (UpdateVsSetupWizard) is
 * the ONE-TIME initial ruleset+setup run from the main menu's SELECT MODE
 * screen; this function is the RECURRING per-hole re-setup, reached only via
 * GAME_STATE_HOLE_PREVIEW's own real update (fn_800C6080, called from
 * UpdateHolePreviewState at 0x800C5ABC - the ONLY place in the whole
 * retail binary that stores literal 20/GAME_STATE_VS_ARENA into
 * g_nextGameStateIndex). This function's own ENTRY case (below,
 * `g_nextGameStateIndex = GAME_STATE_HOLE_PREVIEW` on B-press) is the
 * confirmed reverse edge of that same 19<->20 link.
 *
 * MATCH-QUALITY NOTES (2026-09-05 pass): this function is still a large
 * genuine gap (~76% fuzzy, raw bytes still mostly diverging), but 2 real
 * confirmed structural bugs were found and fixed this pass, both instances
 * of this project's established "don't cache a field/value across
 * statements the way a human naturally would - retail's real -O4 output
 * either re-reads a pointer field fresh at each use, or reuses a
 * just-computed register directly instead of reloading from memory"
 * pattern (see memory kero_register_tiebreak_playbook):
 *   1. The per-player stick-tilt block used to cache `pad->prevStickX`/
 *      `prevStickY` into local `prevX`/`prevY` scalars and reuse them for
 *      both the deadzone comparison and the accumulator add. Retail
 *      re-reads `pad->prevStickX`/`prevStickY` fresh (a second `lbz`+
 *      `extsb`) at the accumulator-add site instead of reusing the
 *      comparison's already-sign-extended register - removing the locals
 *      and referencing `pad->prevStickX`/`prevStickY` directly at both
 *      sites matches this.
 *   2. Every `playerInput[playerIndex] |= BIT; anyInput |=
 *      playerInput[playerIndex];` pair (8 sites, stick-tilt synth + the
 *      +-500 wraparound clamp) used to redundantly reload the just-stored
 *      value back from the stack array before OR-ing it into anyInput;
 *      retail keeps the just-computed value live in its register and OR's
 *      it directly. Fixed by computing the new value into an explicit
 *      local once and reusing it for both the store-back and the
 *      `anyInput |=`.
 * Real remaining gap, NOT yet root-caused: near the very top of the
 * function, retail hoists a bare `lbl_802502B0` base pointer into a single
 * saved register (reused via small immediate displacements at every
 * M2C_FIELD access throughout the whole function), while this compile
 * instead hoists `lbl_802502B0 + 0x28` (folding in the STOCKED-counts
 * memcpy's own offset) into that same register slot - a real MWCC
 * loop-invariant-code-motion tie-break between 2 candidate invariants
 * inside the whole-function catch-up loop, not something fixed by
 * rewording the 2 `memcpy(..., lbl_802502B0 + 0x28, 0x11)` call sites
 * (tried `&lbl_802502B0[0x28]` at one site - MWCC's CSE operates on the
 * resulting address VALUE, not surface syntax, so it made no difference).
 * This one 4-byte hoisted-constant choice cascades into a large fraction
 * of the file's remaining raw-byte diff (every M2C_FIELD displacement
 * downstream differs by a constant 0x28) and is the highest-value next
 * lead - likely needs either a real permuter run scoped to just the
 * function's opening block, or finding what retail's source did
 * differently to keep the 2 memcpy sites from being seen as loop-invariant
 * alongside the bare base.
 *
 * TRIED 2026-09-10, REGRESSED (reverted, byte-identical to before): retail's
 * outer catch-up-frame loop also front-jumps to a bottom-of-loop condition
 * check (`b`-to-end, then `cmpw`/`blt` back to the top) instead of checking
 * at the top before the first iteration, the classic -O4 "loop rotation"
 * shape - unlike this file's own hand-written `catchUpIndex = 0; loop_316:
 * if (catchUpIndex < catchUpFrames) { ...; goto loop_316; }` guard-then-loop
 * form. Rewriting it as a real `for (catchUpIndex = 0; catchUpIndex <
 * catchUpFrames; catchUpIndex++) { ... }` DID make MWCC emit the same
 * rotated front-jump shape, but the `lbl_802502B0` vs `lbl_802502B0 + 0x28`
 * hoist choice was unaffected (still folds in +0x28), and overall raw word
 * diffs got WORSE (2145 -> 2298 real differences, `elfutil.py diff --full`,
 * raw_bytes_match-confirmed) from knock-on register-allocation changes
 * elsewhere - reverted. The loop-rotation shape and the base-pointer hoist
 * choice are confirmed INDEPENDENT MWCC decisions, not the same root cause. */
void UpdateVsArenaSetupState(VsArenaSetupState *state, s32 catchUpFrames) {
    u8 *base = (u8 *) state;
    s32 catchUpIndex;
    s32 playerIndex;
    s32 slotIndex;
    s32 readyCount;
    s32 remaining;
    u32 playerInput[5];
    u32 playerHeld[5];
    u32 anyHeld;
    u32 anyInput;
    PadSlot *pad;
    u32 randBit;
    u32 realPlayer;
    u32 curInput;
    s32 widgetIdx;
    f32 x0;
    f32 y0;

    state->unk40 = 0;
    catchUpIndex = 0;
loop_316:
    if (catchUpIndex < catchUpFrames) {
        if (catchUpIndex > 0) {
            state->pads[0] = UpdatePadSystem(0);
        } else {
            state->pads[0] = g_padStatus;
        }
        state->pads[1] = UpdatePadSystem(1);
        state->pads[2] = UpdatePadSystem(2);
        state->pads[3] = UpdatePadSystem(3);
        state->unk10 = 0;
        anyInput = 0;
        anyHeld = 0;
        for (playerIndex = 0; playerIndex < 5; playerIndex++) {
            playerInput[playerIndex] = 0;
            playerHeld[playerIndex] = 0;
            pad = GetConnectedPadSlot(state, (s8) playerIndex);
            if (pad != NULL) {
                playerHeld[playerIndex] = pad->held;
                playerInput[playerIndex] = pad->trg;
                anyHeld |= pad->held;
                anyInput |= pad->trg;
                if (pad->prevStickX < -0x1E) {
                    if (state->stickXAccum[playerIndex] == 0) {
                        u32 newInput = playerInput[playerIndex] | 1;
                        playerInput[playerIndex] = newInput;
                        anyInput |= newInput;
                    }
                    state->stickXAccum[playerIndex] = pad->prevStickX + state->stickXAccum[playerIndex] + 0x1E;
                } else if (pad->prevStickX > 0x1E) {
                    if (state->stickXAccum[playerIndex] == 0) {
                        u32 newInput = playerInput[playerIndex] | 2;
                        playerInput[playerIndex] = newInput;
                        anyInput |= newInput;
                    }
                    state->stickXAccum[playerIndex] = (pad->prevStickX + state->stickXAccum[playerIndex]) - 0x1E;
                } else {
                    state->stickXAccum[playerIndex] = 0;
                }
                if (pad->prevStickY < -0x1E) {
                    if (state->stickYAccum[playerIndex] == 0) {
                        u32 newInput = playerInput[playerIndex] | 4;
                        playerInput[playerIndex] = newInput;
                        anyInput |= newInput;
                    }
                    state->stickYAccum[playerIndex] = pad->prevStickY + state->stickYAccum[playerIndex] + 0x1E;
                } else if (pad->prevStickY > 0x1E) {
                    if (state->stickYAccum[playerIndex] == 0) {
                        u32 newInput = playerInput[playerIndex] | 8;
                        playerInput[playerIndex] = newInput;
                        anyInput |= newInput;
                    }
                    state->stickYAccum[playerIndex] = (pad->prevStickY + state->stickYAccum[playerIndex]) - 0x1E;
                } else {
                    state->stickYAccum[playerIndex] = 0;
                }
                if (state->stickXAccum[playerIndex] < -0x1F4) {
                    u32 newInput = playerInput[playerIndex] | 1;
                    state->stickXAccum[playerIndex] += 0xC8;
                    playerInput[playerIndex] = newInput;
                    anyInput |= newInput;
                } else if (state->stickXAccum[playerIndex] > 0x1F4) {
                    u32 newInput = playerInput[playerIndex] | 2;
                    state->stickXAccum[playerIndex] -= 0xC8;
                    playerInput[playerIndex] = newInput;
                    anyInput |= newInput;
                }
                if (state->stickYAccum[playerIndex] < -0x1F4) {
                    u32 newInput = playerInput[playerIndex] | 4;
                    state->stickYAccum[playerIndex] += 0xC8;
                    playerInput[playerIndex] = newInput;
                    anyInput |= newInput;
                } else if (state->stickYAccum[playerIndex] > 0x1F4) {
                    u32 newInput = playerInput[playerIndex] | 8;
                    state->stickYAccum[playerIndex] -= 0xC8;
                    playerInput[playerIndex] = newInput;
                    anyInput |= newInput;
                }
            }
        }

        switch (state->unk55) {
        case 0:
            state->menuInputLocked = (u8) ((anyHeld >> 0xA) & 1);
            if (state->menuInputLocked == 0) {
                if (anyInput & 0x200) {
                    state->unk55 = 0xFF;
                    state->unk42 = 1;
                    g_nextGameStateIndex = GAME_STATE_HOLE_PREVIEW;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    PlayUISound(0x17B);
                } else if (anyInput & 0x100) {
                    if (state->ruleset != 0) {
                        f32 offTarget = 1.0f;
                        f32 offRate = 0.2f;
                        f32 onTarget = 1.2f;
                        f32 onRate = 0.3f;
                        readyCount = 0;
                        slotIndex = 0;
                        state->widgets[state->joinedPlayerCount].target = offTarget;
                        state->widgets[state->joinedPlayerCount].rate = offRate;
                        state->widgets[state->joinedPlayerCount + 4].target = offTarget;
                        state->widgets[state->joinedPlayerCount + 4].rate = offRate;
                        state->joinedPlayerCount = 1;
                        state->widgets[state->joinedPlayerCount].target = onTarget;
                        state->widgets[state->joinedPlayerCount].rate = onRate;
                        state->widgets[state->joinedPlayerCount + 4].target = onTarget;
                        state->widgets[state->joinedPlayerCount + 4].rate = onRate;
                    loop_45:
                        if (slotIndex < 5) {
                            if (readyCount < 2) {
                                if (GetConnectedPadSlot(state, (s8) slotIndex) != NULL) {
                                    state->playerPadSlot[readyCount] = (u8) slotIndex;
                                    readyCount += 1;
                                }
                                slotIndex += 1;
                                goto loop_45;
                            }
                        }
                        for (; readyCount < 4; readyCount++) {
                            state->playerPadSlot[readyCount] = 5;
                            state->unk92[readyCount] = 0;
                        }
                        state->activePlayerCursor = 0;
                        state->unk92[state->activePlayerCursor] = 3;
                        state->widgets[8].target = 1.1f;
                        state->widgets[8].current = 1.1f;
                        state->widgets[9].target = 1.0f;
                        state->widgets[9].current = 1.0f;
                        state->widgets[10].target = 1.0f;
                        state->widgets[10].current = 1.0f;
                        state->widgets[11].target = 1.0f;
                        state->widgets[11].current = 1.0f;
                        state->unk55 = 2;
                        PlayUISound(0x178);
                    } else {
                        state->unk55 = 1;
                        PlayUISound(0x178);
                    }
                } else if (anyInput & 8) {
                    if (state->ruleset != 0) {
                        state->ruleset = 0;
                        PlayUISound(0x177);
                    } else {
                        PlayUISound(0x17C);
                    }
                } else if (anyInput & 4) {
                    if (state->ruleset == 0) {
                        state->ruleset = 1;
                        PlayUISound(0x177);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
            }
            state->unk98 -= (1.0f / 60.0f);
            if (state->unk98 < 0.0f) {
                if (state->unk90 != 0) {
                    state->unk90 = 0;
                    state->unk98 = (20.0f * MTRandomFloat()) + 12.0f;
                } else {
                    randBit = MTRandomSmall() & 1;
                    state->unk90 = (u8) (randBit + 1);
                    state->unk98 = (3.0f * MTRandomFloat()) + 4.0f;
                }
            }
            break;
        case 1:
            slotIndex = 0;
            readyCount = 0;
        loop_71:
            if (slotIndex < 5) {
                if (readyCount < 4) {
                    if (GetConnectedPadSlot(state, (s8) slotIndex) != NULL) {
                        state->playerPadSlot[readyCount] = (u8) slotIndex;
                        readyCount += 1;
                    }
                    slotIndex += 1;
                    goto loop_71;
                }
            }
            for (; readyCount < 4; readyCount++) {
                state->playerPadSlot[readyCount] = 5;
            }
            state->menuInputLocked = (u8) ((anyHeld >> 0xA) & 1);
            if (state->menuInputLocked == 0) {
                if (anyInput & 0x200) {
                    state->unk55 = 0;
                    PlayUISound(0x17B);
                } else if (anyInput & 0x100) {
                    state->unk92[3] = 0;
                    state->unk92[2] = 0;
                    state->unk92[1] = 0;
                    state->unk92[0] = 0;
                    state->activePlayerCursor = 0;
                    state->unk92[state->activePlayerCursor] = 3;
                    state->widgets[8].target = 1.1f;
                    state->widgets[8].current = 1.1f;
                    state->widgets[9].target = 1.0f;
                    state->widgets[9].current = 1.0f;
                    state->widgets[10].target = 1.0f;
                    state->widgets[10].current = 1.0f;
                    state->widgets[11].target = 1.0f;
                    state->widgets[11].current = 1.0f;
                    state->unk55 = 2;
                    PlayUISound(0x178);
                } else {
                    if (anyInput & 8) {
                        if (state->joinedPlayerCount != 0) {
                            f32 offTarget = 1.0f;
                            f32 offRate = 0.2f;
                            f32 onTarget = 1.2f;
                            f32 onRate = 0.3f;
                            state->widgets[state->joinedPlayerCount].target = offTarget;
                            state->widgets[state->joinedPlayerCount].rate = offRate;
                            state->widgets[state->joinedPlayerCount + 4].target = offTarget;
                            state->widgets[state->joinedPlayerCount + 4].rate = offRate;
                            state->joinedPlayerCount -= 1;
                            state->widgets[state->joinedPlayerCount].target = onTarget;
                            state->widgets[state->joinedPlayerCount].rate = onRate;
                            state->widgets[state->joinedPlayerCount + 4].target = onTarget;
                            state->widgets[state->joinedPlayerCount + 4].rate = onRate;
                            PlayUISound(0x177);
                        } else {
                            PlayUISound(0x17C);
                        }
                    }
                    if (anyInput & 4) {
                        if (state->joinedPlayerCount < 3) {
                            f32 offTarget = 1.0f;
                            f32 offRate = 0.2f;
                            f32 onTarget = 1.2f;
                            f32 onRate = 0.3f;
                            state->widgets[state->joinedPlayerCount].target = offTarget;
                            state->widgets[state->joinedPlayerCount].rate = offRate;
                            state->widgets[state->joinedPlayerCount + 4].target = offTarget;
                            state->widgets[state->joinedPlayerCount + 4].rate = offRate;
                            state->joinedPlayerCount += 1;
                            state->widgets[state->joinedPlayerCount].target = onTarget;
                            state->widgets[state->joinedPlayerCount].rate = onRate;
                            state->widgets[state->joinedPlayerCount + 4].target = onTarget;
                            state->widgets[state->joinedPlayerCount + 4].rate = onRate;
                            PlayUISound(0x177);
                        } else {
                            PlayUISound(0x17C);
                        }
                    }
                }
            }
            state->unk9C -= (1.0f / 60.0f);
            if (state->unk9C < 0.0f) {
                if (state->unk91 != 0) {
                    state->unk91 = 0;
                    state->unk9C = (20.0f * MTRandomFloat()) + 12.0f;
                } else {
                    state->unk91 = 1;
                    state->unk9C = (3.0f * MTRandomFloat()) + 4.0f;
                }
            }
            break;
        case 2:
            for (slotIndex = 0; slotIndex < 4; slotIndex++) {
                if (GetConnectedPadSlot(state, (s8) state->playerPadSlot[slotIndex]) == NULL) {
                    state->playerPadSlot[slotIndex] = 5;
                }
            }
            state->unk41 = 1;
            remaining = state->joinedPlayerCount + 1;
            slotIndex = 0;
            if ((s32) state->joinedPlayerCount >= 0) {
                for (;;) {
                    if (state->playerPadSlot[slotIndex] < 5) {
                        state->unk41 = 0;
                        break;
                    }
                    slotIndex += 1;
                    remaining -= 1;
                    if (remaining == 0) {
                        break;
                    }
                }
            }
            state->menuInputLocked = (u8) ((anyHeld >> 0xA) & 1);
            if (state->menuInputLocked == 0) {
                if (anyInput & 0x200) {
                    state->unk55 = (state->ruleset != 0) ? 0 : 1;
                    PlayUISound(0x17B);
                } else if (anyInput & 0x100) {
                    if (state->unk41 != 0) {
                        PlayUISound(0x17C);
                    } else {
                        state->characterCursor[0] = 0;
                        state->frogCursor[0] = 0;
                        state->charPickTurn = 0;
                        state->frogPickTurn = (u8) -1;
                        state->unkB0 = 0.0f;
                        state->unk55 = 3;
                        PlayUISound(0x178);
                    }
                } else {
                    if (anyInput & 1) {
                        if (state->activePlayerCursor != 0) {
                            state->widgets[13 + state->activePlayerCursor].target = 1.0f;
                            state->widgets[13 + state->activePlayerCursor].rate = 0.2f;
                            state->unk92[state->activePlayerCursor] = 3;
                            state->unkA0[state->activePlayerCursor] = -1.0f;
                            state->activePlayerCursor -= 1;
                            state->unk92[state->activePlayerCursor] = 3;
                            state->widgets[13 + state->activePlayerCursor].target = 1.2f;
                            state->widgets[13 + state->activePlayerCursor].rate = 0.3f;
                            PlayUISound(0x177);
                        } else {
                            PlayUISound(0x17C);
                        }
                    }
                    if (anyInput & 2) {
                        if (state->activePlayerCursor < state->joinedPlayerCount) {
                            state->widgets[13 + state->activePlayerCursor].target = 1.0f;
                            state->widgets[13 + state->activePlayerCursor].rate = 0.2f;
                            state->unk92[state->activePlayerCursor] = 3;
                            state->unkA0[state->activePlayerCursor] = -1.0f;
                            state->activePlayerCursor += 1;
                            state->unk92[state->activePlayerCursor] = 3;
                            state->widgets[13 + state->activePlayerCursor].target = 1.2f;
                            state->widgets[13 + state->activePlayerCursor].rate = 0.3f;
                            PlayUISound(0x177);
                        } else {
                            PlayUISound(0x17C);
                        }
                    }
                    if (anyInput & 8) {
                        state->playerPadSlot[state->activePlayerCursor] = GetPrevPadSlot(state, state->playerPadSlot[state->activePlayerCursor]);
                        state->unk92[state->activePlayerCursor] = 4;
                        state->unkA0[state->activePlayerCursor] = 0.5f;
                        PlayUISound(0x177);
                    }
                    if (anyInput & 4) {
                        state->playerPadSlot[state->activePlayerCursor] = GetNextPadSlot(state, state->playerPadSlot[state->activePlayerCursor]);
                        state->unk92[state->activePlayerCursor] = 4;
                        state->unkA0[state->activePlayerCursor] = 0.5f;
                        PlayUISound(0x177);
                    }
                }
            }
            for (slotIndex = 0; slotIndex < 4; slotIndex++) {
                if (state->unk92[slotIndex] != 3) {
                    state->unkA0[slotIndex] -= (1.0f / 60.0f);
                }
                if (state->unkA0[slotIndex] < 0.0f) {
                    switch (state->unk92[slotIndex]) {
                    case 0:
                        randBit = MTRandomSmall() & 1;
                        state->unk92[slotIndex] = (u8) (randBit + 1);
                        state->unkA0[slotIndex] = (4.0f * MTRandomFloat()) + 2.0f;
                        break;
                    case 4:
                        state->unk92[slotIndex] = 3;
                        state->unkA0[slotIndex] = 1.0f;
                        break;
                    default:
                        state->unk92[slotIndex] = 0;
                        state->unkA0[slotIndex] = (30.0f * MTRandomFloat()) + 12.0f;
                        break;
                    }
                }
            }
            break;
        case 3:
            realPlayer = state->playerPadSlot[state->charPickTurn];
            if (realPlayer < 5) {
                anyHeld = playerHeld[realPlayer];
                anyInput = playerInput[realPlayer];
            }
            state->menuInputLocked = (u8) ((anyHeld >> 0xA) & 1);
            if (state->menuInputLocked == 0) {
                if (anyInput & 0x200) {
                    if (state->charPickTurn != 0) {
                        state->charPickTurn -= 1;
                        state->availableFrogMask |= 1 << state->frogCursor[state->frogPickTurn];
                        state->unk55 = 4;
                    } else {
                        state->unk55 = 2;
                    }
                    PlayUISound(0x17B);
                } else if (anyInput & 0x100) {
                    state->availableCharacterMask &= ~(1 << state->characterCursor[state->charPickTurn]);
                    state->frogPickTurn = state->charPickTurn;
                    state->frogCursor[state->frogPickTurn] = lbl_802502B0[state->characterCursor[state->charPickTurn]];
                    while (!(state->availableFrogMask & (1 << state->frogCursor[state->frogPickTurn]))) {
                        state->frogCursor[state->frogPickTurn] = (u8) ((state->frogCursor[state->frogPickTurn] + 0xE) % 15);
                    }
                    state->unk55 = 4;
                    PlayUISound(0x178);
                } else {
                    if (anyInput & 1) {
                        do {
                            state->characterCursor[state->charPickTurn] = (u8) ((state->characterCursor[state->charPickTurn] + 0x13) % 20);
                        } while (!(state->availableCharacterMask & (1 << state->characterCursor[state->charPickTurn])));
                        PlayUISound(0x177);
                    }
                    if (anyInput & 2) {
                        do {
                            state->characterCursor[state->charPickTurn] = (u8) ((state->characterCursor[state->charPickTurn] + 1) % 20);
                        } while (!(state->availableCharacterMask & (1 << state->characterCursor[state->charPickTurn])));
                        PlayUISound(0x177);
                    }
                }
            }
            break;
        case 4:
            realPlayer = state->playerPadSlot[state->charPickTurn];
            if (realPlayer < 5) {
                anyHeld = playerHeld[realPlayer];
                anyInput = playerInput[realPlayer];
            }
            state->menuInputLocked = (u8) ((anyHeld >> 0xA) & 1);
            if (state->menuInputLocked == 0) {
                if (anyInput & 0x200) {
                    state->frogPickTurn -= 1;
                    state->availableCharacterMask |= 1 << state->characterCursor[state->charPickTurn];
                    state->unk55 = 3;
                    PlayUISound(0x17B);
                } else if (anyInput & 0x100) {
                    state->availableFrogMask &= ~(1 << state->frogCursor[state->frogPickTurn]);
                    if (state->frogPickTurn >= (s32) state->joinedPlayerCount) {
                        state->unkB0 = 1.0f;
                        state->unk55 = 5;
                    } else {
                        state->charPickTurn = (u8) (state->frogPickTurn + 1);
                        state->characterCursor[state->charPickTurn] = lbl_802502B0[0x14 + state->characterCursor[state->frogPickTurn]];
                        while (!(state->availableCharacterMask & (1 << state->characterCursor[state->charPickTurn]))) {
                            state->characterCursor[state->charPickTurn] = (u8) ((state->characterCursor[state->charPickTurn] + 0x13) % 20);
                        }
                        state->unk55 = 3;
                    }
                    PlayUISound(0x178);
                } else {
                    if (anyInput & 1) {
                        do {
                            state->frogCursor[state->frogPickTurn] = (u8) ((state->frogCursor[state->frogPickTurn] + 0xE) % 15);
                        } while (!(state->availableFrogMask & (1 << state->frogCursor[state->frogPickTurn])));
                        PlayUISound(0x177);
                    }
                    if (anyInput & 2) {
                        do {
                            state->frogCursor[state->frogPickTurn] = (u8) ((state->frogCursor[state->frogPickTurn] + 1) % 15);
                        } while (!(state->availableFrogMask & (1 << state->frogCursor[state->frogPickTurn])));
                        PlayUISound(0x177);
                    }
                }
            }
            break;
        case 5:
            state->unkB0 -= (1.0f / 60.0f);
            if (state->unkB0 <= 0.01f) {
                memcpy(state->stockedItemCounts, lbl_802502B0 + 0x28, 0x11);
                state->unk55 = 6;
            }
            break;
        case 6:
        case 7:
        case 8:
        case 9:
            playerIndex = state->unk55 - 6;
            realPlayer = state->playerPadSlot[playerIndex];
            curInput = playerInput[realPlayer];
            state->menuInputLocked = (u8) ((playerHeld[realPlayer] >> 0xA) & 1);
            if (state->menuInputLocked == 0) {
                if (curInput & 0x1000) {
                    state->unk55 += 1;
                    if (state->unk55 <= 9) {
                        memcpy(state->stockedItemCounts, lbl_802502B0 + 0x28, 0x11);
                    }
                    PlayUISound(0x179);
                } else {
                    switch (state->readySubState[playerIndex]) {
                    case 0:
                        if (curInput & 0x100) {
                            if (state->pickedCount[playerIndex] >= 5) {
                                PlayUISound(0x17C);
                            } else if (state->stockedItemCounts[state->stockedCursor[playerIndex]] != 0) {
                                state->stockedItemCounts[state->stockedCursor[playerIndex]] -= 1;
                                state->pickedItems[playerIndex][state->pickedCount[playerIndex]] = state->stockedCursor[playerIndex];
                                widgetIdx = 89 + playerIndex * 5 + state->pickedCount[playerIndex];
                                x0 = (f32) M2C_FIELD(lbl_802502B0, u16 *, 0x50 + state->stockedCursor[playerIndex] * 4);
                                state->widgets[widgetIdx].target = x0;
                                state->widgets[widgetIdx].current = x0;
                                y0 = (f32) M2C_FIELD(lbl_802502B0, u16 *, 0x50 + state->stockedCursor[playerIndex] * 4 + 2);
                                state->widgets[widgetIdx + 88].target = y0;
                                state->widgets[widgetIdx + 88].current = y0;
                                state->widgets[widgetIdx].target = (f32) M2C_FIELD(lbl_802502B0, u16 *, 0x50 + 0x44 + state->pickedCount[playerIndex] * 4);
                                state->widgets[widgetIdx].rate = 0.3f;
                                state->widgets[widgetIdx + 88].target = (f32) M2C_FIELD(lbl_802502B0, u16 *, 0x50 + 0x46 + state->pickedCount[playerIndex] * 4);
                                state->widgets[widgetIdx + 88].rate = 0.3f;
                                state->pickedCount[playerIndex] += 1;
                                PlayUISound(0x178);
                            } else {
                                PlayUISound(0x17C);
                            }
                        } else {
                            u32 leftHeld = curInput & 8;
                            if (leftHeld && state->stockedCursor[playerIndex] < 2) {
                                state->readySubState[playerIndex] = 2;
                                state->widgets[13 + playerIndex].target = 210.0f;
                                state->widgets[13 + playerIndex].rate = 0.4f;
                                state->widgets[17 + playerIndex].target = 150.0f;
                                state->widgets[17 + playerIndex].rate = 0.4f;
                                PlayUISound(0x184);
                            } else if (leftHeld && state->stockedCursor[playerIndex] < 5) {
                                if (state->pickedCount[playerIndex] != 0) {
                                    state->pickedCursor[playerIndex] = state->pickedCount[playerIndex] - 1;
                                    state->readySubState[playerIndex] = 1;
                                    state->widgets[13 + playerIndex].target = (f32) (M2C_FIELD(lbl_802502B0, u16 *, 0x50 + 0x44 + state->pickedCursor[playerIndex] * 4) + 0x1A);
                                    state->widgets[13 + playerIndex].rate = 0.4f;
                                    state->widgets[17 + playerIndex].target = (f32) (M2C_FIELD(lbl_802502B0, u16 *, 0x50 + 0x46 + state->pickedCursor[playerIndex] * 4) + 0x12);
                                    state->widgets[17 + playerIndex].rate = 0.4f;
                                    PlayUISound(0x184);
                                } else {
                                    PlayUISound(0x17C);
                                }
                            } else {
                                if (leftHeld) {
                                    if (state->stockedCursor[playerIndex] > 4) {
                                        state->stockedCursor[playerIndex] -= 5;
                                        state->widgets[13 + playerIndex].target = (f32) (M2C_FIELD(lbl_802502B0, u16 *, 0x50 + state->stockedCursor[playerIndex] * 4) + 0x1A);
                                        state->widgets[13 + playerIndex].rate = 0.4f;
                                        state->widgets[17 + playerIndex].target = (f32) (M2C_FIELD(lbl_802502B0, u16 *, 0x50 + state->stockedCursor[playerIndex] * 4 + 2) + 0x12);
                                        state->widgets[17 + playerIndex].rate = 0.4f;
                                        PlayUISound(0x184);
                                    } else {
                                        PlayUISound(0x17C);
                                    }
                                }
                                if (curInput & 4) {
                                    if (state->stockedCursor[playerIndex] < 0xC) {
                                        state->stockedCursor[playerIndex] += 5;
                                        state->widgets[13 + playerIndex].target = (f32) (M2C_FIELD(lbl_802502B0, u16 *, 0x50 + state->stockedCursor[playerIndex] * 4) + 0x1A);
                                        state->widgets[13 + playerIndex].rate = 0.4f;
                                        state->widgets[17 + playerIndex].target = (f32) (M2C_FIELD(lbl_802502B0, u16 *, 0x50 + state->stockedCursor[playerIndex] * 4 + 2) + 0x12);
                                        state->widgets[17 + playerIndex].rate = 0.4f;
                                        PlayUISound(0x184);
                                    } else {
                                        PlayUISound(0x17C);
                                    }
                                }
                                if (curInput & 1) {
                                    if (state->stockedCursor[playerIndex] > 0) {
                                        state->stockedCursor[playerIndex] -= 1;
                                        state->widgets[13 + playerIndex].target = (f32) (M2C_FIELD(lbl_802502B0, u16 *, 0x50 + state->stockedCursor[playerIndex] * 4) + 0x1A);
                                        state->widgets[13 + playerIndex].rate = 0.4f;
                                        state->widgets[17 + playerIndex].target = (f32) (M2C_FIELD(lbl_802502B0, u16 *, 0x50 + state->stockedCursor[playerIndex] * 4 + 2) + 0x12);
                                        state->widgets[17 + playerIndex].rate = 0.4f;
                                        PlayUISound(0x184);
                                    } else {
                                        PlayUISound(0x17C);
                                    }
                                }
                                if (curInput & 2) {
                                    if (state->stockedCursor[playerIndex] < 0x10) {
                                        state->stockedCursor[playerIndex] += 1;
                                        state->widgets[13 + playerIndex].target = (f32) (M2C_FIELD(lbl_802502B0, u16 *, 0x50 + state->stockedCursor[playerIndex] * 4) + 0x1A);
                                        state->widgets[13 + playerIndex].rate = 0.4f;
                                        state->widgets[17 + playerIndex].target = (f32) (M2C_FIELD(lbl_802502B0, u16 *, 0x50 + state->stockedCursor[playerIndex] * 4 + 2) + 0x12);
                                        state->widgets[17 + playerIndex].rate = 0.4f;
                                        PlayUISound(0x184);
                                    } else {
                                        PlayUISound(0x17C);
                                    }
                                }
                            }
                        }
                        FadeDownPicwickOverlay(&state->unkFC, (1.0f / 15.0f));
                        break;
                    case 1:
                        if (curInput & 0x100) {
                            /* remove the currently-selected item from the picked-item list,
                             * shifting everything after it down by one slot */
                            s32 removeIdx = state->pickedCursor[playerIndex];
                            u8 removedItem = state->pickedItems[playerIndex][removeIdx];
                            state->pickedCount[playerIndex] -= 1;
                            for (slotIndex = removeIdx; slotIndex < (s32) state->pickedCount[playerIndex]; slotIndex++) {
                                f32 slideX;
                                f32 slideY;

                                state->pickedItems[playerIndex][slotIndex] = state->pickedItems[playerIndex][slotIndex + 1];
                                /* The item starts at the next slot's position and slides back to its own. */
                                slideX = (f32) M2C_FIELD(lbl_802502B0, u16 *, 0x50 + 0x48 + slotIndex * 4);
                                state->widgets[89 + playerIndex * 5 + slotIndex].target = slideX;
                                state->widgets[89 + playerIndex * 5 + slotIndex].current = slideX;
                                slideY = (f32) M2C_FIELD(lbl_802502B0, u16 *, 0x50 + 0x4A + slotIndex * 4);
                                state->widgets[177 + playerIndex * 5 + slotIndex].target = slideY;
                                state->widgets[177 + playerIndex * 5 + slotIndex].current = slideY;
                                state->widgets[89 + playerIndex * 5 + slotIndex].target = (f32) M2C_FIELD(lbl_802502B0, u16 *, 0x50 + 0x44 + slotIndex * 4);
                                state->widgets[89 + playerIndex * 5 + slotIndex].rate = 0.3f;
                                state->widgets[177 + playerIndex * 5 + slotIndex].target = (f32) M2C_FIELD(lbl_802502B0, u16 *, 0x50 + 0x46 + slotIndex * 4);
                                state->widgets[177 + playerIndex * 5 + slotIndex].rate = 0.3f;
                            }
                            state->pickedItems[playerIndex][state->pickedCount[playerIndex]] = removedItem;
                            if (state->stockedItemCounts[removedItem] == 0) {
                                x0 = (f32) M2C_FIELD(lbl_802502B0, u16 *, 0x50 + 0x44 + state->pickedCursor[playerIndex] * 4);
                                y0 = (f32) M2C_FIELD(lbl_802502B0, u16 *, 0x50 + 0x46 + state->pickedCursor[playerIndex] * 4);
                                state->widgets[89 + playerIndex * 5 + state->pickedCount[playerIndex]].target = x0;
                                state->widgets[89 + playerIndex * 5 + state->pickedCount[playerIndex]].current = x0;
                                state->widgets[177 + playerIndex * 5 + state->pickedCount[playerIndex]].target = y0;
                                state->widgets[177 + playerIndex * 5 + state->pickedCount[playerIndex]].current = y0;
                            } else {
                                f32 fadeX = (f32) M2C_FIELD(lbl_802502B0, u16 *, 0x50 + 0x48 + state->pickedCount[playerIndex] * 4);
                                f32 fadeY = (f32) M2C_FIELD(lbl_802502B0, u16 *, 0x50 + 0x4A + state->pickedCount[playerIndex] * 4);
                                state->widgets[89 + playerIndex * 5 + state->pickedCount[playerIndex]].target = fadeX;
                                state->widgets[89 + playerIndex * 5 + state->pickedCount[playerIndex]].current = fadeX;
                                state->widgets[177 + playerIndex * 5 + state->pickedCount[playerIndex]].target = fadeY;
                                state->widgets[177 + playerIndex * 5 + state->pickedCount[playerIndex]].current = fadeY;
                            }
                            /* Either way the removed item then slides into the first free picked slot. */
                            state->widgets[89 + playerIndex * 5 + state->pickedCount[playerIndex]].target = (f32) M2C_FIELD(lbl_802502B0, u16 *, 0x50 + 0x44 + state->pickedCount[playerIndex] * 4);
                            state->widgets[89 + playerIndex * 5 + state->pickedCount[playerIndex]].rate = 0.3f;
                            state->widgets[177 + playerIndex * 5 + state->pickedCount[playerIndex]].target = (f32) M2C_FIELD(lbl_802502B0, u16 *, 0x50 + 0x46 + state->pickedCount[playerIndex] * 4);
                            state->widgets[177 + playerIndex * 5 + state->pickedCount[playerIndex]].rate = 0.3f;
                            state->stockedItemCounts[removedItem] += 1;
                            if (state->pickedCount[playerIndex] == 0) {
                                state->readySubState[playerIndex] = 0;
                                state->widgets[13 + playerIndex].target = (f32) (M2C_FIELD(lbl_802502B0, u16 *, 0x50 + state->stockedCursor[playerIndex] * 4) + 0x1A);
                                state->widgets[13 + playerIndex].rate = 0.4f;
                                state->widgets[17 + playerIndex].target = (f32) (M2C_FIELD(lbl_802502B0, u16 *, 0x50 + state->stockedCursor[playerIndex] * 4 + 2) + 0x12);
                                state->widgets[17 + playerIndex].rate = 0.4f;
                            } else if (state->pickedCursor[playerIndex] >= (s32) state->pickedCount[playerIndex]) {
                                state->pickedCursor[playerIndex] = state->pickedCount[playerIndex] - 1;
                                state->widgets[13 + playerIndex].target = (f32) (M2C_FIELD(lbl_802502B0, u16 *, 0x50 + 0x44 + state->pickedCursor[playerIndex] * 4) + 0x1A);
                                state->widgets[13 + playerIndex].rate = 0.4f;
                            }
                            PlayUISound(0x178);
                        } else if (curInput & 4) {
                            state->readySubState[playerIndex] = 0;
                            state->widgets[13 + playerIndex].target = (f32) (M2C_FIELD(lbl_802502B0, u16 *, 0x50 + state->stockedCursor[playerIndex] * 4) + 0x1A);
                            state->widgets[13 + playerIndex].rate = 0.4f;
                            state->widgets[17 + playerIndex].target = (f32) (M2C_FIELD(lbl_802502B0, u16 *, 0x50 + state->stockedCursor[playerIndex] * 4 + 2) + 0x12);
                            state->widgets[17 + playerIndex].rate = 0.4f;
                            PlayUISound(0x184);
                        } else {
                            u32 upHeld = curInput & 1;
                            if (upHeld && state->pickedCursor[playerIndex] == 0) {
                                state->readySubState[playerIndex] = 2;
                                state->widgets[13 + playerIndex].target = 210.0f;
                                state->widgets[13 + playerIndex].rate = 0.4f;
                                state->widgets[17 + playerIndex].target = 150.0f;
                                state->widgets[17 + playerIndex].rate = 0.4f;
                                PlayUISound(0x184);
                            } else {
                                if (upHeld) {
                                    if (state->pickedCursor[playerIndex] > 0) {
                                        state->pickedCursor[playerIndex] -= 1;
                                        state->widgets[13 + playerIndex].target = (f32) (M2C_FIELD(lbl_802502B0, u16 *, 0x50 + 0x44 + state->pickedCursor[playerIndex] * 4) + 0x1A);
                                        state->widgets[13 + playerIndex].rate = 0.4f;
                                        state->widgets[17 + playerIndex].target = (f32) (M2C_FIELD(lbl_802502B0, u16 *, 0x50 + 0x46 + state->pickedCursor[playerIndex] * 4) + 0x12);
                                        state->widgets[17 + playerIndex].rate = 0.4f;
                                        PlayUISound(0x184);
                                    } else {
                                        PlayUISound(0x17C);
                                    }
                                }
                                if (curInput & 2) {
                                    if (state->pickedCursor[playerIndex] < (s32) (state->pickedCount[playerIndex] - 1)) {
                                        state->pickedCursor[playerIndex] += 1;
                                        state->widgets[13 + playerIndex].target = (f32) (M2C_FIELD(lbl_802502B0, u16 *, 0x50 + 0x44 + state->pickedCursor[playerIndex] * 4) + 0x1A);
                                        state->widgets[13 + playerIndex].rate = 0.4f;
                                        state->widgets[17 + playerIndex].target = (f32) (M2C_FIELD(lbl_802502B0, u16 *, 0x50 + 0x46 + state->pickedCursor[playerIndex] * 4) + 0x12);
                                        state->widgets[17 + playerIndex].rate = 0.4f;
                                        PlayUISound(0x184);
                                    } else {
                                        PlayUISound(0x17C);
                                    }
                                }
                            }
                        }
                        FadeDownPicwickOverlay(&state->unkFC, (1.0f / 15.0f));
                        break;
                    case 2:
                        if (curInput & 0x100) {
                            state->readySubState[playerIndex] = 3;
                            state->widgets[13 + playerIndex].target = 50.0f;
                            state->widgets[13 + playerIndex].rate = 0.4f;
                            state->widgets[17 + playerIndex].target = (f32) (state->doneMenuCursor[playerIndex] * 0x50 + 0xD7);
                            state->widgets[17 + playerIndex].rate = 0.4f;
                            PlayUISound(0x178);
                        } else if (curInput & 2) {
                            if (state->pickedCount[playerIndex] != 0) {
                                state->pickedCursor[playerIndex] = 0;
                                state->readySubState[playerIndex] = 1;
                                state->widgets[13 + playerIndex].target = (f32) (M2C_FIELD(lbl_802502B0, u16 *, 0x50 + 0x44 + state->pickedCursor[playerIndex] * 4) + 0x1A);
                                state->widgets[13 + playerIndex].rate = 0.4f;
                                state->widgets[17 + playerIndex].target = (f32) (M2C_FIELD(lbl_802502B0, u16 *, 0x50 + 0x46 + state->pickedCursor[playerIndex] * 4) + 0x12);
                                state->widgets[17 + playerIndex].rate = 0.4f;
                                PlayUISound(0x184);
                            } else {
                                PlayUISound(0x17C);
                            }
                        } else if (curInput & 4) {
                            state->readySubState[playerIndex] = 0;
                            state->widgets[13 + playerIndex].target = (f32) (M2C_FIELD(lbl_802502B0, u16 *, 0x50 + state->stockedCursor[playerIndex] * 4) + 0x1A);
                            state->widgets[13 + playerIndex].rate = 0.4f;
                            state->widgets[17 + playerIndex].target = (f32) (M2C_FIELD(lbl_802502B0, u16 *, 0x50 + state->stockedCursor[playerIndex] * 4 + 2) + 0x12);
                            state->widgets[17 + playerIndex].rate = 0.4f;
                            PlayUISound(0x184);
                        }
                        FadeDownPicwickOverlay(&state->unkFC, (1.0f / 15.0f));
                        break;
                    case 3:
                        if (curInput & 0x200) {
                            state->readySubState[playerIndex] = 2;
                            state->widgets[13 + playerIndex].target = 210.0f;
                            state->widgets[13 + playerIndex].rate = 0.4f;
                            state->widgets[17 + playerIndex].target = 150.0f;
                            state->widgets[17 + playerIndex].rate = 0.4f;
                            PlayUISound(0x17B);
                        } else {
                            if (curInput & 8) {
                                if (state->doneMenuCursor[playerIndex] != 0) {
                                    state->doneMenuCursor[playerIndex] -= 1;
                                    state->widgets[17 + playerIndex].target = (f32) (state->doneMenuCursor[playerIndex] * 0x50 + 0xD7);
                                    state->widgets[17 + playerIndex].rate = 0.4f;
                                    PlayUISound(0x184);
                                } else {
                                    PlayUISound(0x17C);
                                }
                            }
                            if (curInput & 4) {
                                if (state->doneMenuCursor[playerIndex] < 2) {
                                    state->doneMenuCursor[playerIndex] += 1;
                                    state->widgets[17 + playerIndex].target = (f32) (state->doneMenuCursor[playerIndex] * 0x50 + 0xD7);
                                    state->widgets[17 + playerIndex].rate = 0.4f;
                                    PlayUISound(0x184);
                                } else {
                                    PlayUISound(0x17C);
                                }
                            }
                        }
                        FadeUpPicwickOverlay(&state->unkFC, 0.116666675f);
                        FadeUpPicwickOverlay(base + ((state->doneMenuCursor[playerIndex] + 9) * 8) + 0xBC, 0.116666675f);
                        FadeDownPicwickOverlay(base + (((state->doneMenuCursor[playerIndex] + 1) % 3 + 9) * 8) + 0xBC, (1.0f / 15.0f));
                        FadeDownPicwickOverlay(base + (((state->doneMenuCursor[playerIndex] + 2) % 3 + 9) * 8) + 0xBC, (1.0f / 15.0f));
                        break;
                    }
                }
            }
            break;
        case 10:
            state->unk55 = 0xFF;
            g_nextGameStateIndex = GAME_STATE_CHARACTER_SELECT;
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            break;
        }

        for (slotIndex = 0; slotIndex < 0xC5; slotIndex++) {
            TickApproachIntegratorWidget(&state->widgets[slotIndex]);
        }
        if (state->unk55 == 0) {
            FadeUpPicwickOverlay(&state->tabGlow[0].value, 0.116666675f);
        } else {
            FadeDownPicwickOverlay(&state->tabGlow[0].value, (1.0f / 15.0f));
        }
        if (state->unk55 == 1) {
            FadeUpPicwickOverlay(&state->tabGlow[1].value, 0.116666675f);
        } else {
            FadeDownPicwickOverlay(&state->tabGlow[1].value, (1.0f / 15.0f));
        }
        if (state->unk55 == 2) {
            FadeUpPicwickOverlay(&state->tabGlow[2].value, 0.116666675f);
        } else {
            FadeDownPicwickOverlay(&state->tabGlow[2].value, (1.0f / 15.0f));
        }
        if (state->unk55 >= 3 && state->unk55 <= 5) {
            FadeUpPicwickOverlay(&state->tabGlow[3].value, 0.116666675f);
        } else {
            FadeDownPicwickOverlay(&state->tabGlow[3].value, (1.0f / 15.0f));
        }
        if (state->unk55 == 6) {
            if ((s32) (state->unk55 - 6) > (s32) state->joinedPlayerCount) {
                state->unk55 += 1;
            } else if (state->playerPadSlot[0] > 4) {
                state->unk55 += 1;
            } else {
                FadeUpPicwickOverlay(&state->tabGlow[4].value, 0.116666675f);
            }
        } else {
            FadeDownPicwickOverlay(&state->tabGlow[4].value, (1.0f / 15.0f));
        }
        if (state->unk55 == 7) {
            if ((s32) (state->unk55 - 6) > (s32) state->joinedPlayerCount) {
                state->unk55 += 1;
            } else if (state->playerPadSlot[1] > 4) {
                state->unk55 += 1;
            } else {
                FadeUpPicwickOverlay(&state->tabGlow[5].value, 0.116666675f);
            }
        } else {
            FadeDownPicwickOverlay(&state->tabGlow[5].value, (1.0f / 15.0f));
        }
        if (state->unk55 == 8) {
            if ((s32) (state->unk55 - 6) > (s32) state->joinedPlayerCount) {
                state->unk55 += 1;
            } else if (state->playerPadSlot[2] > 4) {
                state->unk55 += 1;
            } else {
                FadeUpPicwickOverlay(&state->tabGlow[6].value, 0.116666675f);
            }
        } else {
            FadeDownPicwickOverlay(&state->tabGlow[6].value, (1.0f / 15.0f));
        }
        if (state->unk55 == 9) {
            if ((s32) (state->unk55 - 6) > (s32) state->joinedPlayerCount) {
                state->unk55 += 1;
            } else if (state->playerPadSlot[3] > 4) {
                state->unk55 += 1;
            } else {
                FadeUpPicwickOverlay(&state->tabGlow[7].value, 0.116666675f);
            }
        } else {
            FadeDownPicwickOverlay(&state->tabGlow[7].value, (1.0f / 15.0f));
        }
        state->bgScrollCounter += 1;
        TickChampionSceneFrame(g_scene, (1.0f / 60.0f));
        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, (1.0f / 60.0f));
        catchUpIndex += 1;
        goto loop_316;
    }
}

/* PadSlot::rawAnalogPair (game/GameSystem.h) is a raw 32-bit copy of
 * PADStatus starting at `analogA` (see game/GameSystem_2.c's own
 * UpdatePadSlot: `slot->rawAnalogPair = *(s32 *) &status->analogA;`) -
 * i.e. byte layout analogA/analogB/err/pad. PADStatus.err therefore
 * survives at PadSlot+0x22 (0x20 + 2), confirmed via this cluster's own
 * disasm (`lbz r0, 0x22(slot); extsb r0, r0; cmpwi r0, -1`). */
static s8 PadSlotErr(PadSlot *slot) {
    return ((s8 *) &slot->rawAnalogPair)[2];
}

static s32 NextPadSlotCandidate(s32 padSlot) {
    switch (padSlot) {
    case 0:
    case 1:
    case 2:
        return padSlot + 1;
    case 3:
        return 5;
    default:
        return 0;
    }
}

static s32 PrevPadSlotCandidate(s32 padSlot) {
    switch (padSlot) {
    case 0:
        return 5;
    case 1:
    case 2:
    case 3:
        return padSlot - 1;
    default:
        return 3;
    }
}

/**
 * @note Address: 0x800C2E80
 * @note Size: 0x80
 * @note Match: 100% (fuzzy)
 *
 * VS Arena ENTRY screen's "next controller/COM assignment" cursor
 * cycler. Advances `padSlot` through 0->1->2->3->5->0->... (skipping the
 * unused index 4 - only 4 real physical ports exist), then rejects any
 * candidate physical port (0-3) that isn't actually connected this frame
 * (NULL `state->pads[]` entry, or a disconnected PADStatus.err) by
 * retrying with the next candidate in the same cycle. Candidate 5
 * ("COM") is always accepted without a `state->pads[]` lookup.
 */
s32 GetNextPadSlot(VsArenaSetupState *state, s32 padSlot) {
    s32 candidate = padSlot;
    PadSlot *slot;

    for (;;) {
        candidate = NextPadSlotCandidate(candidate);

        if (candidate < 4) {
            if ((u32) candidate > 3) {
                slot = NULL;
            } else {
                /* The `slot == NULL` arm below is a no-op re-assignment -
                 * kept because retail's own real object code has a
                 * genuine standalone "slot = NULL" + branch for this
                 * exact case (not simply falling through), confirmed via
                 * disasm; writing this as a plain `if (slot != NULL)`
                 * wrapper instead compiles to fewer real instructions
                 * than retail. */
                slot = state->pads[candidate];
                if (slot == NULL) {
                    slot = NULL;
                } else if (PadSlotErr(slot) == PAD_ERR_NO_CONTROLLER) {
                    slot = NULL;
                }
            }
            if (slot == NULL) {
                continue;
            }
        }
        return candidate;
    }
}

/**
 * @note Address: 0x800C2F00
 * @note Size: 0x80
 * @note Match: 100% (fuzzy)
 *
 * VS Arena ENTRY screen's "previous controller/COM assignment" cursor
 * cycler - the decrement counterpart of GetNextPadSlot above. Cycles
 * 0<-1<-2<-3<-5<-0<-... (same skipped index 4), with the same
 * connectivity-retry logic.
 */
s32 GetPrevPadSlot(VsArenaSetupState *state, s32 padSlot) {
    s32 candidate = padSlot;
    PadSlot *slot;

    for (;;) {
        candidate = PrevPadSlotCandidate(candidate);

        if (candidate < 4) {
            if ((u32) candidate > 3) {
                slot = NULL;
            } else {
                slot = state->pads[candidate];
                if (slot == NULL) {
                    slot = NULL;
                } else if (PadSlotErr(slot) == PAD_ERR_NO_CONTROLLER) {
                    slot = NULL;
                }
            }
            if (slot == NULL) {
                continue;
            }
        }
        return candidate;
    }
}

/**
 * @note Address: 0x800C2F80
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Returns `state->pads[padIndex]` only if `padIndex` is a real physical
 * port index (0-3) AND that port is actually connected this frame (non-
 * NULL, PADStatus.err != PAD_ERR_NO_CONTROLLER) - NULL otherwise. Used
 * both to fetch a connected pad's input and, via its NULL/non-NULL
 * result alone, as a plain "is this index a connected controller"
 * predicate (VsArenaStateCluster.c's own ENTRY/ASSIGN-PLAYERS join
 * scans).
 */
PadSlot *GetConnectedPadSlot(VsArenaSetupState *state, s32 padIndex) {
    PadSlot *slot;

    if ((u32) padIndex > 3) {
        return NULL;
    }
    slot = state->pads[padIndex];
    if (slot == NULL) {
        return NULL;
    }
    if (PadSlotErr(slot) == PAD_ERR_NO_CONTROLLER) {
        return NULL;
    }
    return slot;
}

/**
 * @note Address: 0x800C2FC0
 * @note Size: 0x354
 * @note Match: 100% (fuzzy)
 *
 * Draws the ruleset page of the VS arena setup (tab 0), faded by that tab's
 * glow: the frame of the panel from the first icon sheet, then, from the
 * second, the highlight over the ruleset the player has picked (total score
 * or most holes won) with that ruleset's blurb below it. While the menu is
 * locked, DrawVsArenaPromptBar draws what is over the frame.
 */
void DrawVsArenaRulesetSelect(VsArenaSetupState *state) {
    s32 color = (u8) (s32) (255.0f * state->tabGlow[0].value) | 0xFFFF0000 | 0xFF00;
    ShapeRecord *icon;

    icon = GetRenderSlotIcon(g_actorTable[4]);
    EnableBlendingB();
    BindTextTexture(icon->firstPrimitive.textureId);
    SetTevPresetA(1);
    DrawColoredQuad(&lbl_802506E8[0], 1, color);
    DrawColoredQuadAtCorners(&lbl_802506E8[1], 1, color, 0x80, 0x140, 0x200, 0x180);
    DrawColoredQuadAtCorners(&lbl_802506E8[2], 1, color, 0x80, 0x120, 0x200, 0x140);
    DrawColoredQuadOffset(&lbl_802506E8[3], 1, color, 0x200, 0x120);
    DrawColoredQuadAtCorners(&lbl_802506E8[4], 1, color, 0x200, 0x140, 0x220, 0x180);
    DrawColoredQuadOffset(&lbl_802506E8[5], 1, color, 0x200, 0x180);
    DrawColoredQuadAtCorners(&lbl_802506E8[6], 1, color, 0x80, 0x180, 0x200, 0x1A0);
    DrawColoredQuadOffset(&lbl_802506E8[7], 1, color, 0x60, 0x180);
    DrawColoredQuadAtCorners(&lbl_802506E8[8], 1, color, 0x60, 0x140, 0x80, 0x180);
    DrawColoredQuadOffset(&lbl_802506E8[9], 1, color, 0x60, 0x120);
    if (state->ruleset != 0) {
        DrawColoredQuadOffset(&lbl_802506E8[10], 1, color, 0xE8, 0x98);
    } else {
        DrawColoredQuadOffset(&lbl_802506E8[11], 1, color, 0xD0, 0xDA);
    }

    icon = GetRenderSlotIcon(g_actorTable[5]);
    EnableBlendingB();
    BindTextTexture(icon->firstPrimitive.textureId);
    SetTevPresetA(1);
    DrawColoredQuadOffset(&lbl_802509C8[1], 1, color, 0x113, 0x1A4);
    if (state->ruleset != 0) {
        DrawColoredQuadAtCorners(&lbl_802509C8[3], 1, color, 0xBA, 0xD5, 0x1C6, 0x10F);
    } else {
        DrawColoredQuadAtCorners(&lbl_802509C8[2], 1, color, 0xD7, 0x93, 0x1A9, 0xCD);
    }

    SetFontAtlas(0);
    DrawMultilineText(0x6E, 0x131, 0x12, 0x1A, 1, (&g_activeVsSetupStringTable->vsRuleTotalScoreDesc)[state->ruleset], state->tabGlow[0].active | 0xFFFF0000 | 0xFF00);
    if (state->menuInputLocked != 0) {
        DrawVsArenaPromptBar(state, 0, &color, state->tabGlow[0].active);
    }
}

/**
 * @note Address: 0x800C3314
 * @note Size: 0x354
 * @note Match: 79.15% (fuzzy)
 *
 * Draws the player rows of the VS arena setup (tab 1), faded by that
 * tab's glow: the header, then for each of the four rows its label and a
 * bar whose height follows the row's widget, and then for each row the
 * cells of the players up to it (a rect picked by the controller port the
 * player was given, the highlighted one while port 1 is taken in the
 * alternate state). While the menu is locked DrawVsArenaPromptBar draws over it.
 *
 * NonMatching: retail adds the rect table's offset to the data base afresh at
 * every use; MWCC folds it into one register here.
 */
void DrawVsArenaPlayerRows(VsArenaSetupState *state) {
    s32 color = (u8) (s32) (255.0f * state->tabGlow[1].value) | 0xFFFF0000 | 0xFF00;
    ShapeRecord *icon;
    s32 *rowY;
    s32 row;
    s32 col;
    s32 y;

    icon = GetRenderSlotIcon(g_actorTable[4]);
    EnableBlendingB();
    BindTextTexture(icon->firstPrimitive.textureId);
    SetTevPresetA(1);
    DrawColoredQuadAtCorners(&ENTRY_RECTS[10], 1, color, 0x41, 0x25, 0xD7, 0x4E);
    DrawColoredQuadOffset(&ENTRY_RECTS[12], 1, color, 0xE7, 0x1D);

    rowY = (s32 *) &SHOP_RECTS[0x3A];
    for (row = 0; row < 4; row++) {
        s32 rowCenter = rowY[row];
        s32 half = (s32) (24.0f * state->widgets[row].current);

        DrawColoredQuadOffset(&ENTRY_RECTS[row + 0xD], 1, color, 0x40, rowCenter - 0x10);
        DrawColoredQuadAtCorners(&ENTRY_RECTS[row + 0x11], 1, color, 0xB4, rowCenter - half, 0xDC, rowCenter + half);
    }

    for (row = 0, y = 0x93; row < 4; row++, y += 0x50) {
        s32 top = y - 0x24;
        s32 bottom = y + 0x24;
        s32 cellColor = (u8) (s32) (255.0f * (state->tabGlow[1].value * (2.0f * (state->widgets[row].current - 1.0f) + 0.5f))) | 0xFFFF0000 | 0xFF00;
        s32 x = 0x113;

        for (col = 0; col <= row; col++, x += 0x60) {
            s8 port = state->playerPadSlot[col];

            switch (port) {
            case 1: {
                s32 cell = 0x16;

                if (state->unk40 != 0) {
                    cell = 0x1B;
                }
                DrawColoredQuadAtCorners(&ENTRY_RECTS[cell], 1, cellColor, x - 0x2C, top, x + 0x2C, bottom);
                break;
            }
            case 0:
            case 2:
            case 3:
            case 4:
                DrawColoredQuadAtCorners(&ENTRY_RECTS[port + 0x15], 1, cellColor, x - 0x2C, top, x + 0x2C, bottom);
                break;
            default:
                DrawColoredQuadAtCorners(&ENTRY_RECTS[0x1A], 1, cellColor, x - 0x2C, top, x + 0x2C, bottom);
                break;
            }
        }
    }

    icon = GetRenderSlotIcon(g_actorTable[5]);
    EnableBlendingB();
    BindTextTexture(icon->firstPrimitive.textureId);
    SetTevPresetA(1);
    DrawColoredQuadOffset(&SHOP_RECTS[1], 1, color, 0x201, 0x28);
    if (state->menuInputLocked != 0) {
        DrawVsArenaPromptBar(state, 0, &color, state->tabGlow[1].active);
    }
}

/**
 * @note Address: 0x800C3668
 * @note Size: 0x3A0
 * @note Match: 76.77% (fuzzy)
 *
 * Draws the player slots of the VS arena setup (tab 2), faded by that tab's
 * glow. The x of each slot comes from a row of the table at lbl_802502B0 +
 * 0x3F8 picked by how many players have joined (four s16 per row). The
 * background and one frame per slot (one more than have joined) go first,
 * then two highlights over the slot of the active cursor whose size follows
 * that slot's widget, and then in each slot the cell of the controller port
 * its player was given (the same rects as the player rows). While the menu is
 * locked DrawVsArenaPromptBar draws over it.

 *
 * NonMatching: retail adds the rect table's offset to the data base afresh at
 * every use; MWCC folds it into one register here.
 */
void DrawVsArenaPlayerSlots(VsArenaSetupState *state) {
    u8 joined = state->joinedPlayerCount;
    s32 count = joined + 1;
    s16 *slotX = (s16 *) (lbl_802502B0 + 0x3F8 + joined * 8);
    s32 color = (u8) (s32) (255.0f * state->tabGlow[2].value) | 0xFFFF0000 | 0xFF00;
    ShapeRecord *icon;
    s32 i;
    s32 cursor;
    s32 left;
    s32 right;
    f32 grow;

    icon = GetRenderSlotIcon(g_actorTable[4]);
    EnableBlendingB();
    BindTextTexture(icon->firstPrimitive.textureId);
    SetTevPresetA(1);
    DrawColoredQuad(&ENTRY_RECTS[0x1C], 1, color);
    for (i = 0; i < count; i++) {
        DrawColoredQuadOffset(&ENTRY_RECTS[i + 0x1D], 1, color, slotX[i] - 0x1C, 0xA1);
    }

    cursor = state->activePlayerCursor;
    grow = state->widgets[cursor + 8].current;
    left = slotX[cursor] - (s32) (10.0f * grow);
    right = slotX[cursor] + (s32) (10.0f * grow);
    DrawColoredQuadAtCorners(&ENTRY_RECTS[0x21], 1, color, left, (s32) (-52.0f * grow) + 0x106, right, (s32) (-28.0f * grow) + 0x106);
    grow = state->widgets[cursor + 8].current;
    DrawColoredQuadAtCorners(&ENTRY_RECTS[0x22], 1, color, left, (s32) (28.0f * grow) + 0x106, right, (s32) (52.0f * grow) + 0x106);

    for (i = 0; i < count; i++) {
        s8 port = state->playerPadSlot[i];
        s32 x = slotX[i];
        f32 widget = state->widgets[i + 8].current;
        s32 half = (s32) (44.0f * widget);
        s32 top = (s32) (-36.0f * widget);
        s32 bottom = (s32) (36.0f * widget);

        switch (port) {
        case 1: {
            s32 cell = 0x16;

            if (state->unk40 != 0) {
                cell = 0x1B;
            }
            DrawColoredQuadAtCorners(&ENTRY_RECTS[cell], 1, color, x - half, top + 0x106, x + half, bottom + 0x106);
            break;
        }
        case 0:
        case 2:
        case 3:
        case 4:
            DrawColoredQuadAtCorners(&ENTRY_RECTS[port + 0x15], 1, color, x - half, top + 0x106, x + half, bottom + 0x106);
            break;
        default:
            DrawColoredQuadAtCorners(&ENTRY_RECTS[0x1A], 1, color, x - half, top + 0x106, x + half, bottom + 0x106);
            break;
        }
    }

    icon = GetRenderSlotIcon(g_actorTable[5]);
    EnableBlendingB();
    BindTextTexture(icon->firstPrimitive.textureId);
    SetTevPresetA(1);
    DrawColoredQuadOffset(&SHOP_RECTS[1], 1, color, 0x201, 0x28);
    if (state->menuInputLocked != 0) {
        DrawVsArenaPromptBar(state, 0, &color, state->tabGlow[2].active);
    }
}

/**
 * @note Address: 0x800C3A08
 * @note Size: 0x474
 * @note Match: 78.28% (fuzzy)
 *
 * Draws the SELECT A CHARACTER AND FROG tab of the VS arena setup (tab 3),
 * faded by that tab's glow. The x of each slot comes from a row of the table
 * at lbl_802502B0 + 0x418 picked by how many players have joined. For each
 * slot up to the joined count it draws the frame, the name plate and the
 * cell of its controller port; then, up to the player now picking, that
 * player's character portrait (from the sheet the character falls on, nine
 * to a sheet) and, up to the one now picking a frog, the frog; the arrows
 * beside the slot being picked in the character (3) and frog (4) states; and
 * the footer. While the menu is locked DrawVsArenaPromptBar draws over it.

 *
 * NonMatching: retail adds the rect table's offset to the data base afresh at
 * every use; MWCC folds it into one register here.
 */
void DrawVsArenaCharacterAndFrogSelect(VsArenaSetupState *state) {
    u8 joined = state->joinedPlayerCount;
    s16 *slotX = (s16 *) (lbl_802502B0 + 0x418 + joined * 8);
    s32 color = (u8) (s32) (255.0f * state->tabGlow[3].value) | 0xFFFF0000 | 0xFF00;
    ShapeRecord *icon;
    s32 i;

    icon = GetRenderSlotIcon(g_actorTable[4]);
    EnableBlendingB();
    BindTextTexture(icon->firstPrimitive.textureId);
    SetTevPresetA(1);
    DrawColoredQuad(&ENTRY_RECTS[0x23], 1, color);
    for (i = 0; i < joined + 1; i++) {
        s8 port = state->playerPadSlot[i];

        DrawColoredQuadOffset(&ENTRY_RECTS[0x24], 1, color, slotX[i] - 0x4C, 0x92);
        DrawColoredQuadOffset(&ENTRY_RECTS[i + 0x1D], 1, color, slotX[i] - 0x3B, 0x61);
        switch (port) {
        case 1: {
            s32 cell = 0x26;

            if (state->unk40 != 0) {
                cell = 0x2B;
            }
            DrawColoredQuadAtCorners(&ENTRY_RECTS[cell], 1, color, slotX[i] - 4, 0x54, slotX[i] + 0x2F, 0x87);
            break;
        }
        case 0:
        case 2:
        case 3:
        case 4:
            DrawColoredQuadAtCorners(&ENTRY_RECTS[port + 0x25], 1, color, slotX[i] - 4, 0x54, slotX[i] + 0x2F, 0x87);
            break;
        default:
            DrawColoredQuadAtCorners(&ENTRY_RECTS[0x2A], 1, color, slotX[i] - 4, 0x54, slotX[i] + 0x3C, 0x87);
            break;
        }
    }

    for (i = 0; i <= state->charPickTurn; i++) {
        u8 character = state->characterCursor[i];

        icon = GetRenderSlotIcon(g_actorTable[character / 9 + 9]);
        EnableBlendingB();
        BindTextTexture(icon->firstPrimitive.textureId);
        SetTevPresetA(1);
        DrawColoredQuadOffset(&PORTRAIT_RECTS[0x12 + character], 1, color, slotX[i] - 0x50, 0xA2);
    }

    icon = GetRenderSlotIcon(g_actorTable[11]);
    EnableBlendingB();
    BindTextTexture(icon->firstPrimitive.textureId);
    SetTevPresetA(1);
    for (i = 0; i <= state->frogPickTurn; i++) {
        DrawColoredQuadOffset(&PORTRAIT_RECTS[0x26 + state->frogCursor[i]], 1, color, slotX[i] - 0x20, 0x14A);
    }

    icon = GetRenderSlotIcon(g_actorTable[4]);
    EnableBlendingB();
    BindTextTexture(icon->firstPrimitive.textureId);
    SetTevPresetA(1);
    if (state->unk55 == 3) {
        s32 turn = state->charPickTurn;

        DrawColoredQuadOffset(&ENTRY_RECTS[0x2C], 1, color, slotX[turn] - 0x45, 0xDC);
        DrawColoredQuadOffset(&ENTRY_RECTS[0x2D], 1, color, slotX[turn] + 0x2D, 0xDC);
    }
    if (state->unk55 == 4) {
        s32 turn = state->frogPickTurn;

        DrawColoredQuadOffset(&ENTRY_RECTS[0x2C], 1, color, slotX[turn] - 0x45, 0x15E);
        DrawColoredQuadOffset(&ENTRY_RECTS[0x2D], 1, color, slotX[turn] + 0x2D, 0x15E);
    }

    icon = GetRenderSlotIcon(g_actorTable[5]);
    EnableBlendingB();
    BindTextTexture(icon->firstPrimitive.textureId);
    SetTevPresetA(1);
    DrawColoredQuadOffset(&SHOP_RECTS[1], 1, color, 0x113, 0x1A6);
    if (state->menuInputLocked != 0) {
        DrawVsArenaPromptBar(state, 0, &color, state->tabGlow[3].active);
    }
}

/* still-unclaimed sibling in the same auto blob, real confirmed 4-arg call site only, out of this function's own scope */

/**
 * @note Address: 0x800C3E7C
 * @note Size: 0xA94
 * @note Match: 77.77% (fuzzy)
 *
 * Draws the GET READY item-shop screen for one player of
 * UpdateVsArenaSetupState's own VsArenaSetupState wizard (states 6-9,
 * one call per active player's turn) - `state` is the same
 * VsArenaSetupState already confirmed in game/UpdateVsArenaSetupState.c/
 * include/game/UpdateVsArenaSetupState.h, `playerIndex` selects which of
 * the 4 joined players' turn this is. Every per-player field access
 * below (readySubState/stockedCursor/pickedCursor/characterCursor/
 * frogCursor/doneMenuCursor/pickedCount/pickedItems/tabGlow[4+playerIndex]) is a
 * real confirmed VsArenaSetupState field indexed by playerIndex,
 * matching ground-truth disasm's own `state + playerIndex` pointer-shift
 * addressing (a shift-then-fixed-displacement idiom that lands on the
 * SAME byte as `state->field[playerIndex]` for every one of these
 * per-player-stride-1 arrays).
 *
 * Real logic, in order:
 * 1) Builds a fade-blended ARGB-ish color (`panelColor`) from
 *    tabGlow[4+playerIndex].value (0-1 fade fraction) and unkFC (a 2nd
 *    generic flash timer), then draws the item-name text panel + its
 *    background quad using MessageTexCacheSlot-style icon lookups
 *    through g_scene+0x4C/g_actorTable (same chain already
 *    established in game/InitVsSetupState.c).
 * 2) 4 more static background quads/corner-quads for the panel frame,
 *    2 of which use `state->widgets[12].current`-scaled corner offsets (a shared
 *    "panel scale" field also read directly, not otherwise modeled
 *    here) and one keyed off `state->characterCursor[playerIndex]+8`.
 * 3) If `state->unk100 < 0xFF` (see include/game/UpdateVsArenaSetupState.h's
 *    own field comment - this function is its sole known consumer):
 *    draws the "STOCKED" item catalog grid (17
 *    slots, `stockedItemCounts[i] != 0` gates each), the current
 *    player's own 5-slot picked-item review row (only while animating -
 *    `widgets[player*5+slot+0x59].current != .target` OR the +0xB1
 *    sibling widget hasn't settled either), and the panel's own item-
 *    count/highlight background quads.
 * 4) If `state->unk100 != 0`: a 3-iteration loop drawing the ENTRY/
 *    ASSIGN-PLAYERS-style controller-port highlight row background
 *    quads (`+0x27`/`+0x54`/`+0x108`/`+0x1BC` column x-positions per
 *    row, `lbl_8016CFEC`-independent local table `&lbl_802502B0[0x3C]`
 *    supplying 6 per-row column-slot ids into `lbl_802509C8`).
 * 5) Draws the current player's own picked-item review row again
 *    (unconditionally this time, gated only by `pickedCount[playerIndex]`)
 *    and 2 more per-player summary panels (character portrait frame at
 *    `characterCursor[playerIndex]`, frog portrait frame at
 *    `frogCursor[playerIndex]`), each preceded by the same
 *    icon-lookup+BindTextTexture+SetTevPresetA sequence.
 * 6) If `state->unk100 < 0xFF`: a 2-case switch on
 *    `readySubState[playerIndex]` forwards a "STOCKED"/picked-item name
 *    tooltip (DrawMultilineText) using the item id under
 *    the cursor (case 0: `stockedCursor[playerIndex]`; case 1: the
 *    OTHER active player's own `pickedItems[..][pickedCursor[
 *    playerIndex]]` - exact cross-player indexing not fully resolved
 *    here) looked up in the shared `g_activeStockedItemTable` name/desc table.
 * 7) If `state->menuInputLocked` (menu-input-locked flag) is set, forwards to
 *    DrawVsArenaPromptBar (still-unclaimed sibling, real 4-arg call site only).
 *
 * NonMatching, 427/765 instruction mismatches. The repeated "icon
 * lookup" (10 call sites, one per EnableBlendingB/BindTextTexture/
 * SetTevPresetA sequence) is extracted into a `static` helper
 * (`GetRenderSlotIcon`, indexing `shapeTable->entries[]` instead of
 * raw byte-pointer arithmetic) that MWCC inlines
 * back in - this specific indexing style is required to reproduce
 * retail's exact addressing mode at every site; raw pointer arithmetic
 * here compiles to a different, wrong addressing mode. Tried and
 * REJECTED: caching `lbl_802502B0`'s base address into a local pointer
 * once at function entry (retail's disasm does cache it, but only for
 * a handful of call sites, not globally) - applying it uniformly
 * regressed mismatches.
 *
 * All quad-rect lookups past `lbl_802502B0`'s own 0x50-byte bound are
 * now expressed as real array indices into the actual neighboring .data
 * objects (`lbl_80250300`/`lbl_80250358`/`lbl_802506E8`/`lbl_802509C8` -
 * dtk's own real relocation-based symbol boundaries, not artificial
 * splits) instead of raw `lbl_802502B0 + N` byte-pointer casts - this
 * closed 31 instruction mismatches and shrank the byte-length gap
 * (2688 vs retail's 2708, was 2724) without any caching. Remaining gap
 * is dominated by the pre-existing color-computation scheduling
 * tie-break documented below, plus a handful of remaining
 * `g_actorTable` base-pointer caching choices that don't fit
 * a single uniform rule.
 *
 * Real gap NOT yet root-caused: retail computes all 3 colors as one
 * tight block right after the prologue (confirmed via disasm - r19/r30
 * are both live before the very first function call), matching this
 * source's own declaration order, but this compile's scheduler still
 * interleaves the `1.0f`/`255.0f` loads in the opposite
 * order retail uses for the FIRST couple of instructions - a pure
 * instruction-scheduling tie-break within an otherwise-correct 3-value
 * preload, not tried against the permuter yet (this session's own
 * permuter attempt hit an unrelated environment gap - decomp-permuter's
 * `preprocess()` shells out to a bare `cpp` binary not present on
 * PATH in this worktree, independent of the project's own decompctx.py-
 * based fix for the same step).
 */
void DrawVsArenaItemShop(VsArenaSetupState *state, s32 playerIndex) {
    f32 tabValue = state->tabGlow[4 + playerIndex].value;
    u32 panelColor = (u8) (s32) (255.0f * tabValue) | 0xFFFFFF00;
    u32 leftColor, rightColor;
    void *renderSlot;
    ShapeRecord *icon;
    s32 i;

    tabValue = state->tabGlow[4 + playerIndex].value;
    leftColor = (u8) (s32) (255.0f * (tabValue * (1.0f - state->unkFC))) | 0xFFFFFF00;
    rightColor = (u8) (s32) (255.0f * (tabValue * state->unkFC)) | 0xFFFFFF00;

    renderSlot = g_actorTable[4];
    icon = GetRenderSlotIcon(renderSlot);
    EnableBlendingB();
    BindTextTexture(icon->firstPrimitive.textureId);
    SetTevPresetA(1);
    DrawColoredQuadOffset(&lbl_802506E8[playerIndex + 0x1D], 1, panelColor, 0x9D, 0x21);

    renderSlot = g_actorTable[5];
    icon = GetRenderSlotIcon(renderSlot);
    EnableBlendingB();
    BindTextTexture(icon->firstPrimitive.textureId);
    SetTevPresetA(1);
    DrawColoredQuadOffset(&lbl_802509C8[1], 1, panelColor, 0x207, 0x26);
    DrawColoredQuadOffset(&lbl_802509C8[4], 1, panelColor, 0xC7, 0x1F);
    DrawColoredQuadOffset(&lbl_802509C8[5], 1, panelColor, 0xE7, 0x56);
    DrawColoredQuad(&lbl_802509C8[6], 1, panelColor);
    DrawColoredQuadAtCorners(&lbl_802509C8[7], 1, panelColor,
                              (s32) (-100.0f * state->widgets[12].current) + 0x81, (s32) (-28.0f * state->widgets[12].current) + 0x90,
                              (s32) (100.0f * state->widgets[12].current) + 0x81, (s32) (28.0f * state->widgets[12].current) + 0x90);
    DrawColoredQuadAtCorners(&lbl_802509C8[state->characterCursor[playerIndex] + 8], 1, panelColor,
                              (s32) (56.0f * state->widgets[12].current) + 0x81, (s32) (-15.0f * state->widgets[12].current) + 0x90,
                              (s32) (88.0f * state->widgets[12].current) + 0x81, (s32) (17.0f * state->widgets[12].current) + 0x90);

    if (state->unk100 < 0xFF) {
        DrawColoredQuadOffset(&lbl_802509C8[0xB], 1, leftColor, 0x21D, 0xAD);
    }
    if (state->unk100 < 0xFF) {
        renderSlot = g_actorTable[6];
        icon = GetRenderSlotIcon(renderSlot);
        EnableBlendingB();
        BindTextTexture(icon->firstPrimitive.textureId);
        SetTevPresetA(1);
        DrawColoredQuadOffset(&lbl_802509C8[0x25], 1, leftColor, 0x1D, 0xAD);

        renderSlot = g_actorTable[5];
        icon = GetRenderSlotIcon(renderSlot);
        EnableBlendingB();
        BindTextTexture(icon->firstPrimitive.textureId);
        SetTevPresetA(1);

        for (i = 0; i < 0x11; i++) {
            u8 itemId = state->stockedItemCounts[i];

            if (itemId != 0) {
                DrawColoredQuadOffset(&lbl_802509C8[itemId + 0xC], 1, leftColor,
                                      lbl_80250300[i].x + 0x3C, lbl_80250300[i].y + 0x14);
            }
        }

        renderSlot = g_actorTable[7];
        icon = GetRenderSlotIcon(renderSlot);
        EnableBlendingB();
        BindTextTexture(icon->firstPrimitive.textureId);
        SetTevPresetA(1);

        for (i = 0; i < 0x11; i++) {
            if (state->stockedItemCounts[i] != 0) {
                s32 idx = i + playerIndex * 0x11;

                DrawColoredQuadOffset(&lbl_802509C8[0x26], 1, leftColor,
                                      (s32) state->widgets[idx + 0x15].current, (s32) state->widgets[idx + 0x6D].current);
            }
        }

        for (i = state->pickedCount[playerIndex]; i < 5; i++) {
            s32 idx = playerIndex * 5 + i;
            VsArenaWidget *wx = &state->widgets[idx + 0x59];
            VsArenaWidget *wy = &state->widgets[idx + 0xB1];

            if ((wx->current != wx->target) || (wy->current != wy->target)) {
                DrawColoredQuadOffset(&lbl_802509C8[0x26 + state->pickedItems[playerIndex][i]], 1, leftColor,
                                      (s32) wx->current, (s32) wy->current);
            }
        }
    }

    if (state->unk100 != 0) {
        u8 *columnIds = &lbl_802502B0[0x3C];
        s32 y = 0xB0;

        renderSlot = g_actorTable[5];
        icon = GetRenderSlotIcon(renderSlot);
        EnableBlendingB();
        BindTextTexture(icon->firstPrimitive.textureId);
        SetTevPresetA(1);

        for (i = 0; i < 3; i++) {
            s32 y2 = y + 0x50;

            DrawColoredQuadOffset(&lbl_802509C8[0x17], 1, rightColor, 0x1C, y);
            DrawColoredQuadAtCorners(&lbl_802509C8[0x18], 1, rightColor, 0xFC, y, 0x124, y2);
            DrawColoredQuadOffset(&lbl_802509C8[0x19], 1, rightColor, 0x124, y);
            DrawColoredQuadAtCorners(&lbl_802509C8[0x18], 1, rightColor, 0x1B4, y, 0x1D4, y2);
            DrawColoredQuadOffset(&lbl_802509C8[0x1A], 1, rightColor, 0x1D4, y);
            DrawColoredQuadOffset(&lbl_802509C8[i + 8], 1, rightColor, 0x27, y + 0x17);
            DrawColoredQuadOffset(&lbl_802509C8[columnIds[0] + 0x1B], 1, rightColor, 0x54, y + 0x11);
            DrawColoredQuadOffset(&lbl_802509C8[columnIds[1] + 0x1B], 1, rightColor, 0x54, y + 0x27);
            DrawColoredQuadOffset(&lbl_802509C8[columnIds[2] + 0x1B], 1, rightColor, 0x108, y + 0x11);
            DrawColoredQuadOffset(&lbl_802509C8[columnIds[3] + 0x1B], 1, rightColor, 0x108, y + 0x27);
            DrawColoredQuadOffset(&lbl_802509C8[columnIds[4] + 0x1B], 1, rightColor, 0x1BC, y + 0x11);
            DrawColoredQuadOffset(&lbl_802509C8[columnIds[5] + 0x1B], 1, rightColor, 0x1BC, y + 0x27);

            y += 0x50;
            columnIds += 6;
        }
    }

    renderSlot = g_actorTable[7];
    icon = GetRenderSlotIcon(renderSlot);
    EnableBlendingB();
    BindTextTexture(icon->firstPrimitive.textureId);
    SetTevPresetA(1);

    for (i = 0; i < state->pickedCount[playerIndex]; i++) {
        s32 idx = playerIndex * 5 + i;

        DrawColoredQuadOffset(&lbl_802509C8[0x26 + state->pickedItems[playerIndex][i]], 1, panelColor,
                              (s32) state->widgets[idx + 0x59].current, (s32) state->widgets[idx + 0xB1].current);
    }

    renderSlot = g_actorTable[5];
    icon = GetRenderSlotIcon(renderSlot);
    EnableBlendingB();
    BindTextTexture(icon->firstPrimitive.textureId);
    SetTevPresetA(1);
    DrawColoredQuadOffset(&lbl_802509C8[0x16], 1, panelColor,
                          (s32) state->widgets[playerIndex + 13].current, (s32) state->widgets[playerIndex + 17].current);

    {
        Actor *charSlot = g_actorTable[state->characterCursor[playerIndex] / 9 * 4 + 9];

        renderSlot = charSlot;
        icon = GetRenderSlotIcon(renderSlot);
        EnableBlendingB();
        BindTextTexture(icon->firstPrimitive.textureId);
        SetTevPresetA(1);
        DrawColoredQuadAtCorners(&lbl_80250358[0x12 + state->characterCursor[playerIndex]], 1, panelColor, 0x23, 0x13, 0x93, 0x83);
    }

    renderSlot = g_actorTable[0xB];
    icon = GetRenderSlotIcon(renderSlot);
    EnableBlendingB();
    BindTextTexture(icon->firstPrimitive.textureId);
    SetTevPresetA(1);
    DrawColoredQuadAtCorners(&lbl_80250358[0x26 + state->frogCursor[playerIndex]], 1, panelColor, 0x8A, 0x57, 0xB6, 0x83);

    if (state->unk100 < 0xFF) {
        SetFontAtlas(0);
        switch (state->readySubState[playerIndex]) {
        case 0: {
            u8 stockedId = state->stockedCursor[playerIndex];

            if (state->stockedItemCounts[stockedId] != 0) {
                DrawMultilineText(0x41, 0x17F, 0x12, 0x14, 0,
                                          g_activeStockedItemTable[stockedId].desc,
                                          (u8) (s32) (255.0f * (state->tabGlow[4 + playerIndex].value * (1.0f - state->unkFC))) | 0x7D0000 | 0xFC00);
            }
            break;
        }
        case 1: {
            u8 pickedId = state->pickedItems[playerIndex][state->pickedCursor[playerIndex]];

            DrawMultilineText(0x41, 0x17F, 0x12, 0x14, 0,
                                      g_activeStockedItemTable[pickedId].desc,
                                      (u8) (s32) (255.0f * (state->tabGlow[4 + playerIndex].value * (1.0f - state->unkFC))) | 0x7D0000 | 0xFC00);
            break;
        }
        }
    }

    if (state->menuInputLocked != 0) {
        s32 sp8 = (s32) panelColor;

        DrawVsArenaPromptBar(state, 1, &sp8, *(u8 *) ((u8 *) &state->tabGlow[4 + playerIndex] + 4));
    }
}

/**
 * @note Address: 0x800C4910
 * @note Size: 0x394
 * @note Match: 100% (fuzzy)
 *
 * Draws the button prompt bar the VS arena screens show while their menu is
 * locked: a nine-part frame, the two button icons on it and the prompt text,
 * "Select/OK/Return" or, with `itemShop`, "Select/Add-Remove/Done!" (the
 * frame's left icon column then sits a little further left and its last icon
 * is another). Every quad is drawn in `*color`; `textAlpha` is the text's
 * alpha, over a fixed color. The first argument is not read.
 */
void DrawVsArenaPromptBar(void *unused, s32 itemShop, s32 *color, u8 textAlpha) {
    ShapeRecord *icon;

    icon = GetRenderSlotIcon(g_actorTable[8]);
    EnableBlendingB();
    BindTextTexture(icon->firstPrimitive.textureId);
    SetTevPresetA(1);
    DrawColoredQuadOffset(&lbl_80250358[0], 1, *color, 0x96, 0x96);
    DrawColoredQuadAtCorners(&lbl_80250358[1], 1, *color, 0x96, 0xCE, 0xB6, 0x106);
    DrawColoredQuadOffset(&lbl_80250358[2], 1, *color, 0x96, 0x106);
    DrawColoredQuadAtCorners(&lbl_80250358[3], 1, *color, 0xB6, 0x96, 0x1C2, 0xCE);
    DrawColoredQuadAtCorners(&lbl_80250358[4], 1, *color, 0xB6, 0xCE, 0x1C2, 0x106);
    DrawColoredQuadAtCorners(&lbl_80250358[5], 1, *color, 0xB6, 0x106, 0x1C2, 0x126);
    DrawColoredQuadOffset(&lbl_80250358[6], 1, *color, 0x1C2, 0x96);
    DrawColoredQuadAtCorners(&lbl_80250358[7], 1, *color, 0x1C2, 0xCE, 0x1E2, 0x106);
    DrawColoredQuadOffset(&lbl_80250358[8], 1, *color, 0x1C2, 0x106);
    DrawColoredQuadOffset(&lbl_80250358[9], 1, *color, 0x11E, 0x9C);
    DrawColoredQuadOffset(&lbl_80250358[10], 1, *color, 0xF7, 0x9A);
    DrawColoredQuadOffset(&lbl_80250358[10], 1, *color, 0x164, 0x9A);
    DrawColoredQuadOffset(&lbl_80250358[11], 1, *color, 0xE0, 0xA1);
    DrawColoredQuadOffset(&lbl_80250358[11], 1, *color, 0x181, 0xA1);
    if (itemShop != 0) {
        DrawColoredQuadOffset(&lbl_80250358[12], 1, *color, 0xB9, 0xC9);
        DrawColoredQuadOffset(&lbl_80250358[13], 1, *color, 0xB9, 0xE1);
        DrawColoredQuadOffset(&lbl_80250358[16], 1, *color, 0xB5, 0xF9);
    } else {
        DrawColoredQuadOffset(&lbl_80250358[12], 1, *color, 0xCB, 0xC9);
        DrawColoredQuadOffset(&lbl_80250358[13], 1, *color, 0xCB, 0xE1);
        DrawColoredQuadOffset(&lbl_80250358[14], 1, *color, 0xCB, 0xF9);
    }
    SetFontAtlas(0);
    if (itemShop != 0) {
        DrawMultilineText(0xE5, 0xCB, 0x12, 0x18, 1, g_activeVsSetupStringTable->selectAddRemoveDonePrompt, textAlpha | 0x1E610000 | 0x7300);
        return;
    }
    DrawMultilineText(0xF7, 0xCB, 0x12, 0x18, 1, g_activeVsSetupStringTable->selectOkReturnPrompt, textAlpha | 0x1E610000 | 0x7300);
}

/**
 * @note Address: 0x800C4CA4
 * @note Size: 0x1A4
 * @note Match: 72.9% (fuzzy)
 *
 * GAME_STATE_VS_ARENA (20)'s real exit handler - see game/GameStates.c's
 * own dispatch table. If the VsArenaSetupState's own +0x42 byte is
 * zero, skips straight to the teardown below. Otherwise, for each of 4
 * holes (i = 0..3), copies real per-hole VS-Arena play-state fields
 * into g_levelTransitionParams' own stride-0x24 per-player record array
 * (base +4+i*0x24) - the results screen's input data - AND,
 * duplicating the SAME "only the last iteration survives" overwrite
 * pattern game/ExitVsSetupState.c already established, into
 * g_currentSaveSlot's own real "recently used key cache" (+6/+7/+8) and
 * the first 5 bytes of its "Shop item-collection counters" (+0x19-0x1d,
 * see include/game/SaveSlotState.h). None of the source-side
 * VsArenaSetupState field offsets used here (+0x65..0x80) have been
 * independently confirmed/named by the sibling VS-Arena functions yet -
 * kept as raw offset casts rather than guessed field names. Also writes
 * g_levelTransitionParams[0] (2 or 4, keyed by state's own +0x65 byte)
 * and g_levelTransitionParams[2] (state's own +0x66 byte, +1) once,
 * before the per-hole loop.
 *
 * Finishes with ClearPadSlotFlags(0x1f), ResetScene,
 * Z_Free(state), state = NULL - the same teardown shape as the 5
 * sibling state-exit handlers landed earlier this session, though this
 * one clears ALL pad slots (mask 0x1f) rather than just slot 1.
 *
 * NonMatching, honest first-cut only - 94/116 real word diffs (elfutil.py
 * diff_symbol), NOT close to matching yet. Every real value/field-offset
 * read and every destination write is confirmed present and correctly
 * sourced via direct disasm cross-check (no logic/field-offset bugs
 * found), but retail's real per-hole write-interleaving order and
 * register reuse pattern differ substantially from this straightforward
 * transcription - retail appears to read each hole's own "outcome" byte
 * (+0x78) ONCE and reuse it across all 5 threshold comparisons via a
 * widening cmplwi chain on one register, and interleaves the
 * g_levelTransitionParams vs g_currentSaveSlot writes in a different
 * relative order than this file's own per-threshold pairing. Not
 * restructured further this pass - a genuine future target, likely
 * needing either m2c assistance or a scoped permuter run once the
 * simpler write-ordering hypothesis is worked out by hand.
 */
void ExitVsArenaState(void) {
    void *state = g_vsArenaSetupState;
    u8 *slot = (u8 *) g_currentSaveSlot;

    if (*(u8 *) ((u8 *) state + 0x42) != 0) {
        s32 i;
        u8 reasonByte = (*(u8 *) ((u8 *) state + 0x65) != 0) ? 4 : 2;

        g_levelTransitionParams.exitReason = reasonByte;
        g_levelTransitionParams.playerCount = *(u8 *) ((u8 *) state + 0x66) + 1;

        for (i = 0; i < 4; i++) {
            u8 *dest = (u8 *) g_levelTransitionParams.players + i * 0x24;
            u8 *holeInfo = (u8 *) state + i;
            u8 *perHoleExtra = (u8 *) state + i * 5;
            u8 outcome = holeInfo[0x78];
            u8 v;

            v = (outcome < 1) ? 0 : perHoleExtra[0x7c] + 1;
            dest[3] = v;
            slot[0x19] = v;

            v = (outcome < 2) ? 0 : perHoleExtra[0x7d] + 1;
            dest[4] = v;
            slot[0x1a] = v;

            v = (outcome < 3) ? 0 : perHoleExtra[0x7e] + 1;
            dest[5] = v;
            slot[0x1b] = v;

            v = (outcome < 4) ? 0 : perHoleExtra[0x7f] + 1;
            dest[6] = v;
            slot[0x1c] = v;

            v = (outcome < 5) ? 0 : perHoleExtra[0x80] + 1;
            dest[7] = v;
            slot[0x1d] = v;

            dest[0] = holeInfo[0x6c];
            dest[2] = holeInfo[0x70];

            v = holeInfo[0x67];
            dest[8] = (v > 4) ? 0 : v;

            slot[6] = dest[2] + 1;
            slot[7] = 0;
            slot[8] = 0;

            dest[0xa] = holeInfo[0x74];
        }
    }

    ClearPadSlotFlags(0x1f);
    ResetScene(g_scene);
    Z_Free(state);
    g_vsArenaSetupState = NULL;
}

/**
 * @note Address: 0x800C4E48
 * @note Size: 0xBE4
 * @note Match: 65.30% (fuzzy)
 *
 * Real init for GAME_STATE_VS_ARENA (state 20) - allocates the
 * 0xD6C-byte VsArenaSetupState record (Z_Malloc(0xD6C), matching
 * that struct's own confirmed size: 0x11C + 0xC5 widgets * 0x10) and
 * stores it into `g_vsArenaSetupState`, the global UpdateVsArenaSetupState/
 * UpdateVsArenaState/ExitVsArenaState/DrawVsArenaItemShop all
 * operate on (confirmed by this being the only real write site to that
 * global across the whole auto blob).
 *
 * Real logic, in order:
 * 1) Alloc + zero, then seed 6 randomized idle-animation timers
 *    (unk98/unk9C, unkA0[4]) via MTRandomFloat() (confirmed real 0-arg
 *    f32 RNG).
 * 2) availableCharacterMask (0xB4): base 0xF (4 always-available
 *    characters - bits 0-3 are Scooter/Picwick/Sluggy/Pan-Pan, per-user
 *    confirmed via the community wiki's own VS Mode page) OR'd with 15
 *    more g_currentSaveSlot Bottle-Cap-unlock
 *    bit tests (+0x32/+0x33/+0x34/+0x7C) - 20 bits total, matching this
 *    struct's own documented "20 characters" for this mask. `+0x7C` is
 *    the real `unlockMask` s32 field (include/game/SaveSlotState.h) -
 *    CORRECTED: was read as `u8`/`lbz` here (3 sites, also feeding
 *    availableFrogMask below), retail's disasm shows a real `lwz` word
 *    load at all 3 sites; fixed to `*(s32 *)`, now byte-identical at
 *    every one of those load instructions. One more condition (`+0x7C &
 *    0x20`) than the sibling wizard's own +0xB1C mask in
 *    game/InitVsSetupState.c, consistent with this being a
 *    genuinely different, independently-implemented character roster
 *    check.
 * 3) availableFrogMask (0xB8): base 0xF OR'd with 9 more two-bit-OR'd
 *    conditions (including 2 more `+0x7C` bit tests than the sibling
 *    wizard's own +0xB20) - matching this struct's own documented "15
 *    real frog list" (memory kero_frog_roster).
 * 4) FadeUpPicwickOverlay(state+0x104, 1.0f) - a real byte/float pair inside
 *    this struct's own +0x100..+0x11C padding range (same still-
 *    unnamed region game/DrawVsArenaItemShop.c's own +0x100 byte read touches;
 *    not promoted to a named field in this pass either).
 * 5) Bulk-initializes all 0xC5 VsArenaWidget entries to the "already
 *    settled" default (current=target=1.0, rate=0.0, threshold=0.00001)
 *    - MWCC's own `-O4` optimizer already unrolls a plain `for (i=0;
 *    i<0xC5;i++)` loop over this exactly the way retail's disasm shows
 *    (a 16-wide unrolled `mtctr 0xc`/`bdnz` main loop plus a separate
 *    5-entry `mtctr`/`bdnz` remainder tail) with no special source
 *    shape needed - CONFIRMED via elfutil.py diff --full, this whole
 *    64-store unrolled block is now raw-byte-identical to retail. The
 *    real per-field store order inside each unrolled group is `target`
 *    then `current` (not declaration order) - retail's disasm stores
 *    the higher-offset field first at every site in this file that
 *    touches a VsArenaWidget pair.
 * 6) Sets 2 fixed highlight widgets (`widgets[joinedPlayerCount]`/`widgets[joinedPlayerCount+
 *    4]`, where joinedPlayerCount is this struct's own confirmed "number of joined
 *    players" field) to 1.2 - the ASSIGN PLAYERS cursor-highlight scale
 *    for whichever row is currently selected. CORRECTED: the 2nd
 *    widget's index is `joinedPlayerCount+4`, not `joinedPlayerCount+68` - confirmed via raw
 *    retail disasm address arithmetic (the literal store displacement
 *    off the `state+joinedPlayerCount*0x10` base is 0x160/0x15c, i.e. widget slot 4
 *    relative to `joinedPlayerCount`, not slot 68). The old `+68` index pointed at
 *    a real, unrelated widget inside the per-player STOCKED-item grid
 *    range (item 8 below) - a genuine logic bug, not a cosmetic offset.
 * 7) Seeds the 4 ENTRY-row controller-slot highlight widgets (indices
 *    13-16 for x, 17-20 for y) to a shared starting position
 *    (`lbl_80250300[0].x+0x1A`, `.y+0x12`).
 * 8) For each of the 4 player slots: seeds that player's own 17 STOCKED-
 *    item grid widgets (`widgets[player*17+item+0x15]`/`+0x6D`) and 5
 *    picked-item review widgets (`widgets[player*5+slot+0x59]`/`+0xB1`)
 *    from `lbl_80250300`'s own stocked/picked position tables -
 *    confirmed the SAME widget-index formulas game/DrawVsArenaItemShop.c reads
 *    at draw time.
 * 9) Common state-transition housekeeping shared with other Init*State
 *    functions (ResetScene, ResetFontAtlases,
 *    SetDvdReadMode(1), LoadStateScene(g_scene, g_stateAssetTable+0xCC,
 *    0, 0), SetSyncDvdRead()) plus the same shared screen-fade overlay
 *    setup (SetScreenFadeOverlayThresholds/SetScreenFadeOverlayEasingType on g_screenFadeOverlay) already established
 *    by game/LevelState.c/game/ScorecardStateInit.c/game/
 *    InitVsSetupState.c's own identical call shape, here fed from
 *    2 dedicated 4-word .rodata tables (kFadeColorBlackOpaqueVsArena/kFadeColorBlackTransparentVsArena)
 *    instead of one shared table's sub-offsets.
 * 10) Clears g_fadeState's own fade timer and calls
 *     ConfigurePadRepeatState(0x1F, 0xF, 8, 4) - a wider slot mask (0x1F, 5 bits)
 *     than the sibling wizard's own ConfigurePadRepeatState(1, ...) call, consistent
 *     with this screen supporting more simultaneous input sources.
 *
 * NonMatching, 61.06% fuzzy (549/883 instruction mismatches, compiled
 * size 3020 vs retail's real 3044). Every field offset, call signature,
 * and constant was cross-checked against ground-truth disasm and this
 * project's own already-confirmed VsArenaSetupState struct (include/
 * game/UpdateVsArenaSetupState.h). 3 real bugs found and fixed via a
 * byte-level `elfutil.py diff --full` pass: (1) all 3 reads of
 * `saveSlot+0x7C` (the real `unlockMask` s32 field) were `u8`/`lbz`
 * instead of `s32`/`lwz`; (2) every VsArenaWidget pair-store needed
 * `target` written before `current` (not source declaration order) to
 * match retail's real store order - fixed throughout (the bulk
 * 197-entry loop, the 2 highlight widgets, the 4 ENTRY-row widgets);
 * (3) the 2nd highlight widget's real index is `joinedPlayerCount+4`, not
 * `joinedPlayerCount+68` (a genuine logic bug - `+68` pointed at an unrelated
 * widget inside the per-player STOCKED-item grid range), confirmed via
 * raw address arithmetic against retail's disasm. The bulk widget-init
 * loop's "16-wide unrolled mtctr/bdnz + 5-entry remainder tail" shape
 * needs no rewrite - MWCC's `-O4` already produces it from the plain
 * `for (i=0;i<0xC5;i++)` loop; that whole 64-store block is raw-byte-
 * identical to retail. Remaining gap is a register-allocation residual:
 * retail's prologue saves r24-r31 (`stmw r24,-0x20`) - one more
 * callee-saved GPR than this compile's r25-r31 (`stmw r25,-0x1c`) -
 * which shifts every later stack slot/branch-target offset through the
 * rest of the function; not yet root-caused which extra value retail
 * keeps live in that 8th register.
 */
void InitVsArenaState(void) {
    Scene *scene = g_scene;
    void *saveSlot = g_currentSaveSlot;
    VsArenaSetupState *state;
    s32 saveFlags32;
    s32 saveFlags33;
    s32 saveFlags7C;
    AlignedColor4f colorStart;
    AlignedColor4f colorEnd;
    s32 player;
    s32 item;
    s32 i;

    state = Z_Malloc(0xD6C);
    g_vsArenaSetupState = state;
    memset(state, 0, 0xD6C);

    state->unk98 = 20.0f * MTRandomFloat() + 15.0f;
    state->unk9C = 20.0f * MTRandomFloat() + 15.0f;
    state->unkA0[0] = 30.0f * MTRandomFloat() + 10.0f;
    state->unkA0[1] = 30.0f * MTRandomFloat() + 10.0f;
    state->unkA0[2] = 30.0f * MTRandomFloat() + 10.0f;
    state->unkA0[3] = 30.0f * MTRandomFloat() + 10.0f;

    state->availableCharacterMask = 0xF;
    if (*(u8 *) ((u8 *) saveSlot + 0x32) & 0x08) {
        state->availableCharacterMask |= 0x10;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x32) & 0x10) {
        state->availableCharacterMask |= 0x20;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x32) & 0x20) {
        state->availableCharacterMask |= 0x40;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x10) {
        state->availableCharacterMask |= 0x80;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x20) {
        state->availableCharacterMask |= 0x100;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x40) {
        state->availableCharacterMask |= 0x200;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x80) {
        state->availableCharacterMask |= 0x400;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x01) {
        state->availableCharacterMask |= 0x800;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x02) {
        state->availableCharacterMask |= 0x1000;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x04) {
        state->availableCharacterMask |= 0x2000;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x08) {
        state->availableCharacterMask |= 0x4000;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x32) & 0x40) {
        state->availableCharacterMask |= 0x8000;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x32) & 0x80) {
        state->availableCharacterMask |= 0x10000;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x34) & 0x01) {
        state->availableCharacterMask |= 0x20000;
    }
    if (*(s32 *) ((u8 *) saveSlot + 0x7C) & 0x20) {
        state->availableCharacterMask |= 0x40000;
    }

    state->availableFrogMask = 0xF;
    saveFlags32 = *(u8 *) ((u8 *) saveSlot + 0x32);
    if ((saveFlags32 & 0x10) || (saveFlags32 & 0x20)) {
        state->availableFrogMask |= 0x10;
    }
    saveFlags33 = *(u8 *) ((u8 *) saveSlot + 0x33);
    if ((saveFlags33 & 0x10) || (saveFlags33 & 0x20)) {
        state->availableFrogMask |= 0x20;
    }
    saveFlags33 = *(u8 *) ((u8 *) saveSlot + 0x33);
    if ((saveFlags33 & 0x40) || (saveFlags33 & 0x80)) {
        state->availableFrogMask |= 0x40;
    }
    saveFlags33 = *(u8 *) ((u8 *) saveSlot + 0x33);
    if ((saveFlags33 & 0x01) || (saveFlags33 & 0x02)) {
        state->availableFrogMask |= 0x80;
    }
    saveFlags33 = *(u8 *) ((u8 *) saveSlot + 0x33);
    if ((saveFlags33 & 0x04) || (saveFlags33 & 0x08)) {
        state->availableFrogMask |= 0x100;
    }
    saveFlags32 = *(u8 *) ((u8 *) saveSlot + 0x32);
    if ((saveFlags32 & 0x40) || (saveFlags32 & 0x80)) {
        state->availableFrogMask |= 0x200;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x34) & 0x01) {
        state->availableFrogMask |= 0x400;
    }
    saveFlags7C = *(s32 *) ((u8 *) saveSlot + 0x7C);
    if (saveFlags7C & 0x10) {
        state->availableFrogMask |= 0x1000;
    }
    saveFlags7C = *(s32 *) ((u8 *) saveSlot + 0x7C);
    if (saveFlags7C & 0x20) {
        state->availableFrogMask |= 0x2000;
    }

    FadeUpPicwickOverlay((u8 *) state + 0x104, 1.0f);

    for (i = 0; i < 0xC5; i++) {
        state->widgets[i].target = 1.0f;
        state->widgets[i].current = 1.0f;
        state->widgets[i].rate = 0.0f;
        state->widgets[i].threshold = 0.00001f;
    }

    state->widgets[state->joinedPlayerCount].target = 1.2f;
    state->widgets[state->joinedPlayerCount].current = 1.2f;
    state->widgets[state->joinedPlayerCount + 4].target = 1.2f;
    state->widgets[state->joinedPlayerCount + 4].current = 1.2f;

    for (i = 0; i < 4; i++) {
        f32 x = (f32) (lbl_80250300[0].x + 0x1A);
        f32 y = (f32) (lbl_80250300[0].y + 0x12);

        state->widgets[13 + i].target = x;
        state->widgets[13 + i].current = x;
        state->widgets[17 + i].target = y;
        state->widgets[17 + i].current = y;
    }

    for (player = 0; player < 4; player++) {
        s32 stockedBase = player * 0x11;
        s32 pickedBase = player * 5;

        for (item = 0; item < 0x11; item++) {
            f32 x = (f32) lbl_80250300[item].x;
            f32 y = (f32) lbl_80250300[item].y;

            state->widgets[stockedBase + item + 0x15].current = x;
            state->widgets[stockedBase + item + 0x15].target = x;
            state->widgets[stockedBase + item + 0x6D].current = y;
            state->widgets[stockedBase + item + 0x6D].target = y;
        }
        for (item = 0; item < 5; item++) {
            f32 x = (f32) lbl_80250300[0x11 + item].x;
            f32 y = (f32) lbl_80250300[0x11 + item].y;

            state->widgets[pickedBase + item + 0x59].current = x;
            state->widgets[pickedBase + item + 0x59].target = x;
            state->widgets[pickedBase + item + 0xB1].current = y;
            state->widgets[pickedBase + item + 0xB1].target = y;
        }
    }

    ResetScene(scene);
    ResetFontAtlases();
    SetDvdReadMode(1);
    LoadStateScene(scene, &g_stateAssetTable[51], FALSE, NULL);
    SetSyncDvdRead();

    colorStart.c = kFadeColorBlackOpaqueVsArena;
    colorEnd.c = kFadeColorBlackTransparentVsArena;

    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, 1.0f, 0.5f);
    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;
    ConfigurePadRepeatState(0x1F, 0xF, 8, 4);
}
