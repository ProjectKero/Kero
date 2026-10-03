#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/PicwickState.h"
#include <dolphin/pad.h>
#include "m2c_macros.h"
#include "game/GameSystem.h"
#include "game/SaveSlotState.h"
#include "game/ScreenFadeOverlay.h"
#include "game/PicwickMenuGrid.h"
#include "game/UpdatePicwickScreenFrame.h"
#include "game/FadeUpPicwickOverlay.h"
#include "game/TickApproachIntegratorWidget.h"
#include "game/PicwickScreenData.h"
#include "game/GameState.h"
#include "game/PlayUISound.h"
#include "game/SetBgmVolume.h"
#include "game/SetSeVolume.h"
#include "game/Scene.h"
#include "game/RenderPipelineState.h"
#include "game/DrawGradientQuad.h"
#include "game/SetTevPresetA.h"
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/Message.h"
#include "game/DrawPicwickFrogsTab.h"
#include "game/DrawPicwickScreenFrame.h"
#include "game/FadeState.h"
#include "game/DrawPicwickScreenBackdrop.h"
#include "game/DrawPicwickItemsTab.h"
#include "game/DrawPicwickOptionsTab.h"
#include "game/DrawPicwickSelectionWindow.h"
#include "game/DolphinRuntimeState.h"
#include "game/DrawQuadAtCorners.h"
#include "game/DrawColoredQuadAtCorners.h"
#include "game/DrawMultilineText.h"
#include "game/LanguageStringTables.h"
#include "game/StateAssetTable.h"
#include "game/InitPadRumbleChannelTable.h"
#include "game/SetIndirectWord.h"
#include "game/DvdReadMode.h"
#include <string.h>
#include "doom/z_zone.h"
#include "game/AmbientSoundChannel.h"
#include "game/game.h"
#include "game/UpdateSceneViewProjection.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/ResetScene.h"
#include "game/LoadStateScene.h"
#include "game/SetVec3.h"
#include "game/FadeColors.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/Color4f.h"


/* set by game/ShopMenuGrid.c when leaving the Shop into Picwick via
 * PAD_BUTTON_X - gates which state PAD_BUTTON_B returns to below (back to
 * the Shop vs back to the course/hub screen). */
extern u8 lbl_8029C0C4;

/* Real 0xC4-byte table (u16[0x62]) - see game/PicwickState.c's own
 * InitPicwickState, which already independently confirmed this
 * type/size via game/PicwickState.c's own real disasm. Read here as
 * several small parallel {x, y} u16 pairs at fixed byte offsets, each
 * indexed by a per-tab list cursor - same access shape as
 * InitPicwickState's own "table-driven overrides" section. */

/* ForwardOneArgToSetSoundModeByte's real signature is void(void) (game/StereoMonoModeThunk.c,
 * byte-exact) - every real caller's own r3 setup is dead, confirmed at this
 * function's own 2 call sites (li r3,0/1 then bl, matching
 * game/OptionsMenu.c's own identical documented case). Declared locally
 * with the dead 1-arg shape to match retail's real bytes at the call site. */
#include "game/StereoMonoModeThunk.h"

/* Widget-highlight animation rate/position constants - same shared-constant
 * idiom as game/PicwickState.c/game/UpdateVsArenaSetupState.c (a small pool
 * of f32 statics reused across many widgets' rate/threshold fields). */


/* NOT confirmed to be a "timer reset value" (an earlier pass's guess) -
 * real disasm shows this loaded via `lfd` immediately before an
 * `xoris rX, rX, 0x8000` + `fsubs` sequence, the standard PPC unsigned-
 * int-to-double bias-constant trick; still unused in this file's own body
 * (0 real references vs retail's 29) - see this function's own top comment
 * "KNOWN OPEN GAP" section. */

/* Real named .sdata2 pooled constants (confirmed via m2c re-decompile
 * against a fresh disasm of this function) - this file previously used
 * bare `255.0f`/`28.0f`/`24.0f` literals, which compile to an anonymous
 * MWCC pool label at the exact same instruction position rather than a
 * relocation pointing at these real named symbols (the standing "always
 * fix, never accept" anonymous-vs-named pooled constant rule). */

/* Real 1-arg signature confirmed in game/UpdateVsArenaSetupState.c/
 * game/TickChannelApproachValues.c: `s32 TickApproachIntegratorWidget(f32 *approach)`
 * nudges approach[0] toward approach[1] by approach[2] each tick until
 * within approach[3] - the SAME {current, target, rate, threshold}
 * 4-float "approach-integrator" widget game/PicwickMenuGrid.c's own top
 * comment already documents for this exact state block (state+0xCC
 * onward), just not yet modeled as a named struct here (matching that
 * file's own established convention for this state block). */

/* Shared f32 constant pool - same "small pool of statics reused across
 * many widgets' rate/threshold fields" idiom game/PicwickMenuGrid.c's own
 * top comment already documents for this exact state block. */

/* The Picwick screen's layout tables (see game/PicwickScreenData.h). */
u16 g_picwickGridPos[0x62] = {
    0x0059, 0x00B4, 0x00BF, 0x00B4, 0x0125, 0x00B4, 0x018B, 0x00B4,
    0x01F1, 0x00B4, 0x0059, 0x00DF, 0x00BF, 0x00DF, 0x0125, 0x00DF,
    0x018B, 0x00DF, 0x01F1, 0x00DF, 0x0059, 0x010A, 0x00BF, 0x010A,
    0x0125, 0x010A, 0x018B, 0x010A, 0x01F1, 0x010A, 0x0059, 0x0135,
    0x00BF, 0x0135, 0x01F1, 0x0135, 0x011E, 0x0064, 0x015B, 0x0064,
    0x0198, 0x0064, 0x01D5, 0x0064, 0x0212, 0x0064, 0x0095, 0x001E,
    0x0159, 0x001E, 0x021D, 0x001E, 0x0053, 0x0061, 0x0090, 0x0061,
    0x00CD, 0x0061, 0x0064, 0x00B7, 0x00CA, 0x00B7, 0x0130, 0x00B7,
    0x0196, 0x00B7, 0x01FC, 0x00B7, 0x0064, 0x00F9, 0x00CA, 0x00F9,
    0x0130, 0x00F9, 0x0196, 0x00F9, 0x01FC, 0x00F9, 0x0064, 0x0133,
    0x00CA, 0x0133, 0x0130, 0x0133, 0x0196, 0x0133, 0x01FC, 0x0133,
    0x0504, 0x0301, 0x0002, 0x0405, 0x0301, 0x0002, 0x0504, 0x0908,
    0x0002, 0x0000,
};

TexturedRect g_picwickFrameRects[102] = {
    {28, 79, 540, 167, 0, 0, 16384, 2816},
    {28, 167, 100, 439, 0, 2816, 2304, 11520},
    {0, 0, 7, 272, 2304, 2816, 2528, 11520},
    {0, 0, 56, 48, 8192, 7680, 9984, 9216},
    {0, 0, 56, 48, 2816, 3072, 4608, 4608},
    {0, 0, 56, 48, 4608, 3072, 6400, 4608},
    {0, 0, 56, 48, 6400, 3072, 8192, 4608},
    {0, 0, 56, 48, 8192, 3072, 9984, 4608},
    {0, 0, 56, 48, 9984, 3072, 11776, 4608},
    {0, 0, 56, 48, 11776, 3072, 13568, 4608},
    {0, 0, 56, 48, 13568, 3072, 15360, 4608},
    {0, 0, 56, 48, 2816, 4608, 4608, 6144},
    {0, 0, 56, 48, 4608, 4608, 6400, 6144},
    {0, 0, 56, 48, 6400, 4608, 8192, 6144},
    {0, 0, 56, 48, 8192, 4608, 9984, 6144},
    {0, 0, 56, 48, 9984, 4608, 11776, 6144},
    {0, 0, 56, 48, 0, 0, 1792, 1536},
    {0, 0, 56, 48, 0, 0, 1792, 1536},
    {0, 0, 56, 48, 8192, 7680, 9984, 9216},
    {0, 0, 56, 48, 11776, 4608, 13568, 6144},
    {0, 0, 56, 48, 13568, 4608, 15360, 6144},
    {0, 0, 56, 48, 2816, 6144, 4608, 7680},
    {0, 0, 56, 48, 4608, 6144, 6400, 7680},
    {0, 0, 56, 48, 6400, 6144, 8192, 7680},
    {0, 0, 56, 48, 8192, 6144, 9984, 7680},
    {0, 0, 56, 48, 9984, 6144, 11776, 7680},
    {0, 0, 56, 48, 11776, 6144, 13568, 7680},
    {0, 0, 56, 48, 13568, 6144, 15360, 7680},
    {0, 0, 56, 48, 2816, 7680, 4608, 9216},
    {0, 0, 56, 48, 4608, 7680, 6400, 9216},
    {0, 0, 56, 48, 6400, 7680, 8192, 9216},
    {0, 0, 56, 48, 0, 0, 1792, 1536},
    {0, 0, 56, 48, 0, 0, 1792, 1536},
    {0, 0, 56, 48, 8192, 7680, 9984, 9216},
    {0, 0, 56, 48, 9984, 7680, 11776, 9216},
    {0, 0, 56, 48, 11776, 7680, 13568, 9216},
    {0, 0, 56, 48, 13568, 7680, 15360, 9216},
    {0, 0, 56, 48, 2816, 9216, 4608, 10752},
    {0, 0, 56, 48, 4608, 9216, 6400, 10752},
    {0, 0, 56, 48, 6400, 9216, 8192, 10752},
    {0, 0, 56, 48, 8192, 9216, 9984, 10752},
    {0, 0, 56, 48, 9984, 9216, 11776, 10752},
    {0, 0, 56, 48, 11776, 9216, 13568, 10752},
    {0, 0, 56, 48, 13568, 9216, 15360, 10752},
    {0, 0, 56, 48, 0, 13568, 1792, 15104},
    {0, 0, 56, 48, 1792, 13568, 3584, 15104},
    {0, 0, 56, 48, 0, 0, 1792, 1536},
    {0, 0, 56, 48, 0, 0, 1792, 1536},
    {0, 0, 8, 32, 15872, 11520, 16128, 12544},
    {0, 0, 16, 32, 15872, 12544, 16384, 13568},
    {126, 189, 302, 221, 0, 11520, 5632, 12544},
    {146, 220, 298, 252, 3072, 11776, 7936, 12800},
    {126, 252, 302, 284, 0, 12544, 5632, 13568},
    {146, 285, 298, 317, 7936, 11776, 12800, 12800},
    {126, 318, 302, 350, 0, 15104, 5632, 16128},
    {352, 189, 448, 221, 8704, 11520, 11776, 12544},
    {461, 189, 557, 221, 5632, 12544, 8704, 13568},
    {331, 224, 355, 248, 4352, 10752, 5120, 11520},
    {378, 224, 402, 248, 4352, 10752, 5120, 11520},
    {425, 224, 449, 248, 4352, 10752, 5120, 11520},
    {472, 224, 496, 248, 4352, 10752, 5120, 11520},
    {331, 255, 355, 279, 5120, 10752, 5888, 11520},
    {378, 255, 402, 279, 5120, 10752, 5888, 11520},
    {425, 255, 449, 279, 5120, 10752, 5888, 11520},
    {472, 255, 496, 279, 5120, 10752, 5888, 11520},
    {352, 285, 448, 317, 11776, 12544, 14848, 13568},
    {461, 285, 557, 317, 12800, 15104, 15872, 16128},
    {364, 318, 396, 350, 14848, 12544, 15872, 13568},
    {435, 318, 467, 350, 6656, 15104, 7680, 16128},
    {508, 318, 540, 350, 8704, 15104, 9728, 16128},
    {0, 0, 80, 40, 0, 15104, 2560, 16384},
    {0, 0, 80, 40, 2560, 15104, 5120, 16384},
    {0, 0, 80, 40, 5120, 15104, 7680, 16384},
    {352, 189, 448, 221, 5632, 11520, 8704, 12544},
    {461, 189, 557, 221, 11776, 11520, 14848, 12544},
    {331, 224, 355, 248, 2816, 10752, 3584, 11520},
    {378, 224, 402, 248, 2816, 10752, 3584, 11520},
    {425, 224, 449, 248, 2816, 10752, 3584, 11520},
    {472, 224, 496, 248, 2816, 10752, 3584, 11520},
    {331, 255, 355, 279, 3584, 10752, 4352, 11520},
    {378, 255, 402, 279, 3584, 10752, 4352, 11520},
    {425, 255, 449, 279, 3584, 10752, 4352, 11520},
    {472, 255, 496, 279, 3584, 10752, 4352, 11520},
    {352, 285, 448, 317, 8704, 12544, 11776, 13568},
    {461, 285, 557, 317, 9728, 15104, 12800, 16128},
    {364, 318, 396, 350, 14848, 11520, 15872, 12544},
    {435, 318, 467, 350, 5632, 15104, 6656, 16128},
    {508, 318, 540, 350, 7680, 15104, 8704, 16128},
    {96, 366, 232, 414, 3584, 13568, 7936, 15104},
    {284, 366, 428, 414, 7936, 13568, 12544, 15104},
    {471, 365, 583, 413, 12544, 13568, 16128, 15104},
    {0, 0, 32, 24, 15360, 6912, 16384, 7680},
    {0, 0, 32, 24, 15360, 3840, 16384, 4608},
    {0, 0, 32, 24, 15360, 6144, 16384, 6912},
    {0, 0, 32, 24, 15360, 3072, 16384, 3840},
    {0, 0, 32, 24, 15360, 4608, 16384, 5376},
    {0, 0, 32, 24, 15360, 5376, 16384, 6144},
    {0, 0, 32, 24, 15360, 5376, 16384, 6144},
    {0, 0, 32, 24, 15360, 8448, 16384, 9216},
    {0, 0, 32, 24, 15360, 8448, 16384, 9216},
    {0, 0, 32, 24, 15360, 7680, 16384, 8448},
    {0, 0, 32, 24, 15360, 7680, 16384, 8448},
};

TexturedRect g_picwickTabRects[45] = {
    {540, 79, 620, 439, 0, 0, 2560, 11520},
    {29, 30, 229, 78, 2560, 0, 8960, 1536},
    {225, 30, 425, 78, 2560, 1536, 8960, 3072},
    {421, 30, 621, 78, 2560, 3072, 8960, 4608},
    {29, 30, 229, 78, 8960, 0, 15360, 1536},
    {225, 30, 425, 78, 8960, 1536, 15360, 3072},
    {421, 30, 621, 78, 8960, 3072, 15360, 4608},
    {38, 270, 70, 334, 13312, 4608, 14336, 6656},
    {38, 270, 70, 334, 14336, 4608, 15360, 6656},
    {38, 207, 70, 335, 15360, 4608, 16384, 8704},
    {0, 0, 48, 56, 0, 11520, 1536, 13312},
    {1, 1, 47, 47, 2592, 8736, 4064, 10208},
    {1, 1, 47, 47, 4128, 8736, 5600, 10208},
    {1, 1, 47, 47, 5664, 8736, 7136, 10208},
    {1, 1, 47, 47, 7200, 8736, 8672, 10208},
    {1, 1, 47, 47, 8736, 8736, 10208, 10208},
    {1, 1, 47, 47, 10272, 8736, 11744, 10208},
    {1, 1, 47, 47, 11808, 8736, 13280, 10208},
    {1, 1, 47, 47, 13344, 8736, 14816, 10208},
    {1, 1, 47, 47, 14880, 8736, 16352, 10208},
    {1, 1, 47, 47, 2592, 10272, 4064, 11744},
    {1, 1, 47, 47, 4128, 10272, 5600, 11744},
    {1, 1, 47, 47, 5664, 10272, 7136, 11744},
    {1, 1, 47, 47, 7200, 10272, 8672, 11744},
    {1, 1, 47, 47, 8736, 10272, 10208, 11744},
    {1, 1, 47, 47, 10272, 10272, 11744, 11744},
    {1, 1, 47, 47, 11808, 10272, 13280, 11744},
    {1, 1, 47, 47, 13344, 10272, 14816, 11744},
    {0, 0, 48, 48, 14848, 10240, 16384, 11776},
    {0, 0, 16, 24, 15360, 0, 15872, 768},
    {0, 0, 16, 24, 15872, 0, 16384, 768},
    {0, 0, 16, 24, 15360, 768, 15872, 1536},
    {0, 0, 16, 24, 15872, 768, 16384, 1536},
    {0, 0, 16, 24, 15360, 1536, 15872, 2304},
    {0, 0, 16, 24, 15872, 1536, 16384, 2304},
    {0, 0, 16, 24, 15360, 2304, 15872, 3072},
    {0, 0, 16, 24, 15872, 2304, 16384, 3072},
    {0, 0, 16, 24, 15360, 3072, 15872, 3840},
    {0, 0, 16, 24, 15872, 3072, 16384, 3840},
    {75, 88, 267, 152, 2560, 6656, 8704, 8704},
    {275, 88, 595, 152, 2560, 4608, 12800, 6656},
    {1, 1, 207, 55, 8736, 6688, 15328, 8416},
    {146, 220, 298, 252, 3072, 11776, 7936, 12800},
    {146, 285, 298, 317, 7936, 11776, 12800, 12800},
    {0, 0, 48, 40, 1536, 11776, 3072, 13056},
};

TexturedRect g_picwickBadgeRects[18] = {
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
};

/**
 * @note Address: 0x8005B4A8
 * @note Size: 0x3F0
 * @note Match: 82.52% (fuzzy)
 *
 * The Picwick screen's (game state 4, see game/PicwickMenuGrid.c's own
 * top comment for the full screen writeup) real outer per-catch-up-frame
 * loop - NOT the "thin orchestrator" its own still-unclaimed placeholder
 * once suggested; this is the SAME real "refresh pad slots, update, tick
 * every crossfade/highlight widget" per-catch-up-frame shape
 * game/UpdateVsArenaSetupState.c's own UpdateVsArenaState already
 * establishes for a different screen (that file's own `state->pads[0] =
 * g_padStatus`-on-first-iteration idiom, confirmed identical across a
 * dozen sibling per-frame update functions project-wide - see e.g.
 * game/LevelStateUpdate.c/game/ResultsStateUpdate.c/game/
 * CourseSelectStateUpdate.c's own comments on the same convention).
 * Called once per frame from game/PicwickState_2.c's UpdatePicwickState
 * as `UpdatePicwickScreenFrame(g_picwickState, arg)` - `state` is therefore
 * `g_picwickState` (that file's own state-ID global, despite its local
 * `s32` typing there - a pre-existing, out-of-scope mistyping elsewhere,
 * not fixed here) and `frames` is the incoming per-catch-up-frame count.
 *
 * Each of the `frames` iterations:
 *  1. Refreshes the 4 cached PadSlot pointers at state+0x0/+0x4/+0x8/+0xC
 *     (player 0-3) - player 0 reuses the already-once-per-real-frame-
 *     refreshed `g_padStatus` on the FIRST iteration only (matching every
 *     sibling file's own identical idiom cited above), else re-polls via
 *     `UpdatePadSystem(0)`; players 1-3 always re-poll.
 *  2. Calls UpdatePicwickMenuGrid(state, state's own pad0) - the
 *     screen's real per-frame input/state-machine body (game/
 *     PicwickMenuGrid.c).
 *  3. Ticks all 0x71 (113) `{current, target, rate, threshold}` widget
 *     records from state+0xCC through state+0x7DC via TickApproachIntegratorWidget - the
 *     SAME shared approach-integrator every highlight-move/reset call in
 *     game/PicwickMenuGrid.c targets.
 *  4. Ticks the 3 tab-panel crossfade records (state+0x1C/+0x24/+0x2C,
 *     each a {accumulator, derived byte} pair via FadeUpPicwickOverlay/
 *     FadeDownPicwickOverlay - see that file's own comment): whichever tab is
 *     committed (state+0x7DD, 0=FROGS/1=ITEMS/2=OPTIONS) fades UP toward
 *     `0.23333335f`'s rate, the other two fade DOWN toward
 *     `0.13333334f`'s rate. The derived byte 4 bytes after each
 *     accumulator (+0x20/+0x28/+0x30) is exactly the gate byte game/
 *     DrawPicwickScreenFrame.c's own real draw dispatcher reads to decide whether to
 *     call DrawPicwickFrogsTab/its own still-unclaimed ITEMS/OPTIONS
 *     siblings that frame - confirmed cross-file via that function's own
 *     ground-truth disasm.
 *  5. Ticks a similar {accumulator, byte} pair at state+0x4C (fades DOWN
 *     while state+0x7DF's own mode byte is 6/OPTIONS, else fades UP) -
 *     exactly the same accumulator+byte pair game/DrawPicwickScreenFrame.c's own
 *     `state+0x50` gate reads for its own OPTIONS-tab-hide draw logic.
 *  6. While in mode 1 (the top-level tab bar): fades the tab-bar-icon
 *     highlight matching state+0x7DE's own 0-2 cursor UP (state+0x34/
 *     +0x3C/+0x44), the other two DOWN; in every other mode, fades all 3
 *     DOWN. These are the SAME 3 fields game/DrawPicwickScreenFrame.c's own draw
 *     dispatcher animates via a 3-iteration, +8-stride loop.
 *  7. Ticks the OPTIONS tab's own per-row highlight indicators the same
 *     way, keyed directly off the live save-slot settings rather than a
 *     cursor: `saveSlot+0x3E` bit 0 (Stereo/Mono) drives state+0x54/+0x5C;
 *     bit 2 (the 2nd on/off toggle, see include/game/GameSettings.h's own
 *     "likely Vibration" note) drives state+0xA4/+0xAC; BGM volume
 *     (`saveSlot+0xB6`, 0-3) and SE volume (`saveSlot+0xB7`, 0-3) each
 *     drive 4 per-level indicators at state+((level+9)*8+0x1C) and
 *     state+((level+0xD)*8+0x1C) respectively (fading up ONLY the segment
 *     exactly matching the current level); Controller Type
 *     (`saveSlot+0xC8`, 0-2) drives 3 more at state+((level+0x13)*8+0x1C)
 *     the same way - all independently cross-checked against game/
 *     OptionsMenu.c's own UpdateSoundOptionsMenu, which edits the
 *     SAME saveSlot fields in the SAME row order.
 *  8. Ticks the "row just changed" highlight-flash state machine at
 *     state+0x7E4/+0x7F0 (set to 1/`0.0f` by game/
 *     PicwickMenuGrid.c's own OPTIONS-row LEFT/RIGHT handlers): state 1
 *     counts +0x7F0 up by `0.033333335f` until it exceeds `0.2f`,
 *     then advances to state 2; state 2 keeps counting until it exceeds
 *     `0.4f`, then resets to state 0 (idle); any other value
 *     resets straight to 0.
 *  9. Unconditionally ticks the shared screen-fade overlay
 *     (`g_screenFadeOverlay`, see game/SetScreenFadeOverlayEasingType.c) via
 *     AdvanceScreenFadeOverlay, reusing the SAME `0.033333335f` per-frame
 *     delta as every widget above.
 *
 * Found via ground-truth disasm (build/GKREB2/asm/auto_01_8005B4A8_text.s)
 * + m2c (`UpdatePadSystem`/`AdvanceScreenFadeOverlay` were both recognized
 * automatically from already-landed sibling headers). NonMatching, honest
 * first cut for a function this size: every call target/field
 * offset/branch condition cross-checked directly against disasm; the
 * exact on-screen meaning of most of these fields beyond "fades some
 * highlight/indicator" is not independently confirmed from a screenshot
 * this pass (same tolerance game/PicwickMenuGrid.c's own top comment
 * already documents for this state block) - left with generic
 * offset-based comments rather than guessed field names.
 */
