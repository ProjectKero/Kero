#include "game/LocalizedText.h"
#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/DrawEngineFlush.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/DrawPlayerColorRings.h"
#include "game/FloatSplitUtil.h"
#include "game/Fmodf.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/RenderPipelineState.h"
#include "game/SetTaskManagerSlot.h"
#include "game/SharedConstants.h"
#include "game/TevStageSetters.h"
#include "game/ParticleTexCoords.h"
#include <stdio.h>
#include "game/GetLanguage.h"
#include "game/DrawText.h"
#include "game/BindTextRenderState.h"
#include "game/DrawFormattedLevelMessage.h"
#include "game/TextureCacheEntry.h"
#include "game/DrawIndexedLevelBox.h"
#include "game/ResourceSlotTable.h"
#include "game/GameStates_3.h"
#include "game/GameState.h"
#include "game/Actor.h"
#include "game/RenderSlotExtraData.h"
#include "game/SetSlotOption.h"
#include "game/DrawChampionTurnIntro.h"


/* Texture coordinates of the digit atlas cell `c` columns along, in the
 * fixed-point units of FloatUvUvCorners (the cell is 4096 wide), written the
 * long way round as retail does. */
#define DIGIT_CELL_U0(c) ((s16) ((s32) ((c) << 0x14) / 256))
#define DIGIT_CELL_U1(c) ((s16) ((s32) ((((c) << 6) + 0x40) << 0xE) / 256))
#include "game/ScaleRecord.h"
#include "game/DrawScaleRecordQuadRuns.h"
#include "game/Scene.h"
#include "game/game.h"
#include "game/SinPoly.h"
#include "game/DrawScaleRecordBanner.h"
#include "game/SetScaleRecordType.h"
#include "game/GetScaleRecordType.h"
#include "game/SaveSlotState.h"
#include "game/MathConstants.h"
#include "game/JitteredWaves.h"
#include "game/ShotMeter.h"
/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "game/PlayUISound.h"
#include "doom/z_zone.h"
#include <string.h>
#include "game/DvdAssetPaths.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/UpdateTexBindingCacheFade.h"
#include "game/GetCoursePlanetIndex.h"
#include "game/LoadLevelTextureSets.h"
#include "game/DispatchActorMovementState.h"
#include "game/ExitLevelState.h"
#include "game/ExitLevelStateStrokePlay.h"
#include "game/InitLevelState.h"
#include "game/InitLevelStateStrokePlay.h"
#include "game/ExitBottleCapState.h"
#include "game/ExitEndingState.h"
#include "game/ExitHolePreviewState.h"
#include "game/ExitLevelStateAttractMode.h"
#include "game/ExitLogoState.h"
#include "game/ExitPicwickState.h"
#include "game/ExitResultsState.h"
#include "game/ExitScorecardState.h"
#include "game/ExitShopState.h"
#include "game/ExitSoundTestState.h"
#include "game/InitLevelStateAttractMode.h"
#include "game/InitLogoState.h"
#include "game/InitPicwickState.h"
#include "game/InitResultsState.h"
#include "game/InitScorecardState.h"
#include "game/InitShopState.h"
#include "game/InitVsArenaState.h"
#include "game/InitVsSetupState.h"
#include "game/UpdateLogoState.h"
#include "game/PlanetSelectState.h"
#include "game/WorldHubState.h"
#include "game/HolePreviewState.h"
#include "game/UpdateFrontEndState.h"
#include "game/NoStateHandler.h"
#include "game/ExitGashaponState.h"
#include "game/ExitFrontEndState.h"
#include "game/ExitSaveScreenState.h"
#include "game/ExitSaveSlotSelectState.h"
#include "game/ExitJpTitleState.h"
#include "game/ExitVsArenaState.h"
#include "game/ExitVsSetupState.h"
#include "game/InitBottleCapState.h"
#include "game/InitEndingState.h"
#include "game/InitGashaponState.h"
#include "game/InitHolePreviewState.h"
#include "game/InitFrontEndState.h"
#include "game/InitSaveScreenState.h"
#include "game/InitSaveSlotSelectState.h"
#include "game/InitJpTitleState.h"
#include "game/InitSoundTestState.h"
#include "game/UpdateEndingState.h"
#include "game/UpdateGashaponState.h"
#include "game/UpdateLevelStateAttractMode.h"
#include "game/UpdateResultsState.h"
#include "game/UpdateSaveScreenState.h"
#include "game/UpdateSaveSlotSelectState.h"
#include "game/UpdateScorecardState.h"
#include "game/UpdateShopState.h"
#include "game/UpdateJpTitleState.h"
#include "game/UpdateSoundTestState.h"
#include "game/UpdateVsArenaState.h"
#include "game/UpdateBottleCapState.h"
#include "game/UpdateLevelState.h"
#include "game/UpdateLevelStateStrokePlay.h"
#include "game/UpdatePicwickState.h"
#include "game/UpdateVsSetupState.h"
#include "game/FadeColors.h"
#include "game/GameBoot.h"
#include "game/UpdateSuddenDeathThrowResult.h"
#include "game/sweep_data/StepActorTrailTasks.h"
#include "game/UpdateModelActor.h"
#include "game/sweep_data/UpdateMotionNode.h"
#include "game/sweep_data/DispatchActorTick.h"
#include "game/NumberPopup.h"
#include "game/sweep_data/TickPositionedSoundEmitter.h"
#include "game/TickCollisionTreeSiblings.h"
#include "game/TickActorTrailPools.h"
#include "game/SetActorReactionKindAndSwitchAnim.h"
#include "game/UpdateChampionResultsBannerSequencer.h"
#include "game/UpdateChampionSwingPhase.h"
#include "game/DrawChampionOverlay.h"
#include "game/FreeLevelTextureSets.h"



/* Texture entry k of the level context (0xC bytes each from +0x488). */
#define LEVEL_TEX(k) (&level->textures[k])


extern u32 g_playerRingColors[8];

/* A small per-`b` (0/1) sprintf argument table (.sdata). Declared without
 * a size: retail forms its address with lis/addi, as MWCC does only when it
 * can't assume the object is small data. */





















extern void *g_planetVariantCatalogPaths[5]; /* one catalog path per variant */

/* One ring: it grows from nothing at `phase` 0 to 96 across at 1, staying
 * opaque for the first three quarters of that and fading out over the rest. */
extern FloatUvUvCorners g_championRingUvs[1];

/* The Champion HUD's layout, all reached from one pooled base in
 * DrawChampionOverlay: the shot meter (frame, power fill and cursor; the
 * fourth is not drawn there), the HUD readouts, the character icons (by
 * model kind) and the frog portraits (by PlayerState.preset.unk27). */
FloatUvRect g_shotMeterRects[4] = {
    { 96.0f, 400.0f, 560.0f, 448.0f, { 0x0000, 0x0000, 0x3A00, 0x1800 } },
    { 96.0f, 400.0f, 560.0f, 448.0f, { 0x0000, 0x1800, 0x3A00, 0x3000 } },
    { 102.0f, 390.0f, 126.0f, 414.0f, { 0x3A00, 0x0C00, 0x3D00, 0x1800 } },
    { 557.0f, 355.0f, 605.0f, 379.0f, { 0x3A00, 0x0000, 0x4000, 0x0C00 } },
};

FloatUvRect g_hudRects[34] = {
    { 558.0f, 384.0f, 630.0f, 448.0f, { 0x1400, 0x2000, 0x2600, 0x3000 } },
    { 7.0f, 19.0f, 143.0f, 123.0f, { 0x0000, 0x0000, 0x2200, 0x1A00 } },
    { 56.0f, 45.0f, 128.0f, 85.0f, { 0x2600, 0x2000, 0x3800, 0x2A00 } },
    { 56.0f, 45.0f, 128.0f, 85.0f, { 0x2600, 0x2A00, 0x3800, 0x3400 } },
    { 77.0f, 79.0f, 109.0f, 111.0f, { 0x3000, 0x1200, 0x3800, 0x1A00 } },
    { 43.0f, 136.0f, 67.0f, 160.0f, { 0x2200, 0x0000, 0x2800, 0x0600 } },
    { 565.0f, 333.0f, 621.0f, 357.0f, { 0x2200, 0x1200, 0x3000, 0x1800 } },
    { 557.0f, 355.0f, 573.0f, 379.0f, { 0x0800, 0x1A00, 0x0C00, 0x2000 } },
    { 567.0f, 355.0f, 583.0f, 379.0f, { 0x0800, 0x1A00, 0x0C00, 0x2000 } },
    { 577.0f, 355.0f, 593.0f, 379.0f, { 0x0800, 0x1A00, 0x0C00, 0x2000 } },
    { 593.0f, 355.0f, 609.0f, 379.0f, { 0x0800, 0x1A00, 0x0C00, 0x2000 } },
    { 589.0f, 355.0f, 597.0f, 379.0f, { 0x3000, 0x1A00, 0x3200, 0x2000 } },
    { 602.0f, 355.0f, 626.0f, 379.0f, { 0x3200, 0x1A00, 0x3800, 0x2000 } },
    { 16.0f, 114.0f, 96.0f, 186.0f, { 0x0000, 0x2000, 0x1400, 0x3200 } },
    { 552.0f, 79.0f, 576.0f, 102.0f, { 0x2200, 0x0C40, 0x2800, 0x1200 } },
    { 570.0f, 79.0f, 594.0f, 102.0f, { 0x3A00, 0x0640, 0x4000, 0x0C00 } },
    { 568.0f, 409.0f, 584.0f, 433.0f, { 0x0800, 0x1A00, 0x0C00, 0x2000 } },
    { 578.0f, 409.0f, 594.0f, 433.0f, { 0x0800, 0x1A00, 0x0C00, 0x2000 } },
    { 590.0f, 409.0f, 598.0f, 433.0f, { 0x3000, 0x1A00, 0x3200, 0x2000 } },
    { 594.0f, 409.0f, 610.0f, 433.0f, { 0x0800, 0x1A00, 0x0C00, 0x2000 } },
    { 66.0f, 195.0f, 82.0f, 219.0f, { 0x0800, 0x1A00, 0x0C00, 0x2000 } },
    { 26.0f, 241.0f, 42.0f, 265.0f, { 0x0800, 0x1A00, 0x0C00, 0x2000 } },
    { 31.0f, 136.0f, 79.0f, 160.0f, { 0x2E00, 0x0600, 0x3A00, 0x0C00 } },
    { 77.0f, 79.0f, 109.0f, 111.0f, { 0x3000, 0x1200, 0x3800, 0x1A00 } },
    { 77.0f, 79.0f, 109.0f, 111.0f, { 0x3800, 0x1200, 0x4000, 0x1A00 } },
    { 77.0f, 79.0f, 109.0f, 111.0f, { 0x3800, 0x1A00, 0x4000, 0x2200 } },
    { 77.0f, 79.0f, 109.0f, 111.0f, { 0x3800, 0x2200, 0x4000, 0x2A00 } },
    { 43.0f, 136.0f, 67.0f, 160.0f, { 0x2200, 0x0000, 0x2800, 0x0600 } },
    { 43.0f, 136.0f, 67.0f, 160.0f, { 0x2800, 0x0000, 0x2E00, 0x0600 } },
    { 43.0f, 136.0f, 67.0f, 160.0f, { 0x2E00, 0x0000, 0x3400, 0x0600 } },
    { 43.0f, 136.0f, 67.0f, 160.0f, { 0x3400, 0x0000, 0x3A00, 0x0600 } },
    { 43.0f, 136.0f, 67.0f, 160.0f, { 0x3A00, 0x0000, 0x4000, 0x0600 } },
    { 43.0f, 136.0f, 67.0f, 160.0f, { 0x2200, 0x0600, 0x2800, 0x0C00 } },
    { 43.0f, 136.0f, 67.0f, 160.0f, { 0x2800, 0x0600, 0x2E00, 0x0C00 } },
};

