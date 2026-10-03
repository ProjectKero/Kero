#include <dolphin/types.h>
#include "game/ApproachValue.h"
#include "game/VsSetupWizardState.h"
#include "game/Scene.h"
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuadAtCorners.h"
#include "game/RenderPipelineState.h"
#include "game/Message.h"
#include "game/DrawVsSetupWizard.h"
#include "game/FadeState.h"
#include "game/DrawVsSetupWizardItemTrackPanel.h"


/* Real 640-entry render-slot-handle array, see game/LevelStateUpdateAttractMode.c's
 * own comment ("the SAME 640-entry render-slot-handle array Champion's own
 * code and game/ShopMenuGrid.c already use"). Each element is itself a
 * pointer to some actor/slot record, cast to s32 like every other user of
 * this array in the project. */

/* Shared screen-fade overlay/fade-state pair drawn at the tail of many state
 * draw functions (game/ResultsStateUpdate.c/game/ScorecardStateUpdate.c/
 * game/LevelStateUpdate.c all share this exact idiom - see those files'
 * own comments). */
#include "game/ScreenFadeOverlay.h"
#include "game/DolphinRuntimeState.h"
#include <string.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/PlayUISound.h"
#include "game/UpdateVsSetupWizard.h"
#include "m2c_macros.h"
#include "game/UpdateVsWizardCursorWidgetPos.h"
#include "game/BuildVsPlayerOrder.h"
#include "game/FillVsPickList.h"
#include "game/StickToPhantomDpad.h"
#include "game/fn_80081D48.h"
#include "game/SharedConstants.h"

extern const f32 lbl_8029E4A0; /* defined at the end of the file */
#include "game/LevelTransitionParams.h"
#include <dolphin/pad.h>
#include "game/MTRandom.h"
#include "game/StateAssetTable.h"
#include "game/InitVsSetupState.h"
#include "game/MainLoop.h"
#include "game/DvdReadMode.h"
#include "game/ExitVsSetupState.h"
#include "game/ReleaseObjectPoolNodes.h"
#include "game/ResetScene.h"
#include "doom/z_zone.h"
#include <dolphin/mtx.h>
#include "game/SaveSlotState.h"
#include "game/AmbientSoundChannel.h"
#include "game/BuildRotationMatrices.h"
#include "game/GetTextureCacheSlot.h"
#include "game/InitObjectPoolNodes.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/LoadStateScene.h"
#include "game/SetVec3.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/game.h"
#include "game/LayoutGlyphCells.h"
#include "game/VsSetupStateRodata.h"
#include "game/AlignedMtx44.h"
#include "game/Color4f.h"
#include "game/TickApproachIntegratorWidget.h"
#include "game/MathConstants.h"


/* Real ground-truth-disasm-confirmed sibling of this function, living right
 * after it in the same still-unclaimed auto blob (0x8007E94C, size 0xBF8) -
 * not decompiled here, out of this function's own scope. Its own real
 * signature (a single pointer-shaped arg, same wizard record as this
 * function's own `a`) is confirmed by this function's own call site. */

u8 lbl_8016CF90[92] = {
    0x00, 0x01, 0x02, 0x03, 0x03, 0x04, 0x04, 0x05,
    0x05, 0x06, 0x06, 0x07, 0x07, 0x08, 0x08, 0x09,
    0x09, 0x0A, 0x00, 0x00, 0x01, 0x02, 0x03, 0x05,
    0x05, 0x07, 0x07, 0x09, 0x09, 0x0B, 0x0B, 0x0D,
    0x0D, 0x0F, 0x0F, 0x11, 0x11, 0x00, 0x00, 0x00,
    0x03, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x01,
    0x01, 0x00, 0x00, 0x00, 0x00, 0xE4, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x4C, 0x00, 0xE4,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x4C,
    0x00, 0x98, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};

/* struct { u16 x, y; }[0x59]: field-level shape RECOVERED via a fresh
 * full-.text accessor search - game/GameStates.c's InitVsSetupState
 * (still asm, not yet decompiled to C, but a real symbols.txt name)
 * materializes this object's address into r4 (0x80081af8-0x80081afc), then
 * `mtctr r0` with r0 previously set to `li r0,0x59` (89 - the exact record
 * count) drives a loop that does `lhz r0,0(r4)` / `lhz r0,2(r4)` /
 * `addi r4,r4,4` per iteration (0x80081bec-0x80081c1c): a real 4-byte
 * stride, u16 pair, loop-bound-confirmed array of exactly 89 entries. Both
 * u16s are converted float via the classic 0x4330_0000-bias int-to-double
 * trick and written into a destination rect's fields - a real (x,y) grid
 * position table. The raw values confirm this reading: two back-to-back
 * 5-column x 4-row grids (x steps of 0x66=102 across 5 columns, y steps of
 * 0x2B=43 across 4 rows for the first 80; x steps of 0x3D=61 across 5
 * columns, constant y=0x80=128 for the next 20), plus one trailing entry -
 * a real VS-setup slot-position layout grid. */
struct {
    u16 x, y;
} lbl_8016CFEC[0x59] = {
    { 0x006B, 0x00D0 }, { 0x00D1, 0x00D0 }, { 0x0137, 0x00D0 }, { 0x019D, 0x00D0 },
    { 0x0203, 0x00D0 }, { 0x006B, 0x00FB }, { 0x00D1, 0x00FB }, { 0x0137, 0x00FB },
    { 0x019D, 0x00FB }, { 0x0203, 0x00FB }, { 0x006B, 0x0126 }, { 0x00D1, 0x0126 },
    { 0x0137, 0x0126 }, { 0x019D, 0x0126 }, { 0x0203, 0x0126 }, { 0x006B, 0x0151 },
    { 0x00D1, 0x0151 }, { 0x006B, 0x00D0 }, { 0x00D1, 0x00D0 }, { 0x0137, 0x00D0 },
    { 0x019D, 0x00D0 }, { 0x0203, 0x00D0 }, { 0x006B, 0x00FB }, { 0x00D1, 0x00FB },
    { 0x0137, 0x00FB }, { 0x019D, 0x00FB }, { 0x0203, 0x00FB }, { 0x006B, 0x0126 },
    { 0x00D1, 0x0126 }, { 0x0137, 0x0126 }, { 0x019D, 0x0126 }, { 0x0203, 0x0126 },
    { 0x006B, 0x0151 }, { 0x00D1, 0x0151 }, { 0x006B, 0x00D0 }, { 0x00D1, 0x00D0 },
    { 0x0137, 0x00D0 }, { 0x019D, 0x00D0 }, { 0x0203, 0x00D0 }, { 0x006B, 0x00FB },
    { 0x00D1, 0x00FB }, { 0x0137, 0x00FB }, { 0x019D, 0x00FB }, { 0x0203, 0x00FB },
    { 0x006B, 0x0126 }, { 0x00D1, 0x0126 }, { 0x0137, 0x0126 }, { 0x019D, 0x0126 },
    { 0x0203, 0x0126 }, { 0x006B, 0x0151 }, { 0x00D1, 0x0151 }, { 0x006B, 0x00D0 },
    { 0x00D1, 0x00D0 }, { 0x0137, 0x00D0 }, { 0x019D, 0x00D0 }, { 0x0203, 0x00D0 },
    { 0x006B, 0x00FB }, { 0x00D1, 0x00FB }, { 0x0137, 0x00FB }, { 0x019D, 0x00FB },
    { 0x0203, 0x00FB }, { 0x006B, 0x0126 }, { 0x00D1, 0x0126 }, { 0x0137, 0x0126 },
    { 0x019D, 0x0126 }, { 0x0203, 0x0126 }, { 0x006B, 0x0151 }, { 0x00D1, 0x0151 },
    { 0x0130, 0x0080 }, { 0x016D, 0x0080 }, { 0x01AA, 0x0080 }, { 0x01E7, 0x0080 },
    { 0x0224, 0x0080 }, { 0x0130, 0x0080 }, { 0x016D, 0x0080 }, { 0x01AA, 0x0080 },
    { 0x01E7, 0x0080 }, { 0x0224, 0x0080 }, { 0x0130, 0x0080 }, { 0x016D, 0x0080 },
    { 0x01AA, 0x0080 }, { 0x01E7, 0x0080 }, { 0x0224, 0x0080 }, { 0x0130, 0x0080 },
    { 0x016D, 0x0080 }, { 0x01AA, 0x0080 }, { 0x01E7, 0x0080 }, { 0x0224, 0x0080 },
    { 0x0226, 0x00FB },
};

TexturedRect lbl_8016D150[81] = {
    { 0, 0, 128, 64, 11904, 4096, 13952, 5120 },
    { 0, 0, 320, 56, 2432, 1280, 7552, 2176 },
    { 0, 0, 184, 48, 8192, 2944, 11136, 3712 },
    { 0, 0, 216, 48, 8192, 3712, 11648, 4480 },
    { 0, 0, 176, 48, 2432, 2944, 5248, 3712 },
    { 0, 0, 208, 48, 2432, 3712, 5760, 4480 },
    { 0, 0, 16, 16, 8704, 1664, 8960, 1920 },
    { 0, 0, 16, 32, 8704, 1152, 8960, 1664 },
    { 0, 0, 32, 32, 8960, 1152, 9472, 1664 },
    { 0, 0, 32, 16, 8960, 1664, 9472, 1920 },
    { 0, 0, 32, 32, 8960, 1920, 9472, 2432 },
    { 0, 0, 16, 32, 8704, 1920, 8960, 2432 },
    { 0, 0, 32, 32, 8192, 1920, 8704, 2432 },
    { 0, 0, 32, 16, 8192, 1664, 8704, 1920 },
    { 0, 0, 32, 32, 8192, 1152, 8704, 1664 },
    { 0, 0, 176, 48, 9472, 1152, 12288, 1920 },
    { 0, 0, 208, 48, 9472, 1920, 12800, 2688 },
    { 0, 0, 200, 48, 2432, 2176, 5632, 2944 },
    { 0, 0, 112, 32, 2432, 4480, 4224, 4992 },
    { 0, 0, 112, 32, 4224, 4480, 6016, 4992 },
    { 0, 0, 112, 32, 2432, 4992, 4224, 5504 },
    { 0, 0, 112, 32, 4224, 4992, 6016, 5504 },
    { 0, 0, 40, 48, 5632, 2176, 6272, 2944 },
    { 0, 0, 40, 48, 6272, 2176, 6912, 2944 },
    { 0, 0, 40, 48, 6912, 2176, 7552, 2944 },
    { 0, 0, 40, 48, 7552, 2176, 8192, 2944 },
    { 0, 0, 96, 80, 12416, 2688, 13952, 3968 },
    { 0, 0, 88, 72, 8192, 0, 9600, 1152 },
    { 0, 0, 88, 72, 9600, 0, 11008, 1152 },
    { 0, 0, 88, 72, 11008, 0, 12416, 1152 },
    { 0, 0, 88, 72, 12416, 0, 13824, 1152 },
    { 0, 0, 88, 72, 13824, 0, 15232, 1152 },
    { 0, 0, 400, 40, 0, 0, 6400, 640 },
    { 0, 0, 56, 40, 6400, 0, 7296, 640 },
    { 0, 0, 56, 40, 7296, 0, 8192, 640 },
    { 0, 0, 56, 40, 6016, 4992, 6912, 5632 },
    { 0, 0, 56, 40, 6912, 4992, 7808, 5632 },
    { 0, 0, 96, 80, 12416, 2688, 13952, 3968 },
    { 0, 0, 40, 24, 7552, 640, 8192, 1024 },
    { 0, 0, 40, 24, 7552, 1024, 8192, 1408 },
    { 0, 0, 472, 40, 0, 640, 7552, 1280 },
    { 0, 0, 152, 272, 13952, 1152, 16384, 5504 },
    { 0, 0, 152, 272, 0, 1280, 2432, 5632 },
    { 0, 0, 64, 64, 6016, 2944, 7040, 3968 },
    { 0, 0, 64, 64, 7040, 2944, 8064, 3968 },
    { 0, 0, 64, 64, 6016, 3968, 7040, 4992 },
    { 0, 0, 64, 64, 7040, 3968, 8064, 4992 },
    { 0, 0, 80, 64, 11136, 2688, 12416, 3712 },
    { 0, 0, 304, 32, 9344, 7040, 14208, 7552 },
    { 0, 0, 384, 88, 9344, 5632, 15488, 7040 },
    { 0, 0, 584, 248, 0, 5632, 9344, 9600 },
    { 0, 0, 584, 64, 0, 8960, 9344, 9984 },
    { 0, 0, 200, 32, 9344, 7552, 12544, 8064 },
    { 0, 0, 12, 20, 9344, 8192, 9536, 8512 },
    { 0, 0, 12, 20, 9600, 8192, 9792, 8512 },
    { 0, 0, 12, 20, 9856, 8192, 10048, 8512 },
    { 0, 0, 12, 20, 10112, 8192, 10304, 8512 },
    { 0, 0, 12, 20, 10368, 8192, 10560, 8512 },
    { 0, 0, 12, 20, 10624, 8192, 10816, 8512 },
    { 0, 0, 12, 20, 10880, 8192, 11072, 8512 },
    { 0, 0, 12, 20, 11136, 8192, 11328, 8512 },
    { 0, 0, 12, 20, 11392, 8192, 11584, 8512 },
    { 0, 0, 12, 20, 11648, 8192, 11840, 8512 },
    { 0, 0, 160, 160, 0, 0, 2560, 2560 },
    { 0, 0, 160, 160, 2560, 0, 5120, 2560 },
    { 0, 0, 160, 160, 5120, 0, 7680, 2560 },
    { 0, 0, 160, 160, 7680, 0, 10240, 2560 },
    { 0, 0, 160, 160, 10240, 0, 12800, 2560 },
    { 0, 0, 160, 160, 12800, 0, 15360, 2560 },
    { 0, 0, 160, 160, 0, 2560, 2560, 5120 },
    { 0, 0, 160, 160, 2560, 2560, 5120, 5120 },
    { 0, 0, 160, 160, 5120, 2560, 7680, 5120 },
    { 0, 0, 160, 160, 7680, 2560, 10240, 5120 },
    { 0, 0, 160, 160, 10240, 2560, 12800, 5120 },
    { 0, 0, 160, 160, 12800, 2560, 15360, 5120 },
    { 0, 0, 160, 160, 0, 5120, 2560, 7680 },
    { 0, 0, 160, 160, 2560, 5120, 5120, 7680 },
    { 0, 0, 160, 160, 5120, 5120, 7680, 7680 },
    { 0, 0, 160, 160, 7680, 5120, 10240, 7680 },
    { 0, 0, 160, 160, 10240, 5120, 12800, 7680 },
    { 0, 0, 160, 160, 12800, 5120, 15360, 7680 },
};

/* Binds the texture of render slot `slotIndex`'s shape (its first
 * primitive's) - `slotIndex` here is always a literal small constant (4 or
 * 6) into g_actorTable's 640-entry array, real per-index meaning
 * not confirmed. */
static void BindSlotMessageTexture(s32 slotIndex) {
    Actor *slot = g_actorTable[slotIndex];
    u16 idx = slot->param2;
    ShapeRecord *shape = g_scene->shapeTable->entries[idx].shape;

    BindTextTexture(shape->firstPrimitive.textureId);
}

/**
 * @note Address: 0x8007D718
 * @note Size: 0x1234
 * @note Match: 84.17% (fuzzy)
 *
 * The real "drawing half" of GAME_STATE_VS_SETUP's wizard - see
 * game/VsSetupState.c's own top comment for the full trace confirming this,
 * and include/game/UpdateVsSetupWizard.h for the sibling "update half"
 * whose own struct this function shares (same `a` value, forwarded by
 * game/VsSetupState.c's UpdateVsSetupState with the PRE-update state
 * id, though this function's own body never actually reads that state id
 * argument - dead-code-only, confirmed via disasm. Kept as a parameter only
 * to match the real ABI/call site).
 *
 * Unlike a simple per-state switch, this function independently gates each
 * of its ~8 screen panels behind its own fade-in/crossfade-transition timer
 * float, all read off the same shared wizard record (`a`, still untyped
 * pending a future full decompile of UpdateVsSetupWizard itself - see
 * that function's own header comment): +0x984 (a repeating 9x6 tiled
 * background grid, phase-scrolled by a per-frame byte at +0xB18 - same
 * shape as game/DrawTiledScrollBackground.c), +0x994 (the "VS SETTINGS"
 * ruleset picker's own 4-way hole-count choice UI, switched on the 2nd
 * counter at +0x34 documented in UpdateVsSetupWizard.h), +0x9A4
 * (defers entirely to the sibling DrawVsSetupWizardItemTrackPanel, out of this function's own
 * scope), +0x9B4 (the ASSIGN PLAYERS screen's 4 per-player join icons, plus
 * a real-but-observably-dead trailing count loop over +0xB19/+0x34 - kept
 * verbatim from disasm despite having no visible effect), and +0x9C4/
 * +0x9D4/+0x9E4/+0x9F4 (4 near-identical GET READY item-shop panels, one
 * per player slot, each drawing up to 0x11 (17) owned-item icons from a
 * per-slot id array at +0x48 positioned via the shared lbl_8016CFEC grid -
 * 17 matching VsArenaSetupState's own sibling `stockedItemCounts[0x11]`).
 * Ends with the same shared ScreenFadeOverlay setup/draw tail idiom already
 * confirmed in game/ResultsStateUpdate.c and others.
 *
 * NonMatching, 59.3% fuzzy - honest partial landing given this function's
 * size (0x1234 bytes, ~1165 instructions) and the amount of still-unnamed
 * wizard-record state it touches; real control flow/call targets fully
 * confirmed via disasm (BindTextTexture's real single-arg signature and
 * DrawQuadAtCorners/fn_800A4FA8's real 6-arg signature, and DrawQuadOffsetXY's
 * real 4-arg signature, all needed fixing from m2c's own raw output, which
 * mis-rendered extra live-but-unused register args on each - same known
 * class of m2c bug already documented in game/LevelStateUpdateAttractMode.c's
 * own comment). Compiled size (0x1244) lands within 16 bytes of retail's real
 * 0x1234 once the 4 GET READY panels are written fully unrolled (confirmed
 * via disasm to be straight-line, not a compiled loop) rather than as a
 * shared loop/helper.
 *
 * REAL BUG found and fixed 2026-09-10 (the "not a logic gap" claim above
 * had never actually been rawdiff-verified): every one of this
 * function's 9 per-panel fade/crossfade gates was written as `value >
 * 640.0f && value < -640.0f`. `640.0f` is 640.0f and
 * `-640.0f` is -640.0f (confirmed via a raw `.sdata2` byte read off
 * `orig/GKREB2/sys/main.dol`) - meaning that condition as written can
 * NEVER be true (nothing is both `> 640` and `< -640`), while retail's
 * own disasm shows the opposite comparison directions at all 9 sites
 * (`bge`/`ble` pattern, not `ble`/`bge`) - the real, sane condition is
 * `value < 640.0f && value > -640.0f`, i.e. "inside
 * [-640, 640]", a normal screen-space bounds check. Fixed all 9
 * occurrences (swap `>`/`<`, same operand order). Confirmed via fresh
 * rawdiff: every one of the 9 gate branches' own `bge`/`ble` pair now
 * matches retail byte-for-byte. Barely moved fuzzy_match_percent
 * (59.30% -> 59.38%) because a large, separate, genuine register-
 * allocation/stack-frame-size gap dominates the diff count (retail
 * keeps far more registers - f23-f31/r19-r31 - resident across panels
 * than this compile does, the same accepted residual class documented
 * throughout this project's register-tiebreak playbook) - but this was
 * a real, confirmed dead-code/inverted-logic bug independent of that
 * gap, not just a tie-break, and is now fixed regardless of its small
 * effect on the byte-diff count.
 */