void UpdatePicwickScreenFrame(void *state, s32 frames) {
    void *saveSlot = g_currentSaveSlot;
    s32 frame;
    s32 i;
    u8 tab;
    u8 mode;
    u8 cursor;
    u8 flashState;

    for (frame = 0; frame < frames; frame++) {
        if (frame > 0) {
            M2C_FIELD(state, PadSlot **, 0) = UpdatePadSystem(0);
        } else {
            M2C_FIELD(state, PadSlot **, 0) = g_padStatus;
        }
        M2C_FIELD(state, PadSlot **, 4) = UpdatePadSystem(1);
        M2C_FIELD(state, PadSlot **, 8) = UpdatePadSystem(2);
        M2C_FIELD(state, PadSlot **, 0xC) = UpdatePadSystem(3);

        UpdatePicwickMenuGrid(state, M2C_FIELD(state, PadSlot **, 0));

        for (i = 0; i < 0x71; i++) {
            TickApproachIntegratorWidget((ApproachValue *) ((u8 *) state + 0xCC + i * 0x10));
        }

        tab = M2C_FIELD(state, u8 *, 0x7DD);
        if (tab == 0) {
            FadeUpPicwickOverlay((u8 *) state + 0x1C, 0.23333335f);
        } else {
            FadeDownPicwickOverlay((u8 *) state + 0x1C, (2.0f / 15.0f));
        }
        if (tab == 1) {
            FadeUpPicwickOverlay((u8 *) state + 0x24, 0.23333335f);
        } else {
            FadeDownPicwickOverlay((u8 *) state + 0x24, (2.0f / 15.0f));
        }
        if (tab == 2) {
            FadeUpPicwickOverlay((u8 *) state + 0x2C, 0.23333335f);
        } else {
            FadeDownPicwickOverlay((u8 *) state + 0x2C, (2.0f / 15.0f));
        }

        mode = M2C_FIELD(state, u8 *, 0x7DF);
        if (mode != 6) {
            FadeUpPicwickOverlay((u8 *) state + 0x4C, (1.0f / 6.0f));
        } else {
            FadeDownPicwickOverlay((u8 *) state + 0x4C, (1.0f / 6.0f));
        }

        if (mode == 1) {
            cursor = M2C_FIELD(state, u8 *, 0x7DE);
            if (cursor == 0) {
                FadeUpPicwickOverlay((u8 *) state + 0x34, 0.23333335f);
            } else {
                FadeDownPicwickOverlay((u8 *) state + 0x34, (2.0f / 15.0f));
            }
            if (cursor == 1) {
                FadeUpPicwickOverlay((u8 *) state + 0x3C, 0.23333335f);
            } else {
                FadeDownPicwickOverlay((u8 *) state + 0x3C, (2.0f / 15.0f));
            }
            if (cursor == 2) {
                FadeUpPicwickOverlay((u8 *) state + 0x44, 0.23333335f);
            } else {
                FadeDownPicwickOverlay((u8 *) state + 0x44, (2.0f / 15.0f));
            }
        } else {
            FadeDownPicwickOverlay((u8 *) state + 0x34, (2.0f / 15.0f));
            FadeDownPicwickOverlay((u8 *) state + 0x3C, (2.0f / 15.0f));
            FadeDownPicwickOverlay((u8 *) state + 0x44, (2.0f / 15.0f));
        }

        if (M2C_FIELD(saveSlot, u16 *, 0x3E) & 1) {
            FadeUpPicwickOverlay((u8 *) state + 0x54, (1.0f / 6.0f));
            FadeDownPicwickOverlay((u8 *) state + 0x5C, (2.0f / 15.0f));
        } else {
            FadeUpPicwickOverlay((u8 *) state + 0x5C, (1.0f / 6.0f));
            FadeDownPicwickOverlay((u8 *) state + 0x54, (2.0f / 15.0f));
        }

        for (i = 0; i < 4; i++) {
            if ((s32) M2C_FIELD(saveSlot, u8 *, 0xB6) == i) {
                FadeUpPicwickOverlay((u8 *) state + (i + 9) * 8 + 0x1C, 0.23333335f);
            } else {
                FadeDownPicwickOverlay((u8 *) state + (i + 9) * 8 + 0x1C, (2.0f / 15.0f));
            }
            if ((s32) M2C_FIELD(saveSlot, u8 *, 0xB7) == i) {
                FadeUpPicwickOverlay((u8 *) state + (i + 0xD) * 8 + 0x1C, 0.23333335f);
            } else {
                FadeDownPicwickOverlay((u8 *) state + (i + 0xD) * 8 + 0x1C, (2.0f / 15.0f));
            }
        }

        if (M2C_FIELD(saveSlot, u16 *, 0x3E) & 4) {
            FadeUpPicwickOverlay((u8 *) state + 0xA4, (1.0f / 6.0f));
            FadeDownPicwickOverlay((u8 *) state + 0xAC, (2.0f / 15.0f));
        } else {
            FadeUpPicwickOverlay((u8 *) state + 0xAC, (1.0f / 6.0f));
            FadeDownPicwickOverlay((u8 *) state + 0xA4, (2.0f / 15.0f));
        }

        for (i = 0; i < 3; i++) {
            if ((s32) M2C_FIELD(saveSlot, u8 *, 0xC8) == i) {
                FadeUpPicwickOverlay((u8 *) state + (i + 0x13) * 8 + 0x1C, 0.23333335f);
            } else {
                FadeDownPicwickOverlay((u8 *) state + (i + 0x13) * 8 + 0x1C, (2.0f / 15.0f));
            }
        }

        flashState = M2C_FIELD(state, u8 *, 0x7E4);
        switch (flashState) {
        case 1:
            M2C_FIELD(state, f32 *, 0x7F0) = (f32) (M2C_FIELD(state, f32 *, 0x7F0) + (1.0f / 30.0f));
            if (M2C_FIELD(state, f32 *, 0x7F0) > 0.2f) {
                M2C_FIELD(state, u8 *, 0x7E4) = 2;
            }
            break;
        case 2:
            M2C_FIELD(state, f32 *, 0x7F0) = (f32) (M2C_FIELD(state, f32 *, 0x7F0) + (1.0f / 30.0f));
            if (M2C_FIELD(state, f32 *, 0x7F0) > 0.4f) {
                M2C_FIELD(state, u8 *, 0x7E4) = 0;
            }
            break;
        default:
            M2C_FIELD(state, u8 *, 0x7E4) = 0;
            break;
        }

        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, (1.0f / 30.0f));
    }
}

/**
 * @note Address: 0x8005B898
 * @note Size: 0x249C
 * @note Match: 81.26% (fuzzy)
 *
 * The Picwick screen's (game state 4, see GAME_STATE_PICWICK in
 * include/game/GameState.h - the hub-world companion character
 * "Basket-kun"/"Picwick", a 3-tab FROGS/ITEMS/OPTIONS management menu)
 * real per-catch-up-frame state machine. Found via a fresh full-blob
 * candidate sweep (tools/m2c_sweep.py's find_candidates(), which lists
 * every STT_FUNC symbol living in dtk's auto_*.o passthrough objects -
 * i.e. every function with genuinely zero Object() claim) ranked by size
 * - the winner, 9372 bytes (~2340 instructions), the largest remaining
 * unclaimed function in the game at the time.
 *
 * NOT a fresh, unidentified function: game/sweep_data/sweep_data_8016A5F8.c's
 * own `jumptable_8016B37C` comment already named this address ("the same
 * large fn_8005B898/DrawPicwickScreenFrame-area 'Picwick' state functions") while
 * documenting a DIFFERENT table, and game/PicwickState_2.c's
 * `UpdatePicwickState` independently confirms the call chain: it
 * forwards to `UpdatePicwickScreenFrame(g_picwickState, arg)` (game/UpdatePicwickScreenFrame.c, now
 * decompiled - the real outer per-catch-up-frame pad-polling loop), which
 * in turn calls `fn_8005B898(ctx, ctx->pad0)` once per frame - this
 * function. `pad` is therefore always player 0's own cached PadSlot
 * (refreshed once per frame by the outer loop, matching
 * game/ShopMenuGrid.c's identical "player 0 uses the cached g_padStatus"
 * convention).
 *
 * Dispatches on `state`'s own mode byte (+0x7DF, set to 1 by
 * game/PicwickState.c's InitPicwickState) through the SAME real
 * 7-entry jump table (`jumptable_8016B37C`, already independently landed
 * in game/sweep_data/sweep_data_8016A5F8.c) that function's own comment
 * names: mode 0 is idle (jump target is literally this function's own
 * shared "do nothing, return" tail - confirmed via the jump table's own
 * `fn_8005B898 + 0x247C` entry landing exactly on that block), mode 1 is
 * the top-level tab bar (PAD_BUTTON_LEFT/RIGHT move a 0-2 tab highlight
 * cursor at +0x7DE, PAD_BUTTON_A commits it into the active tab byte at
 * +0x7DD, PAD_BUTTON_DOWN drills into whichever tab is committed: 0 =
 * FROGS -> mode 4, 1 = ITEMS -> mode 2 or 3, 2 = OPTIONS -> mode 6), modes
 * 2/3 are the ITEMS tab's browsing/pick-and-place sub-modes (a "pick an
 * item into a loadout" list-shift over `saveSlot`'s own +0x19/+0x1A/+0x1E
 * per-category counters - the SAME fields include/game/SaveSlotState.h's
 * own header comment already documents as "per-category Shop
 * item-collection counters"), modes 4/5 are the FROGS tab's equivalent
 * pick/browse sub-modes, and mode 6 is the OPTIONS tab - its own inner
 * switch on a 0-4 row cursor (+0x7E5) is independently confirmed via
 * game/OptionsMenu.c's `UpdateSoundOptionsMenu`, which edits the SAME
 * fields with the SAME row order (0 = stereo/mono via `ForwardOneArgToSetSoundModeByte`,
 * toggling `saveSlot+0x3E` bit 0; 1 = BGM volume 0-3 at `saveSlot+0xB6`
 * via SetBgmVolume; 2 = SE volume 0-3 at `saveSlot+0xB7` via
 * SetSeVolume; 3 = a 2nd on/off toggle at `saveSlot+0x3E` bit 2,
 * matching include/game/GameSettings.h's own "likely Vibration" note; 4 =
 * a 0-2 setting at `saveSlot+0xC8`, i.e. Controller Type) - this function
 * edits the live save-slot fields directly rather than going through
 * UpdateSoundOptionsMenu's own buffered copies in FrontEndState, so it's a
 * separate, simpler settings editor embedded in Picwick's own OPTIONS tab
 * rather than a literal call into that other menu.
 *
 * Every mode shares the same PAD_BUTTON_B handling: play sound 0x188, set
 * mode 0 (idle), and request a transition back to whichever screen we
 * came from - GAME_STATE_SHOP if `lbl_8029C0C4` (set by
 * game/ShopMenuGrid.c when it sent us here) is non-zero, else
 * GAME_STATE_WORLD_HUB. Every mode also gates ALL of its own input
 * handling behind `xHeld` (+0x7DC, recomputed fresh every mode from
 * `pad->held & PAD_BUTTON_X`) - the exact same "holding X suppresses menu
 * input" idiom game/OptionsMenu.c's own `menuState->xHeld` already
 * documents.
 *
 * The widget-highlight-move idiom seen throughout (`state+0xD0`/`+0xD4`
 * and `+0xE0`/`+0xE4`, always written together as a {newTargetX, rate}
 * pair) is the SAME `{current, target, rate, threshold}` 4-float
 * "approach-integrator" struct include/game/UpdateVsArenaSetupState.h's
 * own `VsArenaWidget` already establishes for a different screen (`current`
 * lives 4 bytes earlier, at +0xCC/+0xDC respectively, matching
 * InitPicwickState's own init pattern of writing +0xD0 and +0xCC to
 * the same value together, i.e. `current = target` for a no-animation
 * snap) - not modeled as a named struct here, kept as raw offsets to match
 * game/PicwickState.c's own established "opaque pointer, field layout not
 * fully confirmed" convention for this exact state block.
 *
 * NonMatching: real control flow, mode dispatch, and field offsets
 * cross-checked against direct disasm (build/GKREB2/asm/auto_01_8005B4A8_text.s
 * for the dispatch tail, and build/GKREB2/obj/game/PicwickMenuGrid.o's own
 * retail bytes/relocations directly for everything inside this function's
 * own range, via tools/elfutil.py raw_symbol_bytes+disasm). 1 real m2c bug
 * fixed throughout: every `PlayUISound` call site was mis-decompiled
 * with 2-6 bogus extra arguments (m2c unifying this function's ~30 call
 * sites under one over-permissive inferred signature) - the REAL signature
 * (`void PlayUISound(s32 soundId)`, already confirmed elsewhere, see
 * include/game/PlayUISound.h) takes exactly 1 argument; every other
 * "argument" m2c printed was a leftover/dead register value from
 * whichever earlier field read happened to still occupy that register,
 * not a real parameter (same dead-argument class as game/OptionsMenu.c's
 * own documented ForwardOneArgToSetSoundModeByte case). The 2 "reset N widgets to their
 * neutral position" blocks (17 slots AND 13 slots, both from `+0x5F0` - a
 * single shared scratch area reused by whichever tab is active, NOT two
 * separate `+0x5F0`/`+0x710` regions as an earlier pass guessed) are
 * written as clean `for` loops rather than m2c's raw unrolled-plus-
 * remainder shape, matching game/PicwickState.c's own documented
 * convention of letting MWCC reproduce -O4's real unroll shape from a
 * compile-time-bounded loop rather than hand-unrolling; confirmed via
 * retail's own compiled shape (16-unrolled-plus-1-tail-loop for the
 * 17-count, 12-plus-1 for the 13-count) and the reset guard's real
 * threshold (5, not the list's own trip count - a separate precondition).
 * The exact on-screen meaning of each tab's own list-scroll/pick sub-modes
 * (2-5) beyond "browses/reassigns a saveSlot-backed collection list" is
 * not independently confirmed from a screenshot this pass (unlike the
 * OPTIONS tab, which cross-checks cleanly against game/OptionsMenu.c) -
 * left with generic offset-based comments rather than guessed field names,
 * matching this project's own established tolerance for partially-
 * understood state blobs (see include/game/UpdateVsArenaSetupState.h's own
 * extensive `unkXX` usage).
 *
 * RESOLVED 2026-09-06 (3rd pass) - the "2 extra registers" whole-function
 * register-pressure gap 2 earlier passes had left as an unisolated "modes
 * 2-5, whole-mode granularity" open item was root-caused via systematic
 * bisection (stub every mode/handler down to nothing, reintroduce one at a
 * time, rebuild+check the prologue each step): it was NEVER modes 2/3/5 or
 * even most of mode 4 - it was exactly ONE block, mode 4's own
 * PAD_BUTTON_A handler's post-loop "commit the picked frog" block, which
 * cached `lastEntryX`/`lastEntryY` (both `g_picwickGridPos + 0x68`/`+0x6A`) in
 * named pointer locals reused both BEFORE and AFTER a `PlayUISound`
 * call - forcing MWCC to keep both resident in 2 more callee-saved GPRs
 * across the call boundary (retail's real disasm confirms it does NOT do
 * this: it re-derives both addresses fresh, via 2 more cheap SDA-relative
 * `lis`/`addi` pairs, after the call instead of keeping them live across
 * it). Removing just those 2 cached pointers - inlining the same
 * `g_picwickGridPos + 0x68/0x6A + cursor*4` computation directly at each of
 * the 2 (pre-call, post-call) use sites instead - restored retail's exact
 * narrow `stw r28-r31` prologue with zero other changes, fixing every
 * mode's persistent-register numbering at once (a cascading win: this
 * single fix realigns register numbers throughout the ENTIRE function, not
 * just mode 4, since the wide-vs-narrow frame choice is a single whole-
 * function decision). One remaining, separate, minor side effect NOT yet
 * chased further: the stack frame is still 0x20 bytes larger than retail's
 * (`-0x60` vs `-0x40`) because of an unrelated `stfd f31`/`psq_st f31`
 * pair - see the `0.4f` paired-single-hoisting note earlier in
 * this comment, a pre-existing, independently-documented MWCC redundancy-
 * elimination artifact from this SAME constant being referenced ~36 times
 * across the function, not a new issue introduced by this fix.
 *
 * UPDATE 2026-09-06: 2 more real, fixed issues found this pass. (1) The 2
 * "shift list" loops (case 2 PAD_BUTTON_A, case 4 PAD_BUTTON_A) cached
 * `entry`/`rec` as pointers incremented once per iteration; real disasm
 * shows retail instead RECOMPUTES both addresses fresh from the loop
 * index every iteration (`lhz r6, 0x2(r5)` off a freshly-added base+index,
 * not an incrementing pointer) - rewriting both loops to declare `entry`/
 * `rec` INSIDE the loop body, computed from the index each time, closed a
 * chunk of the register-pressure gap (raw diff count dropped, though the
 * `stmw r26` prologue itself is not yet fully resolved). (2) `0.4f`
 * (the shared widget-animation "rate" constant) was independently re-
 * loaded via its own `lfs` at EVERY store site - real disasm shows retail
 * loads it ONCE per block and reuses the same FPR for every store in that
 * block (e.g. both the D4 and E4 highlight-cursor fields, or all 2-3
 * per-record fields inside a loop iteration); this was NOT the same
 * "13 vs 5 1.2f gap" the previous pass's comment described -
 * re-counting via a clean rawdiff (not contaminated by objdiff's own
 * trailing relocation-summary section, which a naive grep can double-count
 * against) shows `1.2f`/`0.3f` were ALREADY 13-for-13 before
 * this pass; the STALE "13 vs 5" claim was corrected. The REAL, previously
 * uncounted gap was `0.4f` itself: retail references it 40 times,
 * this file's own compiled output referenced it 110 times (each site
 * reloading instead of caching) before this pass's fix - introducing a
 * local `f32 rate = 0.4f;` once per block (reused for every store
 * in that block) at every one of the ~24 sites closed this gap and
 * dropped 58.29% -> 59.21% (2239 -> 2198 real word diffs) in this one
 * pass. Side effect worth watching: MWCC's own redundancy elimination now
 * additionally hoists ONE of these many identical-valued locals into a
 * persistent, callee-saved paired-single register (`f31`, with a new
 * `stfd`+`psq_st` prologue save retail does NOT have) - a real, if minor,
 * NEW divergence from this fix, not chased further since the net effect
 * is still a clear improvement.
 *
 * (3) The SAME redundant-reload issue additionally applied to the 2 bulk
 * "reset N widgets" for-loops (17-slot ITEMS reset, 13-slot FROGS reset):
 * `1.0f` and `0.4f` are LOOP-INVARIANT (same value every
 * iteration) but were declared INSIDE the loop body, so retail's own
 * unrolled-plus-tail shape loads them ONCE for the whole loop while ours
 * reloaded per-iteration (17+13 = 30 redundant loads). Hoisting both to
 * `f32 origin = 1.0f; f32 rate = 0.4f;` BEFORE the `for`
 * (not just before the loop body) let MWCC's own unroller reuse one
 * loaded register across every unrolled copy, matching retail exactly -
 * `1.0f` went from 38 references (should be 10) to an exact
 * 10-for-10 match, and dropped 59.21% -> 61.09% (2198 -> 2142 real word
 * diffs) in this one pass alone - the single largest gain of this
 * session. `0.4f` is now 36 vs retail's 40 (close, a few sites
 * likely still cache at the wrong granularity - not fully chased).
 *
 * Separately, a genuinely unexplained real reference (29x `4503601774854144.0`,
 * an f64 in .sdata2 holding the classic signed-int-to-double magic-bias
 * constant 0x4330000080000000, plus 7x a sibling `lbl_8029DBC0` holding
 * the unsigned variant 0x4330000000000000) appears throughout every mode
 * including OPTIONS - this file's own (f32)(M2C_FIELD(...u16...)) casts
 * DO already compile to the identical bias-trick instruction sequence
 * (`lis 0x4330`/`xoris ...,0x8000`/`stw`/`lfd`/`fsubs`), just referencing
 * an MWCC-internal ANONYMOUS pool constant (`@512`-style) instead of this
 * named symbol - confirmed NOT a manual union/bias helper in retail's
 * source (both sides emit the identical automatic-conversion shape), so
 * the named-vs-anonymous split is a compiler pool-symbol-naming difference
 * whose triggering condition (why retail's copy of this SAME implicit
 * conversion resolves to a real named .sdata2 symbol) is still not
 * identified - a future pass should try compiling a case with the
 * constant referenced as an explicit named `extern const f64` literal
 * elsewhere in the same translation unit to see if MWCC's literal-pool
 * folding picks it up, or check whether this is a `-pool`/cflags
 * difference per the compiler-config playbook rather than a C-source-
 * level fix at all.
 *
 * SESSION 2026-09-06 (3rd pass), continued - after root-causing the
 * register-pressure gap above (61.09% -> 61.41%) and fixing a real
 * inverted-condition branch-layout bug in case 3's PAD_BUTTON_A handler
 * (the "success" 0x178 call was nested inside an early-return-on-fail
 * guard clause instead of a positive `if`, which compiles retail's real
 * 0x178/0x17C call sites in the OPPOSITE order - confirmed via ordered
 * linear-disasm+relocation cross-check, not the aligned text diff; fixed,
 * 61.41% -> 61.89%), this pass found ONE dominant remaining structural bug
 * class, confirmed via a systematic read-count audit (a script counting
 * every `lbz`/`lhz`/`lwz` off `r28` at each `state+0x7Dx`/`+0x7Ex` offset
 * in both retail's and our own compiled object): **retail re-reads nearly
 * every one of this function's own per-mode cursor/index/counter fields
 * (+0x7DE list-highlight, +0x7E0/+0x7E1/+0x7E2/+0x7E3 per-tab cursors,
 * +0x7E5 OPTIONS row, +0x7E6/+0x7E7 per-tab item counts) FRESH from memory
 * at every point of use, rather than caching the value in a local after
 * the initial read** - the same "don't cache, re-derive fresh" pattern
 * this project has documented before for pointer fields, but recurring
 * here at a much larger scale (retail had 36 MORE reads of `+0x7E1` alone,
 * 31 more of `+0x7E3`, spread across nearly every mode's own LEFT/RIGHT/
 * UP/DOWN navigation handler and the mode-1 tab-bar DOWN dispatch). Fixing
 * this - removing the cached `idx`/`count`/`cursor`/`row` local from each
 * handler and replacing every subsequent use (especially after a writeback
 * to the SAME field) with a fresh `M2C_FIELD(state, u8*, offset)` read -
 * closed the object's own real size gap from ~740 bytes short of retail's
 * true 9372 bytes down to 4 bytes short, and raised this function's fuzzy
 * match from 61.89% to 73.04% (raw word-diff count 2142 -> 2293... in an
 * absolute sense the count didn't drop much, since realigning register
 * numbers/instruction positions shifts WHICH words differ as much as it
 * reduces how many do - the object SIZE gap closing from ~740 to 4 bytes
 * is the more reliable signal of real progress here, not the raw diff
 * count alone). The single most extreme instance: case 3's ITEMS "pick an
 * item into a loadout" success block independently re-read `state+0x7E6`
 * (or recomputed `saveSlot+idx`) fresh for EVERY ONE of its ~8 field
 * stores plus the stock-decrement, never caching the `rec`/`item` pointer
 * at all - the exact mirror-image block in case 5 (FROGS tab, `+0x7E7`)
 * looks identical by inspection but did NOT respond the same way to the
 * identical rewrite (it closed the read-count gap but *grew* the object
 * past retail's real size and made the raw diff count measurably WORSE,
 * confirmed via `rawdiff` before/after - reverted, left in its prior,
 * partially-cached form) - a reminder that "looks like the same shape" is
 * not sufficient without re-verifying via `rawdiff`/object size after
 * every single instance, not just the first one that works.
 *
 * Also fixed along the way: `SetBgmVolume`/`SetSeVolume`'s own
 * call argument, and the post-decrement/increment mute-flag recheck, were
 * both being fed the cached `volume` local instead of a fresh
 * `state+0xB6`/`+0xB7` re-read (same fresh-read pattern, applied to the
 * OPTIONS tab).
 *
 * KNOWN REMAINING GAP, not yet root-caused: `saveSlot` and `inputBits`
 * still occupy `r30`/`r31` instead of retail's real `r29`/`r30` (`state`
 * itself IS correctly `r28`, confirmed byte-exact) - a pure register-
 * NUMBERING shift, not the earlier register-COUNT/frame-width bug (both
 * sides still use exactly 4 callee-saved GPRs, r28-r31). Bisection
 * (stubbing each mode 2-5 individually, then all of them at once down to
 * just mode 1 + mode 6) did NOT isolate a single culprit block the way
 * the earlier register-COUNT bug did - every configuration tried still
 * showed the same misalignment, including one where stubbing MORE code
 * made `state` itself regress too, suggesting a more diffuse, function-
 * wide register-allocation interaction rather than one fixable block. Left
 * for a future pass - try the permuter (this file is single-function and
 * has no raw `asm{}`, so it's a valid target, just a large/slow one given
 * the function's size), or a fresh declaration-order sweep of the top-
 * level locals against real ground truth. A second, smaller, pre-existing
 * side effect also remains: the stack frame is still 0x20 bytes wider than
 * retail's (`-0x60` vs `-0x40`) from the `0.4f` paired-single f31
 * hoist noted earlier in this comment.
 */