FloatUvRect g_characterIconRects[20] = {
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x0000, 0x0000, 0x0E00, 0x0C00 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x0E00, 0x0000, 0x1C00, 0x0C00 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x1C00, 0x0000, 0x2A00, 0x0C00 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x2A00, 0x0000, 0x3800, 0x0C00 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x0000, 0x0C00, 0x0E00, 0x1800 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x0E00, 0x0C00, 0x1C00, 0x1800 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x1C00, 0x0C00, 0x2A00, 0x1800 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x2A00, 0x0C00, 0x3800, 0x1800 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x0000, 0x1800, 0x0E00, 0x2400 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x0E00, 0x1800, 0x1C00, 0x2400 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x1C00, 0x1800, 0x2A00, 0x2400 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x2A00, 0x1800, 0x3800, 0x2400 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x0000, 0x2400, 0x0E00, 0x3000 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x0E00, 0x2400, 0x1C00, 0x3000 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x1C00, 0x2400, 0x2A00, 0x3000 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x2A00, 0x2400, 0x3800, 0x3000 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x0000, 0x3000, 0x0E00, 0x3C00 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x0E00, 0x3000, 0x1C00, 0x3C00 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x1C00, 0x3000, 0x2A00, 0x3C00 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x2A00, 0x3000, 0x3800, 0x3C00 } },
};

FloatUvRect g_frogPortraitRects[8] = {
    { 23.0f, 390.0f, 87.0f, 454.0f, { 0x0000, 0x0000, 0x1000, 0x2000 } },
    { 23.0f, 390.0f, 87.0f, 454.0f, { 0x1000, 0x0000, 0x2000, 0x2000 } },
    { 23.0f, 390.0f, 87.0f, 454.0f, { 0x2000, 0x0000, 0x3000, 0x2000 } },
    { 23.0f, 390.0f, 87.0f, 454.0f, { 0x3000, 0x0000, 0x4000, 0x2000 } },
    { 23.0f, 390.0f, 87.0f, 454.0f, { 0x0000, 0x2000, 0x1000, 0x4000 } },
    { 23.0f, 390.0f, 87.0f, 454.0f, { 0x1000, 0x2000, 0x2000, 0x4000 } },
    { 23.0f, 390.0f, 87.0f, 454.0f, { 0x2000, 0x2000, 0x3000, 0x4000 } },
    { 23.0f, 390.0f, 87.0f, 454.0f, { 0x3000, 0x2000, 0x4000, 0x4000 } },
};

FloatUvUvCorners g_textBanner3RectsJp[2] = {
    { 0x0000, 0x0000, 0x1C00, 0x3B6D },
    { 0x1C00, 0x0000, 0x3800, 0x3B6D },
};

UvRectList g_textBanner3Rects[6] = {
    { g_textBanner3RectsJp, 2 },
    { g_textBanner3RectsJp, 2 },
    { g_championRingUvs, 1 },
    { g_textBanner3RectsJp, 2 },
    { g_textBanner3RectsJp, 2 },
    { g_textBanner3RectsJp, 2 },
};

FloatUvUvCorners g_textBanner1RectsJp[6] = {
    { 0x0000, 0x0000, 0x1200, 0x1492 },
    { 0x1200, 0x0000, 0x2400, 0x1492 },
    { 0x2400, 0x0000, 0x3600, 0x1492 },
    { 0x0000, 0x1492, 0x1200, 0x2924 },
    { 0x1200, 0x1492, 0x2400, 0x2924 },
    { 0x0000, 0x2924, 0x1200, 0x3DB6 },
};

FloatUvUvCorners g_textBanner1RectsEn[8] = {
    { 0x0000, 0x0000, 0x1200, 0x1492 },
    { 0x1200, 0x0000, 0x2400, 0x1492 },
    { 0x2400, 0x0000, 0x3600, 0x1492 },
    { 0x0000, 0x1492, 0x1200, 0x2924 },
    { 0x1200, 0x1492, 0x2400, 0x2924 },
    { 0x2400, 0x1492, 0x3600, 0x2924 },
    { 0x0000, 0x2924, 0x1200, 0x3DB6 },
    { 0x2400, 0x2924, 0x3600, 0x3DB6 },
};

FloatUvUvCorners g_textBanner1RectsEs[11] = {
    { 0x0000, 0x0000, 0x1000, 0x1400 },
    { 0x1000, 0x0000, 0x2000, 0x1400 },
    { 0x2000, 0x0000, 0x3000, 0x1400 },
    { 0x1000, 0x0000, 0x2000, 0x1400 },
    { 0x3000, 0x0000, 0x4000, 0x1400 },
    { 0x3000, 0x1400, 0x4000, 0x2800 },
    { 0x0000, 0x1400, 0x1000, 0x2800 },
    { 0x2000, 0x0000, 0x3000, 0x1400 },
    { 0x0000, 0x2800, 0x1000, 0x3C00 },
    { 0x0000, 0x0000, 0x1000, 0x1400 },
    { 0x2000, 0x1400, 0x3000, 0x2800 },
};

FloatUvUvCorners g_textBanner1RectsFr[4] = {
    { 0x0000, 0x0000, 0x1200, 0x1492 },
    { 0x1200, 0x0000, 0x2400, 0x1492 },
    { 0x2400, 0x0000, 0x3600, 0x1492 },
    { 0x0000, 0x1492, 0x1200, 0x2924 },
};

FloatUvUvCorners g_textBanner1RectsDe[9] = {
    { 0x0000, 0x0000, 0x1000, 0x1492 },
    { 0x1000, 0x0000, 0x2000, 0x1492 },
    { 0x2000, 0x0000, 0x3000, 0x1492 },
    { 0x3000, 0x0000, 0x4000, 0x1492 },
    { 0x0000, 0x1492, 0x1000, 0x2924 },
    { 0x1000, 0x1492, 0x2000, 0x2924 },
    { 0x2000, 0x1492, 0x3000, 0x2924 },
    { 0x3000, 0x1492, 0x4000, 0x2924 },
    { 0x0000, 0x2924, 0x1000, 0x3DB6 },
};

FloatUvUvCorners g_textBanner1RectsIt[4] = {
    { 0x0000, 0x0000, 0x1280, 0x1524 },
    { 0x1280, 0x0000, 0x2500, 0x1524 },
    { 0x2500, 0x0000, 0x3780, 0x1524 },
    { 0x0000, 0x1524, 0x1280, 0x2A49 },
};

UvRectList g_textBanner1Rects[6] = {
    { g_textBanner1RectsJp, 6 },
    { g_textBanner1RectsEn, 8 },
    { g_textBanner1RectsEs, 11 },
    { g_textBanner1RectsFr, 4 },
    { g_textBanner1RectsDe, 9 },
    { g_textBanner1RectsIt, 4 },
};

FloatUvUvCorners g_textBanner2RectsJp[8] = {
    { 0x0000, 0x0000, 0x1200, 0x1492 },
    { 0x1200, 0x0000, 0x2400, 0x1492 },
    { 0x2400, 0x0000, 0x3600, 0x1492 },
    { 0x0000, 0x1492, 0x1200, 0x2924 },
    { 0x1200, 0x1492, 0x2400, 0x2924 },
    { 0x2400, 0x1492, 0x3600, 0x2924 },
    { 0x1200, 0x1492, 0x2400, 0x2924 },
    { 0x0000, 0x2924, 0x1200, 0x3DB6 },
};

FloatUvUvCorners g_textBanner2RectsEn[12] = {
    { 0x0000, 0x0000, 0x1200, 0x1492 },
    { 0x1200, 0x0000, 0x2400, 0x1492 },
    { 0x2400, 0x0000, 0x3600, 0x1492 },
    { 0x0000, 0x1492, 0x1200, 0x2924 },
    { 0x1200, 0x1492, 0x2400, 0x2924 },
    { 0x2400, 0x1492, 0x3600, 0x2924 },
    { 0x0000, 0x2924, 0x1200, 0x3DB6 },
    { 0x1200, 0x1492, 0x2400, 0x2924 },
    { 0x2400, 0x0000, 0x3600, 0x1492 },
    { 0x0000, 0x2924, 0x1200, 0x3DB6 },
    { 0x1200, 0x2924, 0x2400, 0x3DB6 },
    { 0x2400, 0x2924, 0x3600, 0x3DB6 },
};

FloatUvUvCorners g_textBanner2RectsEs[13] = {
    { 0x2000, 0x2800, 0x3000, 0x3C00 },
    { 0x0000, 0x0000, 0x1000, 0x1400 },
    { 0x1000, 0x0000, 0x2000, 0x1400 },
    { 0x2000, 0x0000, 0x3000, 0x1400 },
    { 0x1000, 0x0000, 0x2000, 0x1400 },
    { 0x3000, 0x0000, 0x4000, 0x1400 },
    { 0x0000, 0x1400, 0x1000, 0x2800 },
    { 0x2000, 0x0000, 0x3000, 0x1400 },
    { 0x3000, 0x0000, 0x4000, 0x1400 },
    { 0x1000, 0x1400, 0x2000, 0x2800 },
    { 0x2000, 0x0000, 0x3000, 0x1400 },
    { 0x2000, 0x1400, 0x3000, 0x2800 },
    { 0x1000, 0x2800, 0x2000, 0x3C00 },
};

FloatUvUvCorners g_textBanner2RectsFr[11] = {
    { 0x0000, 0x0000, 0x1200, 0x1492 },
    { 0x1200, 0x0000, 0x2400, 0x1492 },
    { 0x2400, 0x0000, 0x3600, 0x1492 },
    { 0x0000, 0x1492, 0x1200, 0x2924 },
    { 0x1200, 0x1492, 0x2400, 0x2924 },
    { 0x0000, 0x2924, 0x1200, 0x3DB6 },
    { 0x1200, 0x2924, 0x2400, 0x3DB6 },
    { 0x1200, 0x1492, 0x2400, 0x2924 },
    { 0x0000, 0x1492, 0x1200, 0x2924 },
    { 0x1200, 0x2924, 0x2400, 0x3DB6 },
    { 0x2400, 0x2924, 0x3600, 0x3DB6 },
};