void DrawVsSetupWizard(VsSetupWizard *wizard) {
    s32 col, row;

    ResetRenderState();
    SetTextRenderState();
    BindSlotMessageTexture(4);

    /* Repeating 9x6 tiled background grid, phase-scrolled by +0xB18. */
    for (col = 0; col < 9; col++) {
        s32 scrollByte = wizard->frameCount;
        s32 lo6 = scrollByte & 0x3f;
        s32 lo7 = scrollByte & 0x7f;

        for (row = 0; row < 6; row++) {
            DrawQuadAtCorners(&lbl_8016D150[0], 1,
                               lo7 + ((row - 1) << 7), (col << 6) - lo6,
                               lo7 + (row << 7), ((col + 1) << 6) - lo6);
        }
    }

    /* "VS SETTINGS" ruleset picker: hole-count choice (4-way). */
    if (wizard->panelX[0].current < 640.0f && wizard->panelX[0].current > -640.0f) {
        f32 base = wizard->panelX[0].current;

        DrawQuadOffsetXY(&lbl_8016D150[1], 1, (s32) (159.0f + base), 0x45);
        {
            f32 dy = 214.0f + base;
            s32 dx = (s32) (24.0f * wizard->scoringChoices[0].scale.current);

            DrawQuadAtCorners(&lbl_8016D150[2], 1, (s32) dy, 0xb9 - dx,
                               (s32) (dy + (f32) (s32) (184.0f * wizard->scoringChoices[0].scale.current)), dx + 0xb9);
        }
        {
            f32 dy = 215.0f + base;
            s32 dx = (s32) (24.0f * wizard->scoringChoices[1].scale.current);

            DrawQuadAtCorners(&lbl_8016D150[3], 1, (s32) dy, 0xfc - dx,
                               (s32) (dy + (f32) (s32) (216.0f * wizard->scoringChoices[1].scale.current)), dx + 0xfc);
        }
        {
            f32 dy = 217.0f + base;
            s32 dxA = (s32) (24.0f * wizard->scoringChoices[0].scale.current);
            s32 dxB;
            s32 x = (s32) dy;

            DrawQuadAtCorners(&lbl_8016D150[4], 1, x, 0xb5 - dxA,
                               (s32) (dy + (f32) (s32) (176.0f * wizard->scoringChoices[0].scale.current)), dxA + 0xb5);
            dxB = (s32) (24.0f * wizard->scoringChoices[1].scale.current);
            DrawQuadAtCorners(&lbl_8016D150[5], 1, x, 0xf7 - dxB,
                               (s32) (dy + (f32) (s32) (208.0f * wizard->scoringChoices[1].scale.current)), dxB + 0xf7);
        }
        {
            s32 left;
            s32 right;
            s32 mid;
            s32 mid2;

            left = (s32) (128.0f + base);
            right = (s32) (512.0f + base);
            DrawQuadAtCorners(&lbl_8016D150[6], 1, left, 0x150, right, 0x190);
            DrawQuadAtCorners(&lbl_8016D150[7], 1, left, 0x130, right, 0x150);
            mid = (s32) (544.0f + base);
            DrawQuadAtCorners(&lbl_8016D150[8], 1, right, 0x130, mid, 0x150);
            DrawQuadAtCorners(&lbl_8016D150[9], 1, right, 0x150, mid, 0x190);
            DrawQuadAtCorners(&lbl_8016D150[10], 1, right, 0x190, mid, 0x1b0);
            DrawQuadAtCorners(&lbl_8016D150[11], 1, left, 0x190, right, 0x1b0);
            mid2 = (s32) (96.0f + base);
            DrawQuadAtCorners(&lbl_8016D150[12], 1, mid2, 0x190, left, 0x1b0);
            DrawQuadAtCorners(&lbl_8016D150[13], 1, mid2, 0x150, left, 0x190);
            DrawQuadAtCorners(&lbl_8016D150[14], 1, mid2, 0x130, left, 0x150);
        }
    }

    /* "VS SETTINGS" ruleset picker page 2. */
    if (wizard->panelX[1].current < 640.0f && wizard->panelX[1].current > -640.0f) {
        f32 base = wizard->panelX[1].current;
        s32 i;
        u8 counter; /* real but observably-dead loop counter, see below */

        DrawQuadOffsetXY(&lbl_8016D150[0x11], 1, (s32) (231.0f + base), 0x1d);
        DrawQuadAtCorners(&lbl_8016D150[2], 1, (s32) (65.0f + base), 0x11, (s32) (156.0f + (65.0f + base)), 0x39);
        DrawQuadAtCorners(&lbl_8016D150[4], 1, (s32) (65.0f + base), 0x11, (s32) (149.0f + (65.0f + base)), 0x39);
        DrawQuadOffsetXY(&lbl_8016D150[0x12], 1, (s32) (104.0f + base), 0x86);
        DrawQuadOffsetXY(&lbl_8016D150[0x13], 1, (s32) (104.0f + base), 0xd6);
        DrawQuadOffsetXY(&lbl_8016D150[0x14], 1, (s32) (104.0f + base), 0x126);
        DrawQuadOffsetXY(&lbl_8016D150[0x15], 1, (s32) (104.0f + base), 0x176);

        for (i = 0; i < 4; i++) {
            f32 scale = wizard->optionScale[i].current;
            s32 dx = (s32) (20.0f * scale);
            s32 dy = (s32) (24.0f * scale);
            s32 y = 0x94 + i * 0x50;

            DrawQuadAtCorners(&lbl_8016D150[0x16 + i], 1, (s32) ((83.0f + base) - (f32) dx), y - dy,
                               (s32) ((83.0f + base) + (f32) dx), dy + y);
        }

        /* Real but observably-dead: recomputes a caller-garbage local
         * (`counter`, an uninitialized callee-saved register in retail's
         * own compiled code - confirmed via disasm, r29 is never written
         * anywhere earlier in this function) through 4 self-referencing
         * loops. No store ever escapes this block. Reproduced verbatim
         * from ground-truth disasm rather than omitted, since it's real
         * compiled retail behavior (just not an observable one). */
        {
            s32 n;
            s32 i2;

            for (n = 1; n < 5; n++) {
                for (i2 = 0; i2 < (counter >> 1); i2++) {
                    counter = n * 2;
                }
            }
        }
    }

    /* Deferred entirely to the sibling draw function. */
    if (wizard->panelX[2].current < 640.0f && wizard->panelX[2].current > -640.0f) {
        DrawVsSetupWizardItemTrackPanel(wizard);
    }

    /* ASSIGN PLAYERS: 4 per-player join icons. */
    if (wizard->panelX[3].current < 640.0f && wizard->panelX[3].current > -640.0f) {
        f32 base = wizard->panelX[3].current;
        s32 i;

        DrawQuadOffsetXY(&lbl_8016D150[0x28], 1, (s32) (75.0f + base), 0x29);
        for (i = 0; i < wizard->optionCursor + 1; i++) {
            u8 pageChoice = wizard->playerOrder[i];
            f32 panelY;

            switch (i) {
            case 0:
                panelY = 34.0f + base;
                DrawQuadOffsetXY(&lbl_8016D150[0x21], 1,
                                  (s32) (panelY + (f32) *(u16 *) (lbl_8016CF90 + 0x3c + ((pageChoice * 8) & 0x7f8))), 0x67);
                break;
            case 1:
                panelY = 186.0f + base;
                DrawQuadOffsetXY(&lbl_8016D150[0x22], 1,
                                  (s32) (panelY + (f32) *(u16 *) (lbl_8016CF90 + 0x3c + ((pageChoice * 8) & 0x7f8))), 0x67);
                break;
            case 2:
                panelY = 338.0f + base;
                DrawQuadOffsetXY(&lbl_8016D150[0x23], 1,
                                  (s32) (panelY + (f32) *(u16 *) (lbl_8016CF90 + 0x3c + ((pageChoice * 8) & 0x7f8))), 0x67);
                break;
            default:
                panelY = 490.0f + base;
                DrawQuadOffsetXY(&lbl_8016D150[0x24], 1,
                                  (s32) (panelY + (f32) *(u16 *) (lbl_8016CF90 + 0x3c + ((pageChoice * 8) & 0x7f8))), 0x67);
                break;
            }

            {
                f32 rowY = (22.0f + base) + (f32) (i * 0x98);
                u16 slotOff = *(u16 *) (lbl_8016CF90 + 0x3c + (wizard->optionCursor * 8) + i * 2);

                DrawQuadOffsetXY(&lbl_8016D150[0x29], 1, (s32) (rowY + (f32) slotOff), 0x9d);
                rowY = (17.0f + base) + (f32) (i * 0x98);
                DrawQuadOffsetXY(&lbl_8016D150[0x2a], 1, (s32) (rowY + (f32) slotOff), 0x98);
            }

            {
                s32 fixedWidth = ((s32) wizard->playerOrder[i] > 3) ? 0x50 : 0x40;
                f32 panelX = (89.0f + base) + (f32) (i * 0x98) +
                             (f32) *(u16 *) (lbl_8016CF90 + 0x3c + (wizard->optionCursor * 8) + i * 2);

                DrawQuadAtCorners(&lbl_8016D150[0x2b + wizard->playerOrder[i]], 1, (s32) panelX, 0x5a,
                                   (s32) ((f32) (s32) (0.8f * (f32) fixedWidth) + panelX), 0x8d);
            }
        }
    }

    /* GET READY item shop: 4 fully unrolled near-identical panels, one per
     * player slot (confirmed via disasm - NOT a compiled loop, each panel
     * is its own straight-line block, unlike the shared 17-item inner loop
     * each one contains). */
    if (wizard->playerPanelX[0].current < 640.0f && wizard->playerPanelX[0].current > -640.0f) {
        f32 base = wizard->playerPanelX[0].current;
        s32 i;

        DrawQuadOffsetXY(&lbl_8016D150[0x30], 1, (s32) (267.0f + base), 0x31);
        DrawQuadOffsetXY(&lbl_8016D150[0x31], 1, (s32) (231.0f + base), 0x54);
        {
            s32 x = (s32) (29.0f + base);

            DrawQuadOffsetXY(&lbl_8016D150[0x32], 1, x, 0xad);
            DrawQuadOffsetXY(&lbl_8016D150[0x33], 1, x, 0x17f);
        }
        DrawQuadOffsetXY(&lbl_8016D150[0x21], 1, (s32) (154.0f + base), 0x30);
        DrawQuadOffsetXY(&lbl_8016D150[0x34], 1, (s32) (221.0f + base), 0x1a4);

        for (i = 0; i < 0x11; i++) {
            u8 itemId = wizard->itemEnabled[i];

            if (itemId != 0) {
                u16 gx = lbl_8016CFEC[i].x;
                u16 gy = lbl_8016CFEC[i].y;

                DrawQuadOffsetXY(&lbl_8016D150[0x35 + itemId], 1,
                                  (s32) (12.0f + (base + (f32) (gx + 0x20))), gy - 4);
            }
        }
    }
    if (wizard->playerPanelX[1].current < 640.0f && wizard->playerPanelX[1].current > -640.0f) {
        f32 base = wizard->playerPanelX[1].current;
        s32 i;

        DrawQuadOffsetXY(&lbl_8016D150[0x30], 1, (s32) (267.0f + base), 0x31);
        DrawQuadOffsetXY(&lbl_8016D150[0x31], 1, (s32) (231.0f + base), 0x54);
        {
            s32 x = (s32) (29.0f + base);

            DrawQuadOffsetXY(&lbl_8016D150[0x32], 1, x, 0xad);
            DrawQuadOffsetXY(&lbl_8016D150[0x33], 1, x, 0x17f);
        }
        DrawQuadOffsetXY(&lbl_8016D150[0x22], 1, (s32) (154.0f + base), 0x30);
        DrawQuadOffsetXY(&lbl_8016D150[0x34], 1, (s32) (221.0f + base), 0x1a4);

        for (i = 0; i < 0x11; i++) {
            u8 itemId = wizard->itemEnabled[i];

            if (itemId != 0) {
                u16 gx = lbl_8016CFEC[i].x;
                u16 gy = lbl_8016CFEC[i].y;

                DrawQuadOffsetXY(&lbl_8016D150[0x35 + itemId], 1,
                                  (s32) (12.0f + (base + (f32) (gx + 0x20))), gy - 4);
            }
        }
    }
    if (wizard->playerPanelX[2].current < 640.0f && wizard->playerPanelX[2].current > -640.0f) {
        f32 base = wizard->playerPanelX[2].current;
        s32 i;

        DrawQuadOffsetXY(&lbl_8016D150[0x30], 1, (s32) (267.0f + base), 0x31);
        DrawQuadOffsetXY(&lbl_8016D150[0x31], 1, (s32) (231.0f + base), 0x54);
        {
            s32 x = (s32) (29.0f + base);

            DrawQuadOffsetXY(&lbl_8016D150[0x32], 1, x, 0xad);
            DrawQuadOffsetXY(&lbl_8016D150[0x33], 1, x, 0x17f);
        }
        DrawQuadOffsetXY(&lbl_8016D150[0x23], 1, (s32) (154.0f + base), 0x30);
        DrawQuadOffsetXY(&lbl_8016D150[0x34], 1, (s32) (221.0f + base), 0x1a4);

        for (i = 0; i < 0x11; i++) {
            u8 itemId = wizard->itemEnabled[i];

            if (itemId != 0) {
                u16 gx = lbl_8016CFEC[i].x;
                u16 gy = lbl_8016CFEC[i].y;

                DrawQuadOffsetXY(&lbl_8016D150[0x35 + itemId], 1,
                                  (s32) (12.0f + (base + (f32) (gx + 0x20))), gy - 4);
            }
        }
    }
    if (wizard->playerPanelX[3].current < 640.0f && wizard->playerPanelX[3].current > -640.0f) {
        f32 base = wizard->playerPanelX[3].current;
        s32 i;

        DrawQuadOffsetXY(&lbl_8016D150[0x30], 1, (s32) (267.0f + base), 0x31);
        DrawQuadOffsetXY(&lbl_8016D150[0x31], 1, (s32) (231.0f + base), 0x54);
        {
            s32 x = (s32) (29.0f + base);

            DrawQuadOffsetXY(&lbl_8016D150[0x32], 1, x, 0xad);
            DrawQuadOffsetXY(&lbl_8016D150[0x33], 1, x, 0x17f);
        }
        DrawQuadOffsetXY(&lbl_8016D150[0x24], 1, (s32) (154.0f + base), 0x30);
        DrawQuadOffsetXY(&lbl_8016D150[0x34], 1, (s32) (221.0f + base), 0x1a4);

        for (i = 0; i < 0x11; i++) {
            u8 itemId = wizard->itemEnabled[i];

            if (itemId != 0) {
                u16 gx = lbl_8016CFEC[i].x;
                u16 gy = lbl_8016CFEC[i].y;

                DrawQuadOffsetXY(&lbl_8016D150[0x35 + itemId], 1,
                                  (s32) (12.0f + (base + (f32) (gx + 0x20))), gy - 4);
            }
        }
    }

    BindSlotMessageTexture(6);

    /* Real but observably-dead: same "count while <= +0x34" pattern as the
     * +0x994 block's own dead loop above - re-checks +0x9b4 fresh (same
     * field the ASSIGN PLAYERS block above already gated on) and, if still
     * in range, counts using +0xb19 with no store ever escaping the block.
     * Reproduced verbatim from ground-truth disasm. */
    if (wizard->panelX[3].current < 640.0f && wizard->panelX[3].current > -640.0f) {
        u8 counter2 = wizard->setupPlayer;
        s32 ctr = counter2 + 1;
        s32 i2 = 0;

        if ((s32) counter2 >= 0) {
            while (i2 <= (s32) wizard->optionCursor) {
                i2++;
                ctr--;
                if (ctr == 0) {
                    break;
                }
            }
        }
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

/* Real opaque wizard record shared with game/DrawVsSetupWizard.c/
 * game/UpdateVsSetupWizard.c - see that file's own comment ("defers
 * entirely to the sibling DrawVsSetupWizardItemTrackPanel") and extern declaration. */


/**
 * @note Address: 0x8007E94C
 * @note Size: 0xBF8
 * @note Match: 94.45% (fuzzy)
 *
 * Real sibling of game/DrawVsSetupWizard.c's own DrawVsSetupWizard
 * (called there as `DrawVsSetupWizardItemTrackPanel(wizard)`, same wizard record `w` - see that
 * file's own extern comment). Reads `w+0x9A4` as a transition-progress
 * float; if `w+0xB1B` is nonzero, draws 9 fixed atlas rects
 * (`lbl_8016D150[6..0xE]`) at corners built from that progress float plus
 * `128.0f`/`512.0f`/`544.0f`/`96.0f`. Always draws
 * one more offset quad (`lbl_8016D150[0x20]`).
 *
 * Then switches on `w+0x34` (0, 1, 2 or anything else - `w+0x34`/`w+0x35`
 * are the same "item count"/"selected index" pair DrawVsSetupWizard.h
 * documents): each of the 3 cases is real per-case duplicated logic
 * (confirmed via disasm - not a refactor target), differing only in which
 * `lbl_8029E4xx` tuning-constant set it reads. Per case, walks item indices
 * `0..w->0x34` inclusive, drawing an offset quad per item
 * (`lbl_8016D150[0x21+i]`) positioned along a track by the progress float,
 * and - for every item except the one matching `w->0x35` - 2 corner quads
 * (`lbl_8016D150[0x25]` and `lbl_8016D150[0x1B + w->0x3C[i]]`) using a
 * per-item float array at `w+0xAC4` (stride 0x10) to compute a horizontal
 * spread around a shared vertical center (`266.0f`). After the loop,
 * repeats the same pair of corner quads once more for the selected item
 * `w->0x35` itself, then draws 2 final offset quads
 * (`lbl_8016D150[0x26]`/`[0x27]`) whose position folds in `w->0x35`.
 *
 * Confirmed via full ground-truth disasm - real DrawQuadAtCorners (6-arg)/
 * DrawQuadOffsetXY (4-arg) signatures needed fixing from m2c's own raw
 * output, which mis-rendered several leftover-register values as extra
 * call arguments (same known m2c artifact class documented in
 * game/DrawVsSetupWizard.c's own comment), and every `&lbl_8016D150 +
 * N` byte offset converted to its real array index (N / sizeof(TexturedRect)).
 * NonMatching: real field/struct names beyond the confirmed offsets are
 * unconfirmed.
 */
void DrawVsSetupWizardItemTrackPanel(VsSetupWizard *wizard) {
    f32 progress = wizard->panelX[2].current;
    s32 i;

    if (wizard->fieldB1B != 0) {
        s32 x0 = (s32) (128.0f + progress);
        s32 x1 = (s32) (512.0f + progress);
        s32 x2;

        DrawQuadAtCorners(&lbl_8016D150[6], 1, x0, 0x164, x1, 0x1A4);
        DrawQuadAtCorners(&lbl_8016D150[7], 1, x0, 0x144, x1, 0x164);
        x2 = (s32) (544.0f + progress);
        DrawQuadAtCorners(&lbl_8016D150[8], 1, x1, 0x144, x2, 0x164);
        DrawQuadAtCorners(&lbl_8016D150[9], 1, x1, 0x164, x2, 0x1A4);
        DrawQuadAtCorners(&lbl_8016D150[0xA], 1, x1, 0x1A4, x2, 0x1C4);
        DrawQuadAtCorners(&lbl_8016D150[0xB], 1, x0, 0x1A4, x1, 0x1C4);
        x1 = (s32) (96.0f + progress);
        DrawQuadAtCorners(&lbl_8016D150[0xC], 1, x1, 0x1A4, x0, 0x1C4);
        DrawQuadAtCorners(&lbl_8016D150[0xD], 1, x1, 0x164, x0, 0x1A4);
        DrawQuadAtCorners(&lbl_8016D150[0xE], 1, x1, 0x144, x0, 0x164);
    }

    DrawQuadOffsetXY(&lbl_8016D150[0x20], 1, (s32) (120.0f + progress), 0x46);

    switch (wizard->optionCursor) {
    case 1:
        for (i = 0; i <= (s32) wizard->optionCursor; i++) {
            f32 itemProgress = progress + (f32) (i * 0x60);

            DrawQuadOffsetXY(&lbl_8016D150[0x21 + i], 1, (s32) (243.0f + itemProgress), 0xA1);
            if (i != (s32) wizard->slotCursor) {
                f32 spread = wizard->slotScale[i].current;
                f32 center = 274.0f + itemProgress;
                f32 dx = 48.0f * spread;
                f32 dy = 40.0f * spread;

                DrawQuadAtCorners(&lbl_8016D150[0x25], 1, (s32) (center - dx), (s32) (266.0f - dy), (s32) (center + dx), (s32) (266.0f + dy));
                spread = wizard->slotScale[i].current;
                dx = 48.0f * spread;
                dy = 40.0f * spread;
                DrawQuadAtCorners(&lbl_8016D150[0x1B + wizard->playerOrder[i]], 1, (s32) (center - dx), (s32) (266.0f - dy), (s32) (center + dx), (s32) (266.0f + dy));
            }
        }
        {
            u8 sel = wizard->slotCursor;
            f32 spread = wizard->slotScale[sel].current;
            f32 dx = 48.0f * spread;
            f32 dy = 40.0f * spread;
            f32 selProgress = progress + (f32) (sel * 0x60);
            f32 center = 274.0f + selProgress;

            DrawQuadAtCorners(&lbl_8016D150[0x25], 1, (s32) (center - dx), (s32) (266.0f - dy), (s32) (center + dx), (s32) (266.0f + dy));
            spread = wizard->slotScale[sel].current;
            dx = 48.0f * spread;
            dy = 40.0f * spread;
            DrawQuadAtCorners(&lbl_8016D150[0x1B + wizard->playerOrder[sel]], 1, (s32) (center - dx), (s32) (266.0f - dy), (s32) (center + dx), (s32) (266.0f + dy));
            DrawQuadOffsetXY(&lbl_8016D150[0x26], 1, (s32) (250.0f + (progress + (f32) (wizard->slotCursor * 0x60))), 0xC8);
            DrawQuadOffsetXY(&lbl_8016D150[0x27], 1, (s32) (250.0f + (progress + (f32) (wizard->slotCursor * 0x60))), 0x12D);
        }
        return;
    case 2:
        for (i = 0; i <= (s32) wizard->optionCursor; i++) {
            f32 itemProgress = progress + (f32) (i * 0x60);

            DrawQuadOffsetXY(&lbl_8016D150[0x21 + i], 1, (s32) (195.0f + itemProgress), 0xA1);
            if (i != (s32) wizard->slotCursor) {
                f32 spread = wizard->slotScale[i].current;
                f32 center = 226.0f + itemProgress;
                f32 dx = 48.0f * spread;
                f32 dy = 40.0f * spread;

                DrawQuadAtCorners(&lbl_8016D150[0x25], 1, (s32) (center - dx), (s32) (266.0f - dy), (s32) (center + dx), (s32) (266.0f + dy));
                spread = wizard->slotScale[i].current;
                dx = 48.0f * spread;
                dy = 40.0f * spread;
                DrawQuadAtCorners(&lbl_8016D150[0x1B + wizard->playerOrder[i]], 1, (s32) (center - dx), (s32) (266.0f - dy), (s32) (center + dx), (s32) (266.0f + dy));
            }
        }
        {
            u8 sel = wizard->slotCursor;
            f32 spread = wizard->slotScale[sel].current;
            f32 dx = 48.0f * spread;
            f32 dy = 40.0f * spread;
            f32 selProgress = progress + (f32) (sel * 0x60);
            f32 center = 226.0f + selProgress;

            DrawQuadAtCorners(&lbl_8016D150[0x25], 1, (s32) (center - dx), (s32) (266.0f - dy), (s32) (center + dx), (s32) (266.0f + dy));
            spread = wizard->slotScale[sel].current;
            dx = 48.0f * spread;
            dy = 40.0f * spread;
            DrawQuadAtCorners(&lbl_8016D150[0x1B + wizard->playerOrder[sel]], 1, (s32) (center - dx), (s32) (266.0f - dy), (s32) (center + dx), (s32) (266.0f + dy));
            DrawQuadOffsetXY(&lbl_8016D150[0x26], 1, (s32) (202.0f + (progress + (f32) (wizard->slotCursor * 0x60))), 0xC8);
            DrawQuadOffsetXY(&lbl_8016D150[0x27], 1, (s32) (202.0f + (progress + (f32) (wizard->slotCursor * 0x60))), 0x12D);
        }
        return;
    default:
        for (i = 0; i <= (s32) wizard->optionCursor; i++) {
            f32 itemProgress = progress + (f32) (i * 0x60);

            DrawQuadOffsetXY(&lbl_8016D150[0x21 + i], 1, (s32) (147.0f + itemProgress), 0xA1);
            if (i != (s32) wizard->slotCursor) {
                f32 spread = wizard->slotScale[i].current;
                f32 center = 178.0f + itemProgress;
                f32 dx = 48.0f * spread;
                f32 dy = 40.0f * spread;

                DrawQuadAtCorners(&lbl_8016D150[0x25], 1, (s32) (center - dx), (s32) (266.0f - dy), (s32) (center + dx), (s32) (266.0f + dy));
                spread = wizard->slotScale[i].current;
                dx = 48.0f * spread;
                dy = 40.0f * spread;
                DrawQuadAtCorners(&lbl_8016D150[0x1B + wizard->playerOrder[i]], 1, (s32) (center - dx), (s32) (266.0f - dy), (s32) (center + dx), (s32) (266.0f + dy));
            }
        }
        {
            u8 sel = wizard->slotCursor;
            f32 spread = wizard->slotScale[sel].current;
            f32 dx = 48.0f * spread;
            f32 dy = 40.0f * spread;
            f32 selProgress = progress + (f32) (sel * 0x60);
            f32 center = 178.0f + selProgress;

            DrawQuadAtCorners(&lbl_8016D150[0x25], 1, (s32) (center - dx), (s32) (266.0f - dy), (s32) (center + dx), (s32) (266.0f + dy));
            spread = wizard->slotScale[sel].current;
            dx = 48.0f * spread;
            dy = 40.0f * spread;
            DrawQuadAtCorners(&lbl_8016D150[0x1B + wizard->playerOrder[sel]], 1, (s32) (center - dx), (s32) (266.0f - dy), (s32) (center + dx), (s32) (266.0f + dy));
            DrawQuadOffsetXY(&lbl_8016D150[0x26], 1, (s32) (154.0f + (progress + (f32) (wizard->slotCursor * 0x60))), 0xC8);
            DrawQuadOffsetXY(&lbl_8016D150[0x27], 1, (s32) (154.0f + (progress + (f32) (wizard->slotCursor * 0x60))), 0x12D);
        }
        return;
    }
}


/* confirmed real .sdata2 float constants, see build/GKREB2/asm/
 * auto_09_8029C8A0_sdata2.s - fade-in/out timer targets/rates for this
 * function's own panel-transition widget array; exact per-constant meaning
 * (which is target vs rate for which of the 8 panels) not yet resolved into
 * named constants pending a future full-cluster pass over this table. */

/* Real opaque widget-layout blob (u8[0x5C]) shared with this wizard's own
 * "drawing half" - see game/DrawVsSetupWizard.c's own comment for the
 * full description of this table and its 2 neighboring tables. */

/* Still-unclaimed sibling functions living in the same auto blob as this one
 * (0x8007E94C) - real confirmed call-site signatures only, not decompiled
 * here per this project's "don't rabbit-hole into the whole dependency tree"
 * scope. Every arg count below was cross-checked directly against ground-
 * truth disasm register state at each call site (not just m2c's own raw
 * printed args) - m2c mis-attributed extra live-but-unused registers as real
 * call arguments at several sites here, the same known bug class already
 * documented in game/DrawVsSetupWizard.c's own comment for
 * DrawQuadAtCorners/DrawQuadOffsetXY. */
/* per-slot pad-trigger aggregator for one ASSIGN PLAYERS/GET READY controller slot; returns that slot's contribution to the frame's anyInput bits */
/* "VS SETTINGS" ruleset-picker per-frame housekeeping (states 1/2) */
/* clears one g_levelTransitionParams per-player sub-record (state 5, "no controller assigned" case) */
/* seeds a newly-joined player's GET READY item-shop UI (states 5/6 entry) */
/* landed: game/UpdateVsWizardCursorWidgetPos.c */

/**
 * @note Address: 0x8007F544
 * @note Size: 0x1BAC
 * @note Match: 93.42% (fuzzy)
 *
 * Real per-frame update for the entire VS-mode setup flow reached from
 * GAME_STATE_VS_SETUP (state 13) - see include/game/UpdateVsSetupWizard.h
 * for the full trace confirming this and the 6 confirmed sub-states this
 * function's own `w->unk30` state byte drives (ruleset picker, ASSIGN
 * PLAYERS, SELECT A CHARACTER AND FROG, a transition tick, and GET READY's
 * per-player item-shop sub-state machine). Runs `b` (the number of active
 * player slots) fixed 1/60s catch-up ticks per call, same structure as the
 * sibling UpdateVsArenaSetupState's own per-hole re-setup.
 *
 * RELATIONSHIP TO UpdateVsArenaSetupState.c (GAME_STATE_VS_ARENA, 0x800C09CC)
 * RESOLVED 2026-09-05 - NOT duplicate/dead code, they are SEQUENTIAL STAGES
 * of one VS Mode session: this function is the ONE-TIME initial ruleset+
 * setup run reached from the main menu's SELECT MODE screen (state 13),
 * while UpdateVsArenaSetupState is the RECURRING PER-HOLE re-setup reached
 * only via GAME_STATE_HOLE_PREVIEW's own dispatch (state 20). See
 * include/game/UpdateVsSetupWizard.h's own top comment for the full
 * evidence chain (a project-wide scan of every real store to
 * g_nextGameStateIndex, cross-checked with find_bl_callers): this function's
 * own compiled body never stores 19 or 20 into g_nextGameStateIndex (only
 * 14, GAME_STATE_CHARACTER_SELECT), so every real exit from state 13 goes
 * through 14 first; the ONLY store of literal 20 anywhere in the retail
 * binary lives in UpdateHolePreviewLogic (game/
 * UpdateHolePreviewLogic.c), confirming the real forward trigger into
 * GAME_STATE_VS_ARENA is GAME_STATE_HOLE_PREVIEW, not this function.
 *
 * NonMatching, ~76.1% fuzzy - honest partial landing given this function's
 * size (0x1BAC bytes, ~1770 instructions) and the amount of still-unnamed
 * wizard-record state it touches (the true struct type is deliberately not
 * modeled here, same call as the sibling draw half in game/
 * DrawVsSetupWizard.c - see that file's own comment) - every field
 * access below is a raw confirmed byte offset off the wizard record via
 * M2C_FIELD, not yet promoted to named struct fields. Control flow, state
 * transitions, and every helper-function signature are confirmed directly
 * against ground-truth disassembly, including the top-level dispatch's own
 * real 7-entry jumptable_8016D660 (states 0-6, state 0 a no-op fallthrough
 * to the tail) - an explicit `case 0: break;` was needed to make MWCC
 * compile the switch to a real jump table instead of a compare chain,
 * confirmed via diff_symbol.
 *
 * MATCH-QUALITY NOTES (2026-09-06 full re-pass): re-verified via ground-truth
 * `objdiff`/`rawdiff` from scratch (not assuming the earlier light pass had
 * covered everything - it hadn't). Two real, confirmed fixes landed this
 * pass, raw diff count 1748 -> 1724, fuzzy_match_percent 68.53% -> 69.31%:
 *
 * 1) Case 1's `var_r24 & 0x100`, `w->unk33 != 0` branch: retail's real
 *    disasm loads ALL SEVEN distinct .sdata2 float constants referenced in
 *    that block (`1.0f/98/8029E3F4/49C/4A0/4A4/4A8`) into 7 live
 *    registers up front and reuses them across every store in the block
 *    (both the pre- and post-`unk34=1U` halves, and the following
 *    `unk35>unk34` sub-branch) - this translation was reloading each
 *    constant fresh at every use. Fixed by declaring one local `f32` per
 *    distinct constant (`c494`/`c498`/`c3F4`/`c49C`/`c4A0`/`c4A4`/`c4A8`)
 *    at the top of the block and referencing those instead of the bare
 *    externs. This generalizes the earlier single-constant `rate494_498`
 *    finding - the earlier fix only caught 1 of the 7 real repeats.
 *
 * 2) Case 5's GET-READY-transition setup: `g_levelTransitionParams[0]` and
 *    `[2]` were being written in program order (index 0 first) via the
 *    raw global name while `var_r24_2` (a pointer already aliased to the
 *    same address, used by the loop right after) was assigned but unused
 *    for these first 2 writes - MWCC's optimizer noticed the coincidence
 *    and folded the materialize-address-then-store-at-offset-0 sequence
 *    into a `stbu` (store-byte-with-update) retail's own compile does NOT
 *    use. Fixed by writing both through `var_r24_2[]` AND swapping which
 *    index is written first (`[2]` then `[0]`) - this was the specific
 *    combination that avoided the `stbu` fusion opportunity; writing
 *    through `var_r24_2[]` in the ORIGINAL `[0]` then `[2]` order still
 *    triggered it. The two stores now end up in the opposite order from
 *    retail's own (a small residual byte-order-of-loads difference
 *    remains), but this is a strict net improvement (1727 -> 1724 real
 *    diffs) over both the raw-global version and the unswapped var_r24_2
 *    version - kept as the best of the 3 variants tried, not a perfect fix.
 *
 * ADDRESSING-MODE FINDING (root cause of most of the REMAINING ~1724 diffs):
 * the overwhelming majority of remaining differences are NOT logic bugs -
 * they're one recurring instruction-SELECTION tie-break. For a
 * `M2C_FIELD(w, T*, (dynamic_index_expr + COMPILE_TIME_CONST))` field
 * access, retail's real compile computes `dynamic_index_expr + CONST` as
 * ONE combined value in a GPR first, then does an INDEXED load/store
 * (`lbzx`/`stfsx`/`stbx`) with the wizard pointer as the fixed base. This
 * translation's identical-looking M2C_FIELD nesting instead gets associated
 * the other way by MWCC (`base + dynamic_index_expr` first as a pointer,
 * then a D-form load/store with CONST folded into the displacement) -
 * mathematically identical address, different instruction FORM. Confirmed
 * via isolated compile experiments (see this session's scratch tests) that
 * this is genuinely difficult to force via source restructuring alone: a
 * plain intermediate offset-variable does NOT change it; a separate
 * `u8 *arr = w + CONST;` pointer variable DOES flip a float (`stfsx`) case
 * to match retail's addressing form in isolation, but the same trick does
 * NOT reproduce the indexed form for a plain byte load/store in isolation -
 * the effect is real but not a single mechanical rule, and repeating this
 * experiment for every one of the (very many) affected sites in this
 * function was not attempted at full scale this pass given the effort-to-
 * payoff ratio. This is the concrete next lead for a future pass: either a
 * scoped permuter run (this residual is exactly the class of "logic
 * correct, only register/instruction-form choice differs" tie-break the
 * permuter is built for), or systematically retrying the `u8 *arr = base +
 * CONST;` pointer-variable trick site-by-site with report.json verification
 * after each one, the same way the 2 fixes above were found and verified.
 * A `u8`-narrowed local for `var_r21`/`var_r21_2` (to remove an extra
 * `clrlwi` mask before their `(u8)`-cast call-argument use) was also tried
 * and did NOT help (regressed 1724 -> 1725/1727 in every combination
 * tried) - reverted, kept as `s32`.
 *
 * REAL BUG FOUND AND FIXED (2026-09-06, same pass): switch 2 case 2's 5
 * highlight-widget-navigation branches (temp_r0_15/16/18/19/21/22/23/24/25,
 * 11 call sites total) all compared `0.0f != M2C_FIELD(temp_r23,
 * u8 *, offset)` - reading a SINGLE BYTE and implicitly promoting it to
 * float for the comparison, immediately followed by the true store
 * `M2C_FIELD(temp_r23, f32 *, offset) = ...;` at the SAME offset. Ground-
 * truth disasm confirms retail's real comparison loads a genuine 4-byte
 * float there directly (`lfsx`/`fcmpu`, no conversion) - retail has NO
 * `lis r0, 0x4330`-style magic-constant int-to-float conversion sequence
 * this translation's u8-vs-float compare was forcing MWCC to emit. Fixed
 * by changing all 11 comparison casts from `u8 *` to `f32 *` to match the
 * field's real type (already correctly typed `f32 *` in every store right
 * next to it - only the READ for comparison had the wrong cast). This is
 * a genuine correctness bug, not just a byte-match nicety: the buggy
 * version was comparing 1 essentially-arbitrary byte of a widget's real
 * float coordinate against a threshold instead of the coordinate itself.
 * fuzzy_match_percent 69.31% -> 73.73% (raw diff count 1724 -> 1718 - a
 * much bigger fuzzy-score win than raw-diff-count win, since removing the
 * whole magic-constant conversion sequence collapses a large structural
 * difference the fuzzy scorer weighs heavily).
 *
 * SECOND REAL BUG FOUND AND FIXED (2026-09-06, same pass): the GET READY
 * item-shop panel-highlight table (`lbl_8016CF90+0x5C`, a per-index table
 * of 2 u16 fields at +0x110/+0x112 within each 4-byte record, matching the
 * already-correctly-typed sibling table read in switch 1's own loop_167 a
 * few lines above) was read via `M2C_FIELD(..., f32 *, ...)` at 3 call
 * sites (6 individual field reads: switch 2 case 1's 2 branches at what
 * are now `temp_r6_11`/`temp_r7_3`, and switch 2 case 2's `temp_r4_9`) -
 * a direct 4-byte float load instead of the real 2-byte u16 read + integer-
 * to-float conversion retail's disasm actually performs (`lhz`/`lhzx` +
 * `fsubs` against the `lbl_8029E4C0` magic-double constant). Fixed by
 * changing all 6 to `u16 *`, matching the sibling that was already right.
 * Confirmed via disasm: every remaining `lhz`/`lhzx` mismatch in the whole
 * function is now purely the addressing-mode tie-break described above,
 * not a missing/wrong conversion. fuzzy_match_percent 73.73% -> 74.55%
 * (raw diff count actually rose slightly, 1718 -> 1725 - another confirmed
 * case of fuzzy-score and raw-diff-count moving in opposite directions on
 * a genuine correctness fix; kept because the fix is unambiguously correct
 * per ground-truth disasm, not chosen by score).
 *
 * A separate, NOT-yet-fixed relocation-only residual: the `lbl_8029E4C0`
 * magic-double bias constant these int-to-float conversions need is a REAL
 * named `.sdata2` symbol in retail (confirmed present in symbols.txt) but
 * compiles here as an anonymous MWCC pool label (`@458` etc) since nothing
 * in this file's C source explicitly references it by name - it's entirely
 * synthesized by MWCC's own `(f32)(u16_value)` cast implementation, unlike
 * the ordinary named-vs-anonymous pooled-float cases elsewhere in this
 * project (those involve a literal we write in source that can just be
 * swapped for the named extern). Not attempted this pass - a possible
 * future lead is manually hand-rolling the same bit-trick with an explicit
 * `extern const double lbl_8029E4C0;` reference in place of the implicit
 * cast, but this changes the source shape non-trivially for an uncertain,
 * likely small (a handful of relocation-only diffs) payoff.
 *
 * STRUCTURAL FIX (2026-09-06, same pass): case 3's 3 sibling "scan up to
 * `unk34+1` consecutive slots for the first one whose byte != 4, clearing
 * `unk B1B` and stopping if found" loops, plus case 6's plain "scan a
 * range for the first slot < 4" loop, were each translated as a
 * decrementing manual-counter goto-loop (a spare `var_ctr*` local counted
 * down from `field+1` to 0, separate from the real index variable). Ground
 * truth disasm showed retail compiles these as genuine `mtctr`/`bdnz`
 * counted loops - or in this port, plain `cmpw`/`bne`, an entirely
 * different loop-control mechanism. Rewrote all 4 as real C `for` loops
 * (with an explicit `break` for the 3 early-exit ones) indexed directly by
 * the real loop variable and bounded by the real field value, removing
 * the redundant separate counter local entirely - this reproduced retail's
 * exact `mtctr`/`bdnz` shape in all 4 loops (previously plain compare-
 * and-branch in every one). fuzzy_match_percent 74.55% -> 74.76%; a
 * genuine structural/control-flow correctness fix (this is really how
 * retail's source expressed the loop), not chosen for the score alone.
 *
 * THIRD REAL BUG FOUND AND FIXED (2026-09-06, same pass): `g_screenFadeOverlay`/
 * `g_fadeState` (the shared screen-fade overlay/fade-state struct checked at
 * the very end of every per-frame tick) were declared as bare scalar `extern u8`
 * here, but the sibling file `game/DrawVsSetupWizard.c` (which
 * already names and comments them the same way) declares them correctly
 * as `u8 g_screenFadeOverlay[0xA0]`/`u8 g_fadeState[0x40]` - confirmed against
 * `symbols.txt` (`size:0xA0`/`size:0x40`). Harmless for THIS file's own
 * runtime behavior (only byte 0 is ever read here), but a real type-
 * declaration bug per this project's extern-correctness convention, and
 * the actual root cause of a real codegen difference: a bare scalar u8
 * global is small enough for MWCC's compact `li rD, sym@sda21` small-data
 * addressing, while a 0x40/0xA0-byte array is not, so retail's real
 * disasm takes their address via a full `lis`+`addi` pair, not sda21 -
 * fixed by correcting both extern declarations to the real array size.
 * Combined with hoisting `lbl_8016CF90`'s own repeated base pointer into
 * one local `cf90` used throughout (matching retail's own persistent-
 * register reuse of it, visible directly in the prologue - a case of the
 * documented "hoist a function's own repeated base-address computation"
 * exception, not the usual "don't cache a field" rule) - together these
 * make the ENTIRE prologue's 4 address materializations (`lbl_8016CF90`,
 * `g_levelTransitionParams`, `g_screenFadeOverlay`, `g_fadeState`) match retail
 * instruction-for-instruction, closing what had been the single biggest
 * remaining structural gap in the whole function. fuzzy_match_percent
 * 74.76% -> 76.07%. (Tried also hoisting `g_levelTransitionParams` and/or
 * `g_screenFadeOverlay`/`g_fadeState` into their own named locals the same way -
 * every combination of that on top of the size fix REGRESSED relative to
 * hoisting `cf90` alone; the register scheduler's independent-instruction
 * reordering doesn't respond to source declaration order the way a
 * dependency chain would, so more hoisting is not automatically better.)
 */
void UpdateVsSetupWizard(VsSetupWizard *wizard, s32 b) {
    u8 *w = (u8 *) wizard;
    u8 *cf90 = lbl_8016CF90;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    s32 temp_r0_12;
    s32 temp_r0_13;
    s32 temp_r0_15;
    s32 temp_r0_16;
    s32 temp_r0_18;
    s32 temp_r0_19;
    s32 temp_r0_21;
    s32 temp_r0_22;
    s32 temp_r0_23;
    s32 temp_r0_24;
    s32 temp_r0_25;
    u8 *temp_r0_9;
    u8 *temp_r23;
    s32 temp_r24;
    u8 *temp_r10;
    s32 temp_r10_2;
    u8 *temp_r10_3;
    s32 temp_r24_2;
    s32 temp_r3;
    s32 temp_r5_6;
    s32 temp_r6_9;
    s32 var_r20;
    s32 var_r20_2;
    s32 var_r21;
    s32 var_r21_2;
    ApproachValue *var_r21_3;
    ApproachValue *var_r21_4;
    s32 var_r22;
    s32 var_r23_2;
    s32 var_r24;
    s32 var_r31;
    s32 var_r4;
    s32 var_r4_2;
    s32 var_r4_3;
    s32 var_r5;
    s32 var_r6;
    u16 temp_r0_10;
    u8 *var_r24_2;
    u8 temp_r0;
    u8 temp_r0_14;
    u8 temp_r0_17;
    u8 temp_r0_20;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_6;
    u8 temp_r0_7;
    u8 temp_r0_8;
    u8 temp_r11;
    u8 temp_r3_10;
    u8 temp_r3_11;
    u8 temp_r3_12;
    u8 temp_r3_13;
    u8 temp_r3_14;
    u8 temp_r3_16;
    u8 temp_r3_17;
    u8 temp_r3_18;
    u8 temp_r3_19;
    u8 temp_r3_20;
    u8 temp_r3_21;
    u8 temp_r3_2;
    u8 temp_r3_3;
    u8 temp_r3_4;
    u8 temp_r3_5;
    u8 temp_r3_6;
    u8 temp_r3_7;
    u8 temp_r3_8;
    u8 temp_r3_9;
    u8 temp_r4;
    u8 temp_r4_11;
    u8 temp_r4_2;
    u8 temp_r4_3;
    u8 temp_r4_7;
    u8 temp_r4_8;
    u8 temp_r5_9;
    u8 temp_r6_3;
    u8 temp_r6_4;
    u8 temp_r6_5;
    u8 temp_r6_6;
    u8 temp_r6_7;
    u8 temp_r6_8;
    u8 temp_r7;
    u8 var_r0;
    u8 var_r23;
    u8 var_r4_4;
    u8 var_r4_5;
    u8 *temp_r4_5;
    u8 *temp_r4_9;
    u8 *temp_r5;
    u8 *temp_r5_10;
    u8 *temp_r5_2;
    u8 *temp_r5_7;
    u8 *temp_r5_8;
    u8 *temp_r6_10;
    u8 *temp_r6_11;
    u8 *temp_r6_12;
    u8 *temp_r7_2;
    u8 *temp_r7_3;
    u8 *var_r3;
    u8 *var_r9;

    var_r31 = 0;
loop_243:
    if (var_r31 < b) {
        if (var_r31 > 0) {
            wizard->pads[0] = UpdatePadSystem(0);
        } else {
            wizard->pads[0] = (PadSlot *) g_padStatus;
        }
        wizard->pads[1] = UpdatePadSystem(1);
        wizard->pads[2] = UpdatePadSystem(2);
        wizard->pads[3] = UpdatePadSystem(3);
        temp_r0 = wizard->phase;
        if (temp_r0 == 6) {
            temp_r4 = wizard->playerOrder[wizard->activePlayer];
            temp_r5 = (u8 *) wizard->pads[temp_r4];
            temp_r24 = M2C_FIELD(temp_r5, s32 *, 8);
            var_r24 = temp_r24 | StickToPhantomDpad(wizard, temp_r4);
        } else if ((temp_r0 == 4) && (temp_r4_2 = wizard->playerOrder[wizard->setupPlayer], ((temp_r4_2 < 4U) != 0))) {
            temp_r5_2 = (u8 *) wizard->pads[temp_r4_2];
            temp_r24_2 = M2C_FIELD(temp_r5_2, s32 *, 8);
            var_r24 = temp_r24_2 | StickToPhantomDpad(wizard, temp_r4_2);
        } else {
            var_r23 = 0;
            var_r24 = wizard->pads[3]->trg | (wizard->pads[2]->trg | (wizard->pads[0]->trg | wizard->pads[1]->trg));
            do {
                temp_r3 = StickToPhantomDpad(wizard, var_r23);
                var_r23 += 1;
                var_r24 |= temp_r3;
            } while ((s32) var_r23 < 4);
        }
        wizard->frameCount = (u8) (wizard->frameCount + 1);
        wizard->fieldB1A = (u8) (wizard->fieldB1A + 1);
        temp_r0_2 = wizard->phase;
        switch (temp_r0_2) {                        /* switch 1 - real 7-entry jumptable_8016D660 (states 0-6); state 0 is a no-op fallthrough to the tail, matching retail's own entry 0 target */
        case 0:                                     /* switch 1 */
            break;
        case 1:                                     /* switch 1 */
            BuildVsPlayerOrder(wizard);
            if (var_r24 & 0x200) {
                PlayUISound(0x17B);
            } else if (var_r24 & 0x100) {
                if ((u8) wizard->scoringMode != 0) {
                    f32 c494 = 1.0f;
                    f32 c498 = 0.3f;
                    f32 c3F4 = 128.0f;
                    f32 c49C = 1.25f;
                    f32 c4A0 = lbl_8029E4A0;
                    f32 c4A4 = 255.0f;
                    f32 c4A8 = 0.2f;
                    wizard->optionScale[wizard->optionCursor].target = c494;
                    wizard->optionScale[wizard->optionCursor].rate = c498;
                    wizard->optionAlpha[wizard->optionCursor].target = c3F4;
                    wizard->optionAlpha[wizard->optionCursor].rate = c498;
                    wizard->optionCursor = 1U;
                    wizard->optionScale[wizard->optionCursor].target = c49C;
                    wizard->optionScale[wizard->optionCursor].rate = c4A0;
                    wizard->optionAlpha[wizard->optionCursor].target = c4A4;
                    wizard->optionAlpha[wizard->optionCursor].rate = c4A8;
                    temp_r3_2 = wizard->slotCursor;
                    if (temp_r3_2 > (u8) wizard->optionCursor) {
                        wizard->slotScale[temp_r3_2].target = c494;
                        wizard->slotScale[wizard->slotCursor].rate = c498;
                        wizard->slotCursor = (u8) wizard->optionCursor;
                        wizard->slotScale[wizard->slotCursor].target = c49C;
                        wizard->slotScale[wizard->slotCursor].rate = c4A0;
                    }
                    wizard->phase = 3U;
                    wizard->panelX[0].target = (f32) -640.0f;
                    wizard->panelX[0].rate = (f32) c498;
                    wizard->panelX[2].target = (f32) 0.0f;
                    wizard->panelX[2].rate = (f32) c4A8;
                } else {
                    wizard->phase = 2U;
                    wizard->panelX[0].target = (f32) -640.0f;
                    wizard->panelX[0].rate = (f32) 0.3f;
                    wizard->panelX[1].target = (f32) 0.0f;
                    wizard->panelX[1].rate = (f32) 0.2f;
                }
                PlayUISound(0x178);
            } else {
                if (var_r24 & 8) {
                    if ((u8) wizard->scoringMode != 0) {
                        wizard->scoringMode = 0U;
                        wizard->scoringChoices[0].scale.target = (f32) 1.25f;
                        wizard->scoringChoices[0].scale.rate = (f32) lbl_8029E4A0;
                        wizard->scoringChoices[0].alpha.target = (f32) 255.0f;
                        wizard->scoringChoices[0].alpha.rate = (f32) 0.2f;
                        wizard->scoringChoices[1].scale.target = (f32) 1.0f;
                        wizard->scoringChoices[1].scale.rate = (f32) 0.3f;
                        wizard->scoringChoices[1].alpha.target = (f32) 0.0f;
                        wizard->scoringChoices[1].alpha.rate = (f32) 0.3f;
                        PlayUISound(0x177);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
                if (var_r24 & 4) {
                    if ((u8) wizard->scoringMode == 0) {
                        wizard->scoringMode = 1U;
                        wizard->scoringChoices[1].scale.target = (f32) 1.25f;
                        wizard->scoringChoices[1].scale.rate = (f32) lbl_8029E4A0;
                        wizard->scoringChoices[1].alpha.target = (f32) 255.0f;
                        wizard->scoringChoices[1].alpha.rate = (f32) 0.2f;
                        wizard->scoringChoices[0].scale.target = (f32) 1.0f;
                        wizard->scoringChoices[0].scale.rate = (f32) 0.3f;
                        wizard->scoringChoices[0].alpha.target = (f32) 0.0f;
                        wizard->scoringChoices[0].alpha.rate = (f32) 0.3f;
                        PlayUISound(0x177);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
            }
            break;
        case 2:                                     /* switch 1 */
            BuildVsPlayerOrder(wizard);
            if (var_r24 & 0x200) {
                wizard->phase = 1U;
                wizard->panelX[1].target = (f32) 640.0f;
                wizard->panelX[1].rate = (f32) 0.3f;
                wizard->panelX[0].target = (f32) 0.0f;
                wizard->panelX[0].rate = (f32) 0.2f;
                PlayUISound(0x17B);
            } else if (var_r24 & 0x100) {
                temp_r0_3 = wizard->optionCursor;
                if (temp_r0_3 == 0) {
                    f32 rate4A8 = 0.2f;
                    wizard->phase = 4U;
                    wizard->field31 = 0U;
                    wizard->field36 = 0U;
                    wizard->setupPlayer = 0U;
                    wizard->panelX[1].target = (f32) -640.0f;
                    wizard->panelX[1].rate = rate4A8;
                    wizard->panelX[3].target = (f32) 0.0f;
                    wizard->panelX[3].rate = rate4A8;
                } else {
                    temp_r3_3 = wizard->slotCursor;
                    if (temp_r3_3 > temp_r0_3) {
                        wizard->slotScale[temp_r3_3].target = 1.0f;
                        wizard->slotScale[wizard->slotCursor].rate = 0.3f;
                        wizard->slotCursor = (u8) wizard->optionCursor;
                        wizard->slotScale[wizard->slotCursor].target = 1.25f;
                        wizard->slotScale[wizard->slotCursor].rate = lbl_8029E4A0;
                    }
                    wizard->phase = 3U;
                    wizard->panelX[1].target = (f32) -640.0f;
                    wizard->panelX[1].rate = (f32) 0.2f;
                    wizard->panelX[2].target = (f32) 0.0f;
                    wizard->panelX[2].rate = (f32) 0.2f;
                }
                PlayUISound(0x178);
            } else {
                if (var_r24 & 8) {
                    temp_r0_4 = wizard->optionCursor;
                    if (temp_r0_4 != 0) {
                        wizard->optionScale[temp_r0_4].target = 1.0f;
                        wizard->optionScale[wizard->optionCursor].rate = 0.3f;
                        wizard->optionAlpha[wizard->optionCursor].target = 128.0f;
                        wizard->optionAlpha[wizard->optionCursor].rate = 0.3f;
                        wizard->optionCursor = (u8) (wizard->optionCursor - 1);
                        wizard->optionScale[wizard->optionCursor].target = 1.25f;
                        wizard->optionScale[wizard->optionCursor].rate = lbl_8029E4A0;
                        wizard->optionAlpha[wizard->optionCursor].target = 255.0f;
                        wizard->optionAlpha[wizard->optionCursor].rate = 0.2f;
                        temp_r3_4 = wizard->slotCursor;
                        if (temp_r3_4 > (u8) wizard->optionCursor) {
                            wizard->slotScale[temp_r3_4].target = 1.0f;
                            wizard->slotScale[wizard->slotCursor].rate = 0.3f;
                            wizard->slotCursor = (u8) wizard->optionCursor;
                            wizard->slotScale[wizard->slotCursor].target = 1.25f;
                            wizard->slotScale[wizard->slotCursor].rate = lbl_8029E4A0;
                        }
                        PlayUISound(0x177);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
                if (var_r24 & 4) {
                    temp_r0_5 = wizard->optionCursor;
                    if (temp_r0_5 < 3U) {
                        wizard->optionScale[temp_r0_5].target = 1.0f;
                        wizard->optionScale[wizard->optionCursor].rate = 0.3f;
                        wizard->optionAlpha[wizard->optionCursor].target = 128.0f;
                        wizard->optionAlpha[wizard->optionCursor].rate = 0.3f;
                        wizard->optionCursor = (u8) (wizard->optionCursor + 1);
                        wizard->optionScale[wizard->optionCursor].target = 1.25f;
                        wizard->optionScale[wizard->optionCursor].rate = lbl_8029E4A0;
                        wizard->optionAlpha[wizard->optionCursor].target = 255.0f;
                        wizard->optionAlpha[wizard->optionCursor].rate = 0.2f;
                        PlayUISound(0x177);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
            }
            break;
        case 3:                                     /* switch 1 */
            temp_r3_5 = wizard->playerOrder[0];
            if ((temp_r3_5 != 4) && ((s8) M2C_FIELD((u8 *) wizard->pads[temp_r3_5], u8 *, 0x22) == -1)) {
                wizard->playerOrder[0] = 4U;
            }
            temp_r3_6 = wizard->playerOrder[1];
            if ((temp_r3_6 != 4) && ((s8) M2C_FIELD((u8 *) wizard->pads[temp_r3_6], u8 *, 0x22) == -1)) {
                wizard->playerOrder[1] = 4U;
            }
            temp_r3_7 = wizard->playerOrder[2];
            if ((temp_r3_7 != 4) && ((s8) M2C_FIELD((u8 *) wizard->pads[temp_r3_7], u8 *, 0x22) == -1)) {
                wizard->playerOrder[2] = 4U;
            }
            temp_r3_8 = wizard->playerOrder[3];
            if ((temp_r3_8 != 4) && ((s8) M2C_FIELD((u8 *) wizard->pads[temp_r3_8], u8 *, 0x22) == -1)) {
                wizard->playerOrder[3] = 4U;
            }
            wizard->fieldB1B = 1U;
            temp_r3_9 = wizard->optionCursor;
            for (var_r4 = 0; var_r4 <= (s32) temp_r3_9; var_r4++) {
                if ((u8) wizard->playerOrder[var_r4] != 4) {
                    wizard->fieldB1B = 0U;
                    break;
                }
            }
            if (var_r24 & 0x200) {
                if ((u8) wizard->scoringMode != 0) {
                    wizard->phase = 1U;
                    wizard->panelX[2].target = (f32) 640.0f;
                    wizard->panelX[2].rate = (f32) 0.3f;
                    wizard->panelX[0].target = (f32) 0.0f;
                    wizard->panelX[0].rate = (f32) 0.2f;
                } else {
                    wizard->phase = 2U;
                    wizard->panelX[2].target = (f32) 640.0f;
                    wizard->panelX[2].rate = (f32) 0.3f;
                    wizard->panelX[1].target = (f32) 0.0f;
                    wizard->panelX[1].rate = (f32) 0.2f;
                }
                wizard->fieldB1B = 0U;
                PlayUISound(0x17B);
            } else if (var_r24 & 0x100) {
                if ((u8) wizard->fieldB1B != 0) {
                    PlayUISound(0x17C);
                } else {
                    wizard->phase = 4U;
                    wizard->field31 = 0U;
                    wizard->field36 = 0U;
                    wizard->setupPlayer = 0U;
                    wizard->panelX[2].target = (f32) -640.0f;
                    wizard->panelX[2].rate = (f32) 0.2f;
                    wizard->panelX[3].target = (f32) 0.0f;
                    wizard->panelX[3].rate = (f32) 0.2f;
                    PlayUISound(0x178);
                }
            } else {
                if (var_r24 & 8) {
loop_76:
                    wizard->playerOrder[wizard->slotCursor] = (wizard->playerOrder[wizard->slotCursor] + 4) % 5;
                    temp_r0_6 = wizard->playerOrder[wizard->slotCursor];
                    if (temp_r0_6 != 4) {
                        if ((s8) M2C_FIELD((u8 *) wizard->pads[temp_r0_6], u8 *, 0x22) == -1) {
                            goto loop_76;
                        }
                    }
                    PlayUISound(0x177);
                    wizard->fieldB1B = 1U;
                    temp_r3_10 = wizard->optionCursor;
                    for (var_r4_2 = 0; var_r4_2 <= (s32) temp_r3_10; var_r4_2++) {
                        if ((u8) wizard->playerOrder[var_r4_2] != 4) {
                            wizard->fieldB1B = 0U;
                            break;
                        }
                    }
                }
                if (var_r24 & 4) {
loop_84:
                    wizard->playerOrder[wizard->slotCursor] = (wizard->playerOrder[wizard->slotCursor] + 1) % 5;
                    temp_r0_7 = wizard->playerOrder[wizard->slotCursor];
                    if (temp_r0_7 != 4) {
                        if ((s8) M2C_FIELD((u8 *) wizard->pads[temp_r0_7], u8 *, 0x22) == -1) {
                            goto loop_84;
                        }
                    }
                    PlayUISound(0x177);
                    wizard->fieldB1B = 1U;
                    temp_r3_11 = wizard->optionCursor;
                    for (var_r4_3 = 0; var_r4_3 <= (s32) temp_r3_11; var_r4_3++) {
                        if ((u8) wizard->playerOrder[var_r4_3] != 4) {
                            wizard->fieldB1B = 0U;
                            break;
                        }
                    }
                }
                if (var_r24 & 1) {
                    temp_r0_8 = wizard->slotCursor;
                    if (temp_r0_8 != 0) {
                        wizard->slotScale[temp_r0_8].target = 1.0f;
                        wizard->slotScale[wizard->slotCursor].rate = 0.3f;
                        wizard->slotCursor = (u8) (wizard->slotCursor - 1);
                        wizard->slotScale[wizard->slotCursor].target = 1.25f;
                        wizard->slotScale[wizard->slotCursor].rate = lbl_8029E4A0;
                        PlayUISound(0x177);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
                if (var_r24 & 2) {
                    temp_r3_12 = wizard->slotCursor;
                    if (temp_r3_12 < (u8) wizard->optionCursor) {
                        wizard->slotScale[temp_r3_12].target = 1.0f;
                        wizard->slotScale[wizard->slotCursor].rate = 0.3f;
                        wizard->slotCursor = (u8) (wizard->slotCursor + 1);
                        wizard->slotScale[wizard->slotCursor].target = 1.25f;
                        wizard->slotScale[wizard->slotCursor].rate = lbl_8029E4A0;
                        PlayUISound(0x177);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
            }
            break;
        case 4:                                     /* switch 1 */
            if (var_r24 & 0x200) {
                if ((u8) wizard->field31 != 0) {
                    wizard->unlockedItems = (s32) (wizard->unlockedItems | (1 << wizard->field40[wizard->setupPlayer]));
                    wizard->field36 = (u8) wizard->field40[wizard->setupPlayer];
                    wizard->field31 = 0U;
                } else {
                    temp_r3_13 = wizard->setupPlayer;
                    if (temp_r3_13 != 0) {
                        wizard->setupPlayer = (u8) (temp_r3_13 - 1);
                        wizard->unlockedGroups = (s32) (wizard->unlockedGroups | (1 << wizard->field44[wizard->setupPlayer]));
                        wizard->field36 = (u8) wizard->field44[wizard->setupPlayer];
                        wizard->field31 = 1U;
                    } else if ((u8) wizard->optionCursor == 0) {
                        wizard->phase = 2U;
                        wizard->panelX[3].target = (f32) 640.0f;
                        wizard->panelX[3].rate = (f32) 0.3f;
                        wizard->panelX[1].target = (f32) 0.0f;
                        wizard->panelX[1].rate = (f32) 0.2f;
                    } else {
                        wizard->phase = 3U;
                        wizard->panelX[3].target = (f32) 640.0f;
                        wizard->panelX[3].rate = (f32) 0.3f;
                        wizard->panelX[2].target = (f32) 0.0f;
                        wizard->panelX[2].rate = (f32) 0.2f;
                    }
                }
                PlayUISound(0x17B);
            } else if (var_r24 & 0x100) {
                PlayUISound(0x179);
                if ((u8) wizard->field31 != 0) {
                    wizard->unlockedGroups = (s32) (wizard->unlockedGroups & ~(1 << wizard->field44[wizard->setupPlayer]));
                    wizard->setupPlayer = (u8) (wizard->setupPlayer + 1);
                    temp_r4_3 = wizard->setupPlayer;
                    if (temp_r4_3 > (u8) wizard->optionCursor) {
                        wizard->phase = 5U;
                        wizard->startDelay = (f32) 1.0f;
                    } else {
                        wizard->field36 = (u8) M2C_FIELD(cf90, u8 *, 0x14 + wizard->field40[temp_r4_3 - 1]);
loop_112:
                        temp_r6_3 = wizard->field36;
                        if (!(wizard->unlockedItems & (1 << temp_r6_3))) {
                            wizard->field36 = (u8) ((temp_r6_3 + 1) % 18);
                            goto loop_112;
                        }
                        wizard->field40[wizard->setupPlayer] = temp_r6_3;
                        wizard->field31 = 0U;
                    }
                } else {
                    wizard->unlockedItems = (s32) (wizard->unlockedItems & ~(1 << wizard->field40[wizard->setupPlayer]));
                    wizard->field36 = (u8) M2C_FIELD(cf90, u8 *, wizard->field40[wizard->setupPlayer]);
loop_116:
                    temp_r6_4 = wizard->field36;
                    if (!(wizard->unlockedGroups & (1 << temp_r6_4))) {
                        wizard->field36 = (u8) ((temp_r6_4 + 1) % 11);
                        goto loop_116;
                    }
                    wizard->field44[wizard->setupPlayer] = temp_r6_4;
                    wizard->field31 = 1U;
                }
            } else {
                if (var_r24 & 1) {
                    PlayUISound(0x177);
                    if ((u8) wizard->field31 != 0) {
                        do {
                            wizard->field36 = (u8) ((wizard->field36 + 0xA) % 11);
                            temp_r6_5 = wizard->field36;
                        } while (!(wizard->unlockedGroups & (1 << temp_r6_5)));
                        wizard->field44[wizard->setupPlayer] = temp_r6_5;
                    } else {
                        do {
                            wizard->field36 = (u8) ((wizard->field36 + 0x11) % 18);
                            temp_r6_6 = wizard->field36;
                        } while (!(wizard->unlockedItems & (1 << temp_r6_6)));
                        wizard->field40[wizard->setupPlayer] = temp_r6_6;
                    }
                }
                if (var_r24 & 2) {
                    PlayUISound(0x177);
                    if ((u8) wizard->field31 != 0) {
                        do {
                            wizard->field36 = (u8) ((wizard->field36 + 1) % 11);
                            temp_r6_7 = wizard->field36;
                        } while (!(wizard->unlockedGroups & (1 << temp_r6_7)));
                        wizard->field44[wizard->setupPlayer] = temp_r6_7;
                    } else {
                        do {
                            wizard->field36 = (u8) ((wizard->field36 + 1) % 18);
                            temp_r6_8 = wizard->field36;
                        } while (!(wizard->unlockedItems & (1 << temp_r6_8)));
                        wizard->field40[wizard->setupPlayer] = temp_r6_8;
                    }
                }
            }
            break;
        case 5:                                     /* switch 1 */
            wizard->startDelay = (f32) (wizard->startDelay - (1.0f / 30.0f));
            if (wizard->startDelay < 0.0f) {
                var_r22 = 0;
                var_r21 = 0;
                var_r4_4 = 2;
                if ((u8) wizard->scoringMode != 0) {
                    var_r4_4 = 4;
                }
                var_r23_2 = 0;
                var_r24_2 = (u8 *) &g_levelTransitionParams;
                var_r24_2[2] = wizard->setupPlayer;
                var_r24_2[0] = var_r4_4;
loop_146:
                if (var_r23_2 < (s32) wizard->setupPlayer) {
                    if ((u8) wizard->playerOrder[var_r23_2] < 4U) {
                        if (var_r22 == 0) {
                            var_r21 = var_r23_2;
                            var_r22 = 1;
                        }
                    } else {
                        FillVsPickList(&var_r24_2[4]);
                    }
                    var_r0 = -1U;
                    var_r24_2[4] = wizard->field40[var_r23_2];
                    var_r24_2[6] = wizard->field44[var_r23_2];
                    temp_r3_14 = wizard->playerOrder[var_r23_2];
                    if (temp_r3_14 <= 3U) {
                        var_r0 = temp_r3_14;
                    }
                    var_r24_2[0xC] = var_r0;
                    var_r24_2 += 0x24;
                    var_r23_2 += 1;
                    goto loop_146;
                }
                if (var_r22 != 0) {
                    wizard->phase = 6U;
                    wizard->activePlayer = (u8) var_r21;
                    memcpy(wizard->itemEnabled, cf90 + 0x28, 0x11U);
                    wizard->subState = 2U;
                    wizard->gridCursor = 0U;
                    wizard->listCursor = 0U;
                    wizard->pickCount = 0U;
                    ResetVsWizardItemScales(wizard, var_r21);
                    wizard->itemIcons[var_r21][0].scale.target = (f32) 1.5f;
                    wizard->itemIcons[var_r21][0].scale.current = (f32) 1.5f;
                    wizard->panelX[3].target = (f32) -640.0f;
                    wizard->panelX[3].rate = (f32) 0.3f;
                    wizard->playerPanelX[var_r21].target = (f32) 0.0f;
                    wizard->playerPanelX[var_r21].rate = (f32) 0.2f;
                    wizard->gridScale.target = (f32) 0.7f;
                    wizard->gridScale.current = (f32) 0.7f;
                    wizard->cursorIcon.scale.target = (f32) 1.0f;
                    wizard->cursorIcon.scale.current = (f32) 1.0f;
                    UpdateVsWizardCursorWidgetPos(wizard);
                } else {
                    wizard->phase = 0U;
                    g_nextGameStateIndex = 0xE;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                }
            }
            break;
        case 6:                                     /* switch 1 */
            temp_r7 = wizard->activePlayer;
            temp_r6_9 = temp_r7 * 5;
            temp_r23 = (u8 *) wizard->itemIcons[temp_r7];
            temp_r0_9 = (u8 *) wizard->pickIcons[temp_r7];
            if (var_r24 & 0x1000) {
                wizard->playerPanelX[temp_r7].target = (f32) -640.0f;
                wizard->playerPanelX[temp_r7].rate = (f32) 0.3f;
                temp_r4_5 = (u8 *) &g_levelTransitionParams + (temp_r7 * 0x24);
                var_r5 = temp_r7 + 1;
                var_r6 = 0;
                var_r21_2 = 0;
                M2C_FIELD(temp_r4_5, u8 *, 7) = (u8) wizard->picks[temp_r7][0];
                M2C_FIELD(temp_r4_5, u8 *, 8) = (u8) wizard->picks[temp_r7][1];
                M2C_FIELD(temp_r4_5, u8 *, 9) = (u8) wizard->picks[temp_r7][2];
                M2C_FIELD(temp_r4_5, u8 *, 0xA) = (u8) wizard->picks[temp_r7][3];
                M2C_FIELD(temp_r4_5, u8 *, 0xB) = (u8) wizard->picks[temp_r7][4];
                temp_r3_16 = wizard->setupPlayer;
                for (; var_r5 < (s32) temp_r3_16; var_r5++) {
                    if (((u8) wizard->playerOrder[var_r5] < 4U) && (var_r6 == 0)) {
                        var_r21_2 = var_r5;
                        var_r6 = 1;
                    }
                }
                if (var_r6 != 0) {
                    wizard->phase = 6U;
                    wizard->activePlayer = (u8) var_r21_2;
                    memcpy(wizard->itemEnabled, cf90 + 0x28, 0x11U);
                    wizard->subState = 2U;
                    wizard->gridCursor = 0U;
                    wizard->listCursor = 0U;
                    wizard->pickCount = 0U;
                    ResetVsWizardItemScales(wizard, var_r21_2);
                    wizard->itemIcons[var_r21_2][0].scale.target = (f32) 1.5f;
                    wizard->itemIcons[var_r21_2][0].scale.current = (f32) 1.5f;
                    wizard->playerPanelX[var_r21_2].target = (f32) 0.0f;
                    wizard->playerPanelX[var_r21_2].rate = (f32) 0.2f;
                    wizard->gridScale.target = (f32) 0.7f;
                    wizard->gridScale.current = (f32) 0.7f;
                    UpdateVsWizardCursorWidgetPos(wizard);
                } else {
                    wizard->phase = 0U;
                    g_nextGameStateIndex = 0xE;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                }
                wizard->field32 = 1;
                PlayUISound(0x179);
            } else {
                temp_r3_17 = wizard->subState;
                switch ((s32) temp_r3_17) {         /* switch 2; irregular */
                case 1:                             /* switch 2 */
                    if (var_r24 & 0x100) {
                        var_r4_5 = wizard->listCursor;
                        var_r3 = cf90 + 0x5C + ((var_r4_5 * 4) & 0x3FC);
                        temp_r5_6 = wizard->picks[temp_r7][var_r4_5] - 1;
                        temp_r6_10 = temp_r0_9 + ((wizard->pickCount - 1) * 0x30);
                        temp_r7_2 = temp_r23 + (temp_r5_6 * 0x30);
                        var_r9 = temp_r0_9 + (var_r4_5 * 0x30);
loop_167:
                        temp_r11 = wizard->pickCount;
                        if ((s32) var_r4_5 < (s32) (temp_r11 - 1)) {
                            temp_r10 = w + ((wizard->activePlayer * 5) + var_r4_5);
                            M2C_FIELD(temp_r10, u8 *, 0x59) = (u8) M2C_FIELD(temp_r10, u8 *, 0x5A);
                            temp_r10_2 = (wizard->activePlayer * 5) + var_r4_5;
                            var_r4_5 += 1;
                            temp_r10_3 = w + temp_r10_2;
                            M2C_FIELD(temp_r10_3, u8 *, 0x6D) = (u8) M2C_FIELD(temp_r10_3, u8 *, 0x6E);
                            temp_f0 = (f32) M2C_FIELD(var_r3, u16 *, 0x114);
                            M2C_FIELD(var_r9, f32 *, 4) = temp_f0;
                            M2C_FIELD(var_r9, f32 *, 0) = temp_f0;
                            temp_f0_2 = (f32) M2C_FIELD(var_r3, u16 *, 0x116);
                            M2C_FIELD(var_r9, f32 *, 0x14) = temp_f0_2;
                            M2C_FIELD(var_r9, f32 *, 0x10) = temp_f0_2;
                            M2C_FIELD(var_r9, f32 *, 0x24) = (f32) 1.0f;
                            M2C_FIELD(var_r9, f32 *, 0x20) = (f32) 1.0f;
                            M2C_FIELD(var_r9, f32 *, 4) = (f32) M2C_FIELD(var_r3, u16 *, 0x110);
                            M2C_FIELD(var_r9, f32 *, 8) = (f32) lbl_8029E4A0;
                            temp_r0_10 = M2C_FIELD(var_r3, u16 *, 0x112);
                            var_r3 += 4;
                            M2C_FIELD(var_r9, f32 *, 0x14) = (f32) temp_r0_10;
                            M2C_FIELD(var_r9, f32 *, 0x18) = (f32) lbl_8029E4A0;
                            var_r9 += 0x30;
                            goto loop_167;
                        }
                        wizard->picks[wizard->activePlayer][temp_r11 - 1] = 0;
                        if ((u8) wizard->itemEnabled[temp_r5_6] == 0) {
                            temp_r6_11 = cf90 + 0x5C;
                            temp_r5_7 = temp_r6_11 + (temp_r5_6 * 4);
                            wizard->pickMarkers[wizard->activePlayer][wizard->pickCount - 1] = 0;
                            temp_f2 = (f32) M2C_FIELD(temp_r6_11, u16 *, ((wizard->listCursor * 4) + 0x110));
                            M2C_FIELD(temp_r7_2, f32 *, 4) = temp_f2;
                            M2C_FIELD(temp_r7_2, f32 *, 0) = temp_f2;
                            temp_f2_2 = (f32) M2C_FIELD(temp_r6_11, u16 *, ((wizard->listCursor * 4) + 0x112));
                            M2C_FIELD(temp_r7_2, f32 *, 0x14) = temp_f2_2;
                            M2C_FIELD(temp_r7_2, f32 *, 0x10) = temp_f2_2;
                            M2C_FIELD(temp_r7_2, f32 *, 0x24) = (f32) 1.0f;
                            M2C_FIELD(temp_r7_2, f32 *, 0x20) = (f32) 1.0f;
                            M2C_FIELD(temp_r7_2, f32 *, 4) = (f32) M2C_FIELD(temp_r5_7, u16 *, 0);
                            M2C_FIELD(temp_r7_2, f32 *, 8) = (f32) lbl_8029E4A0;
                            M2C_FIELD(temp_r7_2, f32 *, 0x14) = (f32) M2C_FIELD(temp_r5_7, u16 *, 2);
                            M2C_FIELD(temp_r7_2, f32 *, 0x18) = (f32) lbl_8029E4A0;
                        } else {
                            temp_r7_3 = cf90 + 0x5C;
                            wizard->pickMarkers[wizard->activePlayer][wizard->pickCount - 1] = temp_r5_6 + 1;
                            temp_r5_8 = temp_r7_3 + (temp_r5_6 * 4);
                            temp_f2_3 = (f32) M2C_FIELD(temp_r7_3, u16 *, ((wizard->listCursor * 4) + 0x110));
                            M2C_FIELD(temp_r6_10, f32 *, 4) = temp_f2_3;
                            M2C_FIELD(temp_r6_10, f32 *, 0) = temp_f2_3;
                            temp_f2_4 = (f32) M2C_FIELD(temp_r7_3, u16 *, ((wizard->listCursor * 4) + 0x112));
                            M2C_FIELD(temp_r6_10, f32 *, 0x14) = temp_f2_4;
                            M2C_FIELD(temp_r6_10, f32 *, 0x10) = temp_f2_4;
                            M2C_FIELD(temp_r6_10, f32 *, 0x24) = (f32) 1.0f;
                            M2C_FIELD(temp_r6_10, f32 *, 0x20) = (f32) 1.0f;
                            M2C_FIELD(temp_r6_10, f32 *, 4) = (f32) M2C_FIELD(temp_r5_8, u16 *, 0);
                            M2C_FIELD(temp_r6_10, f32 *, 8) = (f32) lbl_8029E4A0;
                            M2C_FIELD(temp_r6_10, f32 *, 0x14) = (f32) M2C_FIELD(temp_r5_8, u16 *, 2);
                            M2C_FIELD(temp_r6_10, f32 *, 0x18) = (f32) lbl_8029E4A0;
                        }
                        wizard->itemEnabled[temp_r5_6] = wizard->itemEnabled[temp_r5_6] + 1;
                        temp_r3_18 = wizard->pickCount - 1;
                        wizard->pickCount = temp_r3_18;
                        if (temp_r3_18 == 0) {
                            wizard->subState = 2U;
                            temp_r0_12 = (wizard->gridCursor * 0x30) + 0x24;
                            if (0.0f != M2C_FIELD(temp_r23, f32 *, temp_r0_12)) {
                                M2C_FIELD(temp_r23, f32 *, temp_r0_12) = 1.5f;
                                M2C_FIELD(temp_r23, f32 *, ((wizard->gridCursor * 0x30) + 0x28)) = 0.6f;
                            }
                            UpdateVsWizardCursorWidgetPos(wizard);
                        } else {
                            temp_r3_19 = wizard->pickCount;
                            if ((u8) wizard->listCursor >= temp_r3_19) {
                                wizard->listCursor = (u8) (temp_r3_19 - 1);
                                UpdateVsWizardCursorWidgetPos(wizard);
                            }
                        }
                        PlayUISound(0x178);
                        wizard->field32 = 1;
                    } else if (var_r24 & 8) {
                        PlayUISound(0x17C);
                    } else if (var_r24 & 4) {
                        wizard->subState = 2U;
                        temp_r0_13 = (wizard->gridCursor * 0x30) + 0x24;
                        if (0.0f != M2C_FIELD(temp_r23, f32 *, temp_r0_13)) {
                            M2C_FIELD(temp_r23, f32 *, temp_r0_13) = 1.5f;
                            M2C_FIELD(temp_r23, f32 *, ((wizard->gridCursor * 0x30) + 0x28)) = 0.6f;
                        }
                        PlayUISound(0x184);
                        UpdateVsWizardCursorWidgetPos(wizard);
                    } else {
                        if (var_r24 & 1) {
                            temp_r3_20 = wizard->listCursor;
                            if (temp_r3_20 != 0) {
                                wizard->listCursor = (u8) (temp_r3_20 - 1);
                                PlayUISound(0x184);
                                UpdateVsWizardCursorWidgetPos(wizard);
                            } else {
                                PlayUISound(0x17C);
                            }
                        }
                        if (var_r24 & 2) {
                            temp_r4_7 = wizard->listCursor;
                            if ((s32) temp_r4_7 < (s32) (wizard->pickCount - 1)) {
                                wizard->listCursor = (u8) (temp_r4_7 + 1);
                                PlayUISound(0x184);
                                UpdateVsWizardCursorWidgetPos(wizard);
                            } else {
                                PlayUISound(0x17C);
                            }
                        }
                    }
                    break;
                case 2:                             /* switch 2 */
                    if (var_r24 & 0x100) {
                        temp_r5_9 = wizard->pickCount;
                        if (temp_r5_9 < 5U) {
                            temp_r4_8 = wizard->gridCursor;
                            if ((u8) wizard->itemEnabled[temp_r4_8] != 0) {
                                temp_r4_9 = cf90 + 0x5C;
                                temp_r6_12 = temp_r23 + (temp_r4_8 * 0x30);
                                temp_f1 = M2C_FIELD(temp_r6_12, f32 *, 0);
                                temp_r5_10 = temp_r0_9 + (temp_r5_9 * 0x30);
                                M2C_FIELD(temp_r5_10, f32 *, 4) = temp_f1;
                                M2C_FIELD(temp_r5_10, f32 *, 0) = temp_f1;
                                temp_f1_2 = M2C_FIELD(temp_r6_12, f32 *, 0x10);
                                M2C_FIELD(temp_r5_10, f32 *, 0x14) = temp_f1_2;
                                M2C_FIELD(temp_r5_10, f32 *, 0x10) = temp_f1_2;
                                temp_f1_3 = M2C_FIELD(temp_r6_12, f32 *, 0x20);
                                M2C_FIELD(temp_r5_10, f32 *, 0x24) = temp_f1_3;
                                M2C_FIELD(temp_r5_10, f32 *, 0x20) = temp_f1_3;
                                M2C_FIELD(temp_r5_10, f32 *, 4) = (f32) M2C_FIELD(temp_r4_9, u16 *, ((wizard->pickCount * 4) + 0x110));
                                M2C_FIELD(temp_r5_10, f32 *, 8) = (f32) lbl_8029E4A0;
                                M2C_FIELD(temp_r5_10, f32 *, 0x14) = (f32) M2C_FIELD(temp_r4_9, u16 *, ((wizard->pickCount * 4) + 0x112));
                                M2C_FIELD(temp_r5_10, f32 *, 0x18) = (f32) lbl_8029E4A0;
                                M2C_FIELD(temp_r5_10, f32 *, 0x24) = (f32) 1.0f;
                                M2C_FIELD(temp_r5_10, f32 *, 0x28) = (f32) lbl_8029E4A0;
                                temp_r3_21 = wizard->itemEnabled[wizard->gridCursor] - 1;
                                wizard->itemEnabled[wizard->gridCursor] = temp_r3_21;
                                if (temp_r3_21 == 0) {
                                    M2C_FIELD(temp_r6_12, f32 *, 0x24) = (f32) 0.0f;
                                    M2C_FIELD(temp_r6_12, f32 *, 0x20) = (f32) 0.0f;
                                }
                                wizard->picks[wizard->activePlayer][wizard->pickCount] = wizard->gridCursor + 1;
                                wizard->pickMarkers[wizard->activePlayer][wizard->pickCount] = wizard->gridCursor + 1;
                                wizard->pickCount = (u8) (wizard->pickCount + 1);
                                wizard->field32 = 1;
                                PlayUISound(0x178);
                            }
                        }
                    } else {
                        if (var_r24 & 1) {
                            temp_r0_14 = wizard->gridCursor;
                            if (temp_r0_14 != 0) {
                                temp_r0_15 = (temp_r0_14 * 0x30) + 0x24;
                                if (0.0f != M2C_FIELD(temp_r23, f32 *, temp_r0_15)) {
                                    M2C_FIELD(temp_r23, f32 *, temp_r0_15) = 1.0f;
                                    M2C_FIELD(temp_r23, f32 *, ((wizard->gridCursor * 0x30) + 0x28)) = lbl_8029E4A0;
                                }
                                wizard->gridCursor = (u8) (wizard->gridCursor - 1);
                                temp_r0_16 = (wizard->gridCursor * 0x30) + 0x24;
                                if (0.0f != M2C_FIELD(temp_r23, f32 *, temp_r0_16)) {
                                    M2C_FIELD(temp_r23, f32 *, temp_r0_16) = 1.5f;
                                    M2C_FIELD(temp_r23, f32 *, ((wizard->gridCursor * 0x30) + 0x28)) = 0.6f;
                                }
                                PlayUISound(0x184);
                                UpdateVsWizardCursorWidgetPos(wizard);
                            } else {
                                PlayUISound(0x17C);
                            }
                        }
                        if (var_r24 & 2) {
                            temp_r0_17 = wizard->gridCursor;
                            if (temp_r0_17 < 0x10U) {
                                temp_r0_18 = (temp_r0_17 * 0x30) + 0x24;
                                if (0.0f != M2C_FIELD(temp_r23, f32 *, temp_r0_18)) {
                                    M2C_FIELD(temp_r23, f32 *, temp_r0_18) = 1.0f;
                                    M2C_FIELD(temp_r23, f32 *, ((wizard->gridCursor * 0x30) + 0x28)) = lbl_8029E4A0;
                                }
                                wizard->gridCursor = (u8) (wizard->gridCursor + 1);
                                temp_r0_19 = (wizard->gridCursor * 0x30) + 0x24;
                                if (0.0f != M2C_FIELD(temp_r23, f32 *, temp_r0_19)) {
                                    M2C_FIELD(temp_r23, f32 *, temp_r0_19) = 1.5f;
                                    M2C_FIELD(temp_r23, f32 *, ((wizard->gridCursor * 0x30) + 0x28)) = 0.6f;
                                }
                                PlayUISound(0x184);
                                UpdateVsWizardCursorWidgetPos(wizard);
                            } else {
                                PlayUISound(0x17C);
                            }
                        }
                        if (var_r24 & 4) {
                            temp_r0_20 = wizard->gridCursor;
                            if (temp_r0_20 < 0xCU) {
                                temp_r0_21 = (temp_r0_20 * 0x30) + 0x24;
                                if (0.0f != M2C_FIELD(temp_r23, f32 *, temp_r0_21)) {
                                    M2C_FIELD(temp_r23, f32 *, temp_r0_21) = 1.0f;
                                    M2C_FIELD(temp_r23, f32 *, ((wizard->gridCursor * 0x30) + 0x28)) = lbl_8029E4A0;
                                }
                                wizard->gridCursor = (u8) (wizard->gridCursor + 5);
                                temp_r0_22 = (wizard->gridCursor * 0x30) + 0x24;
                                if (0.0f != M2C_FIELD(temp_r23, f32 *, temp_r0_22)) {
                                    M2C_FIELD(temp_r23, f32 *, temp_r0_22) = 1.5f;
                                    M2C_FIELD(temp_r23, f32 *, ((wizard->gridCursor * 0x30) + 0x28)) = 0.6f;
                                }
                                PlayUISound(0x184);
                                UpdateVsWizardCursorWidgetPos(wizard);
                            } else {
                                PlayUISound(0x17C);
                            }
                        }
                        if (var_r24 & 8) {
                            temp_r4_11 = wizard->gridCursor;
                            if (temp_r4_11 < 5U) {
                                if ((u8) wizard->picks[wizard->activePlayer][0] != 0) {
                                    temp_r0_23 = (temp_r4_11 * 0x30) + 0x24;
                                    if (0.0f != M2C_FIELD(temp_r23, f32 *, temp_r0_23)) {
                                        M2C_FIELD(temp_r23, f32 *, temp_r0_23) = 1.0f;
                                        M2C_FIELD(temp_r23, f32 *, ((wizard->gridCursor * 0x30) + 0x28)) = lbl_8029E4A0;
                                    }
                                    wizard->subState = 1U;
                                    wizard->listCursor = (u8) (wizard->pickCount - 1);
                                    PlayUISound(0x184);
                                    UpdateVsWizardCursorWidgetPos(wizard);
                                } else {
                                    PlayUISound(0x17C);
                                }
                            } else {
                                temp_r0_24 = (temp_r4_11 * 0x30) + 0x24;
                                if (0.0f != M2C_FIELD(temp_r23, f32 *, temp_r0_24)) {
                                    M2C_FIELD(temp_r23, f32 *, temp_r0_24) = 1.0f;
                                    M2C_FIELD(temp_r23, f32 *, ((wizard->gridCursor * 0x30) + 0x28)) = lbl_8029E4A0;
                                }
                                wizard->gridCursor = (u8) (wizard->gridCursor - 5);
                                temp_r0_25 = (wizard->gridCursor * 0x30) + 0x24;
                                if (0.0f != M2C_FIELD(temp_r23, f32 *, temp_r0_25)) {
                                    M2C_FIELD(temp_r23, f32 *, temp_r0_25) = 1.5f;
                                    M2C_FIELD(temp_r23, f32 *, ((wizard->gridCursor * 0x30) + 0x28)) = 0.6f;
                                }
                                PlayUISound(0x184);
                                UpdateVsWizardCursorWidgetPos(wizard);
                            }
                        }
                    }
                    break;
                }
            }
            break;
        }
        var_r20 = 0;
        var_r21_3 = &wizard->icons[0].x;
        do {
            TickApproachIntegratorWidget(var_r21_3);
            TickApproachIntegratorWidget(var_r21_3 + 1);
            TickApproachIntegratorWidget(var_r21_3 + 2);
            var_r20 += 1;
            var_r21_3 += 3;
        } while (var_r20 < 0x59);
        var_r20_2 = 0;
        var_r21_4 = wizard->tweens;
        do {
            TickApproachIntegratorWidget(var_r21_4);
            var_r20_2 += 1;
            var_r21_4 += 1;
        } while (var_r20_2 < 0x19);
        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            AdvanceScreenFadeOverlay(&g_screenFadeOverlay, (1.0f / 30.0f));
        }
        if (g_fadeState.phase != 0) {
            UpdateFadeState(&g_fadeState, (1.0f / 30.0f));
        }
        var_r31 += 1;
        goto loop_243;
    }
}

/**
 * @note Address: 0x800810F0
 * @note Size: 0xD8
 * @note Match: 100.00% (fuzzy)
 *
 * Builds the Vs setup wizard's player order at `wizard+0x3C`: the index of
 * every pad slot (`wizard+0`, 4 PadSlot pointers) with a controller
 * plugged in (its raw PADStatus copy's `err`, at PadSlot+0x22, isn't
 * PAD_ERR_NO_CONTROLLER), then 4 for each unused entry.
 */
void BuildVsPlayerOrder(VsSetupWizard *wizard) {
    VsSetupWizard *w = wizard;
    s32 i;
    s32 count;

    for (i = count = 0; i < 4; i++) {
        if (w != NULL && *(s8 *) ((u8 *) w->pads[i] + 0x22) != PAD_ERR_NO_CONTROLLER) {
            w->playerOrder[count++] = i;
        }
    }
    for (; count < 4; count++) {
        w->playerOrder[count] = 4;
    }
}

/**
 * @note Address: 0x800811C8
 * @note Size: 0xC8
 * @note Match: 100.00% (fuzzy)
 *
 * Fills a 5-byte pick list at `param+3`: 1, 2, 3, then two distinct random
 * values from 4-17, never 15.
 */
void FillVsPickList(void *param) {
    u8 *p = (u8 *) param;
    s32 first;
    s32 second;

    do {
        first = MTRandom() % 14 + 4;
    } while (first == 15);
    do {
        do {
            second = MTRandom() % 14 + 4;
        } while (second == 15);
    } while (second == first);

    p[3] = 1;
    p[4] = 2;
    p[5] = 3;
    p[6] = first;
    p[7] = second;
}

/**
 * @note Address: 0x80081290
 * @note Size: 0x184
 * @note Match: 89.54% (fuzzy)
 *
 * Turns pad `slot`'s stick tilt into phantom d-pad bits (1 left, 2 right,
 * 4 down, 8 up), the same accumulate-past-a-threshold idiom as the hole
 * preview and Vs arena screens: per-slot X/Y accumulators at
 * `wizard+0x10`/`wizard+0x20` fire once when the stick first leaves the
 * dead zone and again every 200 units past +/-500.
 */
s32 StickToPhantomDpad(VsSetupWizard *wizard, s32 slot) {
    VsSetupWizard *w = wizard;
    PadSlot *pad = w->pads[slot];
    s32 input = 0;
    s8 stickX;
    s8 stickY;

    if (w == NULL) {
        return 0;
    }

    stickX = pad->prevStickX;
    if (stickX < -0x1E) {
        if (w->stickXAccum[slot] == 0) {
            input |= 1;
        }
        w->stickXAccum[slot] = stickX + w->stickXAccum[slot] + 0x1E;
    } else if (stickX > 0x1E) {
        if (w->stickXAccum[slot] == 0) {
            input |= 2;
        }
        w->stickXAccum[slot] = (stickX + w->stickXAccum[slot]) - 0x1E;
    } else {
        w->stickXAccum[slot] = 0;
    }

    stickY = pad->prevStickY;
    if (stickY < -0x1E) {
        if (w->stickYAccum[slot] == 0) {
            input |= 4;
        }
        w->stickYAccum[slot] = stickY + w->stickYAccum[slot] + 0x1E;
    } else if (stickY > 0x1E) {
        if (w->stickYAccum[slot] == 0) {
            input |= 8;
        }
        w->stickYAccum[slot] = (stickY + w->stickYAccum[slot]) - 0x1E;
    } else {
        w->stickYAccum[slot] = 0;
    }

    if (w->stickXAccum[slot] < -500) {
        input |= 1;
        w->stickXAccum[slot] += 200;
    } else if (w->stickXAccum[slot] > 500) {
        input |= 2;
        w->stickXAccum[slot] -= 200;
    }

    if (w->stickYAccum[slot] < -500) {
        input |= 4;
        w->stickYAccum[slot] += 200;
    } else if (w->stickYAccum[slot] > 500) {
        input |= 8;
        w->stickYAccum[slot] -= 200;
    }

    return input;
}



/* confirmed real .sdata2 float constants, see build/GKREB2/asm/
 * auto_09_8029C8A0_sdata2.s */

/**
 * @note Address: 0x80081414
 * @note Size: 0xF8
 * @note Match: 100.00% (fuzzy)
 *
 * Refreshes the GET READY screen's current cursor-highlight widget
 * position within a VS setup wizard record (see
 * game/UpdateVsSetupWizard.c's own struct-layout notes - `wizard`
 * is the same shared per-wizard record, field +0x38 the sub-state byte).
 * Only sub-states 1 and 2 (the 2 GET READY list layouts) compute a new
 * highlight rect at +0x1BA8/+0x1BAC/+0x1BB8/+0x1BBC (x/w/y/h); any other
 * state value is a no-op. State 2's row/column split (`% 5`, `/ 5`) is a
 * real compiler-generated signed-divide-by-5 idiom, not hand-written
 * shift/mask.
 *
 * Remaining gap: the 2 `lfd`s of MWCC's synthesized u8->f32 magic double
 * reference an anonymous pool slot instead of retail's lbl_8029E458.
 */
void UpdateVsWizardCursorWidgetPos(VsSetupWizard *wizard) {
    s32 state = wizard->subState;

    switch (state) {
    case 1:
        wizard->cursorIcon.x.target = (f32) (wizard->listCursor * 0x3D + 0x14A);
        wizard->cursorIcon.x.rate = lbl_8029E4A0;
        wizard->cursorIcon.y.target = 170.0f;
        wizard->cursorIcon.y.rate = lbl_8029E4A0;
        return;
    case 2:
        wizard->cursorIcon.x.target = (f32) ((wizard->gridCursor % 5) * 0x69 + 0x82);
        wizard->cursorIcon.x.rate = lbl_8029E4A0;
        wizard->cursorIcon.y.target = (f32) ((wizard->gridCursor / 5) * 0x28 + 0xFA);
        wizard->cursorIcon.y.rate = lbl_8029E4A0;
        return;
    }
}

/**
 * @note Address: 0x8008150C
 * @note Size: 0xE8
 * @note Match: 95.69% (fuzzy)
 *
 * GAME_STATE_VS_SETUP (13)'s real exit handler - see game/GameStates.c's
 * own dispatch table.
 *
 * For each of g_levelTransitionParams' own 4 stride-0x24 per-player
 * records (real absolute offsets 6/0x2a/0x4e/0x72, i.e. base+6+i*0x24),
 * unconditionally copies that player's own +1..+5 sub-fields into
 * g_currentSaveSlot's own real "recently used key cache" (+6/+7/+8, see
 * include/game/SaveSlotState.h) and the first 5 bytes of its real
 * "per-category Shop item-collection counters" (+0x19..+0x1d of the
 * +0x19..+0x22 block) - since these destination fields are never
 * re-based per iteration, only the LAST (4th) player's copy actually
 * survives in the save slot; real intent (why iterate all 4 just to
 * keep the last) not independently confirmed from this function alone.
 *
 * NonMatching, 12/59 real word diffs remaining (down from an original
 * 60/88 - see git history for the full investigation). An earlier pass's
 * doc comment here had the primary residual completely backwards: retail
 * does NOT fully unroll this function - ground-truth disasm shows a real
 * `li r0,0x2; mtctr r0; ...; bdnz` 2-iteration counted loop, with each
 * iteration body covering 2 of the 4 player copies (a `player` pointer
 * that starts at `g_levelTransitionParams+4` and advances by 0x48 =
 * 2*0x24 per iteration). Rewriting the source as a genuine `for (i=0;
 * i<2; i++)` loop with 2 unrolled per-iteration copies (matching that
 * exact shape) closed the loop-vs-unroll structural mismatch outright
 * (61/88 -> 12/59) - this project's usual "MWCC auto-unrolls a real
 * source loop" class, not the opposite direction as previously claimed.
 *
 * The remaining 12/59 gap is a genuine register-tiebreak, permuter-
 * confirmed: retail keeps the per-iteration "+1" field value in r4 and
 * the hoisted `zero` constant in r3, this compile has them swapped
 * (r3/r4 reversed) despite identical instruction order/count/values,
 * plus a 1-instruction `mtctr` scheduling-position difference. Tried by
 * hand: declaration-order permutations of `player`/`slot`/`zero`/`i`
 * (one ordering closed a separate `g_currentSaveSlot`-load-position gap,
 * 14->12 diffs; found via permuter, re-verified TRUE against the real
 * project build - see git history), a named `zero` local (no effect
 * either way vs the bare literal), and a named temp for the "+1" value
 * (no effect). Then ran decomp-permuter for real: ~77,000 iterations
 * total across 2 rounds (43,116 from the original 61/88 base, reseeded
 * from the 12/59 improvement it found, then 33,686 more) with
 * `-j 18 --best-only --stop-on-zero` - plateaued firmly at the same
 * score with zero further improvement in the 2nd round. Genuinely
 * appears unreachable from this exact C shape without a more invasive
 * structural lever (e.g. the shared-pointer-helper-function trick that
 * has closed wholesale register swaps elsewhere in this project).
 *
 * Then: ClearPadSlotFlags(1), ReleaseObjectPoolNodes(g_scene,
 * state+0x1ce4), ResetScene(g_scene), Z_Free(state),
 * state = NULL - the identical teardown sequence game/ExitGashaponState.c
 * already established (this state's own object-pool-chain offset is
 * +0x1ce4 here vs Gashapon's +0x400 - a real, much larger state blob).
 */
void ExitVsSetupState(void) {
    u8 *slot;
    u8 *player = (u8 *) &g_levelTransitionParams + 4;
    u8 zero;
    s32 i;

    zero = 0;
    for (i = 0; i < 2; i++) {
        slot = (u8 *) g_currentSaveSlot;
        slot[0x19] = player[0x3];
        slot[0x1a] = player[0x4];
        slot[0x1b] = player[0x5];
        slot[0x1c] = player[0x6];
        slot[0x1d] = player[0x7];
        slot[6] = player[0x2] + 1;
        slot[7] = zero;
        slot[8] = zero;

        slot[0x19] = player[0x27];
        slot[0x1a] = player[0x28];
        slot[0x1b] = player[0x29];
        slot[0x1c] = player[0x2a];
        slot[0x1d] = player[0x2b];
        slot[6] = player[0x26] + 1;
        slot[7] = zero;
        slot[8] = zero;

        player += 0x48;
    }

    ClearPadSlotFlags(1);
    ReleaseObjectPoolNodes(g_scene, g_vsSetupState->poolNodes);
    ResetScene(g_scene);
    Z_Free(g_vsSetupState);
    g_vsSetupState = NULL;
}

/* Still-unclaimed sibling function living in the same auto blob as this
 * one - real confirmed 5-arg signature and 3 real call sites (each
 * copying one of lbl_8014A740's 3 sub-tables into one of this wizard's
 * own 0x300-byte text-panel buffers) only, out of this function's own
 * scope. Return value is a single confirmed byte (stored to the
 * wizard's own +0x81/+0x82/+0x83), real meaning not determined. */

/**
 * @note Address: 0x800815F4
 * @note Size: 0x754
 * @note Match: 96.18% (fuzzy)
 *
 * Real init for GAME_STATE_VS_SETUP (state 13, "VS SETTINGS") - allocates
 * the 0x9170-byte wizard record read/written throughout
 * UpdateVsSetupWizard/DrawVsSetupWizard (game/
 * UpdateVsSetupWizard.c) and stores it into the shared global
 * `g_vsSetupState` those functions receive as `w`. Confirmed
 * by this function being the ONLY real write site to `g_vsSetupState`
 * found via a whole-.text scan, and by every wizard-record field this
 * function initializes (+0x30 state byte, +0xB1C/+0xB20 exclusion
 * bitmasks, +0xB24 generic widget array) matching offsets that function's
 * own switch/bit-test code already reads.
 *
 * Same struct convention as that sibling file: the true wizard-record
 * type is deliberately not modeled here either (see that file's own
 * comment for why) - every field access below is a raw confirmed byte
 * offset via M2C_FIELD, not yet promoted to named struct fields.
 *
 * Real logic, in order:
 * 1) Z_Malloc(0x9170), stored into g_vsSetupState, zeroed, plus a
 *    separate zero of g_levelTransitionParams (0xAC bytes).
 * 2) Common state-transition housekeeping shared with several other
 *    Init*State functions (ResetScene, ResetFontAtlases,
 *    SetDvdReadMode(1), LoadStateScene(g_scene, g_stateAssetTable+0x14,
 *    0, 0)) plus one call to RotYXZToMtx44 building a rotation matrix
 *    (-0.2, pi, 0.0) into a local Mtx44 that's never read afterward -
 *    confirmed dead output via disasm (r3 is not read again before the
 *    next call clobbers it), kept anyway since it's genuinely what
 *    retail's own compiled code does; a real 16-byte-aligned local is
 *    what forces retail's own dynamic-stack-realignment prologue
 *    (`clrlwi`/`subfic`/`stwux`) here, same established convention as
 *    game/LevelState.c's own aligned `colorStart`/`colorEnd` locals (see that
 *    file's own comment for the fuller evidence trail).
 * 3) InitObjectPoolNodes(g_scene, wizard+0x1CE4, 4).
 * 4) If g_actorTable[0] (a real render-slot handle) is non-NULL, looks
 *    up that slot's own +0x14 icon id against a SEPARATE 8-byte-stride
 *    table reached via g_scene's own +0x4C field (structurally
 *    similar to, but a different table from, the g_renderState+0x1168
 *    chain seen in game/ActorEventHandlerCluster_80026630.c's own
 *    OpOrChainElementFieldAlt), then calls GetTextureCacheSlot and
 *    configures the returned message-tex slot's alpha/flags fields for
 *    this screen's fade-in.
 * 5) Sets the wizard's own +0x30 state byte to 1 (ENTRY/ruleset-picker,
 *    matching UpdateVsSetupWizard's own documented state 1) and
 *    +0xB1C to a base of 0xF (4 always-available characters) OR'd with
 *    14 more bits gated on individual g_currentSaveSlot Bottle-Cap-
 *    unlock bits (+0x32/+0x33/+0x34, see include/game/SaveSlotState.h's
 *    own "+0x32 is a 50-bit Bottle Cap unlock bitmask" finding) - 18
 *    bits total, matching that file's own documented "18 = the real
 *    character count" for this same +0xB1C mask. The exact bit->
 *    character mapping isn't resolved here (out of this pass's scope);
 *    retail genuinely repeats one if-block per bit rather than looping
 *    a table, so that shape is preserved as-is rather than refactored.
 * 6) Same shape for +0xB20 (base 0xF OR'd with 7 more two-bit-OR'd
 *    conditions - 11 bits total, matching that same file's "11 = the
 *    real frog count").
 * 7) 3 calls to LayoutGlyphCellsLfLines copying lbl_8014A740's own +0x2C/+0x9C/
 *    +0x10C sub-tables into 3 0x300-byte text-panel buffers at the
 *    wizard's own +0x84/+0x384/+0x684, each storing its own return byte
 *    at +0x81/+0x82/+0x83.
 * 8) Resets the scene's own viewport (g_scene+0xC, same
 *    confirmed field as game/ScorecardStateInit.c's own "viewport"
 *    finding) via SetVec3(viewport, 0.0, 0.5, -1.4) then a 9-float
 *    identity-shaped basis write (+0xC..+0x2C). Retail preloads all 10
 *    distinct .sdata2 float constants referenced anywhere in the rest
 *    of the function (this identity write, the following +0x984..
 *    +0xB10 literal block, and the widget-init loop's own fixed
 *    fields) into 10 separate registers right after this call and
 *    reuses them throughout - same established pattern as
 *    game/UpdateVsSetupWizard.c's own documented "hoist repeated
 *    .sdata2 constants into locals" fix.
 * 9) A long straight-line block of literal float writes across the
 *    wizard's own +0x984..+0xB10 range initializing a small number of
 *    fixed on-screen highlight quads (current/target/rate/threshold-
 *    shaped, same layout as UpdateVsArenaSetupState.h's own
 *    VsArenaWidget, but this is a different top-level struct so not
 *    modeled as that same type) - transcribed in retail's own exact
 *    store order/values, including 2 genuine same-address double-writes
 *    (+0x984/+0x988 each get an initial value immediately superseded by
 *    a second store later in the same block).
 * 10) A do/while loop over all 0x59 entries of the shared lbl_8016CFEC
 *     {x,y} position grid, converting each u16 pair to floats and
 *     writing a 0x30-byte generic widget record (3 stacked current/
 *     target/rate/threshold-shaped quads) at the wizard's own
 *     +0xB24 + i*0x30.
 * 11) ConfigurePadRepeatState(1, 0xF, 8, 4), SetSyncDvdRead(), then a
 *     fade from opaque to transparent black on g_screenFadeOverlay, with
 *     the colors from lbl_8014A740 (see game/VsSetupStateRodata.h).
 * 12) Clears g_fadeState's own fade timer, and - only when the
 *     previous game state wasn't 0xC (GAME_STATE_JP_TITLE) - cycles
 *     the ambient sound channel through SetAmbientSoundChannel/
 *     UpdateAmbientSoundChannel, matching the same
 *     "already-confirmed caller" relationship game/
 *     AmbientSoundChannel.c's own top comment documents.
 * 13) g_frameTimeNeedsReset = 1.
 *
 * NonMatching, ~90% match (objdiff-cli, `diff -1
 * build/GKREB2/obj/auto_01_800810F0_text.o` against this compiled object -
 * not yet claimed in splits.txt/report.json). Prologue, every call
 * argument/signature, both bit-test masks, the message-tex-cache slot
 * setup, and the widget-init loop are all TRUE/byte-exact; the real
 * frame size (0x90) and register set (r28-r31 only, no float saves)
 * match exactly. The remaining gap is entirely inside the +0xC..+0x2C
 * viewport-basis write and the following +0x984..+0xB10 literal block:
 * retail INTERLEAVES each constant's load with its own immediate store
 * (load-store, load-store, ...), while this compile schedules all 10
 * distinct .sdata2 constant loads as one batch before any of the
 * stores - same values, same store targets, same store ORDER, just a
 * load/store interleaving-vs-batching tie-break plus the resulting
 * register-number differences. Tried: matching retail's exact first-
 * load order via local declaration/assignment order (helped, 86%->90%);
 * not yet tried: splitting the 10-local preload into several smaller
 * per-group scopes to discourage MWCC from batching all 10 loads
 * together, or a permuter run scoped to just this block.
 */
void InitVsSetupState(void) {
    VsSetupStateRodata *table = &lbl_8014A740;
    void *saveSlot = g_currentSaveSlot;
    Scene *scene = g_scene;
    VsSetupWizard *w;
    AlignedMtx44 unusedMtx;
    AlignedColor4f colorStart;
    AlignedColor4f colorEnd;
    u8 *grid;
    VsWizardIcon *icon;
    s32 i;
    u8 saveFlags32;
    u8 saveFlags33;
    f32 c494, c4AC, c3C8, c4D4, c4A8, c49C, c4DC, c4A4, c3F4, c4E0;

    w = Z_Malloc(0x9170);
    g_vsSetupState = w;
    memset(w, 0, 0x9170);
    memset(&g_levelTransitionParams, 0, 0xAC);

    ResetScene(scene);
    ResetFontAtlases();
    SetDvdReadMode(1);
    LoadStateScene(scene, &g_stateAssetTable[5], FALSE, NULL);
    RotYXZToMtx44(unusedMtx.m, -0.2f, PI_F, 0.0f);
    InitObjectPoolNodes(scene, w->poolNodes, 4);

    if (g_actorTable[0] != NULL) {
        Actor *slot = g_actorTable[0];
        s32 iconId = slot->param2;
        ShapeRecord *shape = scene->shapeTable->entries[iconId].shape;
        s32 texIndex = shape->firstPrimitive.textureId;
        DrawItemList *msgSlot = GetTextureCacheSlot(g_renderState.texBindingCache, texIndex);
        u8 alpha;

        msgSlot->transparency = 0.1f;
        alpha = (u8) ((1.0f - msgSlot->transparency) * 255.0f);
        msgSlot->defaultChanColor.rgba.a = alpha;
        msgSlot->color0C.rgba.a = alpha;
        msgSlot->unk1C = (u16) (msgSlot->unk1C | 0x10);
        msgSlot->items->unk4 = 3;
    }

    w->phase = 1;
    w->unlockedItems = 0xF;
    if (*(u8 *) ((u8 *) saveSlot + 0x32) & 0x08) {
        w->unlockedItems |= 0x10;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x32) & 0x10) {
        w->unlockedItems |= 0x20;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x32) & 0x20) {
        w->unlockedItems |= 0x40;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x10) {
        w->unlockedItems |= 0x80;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x20) {
        w->unlockedItems |= 0x100;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x40) {
        w->unlockedItems |= 0x200;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x80) {
        w->unlockedItems |= 0x400;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x01) {
        w->unlockedItems |= 0x800;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x02) {
        w->unlockedItems |= 0x1000;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x04) {
        w->unlockedItems |= 0x2000;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x08) {
        w->unlockedItems |= 0x4000;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x32) & 0x40) {
        w->unlockedItems |= 0x8000;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x32) & 0x80) {
        w->unlockedItems |= 0x10000;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x34) & 0x01) {
        w->unlockedItems |= 0x20000;
    }

    w->unlockedGroups = 0xF;
    saveFlags32 = *(u8 *) ((u8 *) saveSlot + 0x32);
    if ((saveFlags32 & 0x10) || (saveFlags32 & 0x20)) {
        w->unlockedGroups |= 0x10;
    }
    saveFlags33 = *(u8 *) ((u8 *) saveSlot + 0x33);
    if ((saveFlags33 & 0x10) || (saveFlags33 & 0x20)) {
        w->unlockedGroups |= 0x20;
    }
    saveFlags33 = *(u8 *) ((u8 *) saveSlot + 0x33);
    if ((saveFlags33 & 0x40) || (saveFlags33 & 0x80)) {
        w->unlockedGroups |= 0x40;
    }
    saveFlags33 = *(u8 *) ((u8 *) saveSlot + 0x33);
    if ((saveFlags33 & 0x01) || (saveFlags33 & 0x02)) {
        w->unlockedGroups |= 0x80;
    }
    saveFlags33 = *(u8 *) ((u8 *) saveSlot + 0x33);
    if ((saveFlags33 & 0x04) || (saveFlags33 & 0x08)) {
        w->unlockedGroups |= 0x100;
    }
    saveFlags32 = *(u8 *) ((u8 *) saveSlot + 0x32);
    if ((saveFlags32 & 0x40) || (saveFlags32 & 0x80)) {
        w->unlockedGroups |= 0x200;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x34) & 0x01) {
        w->unlockedGroups |= 0x400;
    }

    w->textLineCounts[0] = LayoutGlyphCellsLfLines(w->textCells[0], table->totalScoreModeText, 0x80, 0x14B, 0x1A);
    w->textLineCounts[1] = LayoutGlyphCellsLfLines(w->textCells[1], table->holeMatchModeText, 0x80, 0x14B, 0x1A);
    w->textLineCounts[2] = LayoutGlyphCellsLfLines(w->textCells[2], table->noHumanPlayerText, 0x80, 0x15F, 0x1A);

    {
        void *viewport = scene->activeView;

        *(u8 *) ((u8 *) viewport + 0x2F0) = 0;

        SetVec3(viewport, 0.0f, 0.5f, -1.4f);
        c494 = 1.0f;
        c4AC = 0.0f;
        c3C8 = 640.0f;
        c4D4 = 0.5f;
        c4A8 = 0.2f;
        c49C = 1.25f;
        c4DC = 0.00078125f;
        c4A4 = 255.0f;
        c3F4 = 128.0f;
        c4E0 = 0.015625f;
        *(f32 *) ((u8 *) viewport + 0xC) = c494;
        *(f32 *) ((u8 *) viewport + 0x10) = c4AC;
        *(f32 *) ((u8 *) viewport + 0x14) = c4AC;
        *(f32 *) ((u8 *) viewport + 0x18) = c4AC;
        *(f32 *) ((u8 *) viewport + 0x1C) = c494;
        *(f32 *) ((u8 *) viewport + 0x20) = c4AC;
        *(f32 *) ((u8 *) viewport + 0x24) = c4AC;
        *(f32 *) ((u8 *) viewport + 0x28) = c4AC;
        *(f32 *) ((u8 *) viewport + 0x2C) = c494;
    }

    w->panelX[0].target = c3C8;
    w->panelX[0].current = c3C8;
    w->panelX[0].rate = c4AC;
    w->panelX[0].threshold = c4D4;
    w->panelX[1].target = c3C8;
    w->panelX[1].current = c3C8;
    w->panelX[1].rate = c4AC;
    w->panelX[1].threshold = c4D4;
    w->panelX[2].target = c3C8;
    w->panelX[2].current = c3C8;
    w->panelX[2].rate = c4AC;
    w->panelX[2].threshold = c4D4;
    w->panelX[3].target = c3C8;
    w->panelX[3].current = c3C8;
    w->panelX[3].rate = c4AC;
    w->panelX[3].threshold = c4D4;
    w->playerPanelX[0].target = c3C8;
    w->playerPanelX[0].current = c3C8;
    w->playerPanelX[0].rate = c4AC;
    w->playerPanelX[0].threshold = c4D4;
    w->playerPanelX[1].target = c3C8;
    w->playerPanelX[1].current = c3C8;
    w->playerPanelX[1].rate = c4AC;
    w->playerPanelX[1].threshold = c4D4;
    w->playerPanelX[2].target = c3C8;
    w->playerPanelX[2].current = c3C8;
    w->playerPanelX[2].rate = c4AC;
    w->playerPanelX[2].threshold = c4D4;
    w->playerPanelX[3].target = c3C8;
    w->playerPanelX[3].current = c3C8;
    w->playerPanelX[3].rate = c4AC;
    w->playerPanelX[3].threshold = c4D4;
    w->panelX[0].target = c4AC;
    w->panelX[0].rate = c4A8;
    w->scoringChoices[0].scale.target = c49C;
    w->scoringChoices[0].scale.current = c49C;
    w->scoringChoices[0].scale.rate = c4AC;
    w->scoringChoices[0].scale.threshold = c4DC;
    w->scoringChoices[0].alpha.target = c4A4;
    w->scoringChoices[0].alpha.current = c4A4;
    w->scoringChoices[0].alpha.rate = c4AC;
    w->scoringChoices[0].alpha.threshold = c494;
    w->scoringChoices[1].scale.target = c494;
    w->scoringChoices[1].scale.current = c494;
    w->scoringChoices[1].scale.rate = c4AC;
    w->scoringChoices[1].scale.threshold = c4DC;
    w->scoringChoices[1].alpha.target = c4AC;
    w->scoringChoices[1].alpha.current = c4AC;
    w->scoringChoices[1].alpha.rate = c4AC;
    w->scoringChoices[1].alpha.threshold = c494;
    w->optionScale[0].target = c49C;
    w->optionScale[0].current = c49C;
    w->optionScale[0].rate = c4AC;
    w->optionScale[0].threshold = c4DC;
    w->optionAlpha[0].target = c4A4;
    w->optionAlpha[0].current = c4A4;
    w->optionAlpha[0].rate = c4AC;
    w->optionAlpha[0].threshold = c494;
    w->optionScale[1].target = c494;
    w->optionScale[1].current = c494;
    w->optionScale[1].rate = c4AC;
    w->optionScale[1].threshold = c4DC;
    w->optionAlpha[1].target = c3F4;
    w->optionAlpha[1].current = c3F4;
    w->optionAlpha[1].rate = c4AC;
    w->optionAlpha[1].threshold = c494;
    w->optionScale[2].target = c494;
    w->optionScale[2].current = c494;
    w->optionScale[2].rate = c4AC;
    w->optionScale[2].threshold = c4DC;
    w->optionAlpha[2].target = c3F4;
    w->optionAlpha[2].current = c3F4;
    w->optionAlpha[2].rate = c4AC;
    w->optionAlpha[2].threshold = c494;
    w->optionScale[3].target = c494;
    w->optionScale[3].current = c494;
    w->optionScale[3].rate = c4AC;
    w->optionScale[3].threshold = c4DC;
    w->optionAlpha[3].target = c3F4;
    w->optionAlpha[3].current = c3F4;
    w->optionAlpha[3].rate = c4AC;
    w->optionAlpha[3].threshold = c494;
    w->slotScale[0].target = c49C;
    w->slotScale[0].current = c49C;
    w->slotScale[0].rate = c4AC;
    w->slotScale[0].threshold = c4DC;
    w->slotScale[1].target = c494;
    w->slotScale[1].current = c494;
    w->slotScale[1].rate = c4AC;
    w->slotScale[1].threshold = c4DC;
    w->slotScale[2].target = c494;
    w->slotScale[2].current = c494;
    w->slotScale[2].rate = c4AC;
    w->slotScale[2].threshold = c4DC;
    w->slotScale[3].target = c494;
    w->slotScale[3].current = c494;
    w->slotScale[3].rate = c4AC;
    w->slotScale[3].threshold = c4DC;
    w->gridScale.target = c494;
    w->gridScale.current = c494;
    w->gridScale.rate = c4AC;
    w->gridScale.threshold = c4DC;

    grid = (u8 *) lbl_8016CFEC;
    icon = w->icons;
    for (i = 0; i < 0x59; i++) {
        f32 gx = (f32) *(u16 *) (grid + 0);

        icon->x.target = gx;
        icon->x.current = gx;
        icon->x.rate = c4AC;
        icon->x.threshold = c494;
        {
            f32 gy = (f32) *(u16 *) (grid + 2);

            grid += 4;
            icon->y.target = gy;
            icon->y.current = gy;
        }
        icon->y.rate = c4AC;
        icon->y.threshold = c494;
        icon->scale.target = c4AC;
        icon->scale.current = c4AC;
        icon->scale.rate = c4AC;
        icon->scale.threshold = c4E0;

        icon++;
    }

    ConfigurePadRepeatState(1, 0xF, 8, 4);
    SetSyncDvdRead();

    colorStart.c = table->fadeColorStart;
    colorEnd.c = table->fadeColorEnd;

    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, 1.0f, 0.5f);
    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;

    if (g_prevGameStateIndex != 0xC) {
        SetAmbientSoundChannel(0, 0);
        UpdateAmbientSoundChannel();
        SetAmbientSoundChannel(0, 3);
    }

    g_frameTimeNeedsReset = 1;
}



/**
 * @note Address: 0x80081D48
 * @note Size: 0x4C
 * @note Match: 100.00% (fuzzy)
 *
 * Snaps the scale of each of the player's 17 item icons to 1 if the item
 * is enabled, else 0. The row index is unsigned, which keeps retail's
 * per-entry multiply instead of a strength-reduced pointer.
 */
void ResetVsWizardItemScales(VsSetupWizard *wizard, s32 playerIndex) {
    s32 i;
    u32 row = playerIndex * 0x11;

    for (i = 0; i < 0x11; i++) {
        f32 value = wizard->itemEnabled[i] != 0 ? 1.0f : 0.0f;

        wizard->icons[row + i].scale.target = value;
        wizard->icons[row + i].scale.current = value;
    }
}

/* Defined after its users, which load it as retail does. */
const f32 lbl_8029E4A0 = 0.4f;