void UpdatePicwickMenuGrid(void *state, PadSlot *pad) {
    u32 held;
    s32 inputBits;
    void *saveSlot;
    s32 x, y;
    u8 mode;

    saveSlot = g_currentSaveSlot;
    inputBits = pad->trg;
    held = pad->held;

    if ((s8) pad->prevStickX < -0x1E) {
        if (M2C_FIELD(state, s32 *, 0x14) == 0) {
            inputBits |= PAD_BUTTON_LEFT;
        }
        M2C_FIELD(state, s32 *, 0x14) = (s8) pad->prevStickX + M2C_FIELD(state, s32 *, 0x14) + 0x1E;
    } else if ((s8) pad->prevStickX > 0x1E) {
        if (M2C_FIELD(state, s32 *, 0x14) == 0) {
            inputBits |= PAD_BUTTON_RIGHT;
        }
        M2C_FIELD(state, s32 *, 0x14) = ((s8) pad->prevStickX + M2C_FIELD(state, s32 *, 0x14)) - 0x1E;
    } else {
        M2C_FIELD(state, s32 *, 0x14) = 0;
    }

    if ((s8) pad->prevStickY < -0x1E) {
        if (M2C_FIELD(state, s32 *, 0x18) == 0) {
            inputBits |= PAD_BUTTON_DOWN;
        }
        M2C_FIELD(state, s32 *, 0x18) = (s8) pad->prevStickY + M2C_FIELD(state, s32 *, 0x18) + 0x1E;
    } else if ((s8) pad->prevStickY > 0x1E) {
        if (M2C_FIELD(state, s32 *, 0x18) == 0) {
            inputBits |= PAD_BUTTON_UP;
        }
        M2C_FIELD(state, s32 *, 0x18) = ((s8) pad->prevStickY + M2C_FIELD(state, s32 *, 0x18)) - 0x1E;
    } else {
        M2C_FIELD(state, s32 *, 0x18) = 0;
    }

    x = M2C_FIELD(state, s32 *, 0x14);
    if (x < -0x1F4) {
        inputBits |= PAD_BUTTON_LEFT;
        M2C_FIELD(state, s32 *, 0x14) = x + 0xC8;
    } else if (x > 0x1F4) {
        inputBits |= PAD_BUTTON_RIGHT;
        M2C_FIELD(state, s32 *, 0x14) = x - 0xC8;
    }
    y = M2C_FIELD(state, s32 *, 0x18);
    if (y < -0x1F4) {
        inputBits |= PAD_BUTTON_DOWN;
        M2C_FIELD(state, s32 *, 0x18) = y + 0xC8;
    } else if (y > 0x1F4) {
        inputBits |= PAD_BUTTON_UP;
        M2C_FIELD(state, s32 *, 0x18) = y - 0xC8;
    }

    mode = M2C_FIELD(state, u8 *, 0x7DF);
    switch (mode) {
    case 0: /* idle - PAD_BUTTON_B (below) is what leaves this state */
        break;

    case 1: /* tab bar: LEFT/RIGHT highlight a tab, A commits it, DOWN enters it */
        M2C_FIELD(state, u8 *, 0x7DC) = (u8) ((held >> 0xA) & 1);
        if (M2C_FIELD(state, u8 *, 0x7DC) == 0) {
            if (inputBits & PAD_BUTTON_B) {
                PlayUISound(0x188);
                M2C_FIELD(state, u8 *, 0x7DF) = 0;
                if (lbl_8029C0C4 != 0) {
                    g_nextGameStateIndex = GAME_STATE_SHOP;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                } else {
                    g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                }
                return;
            }
            if (inputBits & PAD_BUTTON_A) {
                M2C_FIELD(state, u8 *, 0x7DD) = M2C_FIELD(state, u8 *, 0x7DE);
                PlayUISound(0x178);
                return;
            }
            if (inputBits & PAD_BUTTON_DOWN) {
                u8 tab = M2C_FIELD(state, u8 *, 0x7DD);
                switch (tab) {
                case 0: { /* FROGS */
                    f32 rate = 0.4f;
                    f32 resetX = 1.2f;
                    f32 resetY = 0.3f;
                    M2C_FIELD(state, u8 *, 0x7E2) = (u8) (M2C_FIELD(state, u8 *, 0x7E7) - 1);
                    M2C_FIELD(state, u8 *, 0x7DF) = 4;
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E2) * 4 + 0x68) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E2) * 4 + 0x6A) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x710) = resetX;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x714) = resetY;
                    break;
                }
                case 1: /* ITEMS */
                    if (M2C_FIELD(state, u8 *, 0x7E6) != 0) {
                        f32 rate = 0.4f;
                        M2C_FIELD(state, u8 *, 0x7E0) = (u8) (M2C_FIELD(state, u8 *, 0x7E6) - 1);
                        M2C_FIELD(state, u8 *, 0x7DF) = 2;
                        M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E0) * 4 + 0x48) + 0x1A);
                        M2C_FIELD(state, f32 *, 0xD4) = rate;
                        M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E0) * 4 + 0x4A) + 0x10);
                        M2C_FIELD(state, f32 *, 0xE4) = rate;
                    } else {
                        f32 rate = 0.4f;
                        M2C_FIELD(state, u8 *, 0x7DF) = 3;
                        M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E1) * 4) + 0x1A);
                        M2C_FIELD(state, f32 *, 0xD4) = rate;
                        M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E1) * 4 + 2) + 0x10);
                        M2C_FIELD(state, f32 *, 0xE4) = rate;
                        M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F0) = 1.2f;
                        M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F4) = 0.3f;
                    }
                    break;
                case 2: /* OPTIONS */
                    M2C_FIELD(state, u8 *, 0x7DF) = 6;
                    break;
                }
                PlayUISound(0x184);
                return;
            }
            /* state->0x7DE is NOT cached across these reads - real disasm
             * shows retail re-reads it fresh (a plain `lbz`) at every use
             * after the decrement/increment writeback, rather than reusing
             * the already-computed new index value from a register (the
             * same "retail re-reads a field fresh instead of caching it"
             * pattern already confirmed repeatedly elsewhere in this file -
             * here pushed one level further: not just a pointer, the plain
             * scalar index itself is never kept in a local across 2+ uses). */
            if (inputBits & PAD_BUTTON_LEFT) {
                if (M2C_FIELD(state, u8 *, 0x7DE) != 0) {
                    f32 rate = 0.4f;
                    M2C_FIELD(state, u8 *, 0x7DE) = (u8) (M2C_FIELD(state, u8 *, 0x7DE) - 1);
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7DE) * 4 + 0x5C) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7DE) * 4 + 0x5E) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    PlayUISound(0x177);
                } else {
                    PlayUISound(0x17C);
                }
            }
            if (inputBits & PAD_BUTTON_RIGHT) {
                if (M2C_FIELD(state, u8 *, 0x7DE) < 2) {
                    f32 rate = 0.4f;
                    M2C_FIELD(state, u8 *, 0x7DE) = (u8) (M2C_FIELD(state, u8 *, 0x7DE) + 1);
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7DE) * 4 + 0x5C) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7DE) * 4 + 0x5E) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    PlayUISound(0x177);
                    return;
                }
                PlayUISound(0x17C);
                return;
            }
        }
        break;

    case 2: /* ITEMS: pick an item from the STOCKED-style list into a loadout */
        M2C_FIELD(state, u8 *, 0x7DC) = (u8) ((held >> 0xA) & 1);
        if (M2C_FIELD(state, u8 *, 0x7DC) == 0) {
            if (inputBits & PAD_BUTTON_B) {
                PlayUISound(0x188);
                M2C_FIELD(state, u8 *, 0x7DF) = 0;
                if (lbl_8029C0C4 != 0) {
                    g_nextGameStateIndex = GAME_STATE_SHOP;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                } else {
                    g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                }
                return;
            }
            if (inputBits & PAD_BUTTON_UP) {
                u8 idx = 1;
                f32 rate = 0.4f;
                M2C_FIELD(state, u8 *, 0x7DF) = 1;
                M2C_FIELD(state, u8 *, 0x7DE) = idx;
                M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, idx * 4 + 0x5C) + 0x1A);
                M2C_FIELD(state, f32 *, 0xD4) = rate;
                M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, idx * 4 + 0x5E) + 0x10);
                M2C_FIELD(state, f32 *, 0xE4) = rate;
                PlayUISound(0x184);
                return;
            }
            if (inputBits & PAD_BUTTON_DOWN) {
                u8 idx = M2C_FIELD(state, u8 *, 0x7E1);
                f32 rate = 0.4f;
                M2C_FIELD(state, u8 *, 0x7DF) = 3;
                M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, idx * 4) + 0x1A);
                M2C_FIELD(state, f32 *, 0xD4) = rate;
                M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, idx * 4 + 2) + 0x10);
                M2C_FIELD(state, f32 *, 0xE4) = rate;
                M2C_FIELD((u8 *) state + idx * 0x10, f32 *, 0x5F0) = 1.2f;
                M2C_FIELD((u8 *) state + idx * 0x10, f32 *, 0x5F4) = 0.3f;
                PlayUISound(0x184);
                return;
            }
            if (inputBits & PAD_BUTTON_A) {
                /* Shift saveSlot's own per-item "recently picked" list up by
                 * 1 (freeing the slot at the current cursor), then place the
                 * picked item's own {x, y} table position into either the
                 * "active" record (+0x230/+0x4A0) if it still has stock
                 * left (saveSlot+idx+0x1E != 0) or the "depleted" record
                 * (+0x110/+0x380) otherwise, bump its own stock counter
                 * (capped at 0x63), and re-target the highlight widget to
                 * either the new list end (no items left) or the current
                 * cursor's own new item. */
                u8 count = (u8) (M2C_FIELD(state, u8 *, 0x7E6) - 1);
                u8 cursor = M2C_FIELD(state, u8 *, 0x7E0);
                u8 pickedIdx = (u8) (M2C_FIELD((u8 *) saveSlot + cursor, u8 *, 0x19) - 1);
                u8 *pickedRecord;
                u8 stock;

                M2C_FIELD(state, u8 *, 0x7E6) = count;
                while (cursor < count) {
                    u8 *item = (u8 *) saveSlot + cursor;
                    u8 *entry = (u8 *) g_picwickGridPos + cursor * 4;
                    u8 *rec = (u8 *) state + cursor * 0x10;
                    u8 next = M2C_FIELD(item, u8 *, 0x1A);
                    f32 rate = 0.4f;
                    cursor += 1;
                    M2C_FIELD(item, u8 *, 0x19) = next;
                    M2C_FIELD(rec, f32 *, 0x230) = (f32) M2C_FIELD(entry, u16 *, 0x4C);
                    M2C_FIELD(rec, f32 *, 0x22C) = (f32) M2C_FIELD(entry, u16 *, 0x4C);
                    M2C_FIELD(rec, f32 *, 0x4A0) = (f32) M2C_FIELD(entry, u16 *, 0x4E);
                    M2C_FIELD(rec, f32 *, 0x49C) = (f32) M2C_FIELD(entry, u16 *, 0x4E);
                    M2C_FIELD(rec, f32 *, 0x230) = (f32) M2C_FIELD(entry, u16 *, 0x48);
                    M2C_FIELD(rec, f32 *, 0x234) = rate;
                    M2C_FIELD(rec, f32 *, 0x4A0) = (f32) M2C_FIELD(entry, u16 *, 0x4A);
                    M2C_FIELD(rec, f32 *, 0x4A4) = rate;
                }

                pickedRecord = (u8 *) saveSlot + pickedIdx;
                if (M2C_FIELD(pickedRecord, u8 *, 0x1E) != 0) {
                    u8 *itemEntry = (u8 *) g_picwickGridPos + cursor * 4;
                    u8 *dst = (u8 *) state + cursor * 0x10;
                    f32 rate = 0.4f;
                    M2C_FIELD((u8 *) state + cursor, s8 *, 0x7E8) = (s8) (pickedIdx + 1);
                    M2C_FIELD(dst, f32 *, 0x230) = (f32) M2C_FIELD(itemEntry, u16 *, 0x48);
                    M2C_FIELD(dst, f32 *, 0x22C) = (f32) M2C_FIELD(itemEntry, u16 *, 0x48);
                    M2C_FIELD(dst, f32 *, 0x4A0) = (f32) M2C_FIELD(itemEntry, u16 *, 0x4A);
                    M2C_FIELD(dst, f32 *, 0x49C) = (f32) M2C_FIELD(itemEntry, u16 *, 0x4A);
                    M2C_FIELD(dst, f32 *, 0x230) = (f32) M2C_FIELD(g_picwickGridPos, u16 *, pickedIdx * 4);
                    M2C_FIELD(dst, f32 *, 0x234) = rate;
                    M2C_FIELD(dst, f32 *, 0x4A0) = (f32) M2C_FIELD(g_picwickGridPos, u16 *, pickedIdx * 4 + 2);
                    M2C_FIELD(dst, f32 *, 0x4A4) = rate;
                } else {
                    u8 *itemEntry = (u8 *) g_picwickGridPos + cursor * 4;
                    u8 *dst = (u8 *) state + pickedIdx * 0x10;
                    f32 rate = 0.4f;
                    M2C_FIELD((u8 *) state + cursor, s8 *, 0x7E8) = 0;
                    M2C_FIELD(dst, f32 *, 0x110) = (f32) M2C_FIELD(itemEntry, u16 *, 0x48);
                    M2C_FIELD(dst, f32 *, 0x10C) = (f32) M2C_FIELD(itemEntry, u16 *, 0x48);
                    M2C_FIELD(dst, f32 *, 0x380) = (f32) M2C_FIELD(itemEntry, u16 *, 0x4A);
                    M2C_FIELD(dst, f32 *, 0x37C) = (f32) M2C_FIELD(itemEntry, u16 *, 0x4A);
                    M2C_FIELD(dst, f32 *, 0x110) = (f32) M2C_FIELD(g_picwickGridPos, u16 *, pickedIdx * 4);
                    M2C_FIELD(dst, f32 *, 0x114) = rate;
                    M2C_FIELD(dst, f32 *, 0x380) = (f32) M2C_FIELD(g_picwickGridPos, u16 *, pickedIdx * 4 + 2);
                    M2C_FIELD(dst, f32 *, 0x384) = rate;
                }

                M2C_FIELD((u8 *) saveSlot + M2C_FIELD(state, u8 *, 0x7E6), s8 *, 0x19) = 0;
                stock = M2C_FIELD(pickedRecord, u8 *, 0x1E);
                if (stock < 0x63) {
                    M2C_FIELD(pickedRecord, u8 *, 0x1E) = (u8) (stock + 1);
                }

                if (M2C_FIELD(state, u8 *, 0x7E6) == 0) {
                    f32 rate = 0.4f;
                    M2C_FIELD(state, u8 *, 0x7DF) = 3;
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E1) * 4) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E1) * 4 + 2) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F0) = 1.2f;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F4) = 0.3f;
                    PlayUISound(0x184);
                } else if (M2C_FIELD(state, u8 *, 0x7E0) >= M2C_FIELD(state, u8 *, 0x7E6)) {
                    f32 rate = 0.4f;
                    M2C_FIELD(state, u8 *, 0x7E0) = (u8) (M2C_FIELD(state, u8 *, 0x7E0) - 1);
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E0) * 4 + 0x48) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E0) * 4 + 0x4A) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                }
                PlayUISound(0x178);
                return;
            }
            if (inputBits & PAD_BUTTON_LEFT) {
                if (M2C_FIELD(state, u8 *, 0x7E0) != 0) {
                    f32 rate = 0.4f;
                    M2C_FIELD(state, u8 *, 0x7E0) = (u8) (M2C_FIELD(state, u8 *, 0x7E0) - 1);
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E0) * 4 + 0x48) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E0) * 4 + 0x4A) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    PlayUISound(0x184);
                } else {
                    PlayUISound(0x17C);
                }
            }
            if (inputBits & PAD_BUTTON_RIGHT) {
                if ((s32) M2C_FIELD(state, u8 *, 0x7E0) < (s32) (M2C_FIELD(state, u8 *, 0x7E6) - 1)) {
                    f32 rate = 0.4f;
                    M2C_FIELD(state, u8 *, 0x7E0) = (u8) (M2C_FIELD(state, u8 *, 0x7E0) + 1);
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E0) * 4 + 0x48) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E0) * 4 + 0x4A) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    PlayUISound(0x184);
                    return;
                }
                PlayUISound(0x17C);
                return;
            }
        }
        break;

    case 3: /* ITEMS: browse the empty/default list state */
        M2C_FIELD(state, u8 *, 0x7DC) = (u8) ((held >> 0xA) & 1);
        if (M2C_FIELD(state, u8 *, 0x7DC) == 0) {
            if (inputBits & PAD_BUTTON_B) {
                PlayUISound(0x188);
                M2C_FIELD(state, u8 *, 0x7DF) = 0;
                if (lbl_8029C0C4 != 0) {
                    g_nextGameStateIndex = GAME_STATE_SHOP;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                } else {
                    g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                }
                return;
            }
            if ((inputBits & PAD_BUTTON_UP) && M2C_FIELD(state, u8 *, 0x7E1) < 5) {
                /* Reset all 17 ITEMS-list widgets to their neutral origin,
                 * matching game/PicwickState.c's own "reset a run of
                 * VsArenaWidget-style records" idiom. Confirmed via real
                 * disasm (build/GKREB2/obj/game/PicwickMenuGrid.o): the
                 * guard threshold is 5 (not 0x11 - that was a stale guess),
                 * and the 17 records live at state+0x5F0 directly (NOT
                 * +0x100 - that extra base offset was a real bug), 0x10
                 * bytes apart, compiled as 16 unrolled stores plus a real
                 * 1-iteration tail loop for the 17th (index 16). */
                u32 i;
                f32 origin = 1.0f;
                f32 rate = 0.4f;
                for (i = 0; i < 17; i++) {
                    u8 *rec = (u8 *) state + i * 0x10;
                    M2C_FIELD(rec, f32 *, 0x5F0) = origin;
                    M2C_FIELD(rec, f32 *, 0x5F4) = rate;
                }
                {
                    f32 rate = 0.4f;
                    if (M2C_FIELD(state, u8 *, 0x7E6) != 0) {
                        M2C_FIELD(state, u8 *, 0x7E0) = (u8) (M2C_FIELD(state, u8 *, 0x7E6) - 1);
                        M2C_FIELD(state, u8 *, 0x7DF) = 2;
                        M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E0) * 4 + 0x48) + 0x1A);
                        M2C_FIELD(state, f32 *, 0xD4) = rate;
                        M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E0) * 4 + 0x4A) + 0x10);
                        M2C_FIELD(state, f32 *, 0xE4) = rate;
                    } else {
                        M2C_FIELD(state, u8 *, 0x7DF) = 1;
                        M2C_FIELD(state, u8 *, 0x7DE) = 1;
                        M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, 1 * 4 + 0x5C) + 0x1A);
                        M2C_FIELD(state, f32 *, 0xD4) = rate;
                        M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, 1 * 4 + 0x5E) + 0x10);
                        M2C_FIELD(state, f32 *, 0xE4) = rate;
                    }
                }
                PlayUISound(0x184);
                return;
            }
            if (inputBits & PAD_BUTTON_A) {
                /* Retail duplicates the "can't pick this item" fail sound
                 * across 2 SEPARATE call sites - one for idx>0x10, one
                 * shared by the count>=5/no-stock guard below - rather than
                 * merging them into one shared trailing call the way a
                 * natural nested-if would. Confirmed via real disasm
                 * (a `bl PlayUISound` this file's compiled output was
                 * missing outright, not just a register/branch-shape
                 * residual). Matching that exact duplication here.
                 *
                 * The 2nd guard is a POSITIVE-sense nested if (success block
                 * inside `if (count<5 && hasStock)`), not an early-return on
                 * the failure condition - confirmed via a real ordered-call
                 * cross-check (build/GKREB2/obj's own linear disasm): the
                 * compiled `0x178`/`0x17C` PlayUISound call SITES are
                 * laid out in the OPPOSITE order from a naive early-return
                 * guard clause (retail emits the SUCCESS block's own 0x178
                 * call BEFORE the 2nd guard's 0x17C fail call in the
                 * compiled instruction stream), which only happens when the
                 * source nests the success path inside a positive `if`
                 * rather than returning early on the negated condition. */
                u8 idx = M2C_FIELD(state, u8 *, 0x7E1);
                u8 count;
                if (idx > 0x10) {
                    PlayUISound(0x17C);
                    return;
                }
                count = M2C_FIELD(state, u8 *, 0x7E6);
                if (count < 5 && M2C_FIELD((u8 *) saveSlot + idx, u8 *, 0x1E) != 0) {
                    /* Neither `count`/`state+0x7E6` NOR `item`/`saveSlot+idx`
                     * is cached in a pointer local across this block - real
                     * disasm shows EVERY ONE of the ~8 field stores below
                     * (plus the item->0x1E decrement) independently re-reads
                     * state->0x7E6 (or recomputes saveSlot+idx) fresh via
                     * its own `lbz`, rather than reusing one already-
                     * computed `rec`/`item` pointer - the same "retail
                     * re-reads instead of caching" pattern this whole file
                     * has confirmed repeatedly, here at its most extreme
                     * (every single field access, not just a handful). */
                    u16 x = (u16) M2C_FIELD(g_picwickGridPos, u16 *, idx * 4);
                    u16 y = M2C_FIELD(g_picwickGridPos, u16 *, idx * 4 + 2);
                    f32 rate = 0.4f;
                    M2C_FIELD((u8 *) saveSlot + M2C_FIELD(state, u8 *, 0x7E6), s8 *, 0x19) = (s8) (idx + 1);
                    M2C_FIELD((u8 *) saveSlot + idx, u8 *, 0x1E) = (u8) (M2C_FIELD((u8 *) saveSlot + idx, u8 *, 0x1E) - 1);
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E6) * 0x10, f32 *, 0x230) = (f32) x;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E6) * 0x10, f32 *, 0x22C) = (f32) x;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E6) * 0x10, f32 *, 0x4A0) = (f32) y;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E6) * 0x10, f32 *, 0x49C) = (f32) y;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E6) * 0x10, f32 *, 0x230) = (f32) M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E6) * 4);
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E6) * 0x10, f32 *, 0x234) = rate;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E6) * 0x10, f32 *, 0x4A0) = (f32) M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E6) * 4 + 2);
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E6) * 0x10, f32 *, 0x4A4) = rate;
                    M2C_FIELD(state, u8 *, 0x7E6) = (u8) (M2C_FIELD(state, u8 *, 0x7E6) + 1);
                    PlayUISound(0x178);
                    return;
                }
                PlayUISound(0x17C);
                return;
            }
            /* A 2nd, distinct PAD_BUTTON_UP handler (confirmed via m2c
             * re-decompile against a synthetic jumptable_8016B37C stand-in,
             * since that data is now claimed elsewhere as real C and no
             * longer available as a raw auto-blob for m2c's usual cross-
             * object jtbl lookup) - completely missing from this file
             * before. UP is tested a SECOND time (independent of the
             * bulk-reset block above, which only fires when idx<5): with
             * idx>4, it "scroll up by one page of 5" (idx-5), snapping to
             * 0xE specifically when idx was already at the max (0x11) -
             * NOT idx-5=0xC, a genuine special-cased wrap value, not a
             * plain modular subtraction. Every one of these page-scroll
             * moves also resets the widget being navigated AWAY FROM back
             * to 1.0f/0.4f (the same "neutral origin" pair
             * the bulk reset above uses) before setting the new position's
             * own widget to 1.2f/0.3f (a distinct "reset to
             * origin, about to animate in" pair) - this is the real source
             * of the previously-documented "13 total 1.2f
             * references vs 5 modeled" gap, split across this handler,
             * PAD_BUTTON_DOWN below (also previously entirely missing),
             * and case 5's mirror-image FROGS list. */
            if (inputBits & PAD_BUTTON_UP) {
                if (M2C_FIELD(state, u8 *, 0x7E1) > 4) {
                    f32 rate = 0.4f;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F0) = 1.0f;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F4) = rate;
                    M2C_FIELD(state, u8 *, 0x7E1) = (M2C_FIELD(state, u8 *, 0x7E1) < 0x11) ? (u8) (M2C_FIELD(state, u8 *, 0x7E1) - 5) : 0xE;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F0) = 1.2f;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F4) = 0.3f;
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E1) * 4) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E1) * 4 + 2) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    PlayUISound(0x184);
                } else {
                    PlayUISound(0x17C);
                }
            }
            /* PAD_BUTTON_DOWN: mirror image of the UP page-scroll above
             * (idx+5), with the same kind of special-cased snap values near
             * the top of the range (0xC->0x10, >0xC->0x11) rather than a
             * plain +5 throughout - also entirely missing before. */
            if (inputBits & PAD_BUTTON_DOWN) {
                if (M2C_FIELD(state, u8 *, 0x7E1) < 0xF) {
                    f32 rate = 0.4f;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F0) = 1.0f;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F4) = rate;
                    if (M2C_FIELD(state, u8 *, 0x7E1) < 0xC) {
                        M2C_FIELD(state, u8 *, 0x7E1) = (u8) (M2C_FIELD(state, u8 *, 0x7E1) + 5);
                    } else if (M2C_FIELD(state, u8 *, 0x7E1) == 0xC) {
                        M2C_FIELD(state, u8 *, 0x7E1) = 0x10;
                    } else {
                        M2C_FIELD(state, u8 *, 0x7E1) = 0x11;
                    }
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F0) = 1.2f;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F4) = 0.3f;
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E1) * 4) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E1) * 4 + 2) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    PlayUISound(0x184);
                } else {
                    PlayUISound(0x17C);
                }
            }
            if (inputBits & PAD_BUTTON_LEFT) {
                if (M2C_FIELD(state, u8 *, 0x7E1) != 0) {
                    /* Reset the widget being navigated AWAY FROM back to
                     * 1.0f/0.4f before moving - see the
                     * PAD_BUTTON_UP handler above for the fuller writeup;
                     * this single-step LEFT/RIGHT case was ALSO missing
                     * this reset before (previously only updated the D0-E4
                     * highlight cursor, never the per-item widget). */
                    f32 rate = 0.4f;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F0) = 1.0f;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F4) = rate;
                    M2C_FIELD(state, u8 *, 0x7E1) = (u8) (M2C_FIELD(state, u8 *, 0x7E1) - 1);
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F0) = 1.2f;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F4) = 0.3f;
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E1) * 4) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E1) * 4 + 2) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    PlayUISound(0x184);
                } else {
                    PlayUISound(0x17C);
                }
            }
            if (inputBits & PAD_BUTTON_RIGHT) {
                if (M2C_FIELD(state, u8 *, 0x7E1) < 0x11) {
                    f32 rate = 0.4f;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F0) = 1.0f;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F4) = rate;
                    M2C_FIELD(state, u8 *, 0x7E1) = (u8) (M2C_FIELD(state, u8 *, 0x7E1) + 1);
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F0) = 1.2f;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E1) * 0x10, f32 *, 0x5F4) = 0.3f;
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E1) * 4) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E1) * 4 + 2) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    PlayUISound(0x184);
                    return;
                }
                PlayUISound(0x17C);
                return;
            }
        }
        break;

    case 4: /* FROGS: browse/pick sub-mode */
        M2C_FIELD(state, u8 *, 0x7DC) = (u8) ((held >> 0xA) & 1);
        if (M2C_FIELD(state, u8 *, 0x7DC) == 0) {
            if (inputBits & PAD_BUTTON_B) {
                PlayUISound(0x188);
                M2C_FIELD(state, u8 *, 0x7DF) = 0;
                if (lbl_8029C0C4 != 0) {
                    g_nextGameStateIndex = GAME_STATE_SHOP;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                } else {
                    g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                }
                return;
            }
            if (inputBits & PAD_BUTTON_A) {
                if (M2C_FIELD(state, u8 *, 0x7E7) > 1) {
                    u8 anchor = M2C_FIELD(state, u8 *, 0x7E2);
                    u8 last = (u8) (M2C_FIELD((u8 *) saveSlot + anchor, u8 *, 6) - 1);
                    u8 count;

                    M2C_FIELD((u8 *) saveSlot + last, s8 *, 9) = 3;
                    M2C_FIELD(state, u8 *, 0x7E7) = (u8) (M2C_FIELD(state, u8 *, 0x7E7) - 1);
                    count = M2C_FIELD(state, u8 *, 0x7E7);

                    while (anchor < count) {
                        u8 *item = (u8 *) saveSlot + anchor;
                        u8 *entry = (u8 *) g_picwickGridPos + anchor * 4;
                        u8 *rec = (u8 *) state + anchor * 0x10;
                        u8 next = M2C_FIELD(item, u8 *, 7);
                        f32 rate = 0.4f;
                        anchor += 1;
                        M2C_FIELD(item, u8 *, 6) = next;
                        M2C_FIELD(rec, f32 *, 0x350) = (f32) M2C_FIELD(entry, u16 *, 0x6C);
                        M2C_FIELD(rec, f32 *, 0x34C) = (f32) M2C_FIELD(entry, u16 *, 0x6C);
                        M2C_FIELD(rec, f32 *, 0x5C0) = (f32) M2C_FIELD(entry, u16 *, 0x6E);
                        M2C_FIELD(rec, f32 *, 0x5BC) = (f32) M2C_FIELD(entry, u16 *, 0x6E);
                        M2C_FIELD(rec, f32 *, 0x350) = (f32) M2C_FIELD(entry, u16 *, 0x68);
                        M2C_FIELD(rec, f32 *, 0x354) = rate;
                        M2C_FIELD(rec, f32 *, 0x5C0) = (f32) M2C_FIELD(entry, u16 *, 0x6A);
                        M2C_FIELD(rec, f32 *, 0x5C4) = rate;
                    }

                    {
                        /* lastEntryX/lastEntryY (g_picwickGridPos+0x68/+0x6A) are
                         * NOT cached across the PlayUISound(0x178) call
                         * below - real disasm confirms retail re-derives both
                         * addresses fresh after the call (a cheap SDA-
                         * relative lis/addi each) rather than keeping them
                         * resident in 2 more callee-saved registers across a
                         * function call boundary. Caching them was the real
                         * root cause of this function's whole-function
                         * "2 extra registers" register-pressure gap (this
                         * mode's own PAD_BUTTON_A handler is the ONLY one of
                         * modes 2-5 that actually needs it - confirmed by
                         * bisection: stubbing every other mode/handler still
                         * reproduced the wide stmw r26 prologue as long as
                         * this exact block was present, and removing only
                         * this block's 2 cached pointers - keeping
                         * everything else identical - restored retail's
                         * narrow stw r28-r31 prologue outright). */
                        u8 cursor = M2C_FIELD(state, u8 *, 0x7E2);
                        u8 *dst = (u8 *) state + last * 0x10;
                        u8 *entry2 = (u8 *) g_picwickGridPos + last * 4;
                        f32 rate = 0.4f;

                        M2C_FIELD(dst, f32 *, 0x280) = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x68 + cursor * 4);
                        M2C_FIELD(dst, f32 *, 0x27C) = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x68 + cursor * 4);
                        M2C_FIELD(dst, f32 *, 0x4F0) = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x6A + cursor * 4);
                        M2C_FIELD(dst, f32 *, 0x4EC) = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x6A + cursor * 4);
                        M2C_FIELD(dst, f32 *, 0x280) = (f32) M2C_FIELD(entry2, u16 *, 0x74);
                        M2C_FIELD(dst, f32 *, 0x284) = rate;
                        M2C_FIELD(dst, f32 *, 0x4F0) = (f32) M2C_FIELD(entry2, u16 *, 0x76);
                        M2C_FIELD(dst, f32 *, 0x4F4) = rate;
                        M2C_FIELD((u8 *) saveSlot + anchor, s8 *, 6) = 0;
                        PlayUISound(0x178);

                        if (cursor >= M2C_FIELD(state, u8 *, 0x7E7)) {
                            cursor -= 1;
                            M2C_FIELD(state, u8 *, 0x7E2) = cursor;
                            M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, 0x68 + cursor * 4) + 0x1A);
                            M2C_FIELD(state, f32 *, 0xD4) = rate;
                            M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, 0x6A + cursor * 4) + 0x10);
                            M2C_FIELD(state, f32 *, 0xE4) = rate;
                            PlayUISound(0x184);
                            return;
                        }
                    }
                } else {
                    PlayUISound(0x17C);
                    return;
                }
            }
            if (inputBits & PAD_BUTTON_UP) {
                /* UP/DOWN were SWAPPED here (a real inverted-condition bug,
                 * confirmed via m2c re-decompile): UP commits to the tab
                 * bar (mode 1, tab-highlight index 0), DOWN drills into the
                 * ITEMS/OPTIONS-style "browse the empty FROGS list" mode 5 -
                 * the OPPOSITE of what this file previously had each key
                 * doing. */
                u8 idx = M2C_FIELD(state, u8 *, 0x7E2);
                f32 rate = 0.4f;
                M2C_FIELD(state, u8 *, 0x7DF) = 1;
                M2C_FIELD(state, u8 *, 0x7DE) = 0;
                M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, 0) + 0x1A);
                M2C_FIELD(state, f32 *, 0xD4) = rate;
                M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, 2) + 0x10);
                M2C_FIELD(state, f32 *, 0xE4) = rate;
                PlayUISound(0x184);
                return;
            }
            if (inputBits & PAD_BUTTON_DOWN) {
                f32 rate = 0.4f;
                M2C_FIELD(state, u8 *, 0x7DF) = 5;
                M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E3) * 4) + 0x1A);
                M2C_FIELD(state, f32 *, 0xD4) = rate;
                M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E3) * 4 + 2) + 0x10);
                M2C_FIELD(state, f32 *, 0xE4) = rate;
                M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x710) = 1.2f;
                M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x714) = 0.3f;
                PlayUISound(0x184);
                return;
            }
            if (inputBits & PAD_BUTTON_LEFT) {
                if (M2C_FIELD(state, u8 *, 0x7E2) != 0) {
                    f32 rate = 0.4f;
                    M2C_FIELD(state, u8 *, 0x7E2) = (u8) (M2C_FIELD(state, u8 *, 0x7E2) - 1);
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E2) * 4 + 0x68) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E2) * 4 + 0x6A) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    PlayUISound(0x184);
                } else {
                    PlayUISound(0x17C);
                }
            }
            if (inputBits & PAD_BUTTON_RIGHT) {
                if ((s32) M2C_FIELD(state, u8 *, 0x7E2) < (s32) (M2C_FIELD(state, u8 *, 0x7E7) - 1)) {
                    f32 rate = 0.4f;
                    M2C_FIELD(state, u8 *, 0x7E2) = (u8) (M2C_FIELD(state, u8 *, 0x7E2) + 1);
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E2) * 4 + 0x68) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E2) * 4 + 0x6A) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    PlayUISound(0x184);
                    return;
                }
                PlayUISound(0x17C);
                return;
            }
        }
        break;

    case 5: /* FROGS: browse the empty/default list state */
        M2C_FIELD(state, u8 *, 0x7DC) = (u8) ((held >> 0xA) & 1);
        if (M2C_FIELD(state, u8 *, 0x7DC) == 0) {
            if (inputBits & PAD_BUTTON_B) {
                PlayUISound(0x188);
                M2C_FIELD(state, u8 *, 0x7DF) = 0;
                if (lbl_8029C0C4 != 0) {
                    g_nextGameStateIndex = GAME_STATE_SHOP;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                } else {
                    g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                }
                return;
            }
            if ((inputBits & PAD_BUTTON_UP) && M2C_FIELD(state, u8 *, 0x7E3) < 5) {
                /* Reset all 13 FROGS-list widgets to their neutral origin.
                 * Confirmed via real disasm: same state+0x5F0 base as the
                 * ITEMS tab's own 17-record reset above (a shared scratch
                 * area reused by whichever tab is active) - NOT +0xC0, that
                 * was a stale guess. Compiled as 12 unrolled stores plus a
                 * real 1-iteration tail loop for the 13th (index 12). */
                u32 i;
                f32 origin = 1.0f;
                f32 rate = 0.4f;
                for (i = 0; i < 13; i++) {
                    u8 *rec = (u8 *) state + i * 0x10;
                    M2C_FIELD(rec, f32 *, 0x5F0) = origin;
                    M2C_FIELD(rec, f32 *, 0x5F4) = rate;
                }
                {
                    f32 rate = 0.4f;
                    M2C_FIELD(state, u8 *, 0x7E2) = (u8) (M2C_FIELD(state, u8 *, 0x7E7) - 1);
                    M2C_FIELD(state, u8 *, 0x7DF) = 4;
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E2) * 4 + 0x68) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E2) * 4 + 0x6A) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                }
                PlayUISound(0x184);
                return;
            }
            if (inputBits & PAD_BUTTON_A) {
                u8 count = M2C_FIELD(state, u8 *, 0x7E7);
                if (count < 3) {
                    u8 idx = M2C_FIELD(state, u8 *, 0x7E3);
                    if (M2C_FIELD((u8 *) saveSlot + idx, u8 *, 9) > 2) {
                        u8 *item = (u8 *) saveSlot + idx;
                        u8 *entry = (u8 *) g_picwickGridPos + idx * 4;
                        u8 *rec = (u8 *) state + count * 0x10;
                        u16 x = M2C_FIELD(entry, u16 *, 0);
                        u16 y = M2C_FIELD(entry, u16 *, 2);
                        f32 rate = 0.4f;

                        M2C_FIELD((u8 *) saveSlot + count, s8 *, 6) = (s8) (idx + 1);
                        M2C_FIELD(item, s8 *, 9) = 0;
                        M2C_FIELD(rec, f32 *, 0x350) = (f32) x;
                        M2C_FIELD(rec, f32 *, 0x34C) = (f32) x;
                        M2C_FIELD(rec, f32 *, 0x5C0) = (f32) y;
                        M2C_FIELD(rec, f32 *, 0x5BC) = (f32) y;
                        M2C_FIELD(rec, f32 *, 0x350) = (f32) M2C_FIELD(g_picwickGridPos, u16 *, count * 4 + 0x68);
                        M2C_FIELD(rec, f32 *, 0x354) = rate;
                        M2C_FIELD(rec, f32 *, 0x5C0) = (f32) M2C_FIELD(g_picwickGridPos, u16 *, count * 4 + 0x6A);
                        M2C_FIELD(rec, f32 *, 0x5C4) = rate;
                        M2C_FIELD(state, u8 *, 0x7E7) = (u8) (count + 1);
                        PlayUISound(0x178);
                        return;
                    }
                }
                PlayUISound(0x17C);
                return;
            }
            /* A 2nd, distinct PAD_BUTTON_UP handler - mirror-image of case
             * 3's own (see its doc comment for the fuller writeup), but
             * WITHOUT case 3's special-cased snap values near the range
             * ends (this list only spans 0-0xC, so a plain idx-5/idx+5
             * never needs one). Was entirely missing before. */
            if (inputBits & PAD_BUTTON_UP) {
                if (M2C_FIELD(state, u8 *, 0x7E3) > 4) {
                    f32 rate = 0.4f;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x710) = 1.0f;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x714) = rate;
                    M2C_FIELD(state, u8 *, 0x7E3) = (u8) (M2C_FIELD(state, u8 *, 0x7E3) - 5);
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x710) = 1.2f;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x714) = 0.3f;
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E3) * 4 + 0x74) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E3) * 4 + 0x76) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    PlayUISound(0x184);
                } else {
                    PlayUISound(0x17C);
                }
            }
            if (inputBits & PAD_BUTTON_DOWN) {
                if (M2C_FIELD(state, u8 *, 0x7E3) < 8) {
                    /* Reset the widget being navigated AWAY FROM - see case
                     * 3's PAD_BUTTON_UP doc comment. Missing before (this
                     * handler existed, but never reset the old position's
                     * own widget, only the D0-E4 highlight cursor). */
                    f32 rate = 0.4f;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x710) = 1.0f;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x714) = rate;
                    M2C_FIELD(state, u8 *, 0x7E3) = (u8) (M2C_FIELD(state, u8 *, 0x7E3) + 5);
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x710) = 1.2f;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x714) = 0.3f;
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E3) * 4 + 0x74) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E3) * 4 + 0x76) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    PlayUISound(0x184);
                } else {
                    PlayUISound(0x17C);
                }
            }
            if (inputBits & PAD_BUTTON_LEFT) {
                if (M2C_FIELD(state, u8 *, 0x7E3) != 0) {
                    f32 rate = 0.4f;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x710) = 1.0f;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x714) = rate;
                    M2C_FIELD(state, u8 *, 0x7E3) = (u8) (M2C_FIELD(state, u8 *, 0x7E3) - 1);
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x710) = 1.2f;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x714) = 0.3f;
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E3) * 4 + 0x74) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E3) * 4 + 0x76) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    PlayUISound(0x184);
                } else {
                    PlayUISound(0x17C);
                }
            }
            if (inputBits & PAD_BUTTON_RIGHT) {
                if (M2C_FIELD(state, u8 *, 0x7E3) < 0xC) {
                    f32 rate = 0.4f;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x710) = 1.0f;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x714) = rate;
                    M2C_FIELD(state, u8 *, 0x7E3) = (u8) (M2C_FIELD(state, u8 *, 0x7E3) + 1);
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x710) = 1.2f;
                    M2C_FIELD((u8 *) state + M2C_FIELD(state, u8 *, 0x7E3) * 0x10, f32 *, 0x714) = 0.3f;
                    M2C_FIELD(state, f32 *, 0xD0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E3) * 4 + 0x74) + 0x1A);
                    M2C_FIELD(state, f32 *, 0xD4) = rate;
                    M2C_FIELD(state, f32 *, 0xE0) = (f32) (M2C_FIELD(g_picwickGridPos, u16 *, M2C_FIELD(state, u8 *, 0x7E3) * 4 + 0x76) + 0x10);
                    M2C_FIELD(state, f32 *, 0xE4) = rate;
                    PlayUISound(0x184);
                    return;
                }
                PlayUISound(0x17C);
                return;
            }
        }
        break;

    case 6: /* OPTIONS - see game/OptionsMenu.c's own UpdateSoundOptionsMenu
             * for the SAME row layout, independently confirmed. */
        M2C_FIELD(state, u8 *, 0x7DC) = (u8) ((held >> 0xA) & 1);
        if (M2C_FIELD(state, u8 *, 0x7DC) == 0) {
            if (inputBits & PAD_BUTTON_B) {
                PlayUISound(0x188);
                M2C_FIELD(state, u8 *, 0x7DF) = 0;
                if (lbl_8029C0C4 != 0) {
                    g_nextGameStateIndex = GAME_STATE_SHOP;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                } else {
                    g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                }
                return;
            }
            /* Real button mapping (confirmed via m2c re-decompile): UP/DOWN
             * move the row cursor (0-4, Sound/BGM/SE/Vibration/Controller),
             * and pressing UP while already on row 0 is what exits back to
             * the tab bar - LEFT/RIGHT are reserved exclusively for
             * adjusting the selected row's own value (matching the per-row
             * switch below, which was already correct). This file
             * previously had it backwards: LEFT/RIGHT drove row navigation
             * and PAD_BUTTON_A (checking the wrong field, 0x7E4 instead of
             * 0x7E5) drove the tab-bar exit - a real inverted-mapping bug,
             * not a codegen artifact. */
            if ((inputBits & PAD_BUTTON_UP) && M2C_FIELD(state, u8 *, 0x7E5) == 0) {
                M2C_FIELD(state, u8 *, 0x7DF) = 1;
                PlayUISound(0x184);
                return;
            }
            if (inputBits & (PAD_BUTTON_UP | PAD_BUTTON_DOWN)) {
                if (inputBits & PAD_BUTTON_UP) {
                    if (M2C_FIELD(state, u8 *, 0x7E5) != 0) {
                        f32 rate = 0.4f;
                        M2C_FIELD(state, u8 *, 0x7E5) = (u8) (M2C_FIELD(state, u8 *, 0x7E5) - 1);
                        PlayUISound(0x184);
                        M2C_FIELD(state, f32 *, 0xF0) = 92.0f;
                        M2C_FIELD(state, f32 *, 0xF4) = rate;
                        M2C_FIELD(state, f32 *, 0x100) = (f32) ((M2C_FIELD(state, u8 *, 0x7E5) << 5) + 0xB9);
                        M2C_FIELD(state, f32 *, 0x104) = rate;
                        M2C_FIELD(state, s8 *, 0x7E4) = 1;
                        M2C_FIELD(state, f32 *, 0x7F0) = 0.0f;
                    } else {
                        PlayUISound(0x17C);
                    }
                }
                if (inputBits & PAD_BUTTON_DOWN) {
                    if (M2C_FIELD(state, u8 *, 0x7E5) < 4) {
                        f32 rate = 0.4f;
                        M2C_FIELD(state, u8 *, 0x7E5) = (u8) (M2C_FIELD(state, u8 *, 0x7E5) + 1);
                        PlayUISound(0x184);
                        M2C_FIELD(state, f32 *, 0xF0) = 92.0f;
                        M2C_FIELD(state, f32 *, 0xF4) = rate;
                        M2C_FIELD(state, f32 *, 0x100) = (f32) ((M2C_FIELD(state, u8 *, 0x7E5) << 5) + 0xB9);
                        M2C_FIELD(state, f32 *, 0x104) = rate;
                        M2C_FIELD(state, s8 *, 0x7E4) = 1;
                        M2C_FIELD(state, f32 *, 0x7F0) = 0.0f;
                        return;
                    }
                    PlayUISound(0x17C);
                    return;
                }
            } else {
                u8 row = M2C_FIELD(state, u8 *, 0x7E5);
                switch (row) {
                case 0: /* Sound (stereo/mono) */
                    if (inputBits & PAD_BUTTON_LEFT) {
                        u16 flags = M2C_FIELD(saveSlot, u16 *, 0x3E);
                        if (!(flags & 1)) {
                            M2C_FIELD(saveSlot, u16 *, 0x3E) = (u16) (flags | 1);
                            ForwardOneArgToSetSoundModeByte(0);
                            PlayUISound(0x184);
                        } else {
                            PlayUISound(0x17C);
                        }
                    }
                    if (inputBits & PAD_BUTTON_RIGHT) {
                        u16 flags = M2C_FIELD(saveSlot, u16 *, 0x3E);
                        if (flags & 1) {
                            M2C_FIELD(saveSlot, u16 *, 0x3E) = (u16) (flags & ~1);
                            ForwardOneArgToSetSoundModeByte(1);
                            PlayUISound(0x184);
                            return;
                        }
                        PlayUISound(0x17C);
                        return;
                    }
                    break;
                case 1: /* BGM Volume */
                    /* saveSlot->0xB6 is NOT cached across these blocks -
                     * real disasm shows retail re-reads it FRESH (a plain
                     * `lbz`) both for the post-decrement/increment "still
                     * nonzero?" mute-flag check AND again as
                     * SetBgmVolume's own argument, rather than reusing
                     * the local `volume` value it already has in a
                     * register - the same "retail re-reads a field fresh
                     * instead of caching it" pattern this project has
                     * confirmed repeatedly elsewhere. `volume` is kept only
                     * for the initial 0/3-bound guard and the +-1 math. */
                    if (inputBits & PAD_BUTTON_LEFT) {
                        u8 volume = M2C_FIELD(saveSlot, u8 *, 0xB6);
                        if (volume != 0) {
                            volume -= 1;
                            M2C_FIELD(saveSlot, u8 *, 0xB6) = volume;
                            if (M2C_FIELD(saveSlot, u8 *, 0xB6) != 0) {
                                M2C_FIELD(saveSlot, u16 *, 0x3E) = (u16) (M2C_FIELD(saveSlot, u16 *, 0x3E) | 2);
                            } else {
                                M2C_FIELD(saveSlot, u16 *, 0x3E) = (u16) (M2C_FIELD(saveSlot, u16 *, 0x3E) & ~2);
                            }
                            SetBgmVolume(M2C_FIELD(saveSlot, u8 *, 0xB6));
                            PlayUISound(0x184);
                        } else {
                            PlayUISound(0x17C);
                        }
                    }
                    if (inputBits & PAD_BUTTON_RIGHT) {
                        u8 volume = M2C_FIELD(saveSlot, u8 *, 0xB6);
                        if (volume < 3) {
                            volume += 1;
                            M2C_FIELD(saveSlot, u8 *, 0xB6) = volume;
                            if (M2C_FIELD(saveSlot, u8 *, 0xB6) != 0) {
                                M2C_FIELD(saveSlot, u16 *, 0x3E) = (u16) (M2C_FIELD(saveSlot, u16 *, 0x3E) | 2);
                            } else {
                                M2C_FIELD(saveSlot, u16 *, 0x3E) = (u16) (M2C_FIELD(saveSlot, u16 *, 0x3E) & ~2);
                            }
                            SetBgmVolume(M2C_FIELD(saveSlot, u8 *, 0xB6));
                            PlayUISound(0x184);
                            return;
                        }
                        PlayUISound(0x17C);
                        return;
                    }
                    break;
                case 2: /* SE Volume */
                    /* Same "re-read fresh, don't cache" pattern as BGM
                     * volume above - real disasm shows SetSeVolume's
                     * own argument is a fresh `lbz saveSlot+0xB7` rather
                     * than the already-computed `volume` local. */
                    if (inputBits & PAD_BUTTON_LEFT) {
                        u8 volume = M2C_FIELD(saveSlot, u8 *, 0xB7);
                        if (volume != 0) {
                            volume -= 1;
                            M2C_FIELD(saveSlot, u8 *, 0xB7) = volume;
                            SetSeVolume(M2C_FIELD(saveSlot, u8 *, 0xB7));
                            PlayUISound(0x184);
                        } else {
                            PlayUISound(0x17C);
                        }
                    }
                    if (inputBits & PAD_BUTTON_RIGHT) {
                        u8 volume = M2C_FIELD(saveSlot, u8 *, 0xB7);
                        if (volume < 3) {
                            volume += 1;
                            M2C_FIELD(saveSlot, u8 *, 0xB7) = volume;
                            SetSeVolume(M2C_FIELD(saveSlot, u8 *, 0xB7));
                            PlayUISound(0x184);
                            return;
                        }
                        PlayUISound(0x17C);
                        return;
                    }
                    break;
                case 3: /* 2nd on/off toggle - likely Vibration, see include/game/GameSettings.h */
                    if (inputBits & PAD_BUTTON_LEFT) {
                        u16 flags = M2C_FIELD(saveSlot, u16 *, 0x3E);
                        if (!(flags & 4)) {
                            M2C_FIELD(saveSlot, u16 *, 0x3E) = (u16) (flags | 4);
                            PlayUISound(0x184);
                        } else {
                            PlayUISound(0x17C);
                        }
                    }
                    if (inputBits & PAD_BUTTON_RIGHT) {
                        u16 flags = M2C_FIELD(saveSlot, u16 *, 0x3E);
                        if (flags & 4) {
                            M2C_FIELD(saveSlot, u16 *, 0x3E) = (u16) (flags & ~4);
                            PlayUISound(0x184);
                            return;
                        }
                        PlayUISound(0x17C);
                        return;
                    }
                    break;
                case 4: /* Controller Type */
                    if (inputBits & PAD_BUTTON_LEFT) {
                        u8 controllerType = M2C_FIELD(saveSlot, u8 *, 0xC8);
                        if (controllerType != 0) {
                            controllerType -= 1;
                            M2C_FIELD(saveSlot, u8 *, 0xC8) = controllerType;
                            PlayUISound(0x184);
                        } else {
                            PlayUISound(0x17C);
                        }
                    }
                    if (inputBits & PAD_BUTTON_RIGHT) {
                        u8 controllerType = M2C_FIELD(saveSlot, u8 *, 0xC8);
                        if (controllerType < 2) {
                            controllerType += 1;
                            M2C_FIELD(saveSlot, u8 *, 0xC8) = controllerType;
                            PlayUISound(0x184);
                            return;
                        }
                        PlayUISound(0x17C);
                    }
                    break;
                }
            }
        }
        break;
    }
}