FloatUvUvCorners g_textBanner2RectsDe[16] = {
    { 0x0000, 0x0000, 0x1000, 0x1492 },
    { 0x1000, 0x0000, 0x2000, 0x1492 },
    { 0x2000, 0x0000, 0x3000, 0x1492 },
    { 0x3000, 0x0000, 0x4000, 0x1492 },
    { 0x0000, 0x1492, 0x1000, 0x2924 },
    { 0x1000, 0x1492, 0x2000, 0x2924 },
    { 0x2000, 0x1492, 0x3000, 0x2924 },
    { 0x3000, 0x1492, 0x4000, 0x2924 },
    { 0x0000, 0x2924, 0x1000, 0x3DB6 },
    { 0x2000, 0x1492, 0x3000, 0x2924 },
    { 0x1000, 0x2924, 0x2000, 0x3DB6 },
    { 0x3000, 0x1492, 0x4000, 0x2924 },
    { 0x0000, 0x2924, 0x1000, 0x3DB6 },
    { 0x1000, 0x2924, 0x2000, 0x3DB6 },
    { 0x2000, 0x2924, 0x3000, 0x3DB6 },
    { 0x3000, 0x2924, 0x4000, 0x3DB6 },
};

FloatUvUvCorners g_textBanner2RectsIt[10] = {
    { 0x0000, 0x0000, 0x1280, 0x1524 },
    { 0x1280, 0x0000, 0x2500, 0x1524 },
    { 0x2500, 0x0000, 0x3780, 0x1524 },
    { 0x0000, 0x1524, 0x1280, 0x2A49 },
    { 0x1280, 0x1524, 0x2500, 0x2A49 },
    { 0x2500, 0x1524, 0x3780, 0x2A49 },
    { 0x1280, 0x0000, 0x2500, 0x1524 },
    { 0x2500, 0x1524, 0x3780, 0x2A49 },
    { 0x0000, 0x2A49, 0x1280, 0x3F6D },
    { 0x1280, 0x2A49, 0x2500, 0x3F6D },
};

UvRectList g_textBanner2Rects[6] = {
    { g_textBanner2RectsJp, 8 },
    { g_textBanner2RectsEn, 12 },
    { g_textBanner2RectsEs, 13 },
    { g_textBanner2RectsFr, 11 },
    { g_textBanner2RectsDe, 16 },
    { g_textBanner2RectsIt, 10 },
};

FloatUvUvCorners g_textBanner4RectsJp[5] = {
    { 0x0000, 0x0000, 0x1200, 0x1E50 },
    { 0x1200, 0x0000, 0x2400, 0x1E50 },
    { 0x2400, 0x0000, 0x3600, 0x1E50 },
    { 0x0000, 0x1E50, 0x1200, 0x3CA1 },
    { 0x1200, 0x1E50, 0x2400, 0x3CA1 },
};

FloatUvUvCorners g_textBanner4RectsEn[6] = {
    { 0x0000, 0x0000, 0x1200, 0x1E50 },
    { 0x1200, 0x0000, 0x2400, 0x1E50 },
    { 0x2400, 0x0000, 0x3600, 0x1E50 },
    { 0x0000, 0x1E50, 0x1200, 0x3CA1 },
    { 0x1200, 0x1E50, 0x2400, 0x3CA1 },
    { 0x2400, 0x1E50, 0x3600, 0x3CA1 },
};

FloatUvUvCorners g_textBanner4RectsEs[8] = {
    { 0x0000, 0x0000, 0x1200, 0x1E50 },
    { 0x1200, 0x0000, 0x2400, 0x1E50 },
    { 0x2400, 0x0000, 0x3600, 0x1E50 },
    { 0x0000, 0x1E50, 0x1200, 0x3CA1 },
    { 0x1200, 0x1E50, 0x2400, 0x3CA1 },
    { 0x0000, 0x0000, 0x1200, 0x1E50 },
    { 0x2400, 0x1E50, 0x3600, 0x3CA1 },
    { 0x1200, 0x0000, 0x2400, 0x1E50 },
};

FloatUvUvCorners g_textBanner4RectsFr[10] = {
    { 0x0000, 0x0000, 0x1000, 0x1E50 },
    { 0x1000, 0x0000, 0x2000, 0x1E50 },
    { 0x0000, 0x0000, 0x1000, 0x1E50 },
    { 0x2000, 0x0000, 0x3000, 0x1E50 },
    { 0x3000, 0x0000, 0x4000, 0x1E50 },
    { 0x0000, 0x1E50, 0x1000, 0x3CA1 },
    { 0x2000, 0x0000, 0x3000, 0x1E50 },
    { 0x2000, 0x0000, 0x3000, 0x1E50 },
    { 0x1000, 0x1E50, 0x2000, 0x3CA1 },
    { 0x2000, 0x1E50, 0x3000, 0x3CA1 },
};

FloatUvUvCorners g_textBanner4RectsDe[8] = {
    { 0x0000, 0x0000, 0x1000, 0x1E50 },
    { 0x1000, 0x0000, 0x2000, 0x1E50 },
    { 0x2000, 0x0000, 0x3000, 0x1E50 },
    { 0x3000, 0x0000, 0x4000, 0x1E50 },
    { 0x0000, 0x1E50, 0x1000, 0x3CA1 },
    { 0x1000, 0x1E50, 0x2000, 0x3CA1 },
    { 0x0000, 0x1E50, 0x1000, 0x3CA1 },
    { 0x2000, 0x1E50, 0x3000, 0x3CA1 },
};

FloatUvUvCorners g_textBanner4RectsIt[8] = {
    { 0x0000, 0x0000, 0x1280, 0x1F28 },
    { 0x1280, 0x0000, 0x2500, 0x1F28 },
    { 0x2500, 0x0000, 0x3780, 0x1F28 },
    { 0x0000, 0x1F28, 0x1280, 0x3E50 },
    { 0x2500, 0x0000, 0x3780, 0x1F28 },
    { 0x1280, 0x1F28, 0x2500, 0x3E50 },
    { 0x1280, 0x0000, 0x2500, 0x1F28 },
    { 0x2500, 0x1F28, 0x3780, 0x3E50 },
};

UvRectList g_textBanner4Rects[6] = {
    { g_textBanner4RectsJp, 5 },
    { g_textBanner4RectsEn, 6 },
    { g_textBanner4RectsEs, 8 },
    { g_textBanner4RectsFr, 10 },
    { g_textBanner4RectsDe, 8 },
    { g_textBanner4RectsIt, 8 },
};

FloatUvUvCorners g_courseNumberBannerRectsJp[4] = {
    { 0x0000, 0x1000, 0x1000, 0x2000 },
    { 0x1000, 0x1000, 0x2000, 0x2000 },
    { 0x2000, 0x1000, 0x3000, 0x2000 },
    { 0x0000, 0x0000, 0x1000, 0x1000 },
};