/* Each texture sheet is found by resolving a render slot to its shape's texture id (the same inline
 * lookup DrawPicwickFrogsTab.c uses); retail inlines it at all four sites here, no shared callee. */

/**
 * @note Address: 0x8005DD34
 * @note Size: 0x3A8
 * @note Match: 94.31% (fuzzy)
 *
 * Picwick's own (game state 4) real top-level per-frame DRAW dispatcher -
 * called once per frame from game/PicwickState_2.c's UpdatePicwickState
 * (`DrawPicwickScreenFrame(stateId)`, only while `g_frameUpdateSuspended` is 0) -
 * cited by name as "still undecompiled" in both game/PicwickMenuGrid.c's
 * own top comment and game/DrawPicwickFrogsTab.c's own top comment,
 * both now confirmed correct by this function's own real body:
 *
 *  1. Resets the text-window/render state (ResetRenderState,
 *     SetTextRenderState) and paints a translucent fullscreen
 *     overlay quad (DrawFullscreenGradientQuad, the SAME color for
 *     both arguments as game/ShopStateUpdate.c's own identical "not
 *     really a gradient" idiom).
 *  2. Draws the tab bar itself unconditionally (DrawPicwickScreenBackdrop).
 *  3. Draws each of the 3 tab panels only while its own crossfade byte
 *     (state+0x20/+0x28/+0x30 - the SAME 3 derived bytes game/
 *     UpdatePicwickScreenFrame.c's own per-frame tick already drives from its sibling
 *     accumulators at state+0x1C/+0x24/+0x2C) is nonzero: FROGS via
 *     DrawPicwickFrogsTab (game/DrawPicwickFrogsTab.c), ITEMS
 *     via DrawPicwickItemsTab, OPTIONS via DrawPicwickOptionsTab.
 *  4. Draws a per-item "recently picked" highlight-glow badge for each of
 *     5 ITEMS-tab list slots whose own `g_currentSaveSlot[i+0x19]` byte is
 *     nonzero (the SAME per-slot byte game/PicwickMenuGrid.c's own mode
 *     2/3 dispatch shifts/reassigns), sized from that slot's own
 *     `state+i*0x10`'s `+0x22C`/`+0x49C` "current position" fields (the
 *     SAME approach-integrator record family game/UpdatePicwickScreenFrame.c ticks)
 *     and picking a style rect from `g_picwickTabRects` via `slot+(count+0xA)`.
 *  5. Draws the same kind of badge for 3 slots keyed off
 *     `g_currentSaveSlot[i+6]` instead (the SAME "anchor"/reorder field
 *     game/PicwickMenuGrid.c's own mode 4 FROGS-pick handler shifts),
 *     using `+0x34C`/`+0x5BC` and a style rect from `g_picwickFrameRects` via
 *     `slot+0x20`.
 *  6. Draws the 3 tab-bar-icon highlight-glow quads (a single shared rect
 *     at `g_picwickTabRects+0x290`, offset horizontally by a fixed per-icon
 *     `dx`), alpha from each icon's own accumulator at
 *     `state+0x34/+0x3C/+0x44` - the SAME 3 fields game/UpdatePicwickScreenFrame.c's
 *     own per-frame tick drives.
 *  7. While `state+0x50` (the derived byte 4 bytes after the
 *     `state+0x4C` "OPTIONS-hide" accumulator game/UpdatePicwickScreenFrame.c also
 *     ticks) is nonzero, draws a fade-in overlay quad at
 *     `g_picwickTabRects+0xA0` positioned from `state+0xCC`/`+0xDC`; while it's
 *     still below full (`< 0xFF`), ALSO draws a complementary fade-OUT
 *     overlay at `g_picwickTabRects+0x2C0` (inverse alpha, `1.0f -
 *     accumulator`) positioned from `state+0xEC`/`+0xFC` - a cross-fade
 *     pair between 2 distinct on-screen positions as this widget's own
 *     accumulator rises.
 *  8. While `state+0x7DC` (the SAME `xHeld` byte game/PicwickMenuGrid.c's
 *     own per-mode dispatch recomputes every frame) is set, draws an
 *     extra overlay via DrawPicwickSelectionWindow.
 *  9. 2 independent, unrelated flag-gated calls: `g_screenFadeOverlay`'s own
 *     first byte gates DrawScreenFadeOverlay(&g_screenFadeOverlay);
 *     `g_fadeState` gates DrawFadeState(&g_fadeState).
 * 10. Restores render state and finishes the frame copy
 *     (RestoreRenderState, FinishFrameCopy).
 */
void DrawPicwickScreenFrame(void *state) {
    void *saveSlot = g_currentSaveSlot;
    s32 i;

    ResetRenderState();
    SetTextRenderState();
    DrawFullscreenGradientQuad((s32) 0xE8961DFF, (s32) 0xE8961DFF);

    DrawPicwickScreenBackdrop(state);

    if (M2C_FIELD(state, u8 *, 0x20) != 0) {
        DrawPicwickFrogsTab(state);
    }
    if (M2C_FIELD(state, u8 *, 0x28) != 0) {
        DrawPicwickItemsTab(state);
    }
    if (M2C_FIELD(state, u8 *, 0x30) != 0) {
        DrawPicwickOptionsTab(state);
    }

    {
        Actor *slot = g_actorTable[5];
        u16 idx = slot->param2;
        ShapeTable *table = g_scene->shapeTable;
        ShapeRecord *shape = table->entries[idx].shape;

        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);
        SetTevPresetB(1);
    }
    for (i = 0; i < 5; i++) {
        u8 count = M2C_FIELD(saveSlot, u8 *, i + 0x19);

        if (count != 0) {
            u8 *rec = (u8 *) state + i * 0x10;

            DrawQuadOffsetXY(&g_picwickTabRects[count + 0xA], 1,
                (s32) M2C_FIELD(rec, f32 *, 0x22C), (s32) M2C_FIELD(rec, f32 *, 0x49C));
        }
    }

    {
        Actor *slot = g_actorTable[4];
        u16 idx = slot->param2;
        ShapeTable *table = g_scene->shapeTable;
        ShapeRecord *shape = table->entries[idx].shape;

        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);
        SetTevPresetB(1);
    }
    for (i = 0; i < 3; i++) {
        u8 count = M2C_FIELD(saveSlot, u8 *, i + 6);

        if (count != 0) {
            u8 *rec = (u8 *) state + i * 0x10;

            DrawQuadOffsetXY(&g_picwickFrameRects[count + 0x20], 1,
                (s32) M2C_FIELD(rec, f32 *, 0x34C), (s32) M2C_FIELD(rec, f32 *, 0x5BC));
        }
    }

    {
        Actor *slot = g_actorTable[5];
        u16 idx = slot->param2;
        ShapeTable *table = g_scene->shapeTable;
        ShapeRecord *shape = table->entries[idx].shape;

        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);
        SetTevPresetA(1);
    }
    for (i = 0; i < 3; i++) {
        u32 color = ((u8) (s32) (255.0f * M2C_FIELD(state, f32 *, 0x34 + i * 8))) | 0xFFFF0000 | 0xFF00;

        DrawColoredQuadOffset(&g_picwickTabRects[41], 1, color, 0x17 + i * 0xC4, 0x18);
    }

    if (M2C_FIELD(state, u8 *, 0x50) != 0) {
        u32 color = ((u8) (s32) (255.0f * M2C_FIELD(state, f32 *, 0x4C))) | 0xFFFF0000 | 0xFF00;

        DrawColoredQuadOffset(&g_picwickTabRects[10], 1, color,
            (s32) M2C_FIELD(state, f32 *, 0xCC), (s32) M2C_FIELD(state, f32 *, 0xDC));
    }

    if (M2C_FIELD(state, u8 *, 0x7DC) != 0) {
        DrawPicwickSelectionWindow(state);
    }

    {
        Actor *slot = g_actorTable[5];
        u16 idx = slot->param2;
        ShapeTable *table = g_scene->shapeTable;
        ShapeRecord *shape = table->entries[idx].shape;

        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);
        SetTevPresetA(1);
    }
    if (M2C_FIELD(state, u8 *, 0x50) < 0xFF) {
        u32 color = ((u8) (s32) (255.0f * (1.0f - M2C_FIELD(state, f32 *, 0x4C)))) | 0xFFFF0000 | 0xFF00;

        DrawColoredQuadOffset(&g_picwickTabRects[44], 1, color,
            (s32) M2C_FIELD(state, f32 *, 0xEC), (s32) M2C_FIELD(state, f32 *, 0xFC));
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

/**
 * @note Address: 0x8005E0DC
 * @note Size: 0x164
 * @note Match: 99.21% (fuzzy)
 *
 * The Picwick screen's backdrop: three texture sheets drawn one after the
 * other. The first sheet (render slot 4) gets the two header quads and the
 * big panel (corners 100,167 to 540,439); the second (slot 5) the four
 * tab-strip quads; the third (slot 6) one badge placed at (270, 426). `state`
 * is not read.
 */
void DrawPicwickScreenBackdrop(void *state) {
    s32 i;
    TexturedRect *quad;

    {
        Actor *slot = g_actorTable[4];
        ShapeRecord *shape = g_scene->shapeTable->entries[slot->param2].shape;

        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);
        SetTevPresetB(1);
    }
    for (i = 0, quad = g_picwickFrameRects; i < 2; i++, quad++) {
        DrawQuad(quad, 1);
    }
    DrawQuadAtCorners(&g_picwickFrameRects[2], 1, 0x64, 0xA7, 0x21C, 0x1B7);

    {
        Actor *slot = g_actorTable[5];
        ShapeRecord *shape = g_scene->shapeTable->entries[slot->param2].shape;

        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);
        SetTevPresetB(1);
    }
    for (i = 0, quad = g_picwickTabRects; i < 4; i++, quad++) {
        DrawQuad(quad, 1);
    }

    {
        Actor *slot = g_actorTable[6];
        ShapeRecord *shape = g_scene->shapeTable->entries[slot->param2].shape;

        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);
        SetTevPresetB(1);
    }
    DrawQuadOffsetXY(&g_picwickBadgeRects[17], 1, 0x10E, 0x1AA);
}