FloatUvUvCorners g_courseNumberBannerRectsEn[7] = {
    { 0x3000, 0x0000, 0x3C00, 0x0C00 },
    { 0x0000, 0x0C00, 0x0C00, 0x1800 },
    { 0x0C00, 0x0C00, 0x1800, 0x1800 },
    { 0x0C00, 0x0C00, 0x1800, 0x1800 },
    { 0x1880, 0x0C00, 0x2480, 0x1800 },
    { 0x2400, 0x0C00, 0x3000, 0x1800 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

FloatUvUvCorners g_courseNumberBannerRectsEs[8] = {
    { 0x3000, 0x0000, 0x3C00, 0x0C00 },
    { 0x0000, 0x0C00, 0x0C00, 0x1800 },
    { 0x0C00, 0x0C00, 0x1800, 0x1800 },
    { 0x0000, 0x0C00, 0x0C00, 0x1800 },
    { 0x1700, 0x0C00, 0x2300, 0x1800 },
    { 0x1700, 0x0C00, 0x2300, 0x1800 },
    { 0x0000, 0x0C00, 0x0C00, 0x1800 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

FloatUvUvCorners g_courseNumberBannerRectsFr[9] = {
    { 0x3000, 0x0000, 0x3C00, 0x0C00 },
    { 0x0000, 0x0C00, 0x0C00, 0x1800 },
    { 0x0C00, 0x0C00, 0x1800, 0x1800 },
    { 0x0000, 0x0C00, 0x0C00, 0x1800 },
    { 0x1800, 0x0C00, 0x2400, 0x1800 },
    { 0x2400, 0x0C00, 0x3000, 0x1800 },
    { 0x2400, 0x0C00, 0x3000, 0x1800 },
    { 0x3000, 0x0C00, 0x3C00, 0x1800 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

FloatUvUvCorners g_courseNumberBannerRectsDe[6] = {
    { 0x3000, 0x0000, 0x3C00, 0x0C00 },
    { 0x0000, 0x0C00, 0x0C00, 0x1800 },
    { 0x0C00, 0x0C00, 0x1800, 0x1800 },
    { 0x1800, 0x0C00, 0x2400, 0x1800 },
    { 0x2400, 0x0C00, 0x3000, 0x1800 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

FloatUvUvCorners g_courseNumberBannerRectsIt[6] = {
    { 0x3000, 0x0000, 0x3C00, 0x0C00 },
    { 0x0000, 0x0C00, 0x0C00, 0x1800 },
    { 0x0C00, 0x0C00, 0x1800, 0x1800 },
    { 0x0C00, 0x0C00, 0x1800, 0x1800 },
    { 0x1800, 0x0C00, 0x2400, 0x1800 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

UvRectList g_courseNumberBannerRects[6] = {
    { g_courseNumberBannerRectsJp, 4 },
    { g_courseNumberBannerRectsEn, 7 },
    { g_courseNumberBannerRectsEs, 8 },
    { g_courseNumberBannerRectsFr, 9 },
    { g_courseNumberBannerRectsDe, 6 },
    { g_courseNumberBannerRectsIt, 6 },
};

FloatUvUvCorners g_courseNumberBannerRectsVsJp[4] = {
    { 0x3000, 0x1000, 0x4000, 0x2000 },
    { 0x0000, 0x2000, 0x1000, 0x3000 },
    { 0x2000, 0x1000, 0x3000, 0x2000 },
    { 0x0000, 0x0000, 0x1000, 0x1000 },
};

FloatUvUvCorners g_courseNumberBannerRectsVsEn[5] = {
    { 0x3000, 0x0C00, 0x3C00, 0x1800 },
    { 0x0000, 0x1880, 0x0C00, 0x2480 },
    { 0x1800, 0x0C00, 0x2400, 0x1800 },
    { 0x2400, 0x0C00, 0x3000, 0x1800 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

FloatUvUvCorners g_courseNumberBannerRectsVsEs[5] = {
    { 0x2400, 0x0C00, 0x3000, 0x1800 },
    { 0x3000, 0x0C00, 0x3C00, 0x1800 },
    { 0x0000, 0x1800, 0x0C00, 0x2400 },
    { 0x3000, 0x0C00, 0x3C00, 0x1800 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

FloatUvUvCorners g_courseNumberBannerRectsVsFr[5] = {
    { 0x0C00, 0x0C00, 0x1800, 0x1800 },
    { 0x0000, 0x1800, 0x0C00, 0x2400 },
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

FloatUvUvCorners g_courseNumberBannerRectsVsDe[5] = {
    { 0x3000, 0x0C00, 0x3C00, 0x1800 },
    { 0x0000, 0x1800, 0x0C00, 0x2400 },
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

FloatUvUvCorners g_courseNumberBannerRectsVsIt[5] = {
    { 0x2400, 0x0C00, 0x3000, 0x1800 },
    { 0x3000, 0x0C00, 0x3C00, 0x1800 },
    { 0x0000, 0x1800, 0x0C00, 0x2400 },
    { 0x1800, 0x0C00, 0x2400, 0x1800 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

UvRectList g_courseNumberBannerRectsVs[6] = {
    { g_courseNumberBannerRectsVsJp, 4 },
    { g_courseNumberBannerRectsVsEn, 5 },
    { g_courseNumberBannerRectsVsEs, 5 },
    { g_courseNumberBannerRectsVsFr, 5 },
    { g_courseNumberBannerRectsVsDe, 5 },
    { g_courseNumberBannerRectsVsIt, 5 },
};

FloatUvUvCorners g_nameBannerUvRects_00[5] = {
    { 0x1000, 0x2000, 0x2000, 0x3000 },
    { 0x2000, 0x2000, 0x3000, 0x3000 },
    { 0x3000, 0x2000, 0x4000, 0x3000 },
    { 0x0000, 0x3000, 0x1000, 0x4000 },
    { 0x1000, 0x3000, 0x2000, 0x4000 },
};

FloatUvUvCorners g_nameBannerUvRects_05[10] = {
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
};

FloatUvUvCorners g_nameBannerUvRects_15[10] = {
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x3000, 0x0C00, 0x3C00 },
};

FloatUvUvCorners g_nameBannerUvRects_01[5] = {
    { 0x1000, 0x2000, 0x2000, 0x3000 },
    { 0x2000, 0x2000, 0x3000, 0x3000 },
    { 0x3000, 0x2000, 0x4000, 0x3000 },
    { 0x0000, 0x3000, 0x1000, 0x4000 },
    { 0x1000, 0x3000, 0x2000, 0x4000 },
};

FloatUvUvCorners g_nameBannerUvRects_06[14] = {
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
};

FloatUvUvCorners g_nameBannerUvRects_11[15] = {
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
};

FloatUvUvCorners g_nameBannerUvRects_16[8] = {
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
};

FloatUvUvCorners g_nameBannerUvRects_21[14] = {
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x0000, 0x3000, 0x0C00, 0x3C00 },
    { 0x0C00, 0x3000, 0x1800, 0x3C00 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
};

FloatUvUvCorners g_nameBannerUvRects_26[15] = {
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x0000, 0x3000, 0x0C00, 0x3C00 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
};

FloatUvUvCorners g_nameBannerUvRects_03[6] = {
    { 0x1000, 0x2000, 0x2000, 0x3000 },
    { 0x2000, 0x2000, 0x3000, 0x3000 },
    { 0x3000, 0x2000, 0x4000, 0x3000 },
    { 0x0000, 0x3000, 0x1000, 0x4000 },
    { 0x1000, 0x3000, 0x2000, 0x4000 },
    { 0x2000, 0x3000, 0x3000, 0x4000 },
};

FloatUvUvCorners g_nameBannerUvRects_08[15] = {
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x0000, 0x3000, 0x0C00, 0x3C00 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x0C00, 0x3000, 0x1800, 0x3C00 },
    { 0x1800, 0x3000, 0x2400, 0x3C00 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
};

FloatUvUvCorners g_nameBannerUvRects_13[16] = {
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x0000, 0x3000, 0x0C00, 0x3C00 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x0C00, 0x3000, 0x1800, 0x3C00 },
    { 0x1800, 0x3000, 0x2400, 0x3C00 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
};

FloatUvUvCorners g_nameBannerUvRects_18[9] = {
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x0000, 0x3000, 0x0C00, 0x3C00 },
    { 0x0C00, 0x3000, 0x1800, 0x3C00 },
};

FloatUvUvCorners g_nameBannerUvRects_23[15] = {
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x0000, 0x3000, 0x0C00, 0x3C00 },
    { 0x0C00, 0x3000, 0x1800, 0x3C00 },
    { 0x1800, 0x3000, 0x2400, 0x3C00 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x2400, 0x3000, 0x3000, 0x3C00 },
    { 0x3000, 0x3000, 0x3C00, 0x3C00 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
};

FloatUvUvCorners g_nameBannerUvRects_28[19] = {
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x0000, 0x3000, 0x0C00, 0x3C00 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x0C00, 0x3000, 0x1800, 0x3C00 },
    { 0x0C00, 0x3000, 0x1800, 0x3C00 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
};

FloatUvUvCorners g_nameBannerUvRects_02[8] = {
    { 0x1000, 0x2000, 0x2000, 0x3000 },
    { 0x2000, 0x2000, 0x3000, 0x3000 },
    { 0x3000, 0x2000, 0x4000, 0x3000 },
    { 0x0000, 0x3000, 0x1000, 0x4000 },
    { 0x1000, 0x3000, 0x2000, 0x4000 },
    { 0x2000, 0x3000, 0x3000, 0x4000 },
    { 0x3000, 0x3000, 0x4000, 0x4000 },
    { 0x0000, 0x3000, 0x1000, 0x4000 },
};

FloatUvUvCorners g_nameBannerUvRects_07[14] = {
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x0000, 0x3000, 0x0C00, 0x3C00 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
};

FloatUvUvCorners g_nameBannerUvRects_12[15] = {
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x0000, 0x3000, 0x0C00, 0x3C00 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
};

FloatUvUvCorners g_nameBannerUvRects_17[8] = {
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
};

FloatUvUvCorners g_nameBannerUvRects_22[14] = {
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3100, 0x1800, 0x3D00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x0000, 0x3000, 0x0C00, 0x3C00 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x0C00, 0x3000, 0x1800, 0x3C00 },
    { 0x1800, 0x3000, 0x2400, 0x3C00 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
};

FloatUvUvCorners g_nameBannerUvRects_27[15] = {
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x0000, 0x3000, 0x0C00, 0x3C00 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
};

FloatUvUvCorners g_nameBannerUvRects_04[9] = {
    { 0x1000, 0x2000, 0x2000, 0x3000 },
    { 0x2000, 0x2000, 0x3000, 0x3000 },
    { 0x3000, 0x2000, 0x4000, 0x3000 },
    { 0x0000, 0x3000, 0x1000, 0x4000 },
    { 0x1000, 0x3000, 0x2000, 0x4000 },
    { 0x2000, 0x3000, 0x3000, 0x4000 },
    { 0x3000, 0x3000, 0x4000, 0x4000 },
    { 0x0000, 0x4000, 0x1000, 0x5000 },
    { 0x1000, 0x4000, 0x2000, 0x5000 },
};

FloatUvUvCorners g_nameBannerUvRects_09[9] = {
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
};

FloatUvUvCorners g_nameBannerUvRects_19[9] = {
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
};

FloatUvUvCorners g_nameBannerUvRects_29[8] = {
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
};

/* The runs DrawChampionOverlay's results state draws after the header,
 * by language and course group. */
UvRectList g_courseNumberDigitRects[6][5] = {
    {
        { g_nameBannerUvRects_00, 5 },
        { g_nameBannerUvRects_01, 5 },
        { g_nameBannerUvRects_02, 8 },
        { g_nameBannerUvRects_03, 6 },
        { g_nameBannerUvRects_04, 9 },
    },
    {
        { g_nameBannerUvRects_05, 10 },
        { g_nameBannerUvRects_06, 14 },
        { g_nameBannerUvRects_07, 14 },
        { g_nameBannerUvRects_08, 15 },
        { g_nameBannerUvRects_09, 9 },
    },
    {
        { g_nameBannerUvRects_05, 10 },
        { g_nameBannerUvRects_11, 15 },
        { g_nameBannerUvRects_12, 15 },
        { g_nameBannerUvRects_13, 16 },
        { g_nameBannerUvRects_09, 9 },
    },
    {
        { g_nameBannerUvRects_15, 10 },
        { g_nameBannerUvRects_16, 14 },
        { g_nameBannerUvRects_17, 8 },
        { g_nameBannerUvRects_18, 9 },
        { g_nameBannerUvRects_19, 9 },
    },
    {
        { g_nameBannerUvRects_15, 10 },
        { g_nameBannerUvRects_21, 14 },
        { g_nameBannerUvRects_22, 14 },
        { g_nameBannerUvRects_23, 15 },
        { g_nameBannerUvRects_19, 9 },
    },
    {
        { g_nameBannerUvRects_05, 10 },
        { g_nameBannerUvRects_26, 15 },
        { g_nameBannerUvRects_27, 15 },
        { g_nameBannerUvRects_28, 19 },
        { g_nameBannerUvRects_29, 8 },
    },
};

/* The same 30 rect tables as g_courseNumberDigitRects's runs, 5 per language x 6
 * languages, without their counts (those are g_nameBannerQuadCounts; read by
 * game/DrawScrollingNameBannerPair.c as [lang*5+idx]). Stays lbl_ until
 * DrawScaleRecordBanner (header-only, not decompiled) is landed - it is the one
 * function that consumes the pointed-to records. */
void *g_nameBannerUvRects[30] = {
    (void*)g_nameBannerUvRects_00,
    (void*)g_nameBannerUvRects_01,
    (void*)g_nameBannerUvRects_02,
    (void*)g_nameBannerUvRects_03,
    (void*)g_nameBannerUvRects_04,
    (void*)g_nameBannerUvRects_05,
    (void*)g_nameBannerUvRects_06,
    (void*)g_nameBannerUvRects_07,
    (void*)g_nameBannerUvRects_08,
    (void*)g_nameBannerUvRects_09,
    (void*)g_nameBannerUvRects_05,
    (void*)g_nameBannerUvRects_11,
    (void*)g_nameBannerUvRects_12,
    (void*)g_nameBannerUvRects_13,
    (void*)g_nameBannerUvRects_09,
    (void*)g_nameBannerUvRects_15,
    (void*)g_nameBannerUvRects_16,
    (void*)g_nameBannerUvRects_17,
    (void*)g_nameBannerUvRects_18,
    (void*)g_nameBannerUvRects_19,
    (void*)g_nameBannerUvRects_15,
    (void*)g_nameBannerUvRects_21,
    (void*)g_nameBannerUvRects_22,
    (void*)g_nameBannerUvRects_23,
    (void*)g_nameBannerUvRects_19,
    (void*)g_nameBannerUvRects_05,
    (void*)g_nameBannerUvRects_26,
    (void*)g_nameBannerUvRects_27,
    (void*)g_nameBannerUvRects_28,
    (void*)g_nameBannerUvRects_29,
};

/* [6 languages][5-byte row] byte table (the DrawScrollingNameBannerPair
 * `g_nameBannerQuadCounts[lang*5 + idx]` read) + 2 trailing pad bytes, kept 32 bytes so the
 * float table below stays u32-aligned. */
u8 g_nameBannerQuadCounts[32] = {
    0x05, 0x05, 0x08, 0x06, 0x09, 0x0a, 0x0e, 0x0e,
    0x0f, 0x09, 0x0a, 0x0f, 0x0f, 0x10, 0x09, 0x0a,
    0x0e, 0x08, 0x09, 0x09, 0x0a, 0x0e, 0x0e, 0x0f,
    0x09, 0x0a, 0x0f, 0x0f, 0x13, 0x08, 0x00, 0x00,
};

/* Six screen rects (position + UV corners), directly before g_levelBoxUvRects. */
FloatUvRect g_bonusCounterRects[6] = {
    { 267.0f, 76.0f, 399.0f, 130.0f, 0x0000, 0x0000, 0x2100, 0x3600 },
    { 389.0f, 78.0f, 437.0f, 132.0f, 0x0000, 0x0000, 0x1000, 0x1492 },
    { 261.0f, 133.0f, 309.0f, 187.0f, 0x0000, 0x0000, 0x1000, 0x1492 },
    { 298.0f, 133.0f, 346.0f, 187.0f, 0x0000, 0x0000, 0x1000, 0x1492 },
    { 343.0f, 133.0f, 391.0f, 187.0f, 0x0000, 0x0000, 0x1000, 0x1492 },
    { 388.0f, 133.0f, 436.0f, 187.0f, 0x0000, 0x0000, 0x1000, 0x1492 },
};

FloatUvRect g_levelBoxUvRects[2] = {
    { 191.0f, 219.0f, 447.0f, 259.0f, {  0x0000, 0x1800, 0x4000, 0x2C00 } },
    { 191.0f, 159.0f, 447.0f, 199.0f, {  0x0000, 0x2C00, 0x4000, 0x4000 } },
};

/* The nine pieces of the icon DrawChampionOverlay draws at (522, 185): five
 * always, the last four blinking. */
FloatUvRect g_championBlinkRects[9] = {
    { 23.0f, 23.0f, 87.0f, 87.0f, {  0x0000, 0x0000, 0x2000, 0x2000 } },
    { 31.0f, 0.0f, 79.0f, 24.0f, {  0x1800, 0x2000, 0x3000, 0x2C00 } },
    { 31.0f, 86.0f, 79.0f, 110.0f, {  0x1800, 0x2C00, 0x3000, 0x3800 } },
    { 0.0f, 31.0f, 24.0f, 79.0f, {  0x0000, 0x2000, 0x0C00, 0x3800 } },
    { 86.0f, 31.0f, 110.0f, 79.0f, {  0x0C00, 0x2000, 0x1800, 0x3800 } },
    { 39.0f, 0.0f, 71.0f, 24.0f, {  0x2000, 0x0000, 0x3000, 0x0C00 } },
    { 39.0f, 86.0f, 71.0f, 110.0f, {  0x3000, 0x0000, 0x4000, 0x0C00 } },
    { 0.0f, 39.0f, 24.0f, 71.0f, {  0x2000, 0x0C00, 0x2C00, 0x1C00 } },
    { 86.0f, 39.0f, 110.0f, 71.0f, {  0x2C00, 0x0C00, 0x3800, 0x1C00 } },
};

u32 g_playerRingColors[8] = {
    0x00000000, 0x4373ff00, 0x00dcff00, 0x64ff6400, 0xffff6400, 0xffbe0000,
    0xff7c6e00, 0xaa78b400,
};


u32 gap_05_8016644C_data[1] = {
    0x00000000,
};

Vec g_unitAxes[3] = {
    { 1.0f, 0.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f },
    { 0.0f, 0.0f, 1.0f },
};

#pragma explicit_zero_data on
u32 g_championDrawUnusedWord = 0;
#pragma explicit_zero_data reset

static inline void DrawColorRing(u32 *packed, f32 phase, f32 centreY, f32 depth) {
    FloatUvRect rect;
    s16 *uv = (s16 *) g_ringUvRows;
    f32 half;

    if (phase < 0.75f) {
        ((u8 *) packed)[3] = 0xFF;
    } else {
        ((u8 *) packed)[3] = (s32) (255.0f * (4.0f * (1.0f - phase)));
    }
    half = 48.0f * phase;
    rect.x0 = 55.0f - half;
    rect.y0 = centreY - half;
    rect.x1 = 55.0f + half;
    rect.y1 = centreY + half;
    rect.uv.corners.u0 = uv[4];
    rect.uv.corners.v0 = uv[5];
    rect.uv.corners.u1 = uv[10];
    rect.uv.corners.v1 = uv[11];
    DrawColoredFloatUvRectQuad(&rect, *packed, depth);
}

/**
 * @note Address: 0x8000D4C4
 * @note Size: 0x4C4
 *
 * Draws three rings, a third of a cycle (`time` over three seconds) apart,
 * each growing and fading as DrawColorRing says, on the left of the screen at
 * a height that rises with `fade` below 1. The ring colour is entry `slot`
 * of the player colour table; slot 0 is the rainbow instead, blending
 * between the table's entries 1-7 as `time` runs through them (seven in
 * seven seconds).
 *
 * NonMatching: retail copies the four texture coordinates before the alpha test and the colour blend is scheduled differently.
 */
void DrawPlayerColorRings(void *ctx, s32 slot, f32 time, f32 depth, f32 fade) {
    u32 packed = g_playerRingColors[slot];
    f32 phaseTime;
    f32 centreY;
    f32 phase;

    if (slot == 0) {
        s32 index;
        f32 frac = SplitFloatToInt(&index, Fmodf(time, 7.0f));
        u32 from = g_playerRingColors[1 + index];
        u32 to;
        u8 *a;
        u8 *b;
        u8 *out;

        index = index + 1;
        if (index >= 7) {
            index = 0;
        }
        to = g_playerRingColors[1 + index];
        a = (u8 *) &from;
        b = (u8 *) &to;
        out = (u8 *) &packed;
        out[0] = (s32) (frac * b[0] + (1.0f - frac) * a[0]);
        out[1] = (s32) (frac * b[1] + (1.0f - frac) * a[1]);
        out[2] = (s32) (frac * b[2] + (1.0f - frac) * a[2]);
    }
    BindTextTexture(-1);
    SetTexObjByIndex(0, GetTaskManagerSlotId(0));
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 1);
    SetChannelParams(0, 9, 0, 1);
    SetChannelParams(2, 9, 0, 1);
    DisableTexCoordGen(0, 0, 4, 0x3C);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
    ClearVtxDesc(GX_VTXFMT0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
    FlushChannelState();

    phaseTime = Fmodf(time, 3.0f);
    if (fade < 1.0f) {
        centreY = 100.0f * (1.0f - fade) + 418.0f;
    } else {
        centreY = 418.0f;
    }
    phase = phaseTime / 3.0f;
    DrawColorRing(&packed, phase, centreY, depth);
    phaseTime = phaseTime + 1.0f;
    if (phaseTime >= 3.0f) {
        phaseTime -= 3.0f;
    }
    phase = phaseTime / 3.0f;
    DrawColorRing(&packed, phase, centreY, depth);
    phaseTime = phaseTime + 1.0f;
    if (phaseTime >= 3.0f) {
        phaseTime -= 3.0f;
    }
    phase = phaseTime / 3.0f;
    DrawColorRing(&packed, phase, centreY, depth);
}

/**
 * @note Address: 0x8000D988
 * @note Size: 0xE4
 *
 * Real params are `s32 a, s32 b` (not `u8 a, s8 b`): retail's `b < 0`
 * check reads the raw incoming register with no `extsb`, and its
 * `GetLanguage()` call has no `clrlwi` before it - both narrower types
 * inserted spurious truncations. Called once per frame from
 * `UpdateLevelState` as `DrawFormattedLevelMessage(ctx[
 * 0x861B], (s8) ctx[0x861A])`. A no-op unless `b >= 0`. Formats a
 * message string via `sprintf` using the current language's format
 * string (`g_levelMessageFormats[lang*3+0]`) and `g_playerNumberStrings[b]`, draws it,
 * then draws the current language's fixed line-1/line-2 text
 * (`g_levelMessageFormats[lang*3+1]`/`[lang*3+2]`) - the line-2 draw is skipped
 * when that language's own line-2 string is empty (first byte 0). The
 * 2nd `DrawText` arg (`0xF2F264FF`, an integer packed-color value, same
 * at all 3 call sites) is loaded into a GPR, not an FPU register -
 * confirmed via disasm that `DrawText`'s real signature has a plain
 * `s32 colorArg` 2nd parameter, not a float.
 */
void DrawFormattedLevelMessage(s32 a, s32 b) {
    char buf[0x100];
    s32 lang;

    if (b < 0) {
        return;
    }

    lang = GetLanguage();
    BindTextRenderState();

    sprintf(buf, g_levelMessageFormats[lang * 3 + 0], g_playerNumberStrings[b]);
    DrawText(buf, 0xF2F264FF, 1.0f, 320.0f, 140.0f);
    DrawText(g_levelMessageFormats[lang * 3 + 1], 0xF2F264FF, 1.0f, 320.0f, 160.0f);
    if (g_levelMessageFormats[lang * 3 + 2][0] != 0) {
        DrawText(g_levelMessageFormats[lang * 3 + 2], 0xF2F264FF, 1.0f, 320.0f, 180.0f);
    }
}

/**
 * @note Address: 0x8000DA6C
 * @note Size: 0xB4
 * @note Match: 100% (fuzzy)
 *
 * Every caller passes `b` (the level states a byte of their context, the
 * world hub -1), but it is never read.
 * Lazily kicks a resource load (`GetResourceSlot(8)` -> `LoadTextureCacheEntry`) the
 * first time `IsResourceSlotLoaded(8)` reports not-yet-loaded, then always sets
 * up a fixed TEV/texture render state and draws the `a`'th
 * `g_levelBoxUvRects` rect via `DrawFloatUvRectQuad`.
 *
 * `BindTextTexture`'s argument is `GetResourceSlotBinding(8)`'s
 * OWN return value (real retail never sets up a fresh `r3` between the
 * 2 calls, letting the first call's return value fall straight through
 * as the second's argument) - not 2 independent calls, confirmed via
 * disasm.
 */
void DrawIndexedLevelBox(u32 a, s8 b) {
    if (IsResourceSlotLoaded(8) == 0) {
        LoadTextureCacheEntry(GetResourceSlot(8), 1, 0x430);
    }

    BindTextTexture(GetResourceSlotBinding(8));
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();

    DrawFloatUvRectQuad(&g_levelBoxUvRects[a], 1.0f);
}

/* Binds `texture` for the next UI quad: alpha blended, the texture's color
 * and alpha taken as they are. */
static inline void BindBlendedUiTexture(s32 texture) {
    BindTextTexture(texture);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 4);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_APREV, 1);
    SetChannelParams(0, 8, 1);
    SetChannelParams(2, 8, 1);
    FlushChannelState();
}

/* Sets the corners of the atlas cell for digit `d`: the digits 1-4 and 5-8
 * are two rows of four cells, 9 and 0 start a third. */
static inline void SetDigitUv(FloatUvUvCorners *uv, s32 d) {
    if (d > 0 && d < 5) {
        s32 column = d - 1;

        uv->v0 = 0;
        uv->v1 = 0x1492;
        uv->u0 = DIGIT_CELL_U0(column);
        uv->u1 = DIGIT_CELL_U1(column);
    } else if (d > 0 && d < 9) {
        s32 column = d - 5;

        uv->v0 = 0x1492;
        uv->v1 = 0x2924;
        uv->u0 = DIGIT_CELL_U0(column);
        uv->u1 = DIGIT_CELL_U1(column);
    } else {
        s32 column = 0x40 & -((d == 0) & 1);

        uv->v0 = 0x2924;
        uv->v1 = 0x3DB6;
        uv->u0 = (s16) ((s32) (column << 0xE) / 256);
        uv->u1 = (s16) ((s32) ((column + 0x40) << 0xE) / 256);
    }
}

/**
 * @note Address: 0x8000DB20
 * @note Size: 0x66C
 * @note Match: 94.63% (fuzzy)
 *
 * The champion overlay's draw for state 6, the start of a turn (the state
 * SetupLevelStateTurn enters): a banner with the active player's portrait,
 * faded in and out by `ctx->0x8604` (up to 1 over its first second, back
 * down over the last one after 4), a number row that is the player's
 * `rec->0` turn count for turns below 8 (drawn as an atlas cell), and the
 * decimal digits of `ctx->0x2CC` (the bonus that counts down by 100 each
 * turn), least significant first, right to left.
 *
 * NonMatching: register allocation and scheduling in the digit cells (retail turns the layout base register itself into the digit-rect cursor).
 */
void DrawChampionTurnIntro(void *ctx_, void *rec_) {
    u8 *ctx = (u8 *) ctx_;
    u8 *rec = (u8 *) rec_;
    f32 fade = 1.0f;
    f32 phase = *(f32 *) (ctx + 0x8604);
    u32 color;
    FloatUvRect rect;
    FloatUvRect *src;
    s32 bonus;
    FloatUvRect *digitRect;

    if (phase < fade) {
        fade = phase;
    } else if (phase > 4.0f) {
        fade = 5.0f - phase;
    }
    color = (u8) (s32) (255.0f * fade) | 0xFFFFFF00;

    BindTextTexture(*(s32 *) (ctx + 0x4A8));
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 4);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_APREV, 1);
    SetChannelParams(0, 8, 1);
    SetChannelParams(2, 8, 1);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
    FlushChannelState();
    src = &g_characterIconRects[*(u16 *) (*(u8 **) (*(u8 **) (rec + 4) + 0x74) + 0x78)];
    rect = *src;
    rect.x0 = 183.0f;
    rect.y0 = 58.0f;
    rect.x1 = 267.0f;
    rect.y1 = 130.0f;
    DrawColoredFloatUvRectQuad(&rect, color, 1.0f);

    BindBlendedUiTexture(*(s32 *) (ctx + 0x49C));
    src = &g_hudRects[13];
    rect = *src;
    rect.x0 = 188.0f;
    rect.y0 = 122.0f;
    rect.x1 = 268.0f;
    rect.y1 = 194.0f;
    DrawColoredFloatUvRectQuad(&rect, color, 1.0f);

    if (rec[0] < 8) {
        BindBlendedUiTexture(*(s32 *) (ctx + 0x4CC));
        DrawColoredFloatUvRectQuad(&g_bonusCounterRects[0], color, 1.0f);
        BindBlendedUiTexture(*(s32 *) (ctx + 0x4B4));
        rect = g_bonusCounterRects[1];
        {
            u8 turn = rec[0];

            if (turn < 4) {
                rect.uv.corners.v0 = 0;
                rect.uv.corners.v1 = 0x1492;
                rect.uv.corners.u0 = DIGIT_CELL_U0(turn);
                rect.uv.corners.u1 = DIGIT_CELL_U1(turn);
            } else {
                s32 column = turn - 4;

                rect.uv.corners.v0 = 0x1492;
                rect.uv.corners.v1 = 0x2924;
                rect.uv.corners.u0 = DIGIT_CELL_U0(column);
                rect.uv.corners.u1 = DIGIT_CELL_U1(column);
            }
        }
        DrawColoredFloatUvRectQuad(&rect, color, 1.0f);
    } else {
        BindBlendedUiTexture(*(s32 *) (ctx + 0x4B4));
    }

    bonus = *(u16 *) (ctx + 0x2CC);
    digitRect = &g_bonusCounterRects[6];
    do {
        digitRect--;
        rect = *digitRect;
        SetDigitUv(&rect.uv.corners, bonus % 10);
        DrawColoredFloatUvRectQuad(&rect, color, 1.0f);
        bonus /= 10;
    } while (bonus > 0);
}

/**
 * @note Address: 0x8000E18C
 * @note Size: 0x218
 * @note Match: 100% (TRUE)
 *
 * Draws the quads of the ScaleRecord at ctx+0x85F4 (its animated corners
 * from EvaluateScaleRecordCorners) in two runs with `texture` bound: the
 * first `countA` quads take their UVs from `uvA` and the next `countB` from
 * `uvB`, all at depth `depth`.
 */
void DrawScaleRecordQuadRuns(void *ctx, s32 texture, FloatUvUvCorners *uvA, s32 countA, FloatUvUvCorners *uvB, s32 countB, f32 depth) {
    f32 corners[50][8];
    f32 *quad;
    s32 i;

    EvaluateScaleRecordCorners(*(ScaleRecord **) ((u8 *) ctx + 0x85F4), corners[0]);
    BindTextTexture(texture);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();
    GXBegin(GX_QUADS, GX_VTXFMT0, (countA + countB) * 4);
    quad = corners[0];
    for (i = 0; i < countA; i++) {
        GXPosition3f32(quad[0], quad[1], depth);
        GXTexCoord2s16(uvA->u0, uvA->v0);
        GXPosition3f32(quad[2], quad[3], depth);
        GXTexCoord2s16(uvA->u1, uvA->v0);
        GXPosition3f32(quad[4], quad[5], depth);
        GXTexCoord2s16(uvA->u1, uvA->v1);
        GXPosition3f32(quad[6], quad[7], depth);
        GXTexCoord2s16(uvA->u0, uvA->v1);
        quad += 8;
        uvA++;
    }
    for (i = 0; i < countB; i++) {
        GXPosition3f32(quad[0], quad[1], depth);
        GXTexCoord2s16(uvB->u0, uvB->v0);
        GXPosition3f32(quad[2], quad[3], depth);
        GXTexCoord2s16(uvB->u1, uvB->v0);
        GXPosition3f32(quad[4], quad[5], depth);
        GXTexCoord2s16(uvB->u1, uvB->v1);
        GXPosition3f32(quad[6], quad[7], depth);
        GXTexCoord2s16(uvB->u0, uvB->v1);
        quad += 8;
        uvB++;
    }
    GXEnd();
}

/* Texture coordinate of texel column `px` of a 256-texel-wide atlas, in the
 * 14-bit fixed point of FloatUvUvCorners. */
#define ATLAS_U(px) ((s16) ((s32) ((px) * 16384) / 256))

/* The model table row a SpawnSceneModel actor was spawned from: the
 * character for a player's parts[0], the frog preset for its frog. */
static inline u16 GetModelKind(Actor *actor) {
    return ((RenderSlotExtraData *) actor->extraData)->modelKind;
}

/* Binds the level's HUD texture `index`. */
static inline void BindLevelTexture(LevelData *level, s32 index) {
    BindTextTexture(level->textures[index].boundIndex);
}

/* Draws rects[index], or while the shot HUD slides in or out (`slide` below
 * 1) a copy of it dropped by up to 100 pixels. Retail indexes the rect in
 * each branch, so the index is passed in rather than a pointer. */
static inline void DrawSlidingRect(FloatUvRect *rects, s32 index, f32 slide) {
    if (slide == 1.0f) {
        DrawFloatUvRectQuad(&rects[index], 1.0f);
    } else {
        FloatUvRect rect = rects[index];
        f32 drop = 100.0f * (1.0f - slide);

        rect.y0 += drop;
        rect.y1 += drop;
        DrawFloatUvRectQuad(&rect, 1.0f);
    }
}

/* Moves `rect`'s texture coordinates `du` along its atlas row. */
static inline void ShiftRectU(FloatUvRect *rect, s16 du) {
    rect->uv.corners.u0 += du;
    rect->uv.corners.u1 += du;
}

/* Draws `src` showing the atlas cell `du` along from its own (a digit). */
static inline void DrawShiftedRect(FloatUvRect *src, s16 du) {
    FloatUvRect rect = *src;

    ShiftRectU(&rect, du);
    DrawFloatUvRectQuad(&rect, 1.0f);
}

/* Draws `digit` of a player's score: `src` moved down to the player's row
 * and `dx` along it. */
static inline void DrawScoreDigit(FloatUvRect *src, s32 digit, f32 rowY, f32 dx) {
    FloatUvRect rect = *src;

    rect.y0 += rowY;
    rect.y1 += rowY;
    ShiftRectU(&rect, ATLAS_U(digit * 16));
    rect.x0 += dx;
    rect.x1 += dx;
    DrawFloatUvRectQuad(&rect, 1.0f);
}

/* Draws a copy of `icon` shifted down by yShift and scaled about its own
 * centre by `scale`, tinted grey by the same factor (0.8 gives the dim
 * default 0xCCCCCCFF). */
static inline void DrawScaledColoredQuad(FloatUvRect *icon, f32 yShift, f32 scale) {
    FloatUvRect rect = *icon;
    f32 cx, cy, hx, hy;
    s32 grey;

    rect.y0 += yShift;
    rect.y1 += yShift;
    hy = 0.5f * (rect.y1 - rect.y0) * scale;
    hx = 0.5f * (rect.x1 - rect.x0) * scale;
    cy = 0.5f * (rect.y0 + rect.y1);
    cx = 0.5f * (rect.x0 + rect.x1);
    grey = (s32) (255.0f * scale);
    rect.y0 = cy - hy;
    rect.x0 = cx - hx;
    rect.x1 = cx + hx;
    rect.y1 = cy + hy;
    DrawColoredFloatUvRectQuad(&rect, (grey << 24) | ((grey & 0xFF) << 16) | ((grey & 0xFF) << 8) | 0xFF, 1.0f);
}

/**
 * @note Address: 0x8000E3A4
 * @note Size: 0x1B5C
 * @note Match: 94.98% (fuzzy)
 *
 * The Champion HUD, drawn every frame by the level states. Outside level
 * phases 8 and 10 it draws:
 *  - while the shot HUD is up (flags bit 31, sliding in with hudSlide): the
 *    shot meter's frame, its power fill (464 pixels at full power) and the
 *    cursor riding on it, then the panel behind the readouts and, with
 *    flags bit 30, the aim's distance to the target as xx.x; all of these
 *    drop off the bottom of the screen as the HUD slides away;
 *  - the active player's distance to the target as xxx.x;
 *  - the count of field2F4 (twice its whole part, at least 1 once it
 *    reaches 0.1) while below 10;
 *  - every player's score, two rows apart for two players;
 *  - outside Stroke Play, the active player's turn count (PlayerState
 *    field00, one cell each up to 6), the mode label (Champion's when
 *    playMode is 1) and the hole;
 *  - the character icons, one row per player, the highlightUp player's
 *    pulsing larger and the highlightDown player's smaller;
 *  - while the HUD is up, the player colour rings and the frog's portrait
 *    inside them;
 *  - with flags bit 26, the icon at (522, 185), its last four pieces
 *    blinking twice a second.
 * Then, by field778: the turn intro (6), one of the scaled banners (1-4),
 * or (10) the results banner for the course group, its last cell set to
 * the current hole.
 *
 * Every slid draw and score digit is at depth 1, and the power fill widens
 * only its u1 texture coordinate (the first cut passed the slide offset or
 * the digit's x as the depth, and stored the fill's whole second UV word,
 * clobbering v1).
 *
 * NonMatching: register numbering in the score loops and the banner cases,
 * scheduling in the scaled icon quads, and the frog texture's offset is
 * added to the level pointer instead of indexed (lwzx).
 */
void DrawChampionOverlay(LevelData *level) {
    PlayerState *player = &level->playerStates[level->activePlayer];
    FloatUvRect rect;
    f32 slide;
    f32 value;
    f32 fraction;
    s32 number;
    s32 i;
    s32 place;

    if (level->subState != 10 && level->subState != 8) {
        if (level->flags & 0x80000000) {
            slide = SinPoly(PI_F * level->shot.hudSlide * 0.5f);
        } else if (level->flags & 0x200) {
            slide = SinPoly(PI_F * level->field8610 * 0.5f);
        } else {
            slide = 0.0f;
        }

        if ((level->flags & 0x80000000) && slide > 0.0f) {
            BindLevelTexture(level, 0);
            SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
            ClearVtxDesc(GX_VTXFMT0);
            SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
            SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
            FlushChannelState();
            DrawSlidingRect(g_shotMeterRects, 0, slide);
            if (level->shot.power > 0.0f) {
                rect = g_shotMeterRects[1];
                rect.x1 = 464.0f * level->shot.power + rect.x0;
                rect.uv.corners.u1 = 16384.0f * (464.0f * level->shot.power) / 512.0f + rect.uv.corners.u0;
                DrawSlidingRect(&rect, 0, slide);
            }
            {
                f32 cursorX;

                rect = g_shotMeterRects[2];
                cursorX = 446.0f * level->shot.power;
                rect.x0 += cursorX;
                rect.x1 += cursorX;
                DrawSlidingRect(&rect, 0, slide);
            }

            BindLevelTexture(level, 1);
            FlushChannelState();
            DrawSlidingRect(g_hudRects, 0, slide);
            if (level->flags & 0x40000000) {
                value = 0.05f + level->aimDistance;
                if (value >= 100.0f) {
                    value = 99.99f;
                }
                fraction = SplitFloatToInt(&number, value);
                if (number >= 10) {
                    rect = g_hudRects[16];
                    ShiftRectU(&rect, ATLAS_U(number / 10 * 16));
                    DrawSlidingRect(&rect, 0, slide);
                    number %= 10;
                }
                rect = g_hudRects[17];
                ShiftRectU(&rect, ATLAS_U(number * 16));
                DrawSlidingRect(&rect, 0, slide);
                number = (s32) (10.0f * fraction);
                rect = g_hudRects[19];
                ShiftRectU(&rect, ATLAS_U(number * 16));
                DrawSlidingRect(&rect, 0, slide);
                DrawSlidingRect(g_hudRects, 18, slide);
            }
        } else {
            BindLevelTexture(level, 1);
            SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
            ClearVtxDesc(GX_VTXFMT0);
            SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
            SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
            FlushChannelState();
        }

        /* The target distance: its label, unit and point, then the digits,
         * the tens shown whenever the hundreds are (retail has the one tens
         * block, jumped into after the hundreds). */
        DrawFloatUvRectQuad(&g_hudRects[6], 1.0f);
        DrawFloatUvRectQuad(&g_hudRects[12], 1.0f);
        DrawFloatUvRectQuad(&g_hudRects[11], 1.0f);
        value = 0.05f + player->targetDistance;
        if (value >= 1000.0f) {
            value = 999.99f;
        }
        fraction = SplitFloatToInt(&number, value);
        if (number >= 100) {
            DrawShiftedRect(&g_hudRects[7], ATLAS_U(number / 100 * 16));
            number %= 100;
            goto tens;
        }
        if (number >= 10) {
        tens:
            DrawShiftedRect(&g_hudRects[8], ATLAS_U(number / 10 * 16));
            number %= 10;
        }
        DrawShiftedRect(&g_hudRects[9], ATLAS_U(number * 16));
        number = (s32) (10.0f * fraction);
        DrawShiftedRect(&g_hudRects[10], ATLAS_U(number * 16));
        DrawFloatUvRectQuad(&g_hudRects[15], 1.0f);

        if (level->windSpeed < 0.1f) {
            number = 0;
        } else {
            number = (s32) level->windSpeed * 2;
            if (number == 0) {
                number = 1;
            }
        }
        if (number < 10) {
            DrawShiftedRect(&g_hudRects[14], ATLAS_U(number * 24));
        }

        /* The scores, least significant digit first, right to left. */
        if (level->playerCount == 2) {
            for (i = 0; i < 2; i++) {
                f32 rowY = i * 88;

                place = 0;
                number = level->playerStates[i].score;
                do {
                    DrawScoreDigit(&g_hudRects[21], number % 10, rowY, 11.0f * (5 - place));
                    place++;
                    number /= 10;
                } while (number > 0);
            }
        } else {
            for (i = 0; i < level->playerCount; i++) {
                f32 rowY = i * 48;

                place = 0;
                number = level->playerStates[i].score;
                do {
                    DrawScoreDigit(&g_hudRects[20], number % 10, rowY, 10.0f * (5 - place));
                    place++;
                    number /= 10;
                } while (number > 0);
            }
        }

        SetRenderOption(RENDER_OPTION_Z_COMP_LOC, 1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
        FlushChannelState();
        if (g_gameStateIndex != GAME_STATE_STROKE_PLAY) {
            DrawFloatUvRectQuad(&g_hudRects[13], 1.0f);
            if (player->field00 + 1 < 8) {
                DrawFloatUvRectQuad(&g_hudRects[27 + player->field00], 1.0f);
            } else {
                DrawFloatUvRectQuad(&g_hudRects[22], 1.0f);
            }
            DrawFloatUvRectQuad(&g_hudRects[1], 1.0f);
            if (level->playMode == 1) {
                DrawFloatUvRectQuad(&g_hudRects[2], 1.0f);
            } else {
                DrawFloatUvRectQuad(&g_hudRects[3], 1.0f);
            }
            DrawFloatUvRectQuad(&g_hudRects[23 + g_currentSaveSlot->courseHole], 1.0f);
        }
        if ((level->flags & 0x80000200) && slide > 0.0f) {
            DrawPlayerColorRings(level, level->playerStates[level->activePlayer].preset.unk27, g_scene->elapsedTime, 1.1f, slide);
        }

        BindLevelTexture(level, 2);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        FlushChannelState();
        if (level->playerCount == 2) {
            for (i = 0; i < 2; i++) {
                FloatUvRect icon = g_characterIconRects[GetModelKind(level->playerStates[i].parts[0])];
                f32 yShift = 88.0f * i;

                icon.x0 += 12.0f;
                icon.x1 += 12.0f;
                if (i == level->shot.player) {
                    DrawScaledColoredQuad(&icon, yShift, 0.2f * level->shot.swapTime + 0.8f);
                } else if (i == level->shot.previousPlayer) {
                    DrawScaledColoredQuad(&icon, yShift, 1.0f - 0.2f * level->shot.swapTime);
                } else {
                    DrawScaledColoredQuad(&icon, yShift, 0.8f);
                }
            }
        } else {
            for (i = 0; i < level->playerCount; i++) {
                FloatUvRect *icon = &g_characterIconRects[GetModelKind(level->playerStates[i].parts[0])];
                f32 yShift = 48.0f * i;

                if (i == level->shot.player) {
                    DrawScaledColoredQuad(icon, yShift, 0.2f * level->shot.swapTime + 0.8f);
                } else if (i == level->shot.previousPlayer) {
                    DrawScaledColoredQuad(icon, yShift, 1.0f - 0.2f * level->shot.swapTime);
                } else {
                    DrawScaledColoredQuad(icon, yShift, 0.8f);
                }
            }
        }

        if ((level->flags & 0x80000200) && slide > 0.0f) {
            u8 cell;

            BindLevelTexture(level, GetModelKind(level->playerStates[level->activePlayer].frog) + 13);
            SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
            SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
            SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
            ClearVtxDesc(GX_VTXFMT0);
            SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
            SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
            FlushChannelState();
            cell = level->playerStates[level->activePlayer].preset.unk27;
            DrawSlidingRect(g_frogPortraitRects, cell, slide);
        }

        if (level->flags & 0x04000000) {
            s32 blink = (s32) (2.0f * g_scene->elapsedTime);

            BindLevelTexture(level, 11);
            SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
            SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
            SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
            SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 2);
            SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 2);
            ClearVtxDesc(GX_VTXFMT0);
            SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
            SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
            FlushChannelState();
            DrawFloatUvRectQuadOffsetXY(&g_championBlinkRects[0], 1.0f, 522.0f, 185.0f);
            DrawFloatUvRectQuadOffsetXY(&g_championBlinkRects[1], 1.0f, 522.0f, 185.0f);
            DrawFloatUvRectQuadOffsetXY(&g_championBlinkRects[2], 1.0f, 522.0f, 185.0f);
            DrawFloatUvRectQuadOffsetXY(&g_championBlinkRects[3], 1.0f, 522.0f, 185.0f);
            DrawFloatUvRectQuadOffsetXY(&g_championBlinkRects[4], 1.0f, 522.0f, 185.0f);
            if (blink & 1) {
                DrawFloatUvRectQuadOffsetXY(&g_championBlinkRects[5], 1.0f, 522.0f, 185.0f);
                DrawFloatUvRectQuadOffsetXY(&g_championBlinkRects[6], 1.0f, 522.0f, 185.0f);
                DrawFloatUvRectQuadOffsetXY(&g_championBlinkRects[7], 1.0f, 522.0f, 185.0f);
                DrawFloatUvRectQuadOffsetXY(&g_championBlinkRects[8], 1.0f, 522.0f, 185.0f);
            }
        }
    }

    switch (level->field778) {
    case 6:
        DrawChampionTurnIntro(level, player);
        break;
    case 1:
        if (GetScaleRecordType(level->scaleRecord) != 1) {
            SetScaleRecordType(level->scaleRecord, 1, 0);
        }
        DrawScaleRecordBanner(level->scaleRecord, &level->textures[6], g_textBanner1Rects[GetLanguage()].rects, g_textBanner1Rects[GetLanguage()].count, 1.0f);
        break;
    case 3:
        if (GetScaleRecordType(level->scaleRecord) != 3) {
            SetScaleRecordType(level->scaleRecord, 3, 0);
        }
        DrawScaleRecordBanner(level->scaleRecord, &level->textures[8], g_textBanner3Rects[GetLanguage()].rects, g_textBanner3Rects[GetLanguage()].count, 1.0f);
        break;
    case 2:
        if (GetScaleRecordType(level->scaleRecord) != 2) {
            SetScaleRecordType(level->scaleRecord, 2, 0);
        }
        DrawScaleRecordBanner(level->scaleRecord, &level->textures[6], g_textBanner2Rects[GetLanguage()].rects, g_textBanner2Rects[GetLanguage()].count, 1.0f);
        break;
    case 4:
        DrawScaleRecordBanner(level->scaleRecord, &level->textures[7], g_textBanner4Rects[GetLanguage()].rects, g_textBanner4Rects[GetLanguage()].count, 1.0f);
        break;
    case 10: {
        s32 lang = GetLanguage();
        s32 texture = level->textures[28].boundIndex;

        if (level->courseIndex == 29) {
            number = 0;
        } else {
            number = (level->courseIndex - 8) / 4;
        }
        if (number + 10 != GetScaleRecordType(level->scaleRecord)) {
            UvRectList *list;

            SetScaleRecordType(level->scaleRecord, number + 10, level->playMode == 1);
            if (level->playMode == 1) {
                list = &g_courseNumberBannerRects[GetLanguage()];
            } else {
                list = &g_courseNumberBannerRectsVs[GetLanguage()];
            }
            list->rects[list->count - 1].u0 = ATLAS_U(g_currentSaveSlot->courseHole * 48);
            list->rects[list->count - 1].u1 = ATLAS_U(g_currentSaveSlot->courseHole * 48 + 48);
        }
        DrawScaleRecordQuadRuns(level, texture,
                                level->playMode == 1 ? g_courseNumberBannerRects[lang].rects : g_courseNumberBannerRectsVs[lang].rects,
                                level->playMode == 1 ? g_courseNumberBannerRects[lang].count : g_courseNumberBannerRectsVs[lang].count,
                                g_courseNumberDigitRects[lang][number].rects, g_courseNumberDigitRects[lang][number].count, 1.0f);
        break;
    }
    }
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
}

/**
 * @note Address: 0x8000FF00
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Slides the shot HUD in (`show` nonzero) or out.
 */
void SlideShotHud(ShotMeter *meter, s32 show) {
    if (show != 0) {
        meter->mode = SHOT_METER_SLIDE_IN;
        return;
    }
    meter->mode = SHOT_METER_SLIDE_OUT;
}

/**
 * @note Address: 0x8000FF20
 * @note Size: 0x210
 * @note Match: 100.00% (fuzzy)
 *
 * Steps the shot meter by `dt`: while charging, bounces the power between
 * 0 and 1 at fillRate (wavering on pending event 4 or flags bit 21, slower
 * on event 8); while sliding, moves hudSlide to 1 or 0 at two per second
 * and then turns the mode off. swapTime runs up to 1 at four per second
 * and restarts whenever the level's active player changes, remembering
 * the last one.
 */
void UpdateShotMeter(ShotMeter *meter, f32 dt) {
    u8 mode = meter->mode;

    switch (mode) {
    case SHOT_METER_CHARGING: {
        f32 rate = meter->fillRate;
        u32 flags = g_levelData->flags;
        s32 pendingId = (flags & 0x08000000) ? -1 : g_levelData->pendingEvent;

        if (pendingId == 4 || (flags & 0x00200000)) {
            rate = (0.8f * rate)
                + (rate * SampleJitteredSmoothWave(g_scene->elapsedTime, 0.0f, 0.8f, 0.75f));
        } else if (pendingId == 8) {
            rate *= 0.4f;
        }

        if ((s8) meter->rising != 0) {
            meter->power += rate;
            if (meter->power >= 1.0f) {
                meter->power = 1.0f;
                meter->rising = 0;
            }
        } else {
            meter->power -= rate;
            if (meter->power <= 0.0f) {
                meter->power = 0.0f;
                meter->rising = 1;
            }
        }
        break;
    }
    case SHOT_METER_SLIDE_IN:
        meter->hudSlide += 2.0f * dt;
        if (meter->hudSlide >= 1.0f) {
            meter->hudSlide = 1.0f;
            meter->mode = SHOT_METER_OFF;
        }
        break;
    case SHOT_METER_SLIDE_OUT:
        meter->hudSlide -= 2.0f * dt;
        if (meter->hudSlide <= 0.0f) {
            meter->hudSlide = 0.0f;
            meter->mode = SHOT_METER_OFF;
        }
        break;
    case SHOT_METER_LOCKED:
    case SHOT_METER_OFF:
    default:
        break;
    }

    if (meter->swapTime < 1.0f) {
        meter->swapTime = 2.0f * (2.0f * dt) + meter->swapTime;
        if (meter->swapTime >= 1.0f) {
            meter->swapTime = 1.0f;
        }
    }

    if (meter->player != g_levelData->activePlayer) {
        meter->previousPlayer = meter->player;
        meter->player = g_levelData->activePlayer;
        meter->swapTime = 0.0f;
    }
}

/**
 * @note Address: 0x80010130
 * @note Size: 0xC
 * @note Match: 100.00% (fuzzy)
 *
 * Stops the power where it is.
 */
void LockShotMeterPower(ShotMeter *meter) {
    meter->mode = SHOT_METER_LOCKED;
}

/**
 * @note Address: 0x8001013C
 * @note Size: 0xA8
 * @note Match: 84.12%
 *
 * Starts charging: the power bounces up from 0 at a fill rate that falls as
 * the sweep's speed passes its maxSpeed (the ratio is kept), with the HUD
 * fully in. Plays UI sound 0x178.
 */
void StartShotMeterCharge(ShotMeter *meter, MotionSweep *sweep) {
    f32 zero = 0.0f;
    f32 ratio;
    f32 speedRatio;
    f32 one;
    f32 rate;
    f32 *ratioPtr;

    meter->maxSpeed = sweep->maxSpeed;
    one = 1.0f;
    meter->rising = 1;
    speedRatio = sweep->maxSpeed;
    speedRatio = sweep->speed / speedRatio;
    meter->speedRatio = speedRatio;
    meter->power = zero;
    ratioPtr = &meter->speedRatio;
    ratio = *ratioPtr;
    if (ratio > one) {
        rate = 2.0f / (90.0f * (one - ratio) + 59.999996f);
        meter->fillRate = rate;
    } else {
        meter->fillRate = 2.0f / (60.0f * (one - ratio) + 59.999996f);
    }
    meter->hudSlide = 1.0f;
    meter->mode = SHOT_METER_CHARGING;
    PlayUISound(0x178);
}

/**
 * @note Address: 0x800101E4
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Frees `obj`'s own `+0x5E4` and `+0x5E8` pointer fields (each only if
 * non-NULL) via Z_Free, then clears both to NULL.
 */
void FreeLevelTextureSets(LevelData *level) {
    if (level->textureCatalog != NULL) {
        Z_Free(level->textureCatalog);
    }
    if (level->variantCatalog != NULL) {
        Z_Free(level->variantCatalog);
    }

    level->textureCatalog = NULL;
    level->variantCatalog = NULL;
}

/* Copies the variant's slice `index` (its offset word and the next) over the
 * default slice: the bytes go where the default slice starts, and the
 * default slice's end offset follows them. Returns the slice's length. */
static inline s32 CopyVariantSlice(u32 *catalog, u32 *variantSlice, s32 index) {
    s32 length = variantSlice[index + 1] - variantSlice[index];

    memcpy((u8 *) catalog + catalog[index], (u8 *) catalog + variantSlice[index], length);
    catalog[index + 1] = catalog[index] + length;
    return length;
}

/**
 * @note Address: 0x80010238
 * @note Size: 0x2B0
 * @note Match: 91.87% (fuzzy)
 *
 * Loads the in-level texture sets for `level`. The game texture catalog is a
 * table of offsets (words i and i + 1 bound image i). For a variant above 0
 * (GetCoursePlanetIndex) that variant's own slice, whose offsets sit at +0x6C + 8 *
 * variant, is copied over the default one at +0x6C. The catalog is then
 * shrunk to fit and kept in textureCatalog, and its images become the
 * level's `textures`: entry 2 from the first image, entries 3-11 from the
 * next nine, 12 from the next, 13-27 from fifteen more, and entries 0 and 1
 * from the trimmed slices. The variant's own catalog (variantCatalog) gives
 * entry 28. Finally the HUD slide and highlight fields are reset.
 *
 * NonMatching, and not just register numbering: retail's prologue saves five
 * registers (stmw r27) where this compile saves four, so retail keeps one
 * more value live across a call. Not found yet; keeping the two trimmed slice
 * lengths apart, holding the running total in a register and an inline slice
 * copy did not change the count.
 */
void LoadLevelTextureSets(LevelData *level) {
    s32 size;
    s32 variant = GetCoursePlanetIndex();
    u32 *catalog = LoadDvdAssetEntry(&g_gameTexCatPath, &size);
    u32 *variantSlice;
    void *variantCatalog;
    s32 keepFirst;
    s32 keepSecond;
    u32 *cursor;
    s32 i;

    if (catalog != NULL) {
        if (variant > 0) {
            variantSlice = catalog + variant * 2;
            keepFirst = CopyVariantSlice(catalog, variantSlice, 0x6C / 4);
            size = catalog[0x6C / 4] + keepFirst;
            keepSecond = CopyVariantSlice(catalog, variantSlice, 0x70 / 4);
            size += keepSecond;
        } else {
            size = catalog[0x74 / 4];
        }
        catalog = Z_Realloc(catalog, size);
        UpdateTexBindingCacheFade(LEVEL_TEX(2), (u8 *) catalog + catalog[1], catalog[2] - catalog[1], 1, 0x520, 0, 0, 0.0f);
        cursor = catalog;
        for (i = 0; i < 9; i++, cursor++) {
            UpdateTexBindingCacheFade(LEVEL_TEX(3 + i), (u8 *) catalog + cursor[2], cursor[3] - cursor[2], 1, 0x520, 0, 0, 0.0f);
        }
        UpdateTexBindingCacheFade(LEVEL_TEX(12), (u8 *) catalog + catalog[0x2C / 4], catalog[0x30 / 4] - catalog[0x2C / 4], 1, 0x530, 0, 0, 0.5f);
        cursor = catalog;
        for (i = 0; i < 15; i++, cursor++) {
            UpdateTexBindingCacheFade(LEVEL_TEX(13 + i), (u8 *) catalog + cursor[0x30 / 4], cursor[0x34 / 4] - cursor[0x30 / 4], 1, 0x530, 0, 0, 0.0f);
        }
        UpdateTexBindingCacheFade(LEVEL_TEX(0), (u8 *) catalog + catalog[0x6C / 4], catalog[0x70 / 4] - catalog[0x6C / 4], 1, 0x520, 0, 0, 0.0f);
        UpdateTexBindingCacheFade(LEVEL_TEX(1), (u8 *) catalog + catalog[0x70 / 4], catalog[0x74 / 4] - catalog[0x70 / 4], 1, 0x520, 0, 0, 0.0f);
    }
    level->textureCatalog = catalog;
    variantCatalog = LoadDvdAssetEntry((char **) &g_planetVariantCatalogPaths[GetCoursePlanetIndex()], &size);
    if (variantCatalog != NULL) {
        u32 *words = variantCatalog;
        UpdateTexBindingCacheFade(LEVEL_TEX(28), (u8 *) variantCatalog + words[1], words[2] - words[1], 1, 0x520, 0, 0, 0.0f);
    }
    level->variantCatalog = variantCatalog;
    level->shot.hudSlide = 0.0f;
    level->shot.mode = 0;
    level->shot.previousPlayer = 0xFF;
    level->shot.player = 0xFF;
    level->shot.swapTime = 0.0f;
    level->shot.field10 = 1.0f;
}