/**
 * @note Address: 0x8005E240
 * @note Size: 0x4FC
 * @note Match: 92.95% (fuzzy)
 *
 * Draws the Picwick screen's ITEMS tab, faded by its accumulator at
 * state + 0x24: the tab's two header quads, then one icon per stocked item
 * the save slot holds (18 of them, the held item skipped and drawn after the
 * rest so it sits on top), each scaled about its animated centre and, for
 * the first 17, followed by its two-digit count placed from the grid
 * positions; then the up-to-five pending item markers that are moving; and
 * finally the name and description of the item under the cursor (the
 * stocked one in mode 2, the one in the held slot in mode 3).
 */
void DrawPicwickItemsTab(void *state_) {
    u8 *state = (u8 *) state_;
    SaveSlotData *saveSlot = g_currentSaveSlot;
    u32 color;
    s32 i;
    u8 *rec;
    u16 *pos;

    {
        Actor *slot = g_actorTable[5];
        ShapeRecord *shape = g_scene->shapeTable->entries[slot->param2].shape;
        u8 alpha = (u8) (s32) (255.0f * *(f32 *) (state + 0x24));

        color = alpha | 0xFFFF0000;
        color |= 0xFF00;
        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);
        SetTevPresetA(1);
    }
    DrawColoredQuad(&g_picwickTabRects[5], 1, color);
    DrawColoredQuad(&g_picwickTabRects[0x28], 1, color);

    for (i = 0, rec = state, pos = g_picwickGridPos; i < 0x12; i++, rec += 0x10, pos += 2) {
        u8 count = *((u8 *) saveSlot + 0x1E + i);

        if (count != 0 && i != state[0x7E1]) {
            u32 tens = count / 10;
            u32 ones = count % 10;
            s32 cx = (s32) (24.0f + *(f32 *) (rec + 0x10C));
            s32 cy = (s32) (24.0f + *(f32 *) (rec + 0x37C));
            s32 half = (s32) (24.0f * *(f32 *) (rec + 0x5EC));

            DrawColoredQuadAtCorners(&g_picwickTabRects[i + 0xB], 1, color, cx - half, cy - half, cx + half, cy + half);
            if (i < 0x11) {
                if ((s32) tens != 0) {
                    DrawColoredQuadOffset(&g_picwickTabRects[tens + 0x1D], 1, color, pos[0] + 0x37, pos[1] + 0x14);
                }
                DrawColoredQuadOffset(&g_picwickTabRects[ones + 0x1D], 1, color, pos[0] + 0x47, pos[1] + 0x14);
            }
        }
    }

    {
        u8 held = state[0x7E1];
        u8 count = *((u8 *) saveSlot + 0x1E + held);

        if (count != 0) {
            u8 *heldRec = state + held * 0x10;
            s32 cx = (s32) (24.0f + *(f32 *) (heldRec + 0x10C));
            s32 cy = (s32) (24.0f + *(f32 *) (heldRec + 0x37C));
            s32 half = (s32) (24.0f * *(f32 *) (heldRec + 0x5EC));
            u32 tens = count / 10;
            u32 ones = count % 10;

            DrawColoredQuadAtCorners(&g_picwickTabRects[held + 0xB], 1, color, cx - half, cy - half, cx + half, cy + half);
            if ((s32) held < 0x11) {
                if ((s32) tens != 0) {
                    DrawColoredQuadOffset(&g_picwickTabRects[tens + 0x1D], 1, color, g_picwickGridPos[held * 2] + 0x37, g_picwickGridPos[held * 2 + 1] + 0x14);
                }
                DrawColoredQuadOffset(&g_picwickTabRects[ones + 0x1D], 1, color, g_picwickGridPos[held * 2] + 0x47, g_picwickGridPos[held * 2 + 1] + 0x14);
            }
        }
    }

    for (i = state[0x7E6], rec = state + i * 0x10; i < 5; i++, rec += 0x10) {
        u8 marker = state[0x7E8 + i];

        if (marker != 0 && (*(f32 *) (rec + 0x22C) != *(f32 *) (rec + 0x230) || *(f32 *) (rec + 0x49C) != *(f32 *) (rec + 0x4A0))) {
            DrawColoredQuadOffset(&g_picwickTabRects[marker + 0xA], 1, color, (s32) *(f32 *) (rec + 0x22C), (s32) *(f32 *) (rec + 0x49C));
        }
    }

    SetFontAtlas(0);
    if (state[0x7DF] == 2) {
        u8 item = *((u8 *) saveSlot + 0x19 + state[0x7E0]);

        if (item != 0) {
            DrawMultilineText(0x41, 0x174, 0x12, 0x15, 0, g_activeStockedItemTable[item - 1].name, *(u32 *) (state + 0x28) | 0xFA420000 | 0x9500);
            DrawMultilineText(0x41, 0x189, 0x12, 0x15, 0, g_activeStockedItemTable[*((u8 *) saveSlot + 0x19 + state[0x7E0]) - 1].desc, *(u32 *) (state + 0x28) | 0x7D0000 | 0xFC00);
        }
    }
    if (state[0x7DF] == 3) {
        u8 held = state[0x7E1];

        if (*((u8 *) saveSlot + 0x1E + held) != 0) {
            DrawMultilineText(0x41, 0x174, 0x12, 0x17, 0, g_activeStockedItemTable[held].name, *(u32 *) (state + 0x28) | 0xFA420000 | 0x9500);
            DrawMultilineText(0x41, 0x189, 0x12, 0x17, 0, g_activeStockedItemTable[state[0x7E1]].desc, *(u32 *) (state + 0x28) | 0x7D0000 | 0xFC00);
        }
    }
}

/* Shared 640-entry render-slot-handle array - see game/LevelStateUpdate.c's
 * own extern comment for the full identity writeup. */

/* Opaque atlas-rect-ish tables - real callers/shapes already surveyed in
 * game/sweep_data/sweep_data_8016A5F8.c's own top comments (this
 * function is one of the real callers that survey found: BindTextTexture,
 * DrawColoredQuad(Offset)/DrawQuadOffsetXY, SetTevPresetA,
 * EnableBlendingB, fn_800A4CAC = DrawColoredQuadAtCorners). Both are real
 * TexturedRect arrays - see that file's own current definitions. */

/* The real 15-frog name/bio table - see game/DrawAttractModeThrowMarkerBoard.c's own extern
 * comment for the full identity writeup (8 bytes/entry: {char *name,
 * char *bio}), and game/sweep_data/sweep_data_8024B138.c's own top
 * comment for the parent table's full identity list. This is the
 * FROGS-tab's own "player picks/browses an owned frog and sees its
 * name+bio" screen (a real screenshot of Picwick's FROGS tab shows this
 * exact "STOCKED" grid + name/description readout) - the primary
 * consumer this table was always missing until now (the only other
 * confirmed reader, game/DrawAttractModeThrowMarkerBoard.c's Attract Mode throw-marker
 * overlay, is a minor secondary user of the same data). */


#include "game/DrawMultilineText.h"
#include "game/DrawMultilineTextWithIndent.h"
#include "game/ComputeTextLineWidth.h"
#include "game/DolphinRuntimeState.h"


/* Ground-truth-disasm-confirmed (0x801378AC) to walk a null-terminated
 * string byte by byte, accumulating each glyph's own advance width from
 * the current font's glyph-width table (a small per-glyph-range lookup
 * gated on a font-state global at -0x7370(r13), returning 0 if that
 * global is NULL) - i.e. "this string's own total on-screen pixel
 * width". Its own return value here feeds the bio text draw's own first
 * argument (`+0x55`), i.e. the bio is positioned relative to how wide the
 * name string rendered. Not itself decompiled here (out of this
 * function's own scope, a separate text/font-metrics subsystem). */

/**
 * @note Address: 0x8005E73C
 * @note Size: 0x2E8
 * @note Match: 74.59% (fuzzy)
 *
 * Picwick's own FROGS-tab draw half (game state 4's 3-tab FROGS/ITEMS/
 * OPTIONS management screen - see game/PicwickMenuGrid.c's own top
 * comment for the full screen writeup). Called from DrawPicwickScreenFrame (game/
 * DrawPicwickScreenFrame.c, now decompiled - the screen's own top-level draw
 * dispatcher) only while `state+0x20` (a per-tab crossfade byte, reused
 * below to build this function's own text colors) is nonzero - the same
 * "gate a screen panel behind its own fade byte/timer" idiom documented in
 * game/DrawVsSetupWizard.c's own top comment, just a plain byte
 * here instead of a float timer.
 *
 * Draws, every call:
 *  1. Two translucent white backdrop quads (`g_picwickTabRects+0x40`/`+0x270`,
 *     alpha from `state+0x1C`), each preceded by the same
 *     "BindSlotMessageTexture"-style idiom already established in
 *     game/DrawVsSetupWizard.c: resolve `g_actorTable[5]`/`[4]`'s own
 *     render-slot handle to a message-texture id via
 *     `g_scene->unk4c`'s 8-byte-stride table, then
 *     `EnableBlendingB`/`BindTextTexture`/`SetTevPresetA`.
 *  2. A per-frog "owned" highlight-glow quad for each of the 13 FROGS-tab
 *     list slots whose own `g_currentSaveSlot[i+9]` byte is nonzero (the
 *     SAME per-slot byte range game/PicwickMenuGrid.c's own mode 4/5
 *     dispatch reads/shifts as a "recently picked" list - real meaning of
 *     the value itself, beyond "nonzero = owned", not confirmed), sized
 *     from that slot's own per-widget position/rate fields (`+0x27C`/
 *     `+0x4EC`/`+0x70C`, same fields game/PicwickMenuGrid.c's own mode
 *     4/5 handlers animate) and picking a style rect from `g_picwickFrameRects`
 *     via `slot + (count-1)*15 + 3` - real meaning of `count` (read as
 *     the gate itself) beyond "a style-rect selector" not confirmed.
 *  3. While in mode 4 (`state+0x7DF==4`, PicwickMenuGrid.c's own "FROGS:
 *     browse/pick sub-mode"): if the cursor's own reordered slot
 *     (`g_currentSaveSlot[cursor+6]`, the SAME "anchor" field that file's
 *     own mode-4 handler shifts/reassigns) names a nonzero frog id, draws
 *     that frog's name (`DrawMultilineText`, `g_activeFrogRosterTable`'s own
 *     field0 at `(id-1)*8`) then its bio (`DrawMultilineTextWithIndent` direct, field1 at
 *     `(id-1)*8+4`, positioned via the name's own measured pixel width -
 *     `ComputeTextLineWidth`).
 *  4. While in mode 5 (`state+0x7DF==5`, that file's own "FROGS: browse
 *     the empty/default list state"): the same name+bio draw, but keyed
 *     directly off the cursor byte at `state+0x7E3` (no anchor
 *     indirection - gated on that SAME slot's own `g_currentSaveSlot[
 *     cursor+9]` "owned" byte from step 2, not a saved frog id).
 *
 * THE primary "select a frog, see its name+bio" screen this table was
 * always missing a proven direct consumer for (see game/DrawAttractModeThrowMarkerBoard.c's
 * own top comment) - found via `tools/elfutil.py`'s `find_sda_refs`
 * against `g_activeFrogRosterTable`'s own real address, then ground-truth disasm +
 * m2c (build/GKREB2/asm/auto_01_8005DD34_text.s) to confirm the full
 * body. `g_scene`'s own struct shape and the various small
 * per-index tables above are NOT independently confirmed - kept as raw
 * offset casts, same convention as game/LevelStateUpdateAttractMode.c's
 * own top comment.
 *
 * NonMatching (first cut) - real control flow/field offsets/call shapes
 * all confirmed via m2c + ground-truth disasm cross-check, not guessed;
 * not yet chased to byte-exact.
 *
 * UPDATE 2026-09-06: 2 real fixes found this pass. (1) A stale
 * `symbols.txt` entry (`fn_800A4CAC`, never renamed when
 * game/DrawColoredQuadAtCorners.c landed under its real name) made
 * retail's own disasm show a DIFFERENT symbol name than this file's
 * real `DrawColoredQuadAtCorners` call at the exact same address -
 * fixed project-wide in symbols.txt, not just here. (2) The mode-4
 * (FROGS browse/pick) name/bio lookup is written `(table + frogId)[-1]`
 * rather than `table[frogId - 1]`: retail computes `table + frogId*8` once
 * and folds the -1 entry into the loads' -8/-4 offsets.
 * fuzzy_match_percent 68.55% -> 69.26% combined (112 -> 111 real word
 * diffs) - a real, if modest, gain; the bulk of the remaining gap is
 * register-allocation churn around these same call sites, not further
 * structural bugs.
 */
void DrawPicwickFrogsTab(void *state) {
    u8 *saveSlot = (u8 *) g_currentSaveSlot;
    s32 i;
    u32 backdropColor;
    u8 cursor;
    u8 frogId;

    {
        Actor *slot = g_actorTable[5];
        u16 idx = slot->param2;
        ShapeTable *table = g_scene->shapeTable;
        ShapeRecord *shape = table->entries[idx].shape;

        u8 alpha = (u8) (s32) (255.0f * *(f32 *) ((u8 *) state + 0x1C));
        backdropColor = alpha | 0xFFFF0000;
        backdropColor |= 0xFF00;

        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);
        SetTevPresetA(1);
        DrawColoredQuad(&g_picwickTabRects[4], 1, backdropColor);
        DrawColoredQuad(&g_picwickTabRects[39], 1, backdropColor);
    }

    {
        Actor *slot = g_actorTable[4];
        u16 idx = slot->param2;
        ShapeTable *table = g_scene->shapeTable;
        ShapeRecord *shape = table->entries[idx].shape;

        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);
        SetTevPresetA(1);
    }

    for (i = 0; i < 0xD; i++) {
        u8 count = saveSlot[i + 9];

        if (count != 0) {
            u8 *rec = (u8 *) state + i * 0x10;
            f32 rate = *(f32 *) (rec + 0x70C);
            f32 cxF = 28.0f + *(f32 *) (rec + 0x27C);
            f32 cyF = 24.0f + *(f32 *) (rec + 0x4EC);
            s32 cx = (s32) cxF;
            s32 cy = (s32) cyF;
            s32 hw = (s32) (28.0f * rate);
            s32 hh = (s32) (24.0f * rate);
            s32 rectIdx = i + (count - 1) * 0xF + 3;

            DrawColoredQuadAtCorners(&g_picwickFrameRects[rectIdx], 1, backdropColor,
                cx - hw, cy - hh, cx + hw, cy + hh);
        }
    }

    SetFontAtlas(0);

    /* Both branches below re-read the frog-id byte (and the g_activeFrogRosterTable
     * table base pointer) a SECOND time from memory for the bio lookup,
     * rather than reusing a cached pointer/index from the name lookup
     * just above it - confirmed via m2c re-decompile (the same "retail
     * often re-reads a field fresh rather than caching" idiom the
     * register-tiebreak playbook already documents elsewhere in this
     * project). Written to match that exact redundant re-read. */
    cursor = *((u8 *) state + 0x7E2);
    if (*((u8 *) state + 0x7DF) == 4 && (frogId = saveSlot[cursor + 6]) != 0) {
        u8 fadeByte = *((u8 *) state + 0x20);
        FrogRosterEntry *entry = g_activeFrogRosterTable + frogId;
        const char *namePtr = entry[-1].name;

        DrawMultilineText(0x41, 0x174, 0x12, 0x17, 0, namePtr, fadeByte | 0xFA420000 | 0x9500);
        {
            FrogRosterEntry *entry2 = g_activeFrogRosterTable + saveSlot[cursor + 6];
            DrawMultilineTextWithIndent(ComputeTextLineWidth(namePtr) + 0x55, 0x174, 0x12, 0x17, 1,
                entry2[-1].bio, fadeByte | 0x7D0000 | 0xFC00, 0x41);
        }
    }

    if (*((u8 *) state + 0x7DF) == 5) {
        u8 idx5 = *((u8 *) state + 0x7E3);

        if (saveSlot[idx5 + 9] != 0) {
            u8 fadeByte = *((u8 *) state + 0x20);
            const char *namePtr = g_activeFrogRosterTable[idx5].name;

            DrawMultilineText(0x41, 0x174, 0x12, 0x15, 0, namePtr, fadeByte | 0xFA420000 | 0x9500);
            DrawMultilineTextWithIndent(ComputeTextLineWidth(namePtr) + 0x55, 0x174, 0x12, 0x17, 1,
                g_activeFrogRosterTable[*((u8 *) state + 0x7E3)].bio, fadeByte | 0x7D0000 | 0xFC00, 0x41);
        }
    }
}

/**
 * @note Address: 0x8005EA24
 * @note Size: 0x46C
 * @note Match: 83.24% (fuzzy)
 *
 * Draws the Picwick screen's OPTIONS tab, faded by its accumulator at
 * state + 0x2C: the tab's header quads (the tab strip sheet), three framed
 * rows with their end caps, the title and the bars; with the cursor row at 4
 * (state + 0x7E5) the controller diagram, its six button icons taken from
 * the controller layout table in front of the grid positions (six bytes per
 * controller type, the save slot's); each of the fifteen volume ticks fades
 * with its own accumulator at state + 0x54; and, while the highlighted row
 * is one of the first four with the state byte at +0x7DF at 6, the row's
 * description.
 */
void DrawPicwickOptionsTab(void *state_) {
    u8 *state = (u8 *) state_;
    SaveSlotData *saveSlot = g_currentSaveSlot;
    u32 color;
    s32 i;
    TexturedRect *quad;
    TexturedRect *capLeft;
    TexturedRect *capRight;

    {
        Actor *slot = g_actorTable[5];
        ShapeRecord *shape = g_scene->shapeTable->entries[slot->param2].shape;
        u8 alpha = (u8) (s32) (255.0f * *(f32 *) (state + 0x2C));

        color = alpha | 0xFFFF0000;
        color |= 0xFF00;
        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);
        SetTevPresetA(1);
    }
    DrawColoredQuad(&g_picwickTabRects[6], 1, color);
    DrawColoredQuad(&g_picwickTabRects[9], 1, color);
    DrawColoredQuad(&g_picwickTabRects[42], 1, color);
    DrawColoredQuad(&g_picwickTabRects[43], 1, color);

    {
        Actor *slot = g_actorTable[4];
        ShapeRecord *shape = g_scene->shapeTable->entries[slot->param2].shape;

        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);
        SetTevPresetA(1);
    }
    capLeft = &g_picwickFrameRects[0x30];
    DrawColoredQuadAtCorners(capLeft, 1, color, 0x12E, 0xBD, 0x22E, 0xDD);
    capRight = &g_picwickFrameRects[0x31];
    DrawColoredQuadOffset(capRight, 1, color, 0x22E, 0xBD);
    DrawColoredQuadAtCorners(capLeft, 1, color, 0x12E, 0xFC, 0x22E, 0x11C);
    DrawColoredQuadOffset(capRight, 1, color, 0x22E, 0xFC);
    DrawColoredQuadAtCorners(capLeft, 1, color, 0x12E, 0x13E, 0x22E, 0x15E);
    DrawColoredQuadOffset(capRight, 1, color, 0x22E, 0x13E);
    DrawColoredQuad(&g_picwickFrameRects[0x32], 1, color);
    DrawColoredQuad(&g_picwickFrameRects[0x34], 1, color);
    for (i = 0x36, quad = &g_picwickFrameRects[0x36]; i < 0x46; i++, quad++) {
        DrawColoredQuad(quad, 1, color);
    }

    if (state[0x7E5] == 4) {
        u8 *layout;
        u8 icon;

        for (i = 0x58, quad = &g_picwickFrameRects[0x58]; i < 0x5B; i++, quad++) {
            DrawColoredQuad(quad, 1, color);
        }
        layout = (u8 *) g_picwickGridPos + 0xB0 + saveSlot->controllerType * 6;
        icon = layout[0];
        DrawColoredQuadOffset(&g_picwickFrameRects[icon + 0x5B], 1, color, 0x40, 0x16F);
        icon = layout[1];
        DrawColoredQuadOffset(&g_picwickFrameRects[icon + 0x5B], 1, color, 0x40, 0x185);
        icon = layout[2];
        DrawColoredQuadOffset(&g_picwickFrameRects[icon + 0x5B], 1, color, 0xFC, 0x16F);
        icon = layout[3];
        DrawColoredQuadOffset(&g_picwickFrameRects[icon + 0x5B], 1, color, 0xFC, 0x185);
        icon = layout[4];
        DrawColoredQuadOffset(&g_picwickFrameRects[icon + 0x5B], 1, color, 0x1B8, 0x16F);
        icon = layout[5];
        DrawColoredQuadOffset(&g_picwickFrameRects[icon + 0x5B], 1, color, 0x1B8, 0x185);
    }

    {
        f32 scale = 255.0f;
        u8 *tick = state;

        for (i = 0; i < 0xF; i++, tick += 8) {
            f32 fade = *(f32 *) (state + 0x2C);

            DrawColoredQuad(&g_picwickFrameRects[0x49 + i], 1, ((u8) (s32) (scale * (fade * *(f32 *) (tick + 0x54))) | 0xFFFF0000) | 0xFF00);
        }
    }

    if (state[0x7DF] == 6 && state[0x7E5] < 4) {
        SetFontAtlas(0);
        DrawMultilineText(0x41, 0x174, 0x12, 0x14, 1, ((const char **) g_activeVsSetupStringTable)[1 + state[0x7E5]], *(u32 *) (state + 0x30) | 0x7D0000 | 0xFC00);
    }
}

/**
 * @note Address: 0x8005EE90
 * @note Size: 0x310
 * @note Match: 100.00% (fuzzy)
 *
 * Draws the Picwick screen's small selection window (render slot 6's
 * sheet): the nine-piece frame at (150, 150) to (482, 294), the title bar and
 * its two arrow pairs, then the entries (two of them when the byte at
 * state + 0x7DD is 2, three otherwise, the last one in a different spot) and
 * the prompt line under them (changeReturnPrompt for the two-entry window,
 * shopPrompt otherwise).
 */
void DrawPicwickSelectionWindow(void *state) {
    Actor *slot = g_actorTable[6];
    ShapeRecord *shape = g_scene->shapeTable->entries[slot->param2].shape;

    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);

    DrawQuadOffsetXY(&g_picwickBadgeRects[0], 1, 0x96, 0x96);
    DrawQuadAtCorners(&g_picwickBadgeRects[1], 1, 0x96, 0xCE, 0xB6, 0x106);
    DrawQuadOffsetXY(&g_picwickBadgeRects[2], 1, 0x96, 0x106);
    DrawQuadAtCorners(&g_picwickBadgeRects[3], 1, 0xB6, 0x96, 0x1C2, 0xCE);
    DrawQuadAtCorners(&g_picwickBadgeRects[4], 1, 0xB6, 0xCE, 0x1C2, 0x106);
    DrawQuadAtCorners(&g_picwickBadgeRects[5], 1, 0xB6, 0x106, 0x1C2, 0x126);
    DrawQuadOffsetXY(&g_picwickBadgeRects[6], 1, 0x1C2, 0x96);
    DrawQuadAtCorners(&g_picwickBadgeRects[7], 1, 0x1C2, 0xCE, 0x1E2, 0x106);
    DrawQuadOffsetXY(&g_picwickBadgeRects[8], 1, 0x1C2, 0x106);
    DrawQuadOffsetXY(&g_picwickBadgeRects[9], 1, 0x11E, 0x9C);
    DrawQuadOffsetXY(&g_picwickBadgeRects[10], 1, 0xF7, 0x9A);
    DrawQuadOffsetXY(&g_picwickBadgeRects[10], 1, 0x164, 0x9A);
    DrawQuadOffsetXY(&g_picwickBadgeRects[11], 1, 0xE0, 0xA1);
    DrawQuadOffsetXY(&g_picwickBadgeRects[11], 1, 0x181, 0xA1);

    if (*(u8 *) ((u8 *) state + 0x7DD) == 2) {
        DrawQuadOffsetXY(&g_picwickBadgeRects[12], 1, 0xB9, 0xC9);
        DrawQuadOffsetXY(&g_picwickBadgeRects[14], 1, 0xB9, 0xE1);
    } else {
        DrawQuadOffsetXY(&g_picwickBadgeRects[12], 1, 0xB9, 0xC9);
        DrawQuadOffsetXY(&g_picwickBadgeRects[13], 1, 0xB9, 0xE1);
        DrawQuadOffsetXY(&g_picwickBadgeRects[14], 1, 0xB9, 0xF9);
    }

    SetFontAtlas(0);
    if (*(u8 *) ((u8 *) state + 0x7DD) == 2) {
        DrawMultilineText(0xE5, 0xCB, 0x12, 0x18, 1, g_activeVsSetupStringTable->changeReturnPrompt, 0x1E6173FF);
        return;
    }
    DrawMultilineText(0xE5, 0xCB, 0x12, 0x18, 1, g_activeVsSetupStringTable->shopPrompt, 0x1E6173FF);
}

/**
 * @note Address: 0x8005F1A0
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Exit handler for game state 4, a 3-tab FROGS/ITEMS/OPTIONS management
 * screen shown by the hub-world companion character "Basket-kun"
 * (English localization: Picwick, whose avatar appears in the screen's
 * own corner), confirmed via a real screenshot of the menu.
 */
void ExitPicwickState(void) {
    M2C_FIELD(g_currentSaveSlot, s8 *, 4) = (s8) (M2C_FIELD(g_currentSaveSlot, u8 *, 6) - 1);

    ClearPadSlotFlags(1U);

    ResetScene(g_scene);

    SetIndirectWord(&g_padRumbleChannels->enabled, ((u16) M2C_FIELD(g_currentSaveSlot, u16 *, 0x3E) >> 2U) & 1);

    Z_Free(g_picwickState);

    g_picwickState = 0;

}

/**
 * @note Address: 0x8005F200
 * @note Size: 0x9EC
 * @note Match: 79.64% (fuzzy)
 *
 * Real init handler for game state 4 (see ExitPicwickState above and
 * GAME_STATE_PICWICK in include/game/GameState.h) - allocates and
 * zero-fills a 0x7F4-byte UI/gameplay-parameter block (stashed in
 * g_picwickState, freed by ExitPicwickState), derives two small
 * course/save-data-driven selector values from g_currentSaveSlot's own
 * save-data flag bytes (+0x19..+0x1D picks 0-5, +6..+8 picks 0-3 - real
 * meaning of either selector not independently confirmed) and stores them
 * at +0x7E6/+0x7E7, then fills a large run of 4-float (likely Vec4)
 * records at +0xCC..+0x7DC with 2 shared constants (probably a default
 * scale/identity pair - real semantics unconfirmed), before layering
 * per-slot float values pulled from a real course/item table
 * (g_picwickGridPos, a real 0xC4-byte .data object - exact field layout not
 * independently confirmed) on top of parts of that same block. Finishes
 * by resetting the scene/font atlases, switching to the async
 * DVD-read+disc-error-polling mode for its own asset load (via
 * SetDvdReadMode(1)/SetSyncDvdRead - see game/DvdReadMode.c's own extern
 * comment for the confirmed polarity: this is NOT "force sync", the old
 * function names had it backwards), priming the first actor's
 * (`g_scene`'s own `+0xC` sub-object) render/sound parameters, and
 * driving the shared screen-fade overlay (g_screenFadeOverlay, see
 * game/SetScreenFadeOverlayEasingType.c) through SetScreenFadeOverlayThresholds/SetScreenFadeOverlayEasingType into
 * its "Picwick loading" state.
 *
 * Real logic + control flow confirmed via disasm cross-check
 * (build/GKREB2/asm/auto_01_8005F200_text.s) and tools/m2c first-cut; 2
 * real m2c argument-count bugs fixed by hand: memset's dropped
 * destination-pointer argument, and FadeUpPicwickOverlay's spurious 2nd pointer
 * argument (real disasm shows r4 dead - holding an unrelated
 * magic-double conversion constant, not a real argument - at every one of
 * its 3 call sites here; same class of m2c misattribution already
 * confirmed for ConfigurePadRepeatState's spurious 5th argument in
 * game/OptionsLanguageSetting.c, so the 4-arg-only call below matches
 * that established real signature too).
 *
 * NonMatching: the repeating-record fill loops' exact MWCC -O4 unroll
 * shape (7x16 + remainder for the first array, 2x6 + remainder for the
 * third) was not reproduced instruction-for-instruction this pass -
 * logic and addressing confirmed correct via disasm, not the codegen
 * shape. UPDATE 2026-09-05: the first array's mtctr-count claim above was
 * WRONG - re-verified via a real side-by-side disasm (tools/elfutil.py's
 * diff_symbol/raw_bytes_match, not fuzzy_match_percent), both real retail
 * AND this file's own prior compile already used the SAME mtctr(7)/
 * 16-unrolled-body/1-record-tail shape (the earlier "0xE-count ctr loop"
 * note was a misread, not a real measurement). The 2 real remaining gaps
 * closed this pass, found by comparing raw instruction addresses word-
 * for-word: (1) the loop's own body stored `rec[-1]` before `rec[0]`
 * (matching this file's source statement order) where retail stores
 * `rec[0]` first - reordering the 4 per-record assignments so the "main"
 * slot (`rec[0]`) is written before the `-1`/`+1`/`+2` neighbors, AND
 * swapping which of the 2 cached constants (`k1`/`k2`) is declared first
 * (`k2` before `k1`), now reproduces retail's exact per-record store
 * order AND its f0/f1 register roles simultaneously - both were coupled
 * to the same 2 source-order choices, not independent tie-breaks.
 * (2) A more consequential structural bug: this loop's index (`i`, `s32`)
 * being SIGNED made MWCC emit an extra, unnecessary `cmpwi`/`bge` guard
 * before the main 7x16 loop that real retail does NOT have (retail's
 * mtctr(7) main loop runs unconditionally - only its 1-record tail loop
 * is runtime-guarded, since the tail's remaining count is a real
 * register value, not a compile-time constant, even though the main
 * loop's own trip count IS one). Declaring the loop index `u32` (a
 * loop-local `j`, since the shared function-top `i` is still `s32` and
 * reused by 2 unrelated loops below) removes that extra guard entirely -
 * MWCC can prove an unsigned literal-bounded loop's main-unrolled portion
 * always runs without a runtime check, the same way it already could for
 * retail's own (evidently also `u32`-indexed) real loop. Combined,
 * raw_bytes_match went from 455 to 388 real word-diffs (fuzzy_match_percent
 * 60.5%->62.2%, no display-artifact discrepancy this time - both metrics
 * agree). The loop's own compiled bytes (mtctr setup through the 1-record
 * tail) are now BYTE-IDENTICAL to retail; the remaining diffs are 2 small,
 * separate, pre-existing residuals - a `subVariant` register tie-break
 * (retail keeps it in r4, this compile reuses r3 right after
 * `courseVariant`'s own r3 lifetime ends; tried `u32`-typing and
 * reordering its declaration relative to `courseVariant`, neither moved
 * it - a genuine tie-break, not chased further) and everything from the
 * table-driven-overrides section onward (the "2x6 + remainder for the
 * third [array]" 13-slot loop below still fully unrolls regardless of
 * `u32`-typing its own index - tried, zero byte change, reverted to keep
 * the source minimal). A future pass should try the SAME "unsigned
 * literal-bounded loop index" lever on that 13-slot loop's real blocker
 * once its own guard/shape is disassembled the same way this one was.
 *
 * UPDATE 2026-09-06: found and fixed a real redundant-constant-reload
 * class (the same one landed in game/PicwickMenuGrid.c the same
 * session) throughout the table-driven-overrides section this comment
 * flagged above as unchased: `1.0f` (the shared "reset to
 * origin" constant) was being re-read via its own `lfs` inside BOTH the
 * 3-iteration and 13-iteration record-fill loops, and independently for
 * each of the 9 `player`-record field writes below - real disasm shows
 * retail loads each shared constant ONCE per loop/block and reuses the
 * same FPR throughout. Hoisting `f32 origin = 1.0f;` (and, where
 * paired, `f32 scale = 0.0f;`) to just above each loop/block
 * closed `1.0f` from 21 references (retail: 8) down to an exact
 * 8-for-8 (well, 7-for-8, one remaining single-instance tie-break) match,
 * and similarly for `0.0f`/`94.0f`/`185.0f`. Also
 * tried the SAME "unsigned literal-bounded loop index" lever the prior
 * pass flagged as a future TODO for the 3-iteration table-row loop above
 * (declaring its own local `u32 j` instead of the shared `s32 i`) - this
 * one was a genuine NO-OP: raw diff count and total function length were
 * BYTE-IDENTICAL before and after (388 diffs, 2048 bytes both times,
 * confirmed via a real before/after diff-of-diffs), just a lateral
 * register shuffle with zero net improvement - reverted, and the 13-slot
 * loop's own real blocker (already known not to respond to the same
 * lever) was not re-tried. fuzzy_match_percent 63.61% -> 65.86% this
 * pass (388 -> 367 real word diffs) from the redundant-constant fix
 * alone. All function calls (Z_Malloc/memset/FadeUpPicwickOverlay x3/
 * ResetScene/ResetFontAtlases/SetDvdReadMode/LoadStateScene/
 * SetSyncDvdRead/SetVec3/UpdateSceneViewProjection/ConfigurePadRepeatState/SetScreenFadeOverlayThresholds/
 * SetScreenFadeOverlayEasingType/SetAmbientSoundChannel) cross-checked call-count-exact
 * against retail - no missing/extra/duplicated calls. Same still-unexplained
 * `4503601774854144.0`/`lbl_8029DBC0` magic-double-bias-constant naming gap as
 * PicwickMenuGrid.c (retail: 1 and 4 references respectively; this file's
 * own compiled output: 0 of either) - not chased here either, see that
 * file's own doc comment for the fuller writeup of what's been ruled out
 * so far.
 *
 * CORRECTED 2026-09-10: the prior "genuinely register-tiebreak-dominated"
 * characterization above was never checked against the actual compiled
 * SIZE gap and is wrong - a pure register tie-break cannot change
 * instruction count. Real numbers (elfutil.py diff --full against
 * build/GKREB2/obj/game/PicwickState.o): compiled size 1964 bytes vs
 * retail's real 2540 (576 bytes / 144 instructions short), 457 mismatches
 * of 660 instructions. Two concrete, address-verified structural gaps
 * found this pass (neither fixed - see below for what was tried and
 * reverted):
 * (1) The `k1`/`k2` main+tail unroll pair (0x71-record loop, item covered
 * above): retail's compiled tail (the 1-record remainder after the main
 * mtctr(7)/16-wide loop) RE-LOADS both `0.0f`/`0.0001f` fresh
 * (2 extra `lfs` before the tail's own `mtctr 1`/`cmpwi`/`bge`) where this
 * compile reuses the already-live registers from the main loop - a real,
 * address-confirmed 8-byte gap right at the main/tail boundary. Tried:
 * splitting the loop into an exact 0x70-count main loop (no compiler-
 * generated tail at all, since 0x70 is evenly divisible by 16) plus a
 * separate explicit 1-record block with its own fresh `0.0f`/
 * `0.0001f` locals - this REGRESSED both metrics (467 mismatches,
 * 1932 bytes) instead of reproducing retail's reload, so reverted. (That
 * regression was from the explicit main/tail SPLIT, unrelated to
 * const-qualification - see 2026-09-17 update below.)
 * (2) The 13-slot loop (`for (i=0;i<13;i++)` over `g_picwickGridPos+0x74`):
 * retail's real disasm has a `cmpwi r5,0xd`/`bge` guard immediately before
 * the loop's own `mtctr`/body (build/GKREB2/asm/game/PicwickState.s
 * :0x8005F950-0x8005F954) that this compile's output does NOT have at all
 * (confirmed via direct raw disasm of this file's own compiled .o, not
 * just the diff tool's LCS-aligned display, which was misaligning this
 * whole section and made it look like retail had extra unrelated stores).
 * A guard implies retail's real trip count for this loop is NOT simply a
 * compile-time literal `13` the way this source models it - possibly a
 * runtime-derived count reusing the SAME register/variable as the
 * preceding 3-row loop's own index (the disasm shows this loop's guard
 * register, r5, is not freshly zeroed here) - not yet resolved; a fresh
 * disasm-only re-read of this loop's real prologue (ignoring the earlier
 * m2c-derived model entirely) is the concrete next step, not a source-
 * level type/declaration tweak (already tried per the note above, zero
 * effect).
 *
 * UPDATE 2026-09-10 (2nd pass, same day): found and fixed a REAL missing
 * block, not a tie-break - a whole 5-slot table-driven override section
 * (`g_picwickGridPos`+0x48..+0x5A, 10 u16 values) that this file never
 * generated at all, writing flat/sequential (no loop) into
 * `state`+0x230..+0x270 and +0x4A0..+0x4E0 (each value stored twice, at
 * offset 0 and -4, same convention as the row loop above; unlike that
 * loop there is no paired 3rd/origin write). Found by disassembling
 * retail's own object directly (raw_symbol_bytes + disasm(), bypassing
 * objdiff-cli's LCS-aligned display entirely, which was hiding this whole
 * block by mis-pairing it against unrelated instructions) and noticing 5
 * `lhz`+`fsubs`+`stfs`x2 groups at retail offset 0x458-0x590, positioned
 * right after the 3-row loop ends (which itself consumes table bytes
 * [0,0x48) - 3 rows * 0x18 bytes/row - so table offset 0x48 is exactly
 * where this new block picks up) and right before the 13-slot loop's own
 * setup (`li r5,0` priming that loop's guard register happens BEFORE this
 * block, at retail offset 0x474, confirming the two are adjacent but
 * distinct). Landed as 20 explicit `M2C_FIELD` statement pairs (one cached
 * local `w` per table read, reused for both the main and -4 duplicate
 * store, matching retail's real single-`lhz`-per-entry shape confirmed via
 * direct disasm - an initial attempt using 2 independent M2C_FIELD reads
 * per entry compiled to double the real `lhz`/`fsubs` count and was
 * rejected in favor of this cached-local version). Improved compiled size
 * 1964 -> 2244 bytes (576 -> 296 bytes short of retail's 2540); this new
 * block's own span is 296 bytes vs retail's 312 for the equivalent
 * address range (a small residual register tie-break within the block
 * itself - `f0`/`f1` naming - not chased further).
 *
 * The remaining ~296-byte gap is now understood to be ENTIRELY the 13-slot
 * loop's own unroll shape (residual (2) above), now further diagnosed: a
 * direct disasm read (not the LCS display) shows retail's real 13-slot
 * section is NOT one 13-iteration loop at all - it is `mtctr(2)` real
 * loop each iteration doing 6 slots (table-relative +0x0..+0x16, dst
 * stride 0x60, IDENTICAL shape/style to the 3-row loop above just with a
 * different table/dst base), i.e. the exact same "MWCC auto-splits an
 * unrolled main loop + guarded remainder tail" mechanism already
 * confirmed for the 0x71-record loop, just with unroll factor 6 instead
 * of 16 (a smaller factor for a 6-store-per-slot body vs that loop's
 * 4-store-per-slot body - consistent with a per-unrolled-group
 * instruction-budget heuristic). 2 more things tried this pass to
 * reproduce it, both dead ends:
 * (a) Broadened the already-documented "u32 loop index" lever - tried the
 * shared function-top `i` itself as `u32` (affecting BOTH the row loop and
 * this loop simultaneously, not just a local shadow as tried previously) -
 * zero byte change, confirming this is not a signedness question at all
 * for this loop (unlike the ORIGINAL k1/k2-loop fix, which really was
 * signedness-gated).
 * (b) Hand-restructured the source into a real `for (j=0;j<2;j++)` loop
 * with the SAME 6-store-per-iteration body shape as the row loop (table
 * base `+0x74+j*0x18`, dst base `+0x280+j*0x60`), plus a separate explicit
 * 13th-slot block for the remainder - this does NOT reproduce retail's
 * `mtctr(2)`/`bdnz` real loop; MWCC instead fully unrolls the 2-iteration
 * loop into 2 duplicated copies of the body (since trip-count 2 is a
 * prime small-loop-unroll target), overshooting to 2620 bytes (80 OVER
 * retail's 2540) with MORE mismatches (510 vs 437) - reverted. The
 * takeaway: getting MWCC to keep this as a genuine runtime loop (not fully
 * unroll it) requires whatever makes retail's compiler treat it as "part
 * of one 13-count loop that gets auto-split by the unroller", not a
 * hand-written 2-count loop - i.e. the fix, if there is one, is a lever on
 * the EXISTING flat `for (i=0;i<13;i++)` single-slot-per-iteration loop
 * (reverted back to, and kept, this pass) that makes MWCC's own unroller
 * apply factor-6 splitting to it, not a manual pre-split. What that lever
 * is remains unresolved - the concrete next step for a future pass.
 *
 * UPDATE 2026-09-17: every pooled `.sdata2` float constant this function
 * references (`1.0f`/`0.0f`/`0.0001f`/`94.0f`/
 * `185.0f`/`0.5f`/`-1.4f`/`0.9599311f`) was declared
 * as a bare (non-`const`) `extern`; per kero_register_tiebreak_playbook's
 * "always fix" rule, re-declared `extern const` - real improvement, 439 ->
 * 432 raw diffs, no regression on this or the sibling ExitPicwickState
 * (still IDENTICAL). Residual gap is unrelated to const-qualification -
 * see the structural loop/tail-reload findings above.
 */
void InitPicwickState(void) {


    Scene *scene;
    void *state;
    void *saveSlot;
    void *player;
    s32 courseVariant;
    s32 subVariant;
    s32 i;
    f32 *rec;
    u8 *dstA;
    u8 *dstB;
    u8 *dstC;
    u8 *row;
    f32 v;
    AlignedColor4f colorStart;
    AlignedColor4f colorEnd;

    scene = g_scene;
    saveSlot = g_currentSaveSlot;

    state = Z_Malloc(0x7F4);
    g_picwickState = state;
    memset(state, 0, 0x7F4);

    M2C_FIELD(state, s8 *, 0x7DD) = 1;
    M2C_FIELD(state, s8 *, 0x7DE) = 1;
    M2C_FIELD(state, s8 *, 0x7DF) = 1;

    courseVariant = 0;
    if (M2C_FIELD(saveSlot, u8 *, 0x19) != 0) {
        courseVariant = 1;
        if (M2C_FIELD(saveSlot, u8 *, 0x1A) != 0) {
            courseVariant = 2;
            if (M2C_FIELD(saveSlot, u8 *, 0x1B) != 0) {
                courseVariant = 3;
                if (M2C_FIELD(saveSlot, u8 *, 0x1C) != 0) {
                    courseVariant = 4;
                    if (M2C_FIELD(saveSlot, u8 *, 0x1D) != 0) {
                        courseVariant = 5;
                    }
                }
            }
        }
    }
    M2C_FIELD(state, s8 *, 0x7E6) = courseVariant;

    subVariant = 0;
    if (M2C_FIELD(saveSlot, u8 *, 6) != 0) {
        subVariant = 1;
        if (M2C_FIELD(saveSlot, u8 *, 7) != 0) {
            subVariant = 2;
            if (M2C_FIELD(saveSlot, u8 *, 8) != 0) {
                subVariant = 3;
            }
        }
    }
    M2C_FIELD(state, s8 *, 0x7E7) = subVariant;

    /* 0x71 (113) repeating 4-float records at +0xCC..+0x7DC: {K1, K1, K1, K2}. */
    {
        f32 k2 = 0.0001f;
        f32 k1 = 0.0f;
        u32 j;

        for (j = 0; j < 0x71; j++) {
            rec = (f32 *) ((u8 *) state + 0xD0 + j * 0x10);
            rec[0] = k1;
            rec[-1] = k1;
            rec[1] = k1;
            rec[2] = k2;
        }
    }

    /* Table-driven overrides on top of the first 2 records above. */
    M2C_FIELD(state, f32 *, 0xD0) = (f32) (g_picwickGridPos[0x30] + 0x1A); /* table u16 @ 0x60 */
    M2C_FIELD(state, f32 *, 0xCC) = (f32) (g_picwickGridPos[0x30] + 0x1A);
    M2C_FIELD(state, f32 *, 0xE0) = (f32) (g_picwickGridPos[0x31] + 0x10); /* table u16 @ 0x62 */
    M2C_FIELD(state, f32 *, 0xDC) = (f32) (g_picwickGridPos[0x31] + 0x10);
    {
    f32 override1 = 94.0f;
    f32 override2 = 185.0f;
    M2C_FIELD(state, f32 *, 0xF0) = override1;
    M2C_FIELD(state, f32 *, 0xEC) = override1;
    M2C_FIELD(state, f32 *, 0x100) = override2;
    M2C_FIELD(state, f32 *, 0xFC) = override2;
    }

    /* 3 table rows (0x18 bytes/row, 6 u16 pairs each) drive 3 parallel
     * record arrays at +0x110/+0x380/+0x5F0 (6 slots/row, 0x60 stride
     * between rows). */
    {
    f32 origin = 1.0f;
    for (i = 0; i < 3; i++) {
        row = (u8 *) g_picwickGridPos + i * 0x18;
        dstA = (u8 *) state + 0x110 + i * 0x60;
        dstB = (u8 *) state + 0x380 + i * 0x60;
        dstC = (u8 *) state + 0x5F0 + i * 0x60;

        v = (f32) M2C_FIELD(row, u16 *, 0x0);
        M2C_FIELD(dstA, f32 *, 0) = v;
        M2C_FIELD(dstA, f32 *, -4) = v;
        v = (f32) M2C_FIELD(row, u16 *, 0x2);
        M2C_FIELD(dstB, f32 *, 0) = v;
        M2C_FIELD(dstB, f32 *, -4) = v;
        M2C_FIELD(dstC, f32 *, 0) = origin;
        M2C_FIELD(dstC, f32 *, -4) = origin;

        v = (f32) M2C_FIELD(row, u16 *, 0x4);
        M2C_FIELD(dstA, f32 *, 0x10) = v;
        M2C_FIELD(dstA, f32 *, 0xC) = v;
        v = (f32) M2C_FIELD(row, u16 *, 0x6);
        M2C_FIELD(dstB, f32 *, 0x10) = v;
        M2C_FIELD(dstB, f32 *, 0xC) = v;
        M2C_FIELD(dstC, f32 *, 0x10) = origin;
        M2C_FIELD(dstC, f32 *, 0xC) = origin;

        v = (f32) M2C_FIELD(row, u16 *, 0x8);
        M2C_FIELD(dstA, f32 *, 0x20) = v;
        M2C_FIELD(dstA, f32 *, 0x1C) = v;
        v = (f32) M2C_FIELD(row, u16 *, 0xA);
        M2C_FIELD(dstB, f32 *, 0x20) = v;
        M2C_FIELD(dstB, f32 *, 0x1C) = v;
        M2C_FIELD(dstC, f32 *, 0x20) = origin;
        M2C_FIELD(dstC, f32 *, 0x1C) = origin;

        v = (f32) M2C_FIELD(row, u16 *, 0xC);
        M2C_FIELD(dstA, f32 *, 0x30) = v;
        M2C_FIELD(dstA, f32 *, 0x2C) = v;
        v = (f32) M2C_FIELD(row, u16 *, 0xE);
        M2C_FIELD(dstB, f32 *, 0x30) = v;
        M2C_FIELD(dstB, f32 *, 0x2C) = v;
        M2C_FIELD(dstC, f32 *, 0x30) = origin;
        M2C_FIELD(dstC, f32 *, 0x2C) = origin;

        v = (f32) M2C_FIELD(row, u16 *, 0x10);
        M2C_FIELD(dstA, f32 *, 0x40) = v;
        M2C_FIELD(dstA, f32 *, 0x3C) = v;
        v = (f32) M2C_FIELD(row, u16 *, 0x12);
        M2C_FIELD(dstB, f32 *, 0x40) = v;
        M2C_FIELD(dstB, f32 *, 0x3C) = v;
        M2C_FIELD(dstC, f32 *, 0x40) = origin;
        M2C_FIELD(dstC, f32 *, 0x3C) = origin;

        v = (f32) M2C_FIELD(row, u16 *, 0x14);
        M2C_FIELD(dstA, f32 *, 0x50) = v;
        M2C_FIELD(dstA, f32 *, 0x4C) = v;
        v = (f32) M2C_FIELD(row, u16 *, 0x16);
        M2C_FIELD(dstB, f32 *, 0x50) = v;
        M2C_FIELD(dstB, f32 *, 0x4C) = v;
        M2C_FIELD(dstC, f32 *, 0x50) = origin;
        M2C_FIELD(dstC, f32 *, 0x4C) = origin;
    }
    }

    /* 5 more slots continuing the row loop's own table range (which ends
     * at +0x48 after 3 rows of 0x18 bytes each) into the +0x230/+0x4A0
     * addresses immediately preceding the 13-slot arrays below - flat
     * sequential stores, no loop, and unlike the row loop above there is
     * no 3rd/origin write paired with these. */
    {
    f32 w;
    w = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x48);
    M2C_FIELD(state, f32 *, 0x230) = w;
    M2C_FIELD(state, f32 *, 0x22C) = w;
    w = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x4A);
    M2C_FIELD(state, f32 *, 0x4A0) = w;
    M2C_FIELD(state, f32 *, 0x49C) = w;
    w = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x4C);
    M2C_FIELD(state, f32 *, 0x240) = w;
    M2C_FIELD(state, f32 *, 0x23C) = w;
    w = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x4E);
    M2C_FIELD(state, f32 *, 0x4B0) = w;
    M2C_FIELD(state, f32 *, 0x4AC) = w;
    w = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x50);
    M2C_FIELD(state, f32 *, 0x250) = w;
    M2C_FIELD(state, f32 *, 0x24C) = w;
    w = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x52);
    M2C_FIELD(state, f32 *, 0x4C0) = w;
    M2C_FIELD(state, f32 *, 0x4BC) = w;
    w = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x54);
    M2C_FIELD(state, f32 *, 0x260) = w;
    M2C_FIELD(state, f32 *, 0x25C) = w;
    w = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x56);
    M2C_FIELD(state, f32 *, 0x4D0) = w;
    M2C_FIELD(state, f32 *, 0x4CC) = w;
    w = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x58);
    M2C_FIELD(state, f32 *, 0x270) = w;
    M2C_FIELD(state, f32 *, 0x26C) = w;
    w = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x5A);
    M2C_FIELD(state, f32 *, 0x4E0) = w;
    M2C_FIELD(state, f32 *, 0x4DC) = w;
    }

    /* 13 slots (0xD) driven by table bytes starting at row-relative +0x74,
     * same row/stride shape as the loop above, into a 2nd pair of
     * parallel arrays at +0x280/+0x4F0 (+0x710 gets the shared constant
     * again). */
    {
    f32 origin = 1.0f;
    for (i = 0; i < 13; i++) {
        dstA = (u8 *) state + 0x280 + i * 0x10;
        dstB = (u8 *) state + 0x4F0 + i * 0x10;
        dstC = (u8 *) state + 0x710 + i * 0x10;

        v = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x74 + i * 4);
        M2C_FIELD(dstA, f32 *, 0) = v;
        M2C_FIELD(dstA, f32 *, -4) = v;
        v = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x76 + i * 4);
        M2C_FIELD(dstB, f32 *, 0) = v;
        M2C_FIELD(dstB, f32 *, -4) = v;
        M2C_FIELD(dstC, f32 *, 0) = origin;
        M2C_FIELD(dstC, f32 *, -4) = origin;
    }
    }

    /* 3 more slots continuing the same +0x280/+0x710 arrays (but not
     * +0x4F0) from a separate, fixed table region (+0x68..+0x72) - real
     * retail code does this as flat sequential stores, not a loop. */
    M2C_FIELD(state, f32 *, 0x350) = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x68);
    M2C_FIELD(state, f32 *, 0x34C) = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x68);
    M2C_FIELD(state, f32 *, 0x5C0) = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x6A);
    M2C_FIELD(state, f32 *, 0x5BC) = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x6A);
    M2C_FIELD(state, f32 *, 0x360) = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x6C);
    M2C_FIELD(state, f32 *, 0x35C) = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x6C);
    M2C_FIELD(state, f32 *, 0x5D0) = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x6E);
    M2C_FIELD(state, f32 *, 0x5CC) = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x6E);
    M2C_FIELD(state, f32 *, 0x370) = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x70);
    M2C_FIELD(state, f32 *, 0x36C) = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x70);
    M2C_FIELD(state, f32 *, 0x5E0) = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x72);
    M2C_FIELD(state, f32 *, 0x5DC) = (f32) M2C_FIELD(g_picwickGridPos, u16 *, 0x72);

    FadeUpPicwickOverlay((u8 *) state + 0x24, 1.0f);
    FadeUpPicwickOverlay((u8 *) state + 0x3C, 1.0f);
    FadeUpPicwickOverlay((u8 *) state + 0x4C, 1.0f);

    ResetScene(scene);
    ResetFontAtlases();
    SetDvdReadMode(1);
    LoadStateScene(scene, &g_stateAssetTable[1], FALSE, NULL);
    SetSyncDvdRead();

    player = scene->activeView;
    M2C_FIELD(player, s8 *, 0x2F0) = 0;
    SetVec3(player, 0.0f, 0.5f, -1.4f);
    M2C_FIELD(player, f32 *, 0x164) = 0.9599311f;
    UpdateSceneViewProjection(player);
    {
    f32 origin = 1.0f;
    f32 scale = 0.0f;
    M2C_FIELD(player, f32 *, 0xC) = origin;
    M2C_FIELD(player, f32 *, 0x10) = scale;
    M2C_FIELD(player, f32 *, 0x14) = scale;
    M2C_FIELD(player, f32 *, 0x18) = scale;
    M2C_FIELD(player, f32 *, 0x1C) = origin;
    M2C_FIELD(player, f32 *, 0x20) = scale;
    M2C_FIELD(player, f32 *, 0x24) = scale;
    M2C_FIELD(player, f32 *, 0x28) = scale;
    M2C_FIELD(player, f32 *, 0x2C) = origin;
    }
    ConfigurePadRepeatState(1, 0xF, 8, 4);

    colorStart.c = lbl_80149EE0;
    colorEnd.c = lbl_80149EF0;
    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, 1.0f, 0.5f);
    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);

    g_fadeState.phase = 0;
    SetAmbientSoundChannel(0, 6);
}
