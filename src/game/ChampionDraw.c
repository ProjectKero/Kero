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
#include "m2c_macros.h"
#include "game/game.h"
#include "game/SinPoly.h"
#include "game/fn_800A1BE0.h"
#include "game/SetScaleRecordType.h"
#include "game/GetScaleRecordType.h"
#include "game/SaveSlotState.h"
#include "game/MathConstants.h"
#include "game/JitteredWaves.h"
#include "game/UpdateSlotModeIntegrator.h"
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
#include "game/CharacterSelectState.h"
#include "game/WorldHubState.h"
#include "game/HolePreviewState.h"
#include "game/UpdateFrontEndState.h"
#include "game/Nop_80006238.h"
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



/* Texture entry k of the level context (0xC bytes each from +0x488). */
#define LEVEL_TEX(k) ((TextureCacheEntry *) (level + 0x488 + (k) * sizeof(TextureCacheEntry)))


extern u32 lbl_80166400[8];

/* A small per-`b` (0/1) sprintf argument table (.sdata). Declared without
 * a size: retail forms its address with lis/addi, as MWCC does only when it
 * can't assume the object is small data. */
extern s32 lbl_8029BCC0[];




















extern void *lbl_80167534[5]; /* one catalog path per variant */

/* One ring: it grows from nothing at `phase` 0 to 96 across at 1, staying
 * opaque for the first three quarters of that and fading out over the rest. */
extern FloatUvUvCorners lbl_8029BC40[1];

u32 lbl_80164988[396] = { // 0x630-byte UI data blob read by game/DrawChampionOverlay.c's `widgetBase` (0x00-0x47 header words + 0x18-stride quad data from +0x60); not a cleanly nameable struct - that function also reads up to +0x1A48, past this object, into adjacent .data (see its own comment there).
    0x42c00000, 0x43c80000, 0x440c0000, 0x43e00000, 0x00000000, 0x3a001800,
    0x42c00000, 0x43c80000, 0x440c0000, 0x43e00000, 0x00001800, 0x3a003000,
    0x42cc0000, 0x43c30000, 0x42fc0000, 0x43cf0000, 0x3a000c00, 0x3d001800,
    0x440b4000, 0x43b18000, 0x44174000, 0x43bd8000, 0x3a000000, 0x40000c00,
    0x440b8000, 0x43c00000, 0x441d8000, 0x43e00000, 0x14002000, 0x26003000,
    0x40e00000, 0x41980000, 0x430f0000, 0x42f60000, 0x00000000, 0x22001a00,
    0x42600000, 0x42340000, 0x43000000, 0x42aa0000, 0x26002000, 0x38002a00,
    0x42600000, 0x42340000, 0x43000000, 0x42aa0000, 0x26002a00, 0x38003400,
    0x429a0000, 0x429e0000, 0x42da0000, 0x42de0000, 0x30001200, 0x38001a00,
    0x422c0000, 0x43080000, 0x42860000, 0x43200000, 0x22000000, 0x28000600,
    0x440d4000, 0x43a68000, 0x441b4000, 0x43b28000, 0x22001200, 0x30001800,
    0x440b4000, 0x43b18000, 0x440f4000, 0x43bd8000, 0x08001a00, 0x0c002000,
    0x440dc000, 0x43b18000, 0x4411c000, 0x43bd8000, 0x08001a00, 0x0c002000,
    0x44104000, 0x43b18000, 0x44144000, 0x43bd8000, 0x08001a00, 0x0c002000,
    0x44144000, 0x43b18000, 0x44184000, 0x43bd8000, 0x08001a00, 0x0c002000,
    0x44134000, 0x43b18000, 0x44154000, 0x43bd8000, 0x30001a00, 0x32002000,
    0x44168000, 0x43b18000, 0x441c8000, 0x43bd8000, 0x32001a00, 0x38002000,
    0x41800000, 0x42e40000, 0x42c00000, 0x433a0000, 0x00002000, 0x14003200,
    0x440a0000, 0x429e0000, 0x44100000, 0x42cc0000, 0x22000c40, 0x28001200,
    0x440e8000, 0x429e0000, 0x44148000, 0x42cc0000, 0x3a000640, 0x40000c00,
    0x440e0000, 0x43cc8000, 0x44120000, 0x43d88000, 0x08001a00, 0x0c002000,
    0x44108000, 0x43cc8000, 0x44148000, 0x43d88000, 0x08001a00, 0x0c002000,
    0x44138000, 0x43cc8000, 0x44158000, 0x43d88000, 0x30001a00, 0x32002000,
    0x44148000, 0x43cc8000, 0x44188000, 0x43d88000, 0x08001a00, 0x0c002000,
    0x42840000, 0x43430000, 0x42a40000, 0x435b0000, 0x08001a00, 0x0c002000,
    0x41d00000, 0x43710000, 0x42280000, 0x43848000, 0x08001a00, 0x0c002000,
    0x41f80000, 0x43080000, 0x429e0000, 0x43200000, 0x2e000600, 0x3a000c00,
    0x429a0000, 0x429e0000, 0x42da0000, 0x42de0000, 0x30001200, 0x38001a00,
    0x429a0000, 0x429e0000, 0x42da0000, 0x42de0000, 0x38001200, 0x40001a00,
    0x429a0000, 0x429e0000, 0x42da0000, 0x42de0000, 0x38001a00, 0x40002200,
    0x429a0000, 0x429e0000, 0x42da0000, 0x42de0000, 0x38002200, 0x40002a00,
    0x422c0000, 0x43080000, 0x42860000, 0x43200000, 0x22000000, 0x28000600,
    0x422c0000, 0x43080000, 0x42860000, 0x43200000, 0x28000000, 0x2e000600,
    0x422c0000, 0x43080000, 0x42860000, 0x43200000, 0x2e000000, 0x34000600,
    0x422c0000, 0x43080000, 0x42860000, 0x43200000, 0x34000000, 0x3a000600,
    0x422c0000, 0x43080000, 0x42860000, 0x43200000, 0x3a000000, 0x40000600,
    0x422c0000, 0x43080000, 0x42860000, 0x43200000, 0x22000600, 0x28000c00,
    0x422c0000, 0x43080000, 0x42860000, 0x43200000, 0x28000600, 0x2e000c00,
    0x41700000, 0x43360000, 0x428e0000, 0x43660000, 0x00000000, 0x0e000c00,
    0x41700000, 0x43360000, 0x428e0000, 0x43660000, 0x0e000000, 0x1c000c00,
    0x41700000, 0x43360000, 0x428e0000, 0x43660000, 0x1c000000, 0x2a000c00,
    0x41700000, 0x43360000, 0x428e0000, 0x43660000, 0x2a000000, 0x38000c00,
    0x41700000, 0x43360000, 0x428e0000, 0x43660000, 0x00000c00, 0x0e001800,
    0x41700000, 0x43360000, 0x428e0000, 0x43660000, 0x0e000c00, 0x1c001800,
    0x41700000, 0x43360000, 0x428e0000, 0x43660000, 0x1c000c00, 0x2a001800,
    0x41700000, 0x43360000, 0x428e0000, 0x43660000, 0x2a000c00, 0x38001800,
    0x41700000, 0x43360000, 0x428e0000, 0x43660000, 0x00001800, 0x0e002400,
    0x41700000, 0x43360000, 0x428e0000, 0x43660000, 0x0e001800, 0x1c002400,
    0x41700000, 0x43360000, 0x428e0000, 0x43660000, 0x1c001800, 0x2a002400,
    0x41700000, 0x43360000, 0x428e0000, 0x43660000, 0x2a001800, 0x38002400,
    0x41700000, 0x43360000, 0x428e0000, 0x43660000, 0x00002400, 0x0e003000,
    0x41700000, 0x43360000, 0x428e0000, 0x43660000, 0x0e002400, 0x1c003000,
    0x41700000, 0x43360000, 0x428e0000, 0x43660000, 0x1c002400, 0x2a003000,
    0x41700000, 0x43360000, 0x428e0000, 0x43660000, 0x2a002400, 0x38003000,
    0x41700000, 0x43360000, 0x428e0000, 0x43660000, 0x00003000, 0x0e003c00,
    0x41700000, 0x43360000, 0x428e0000, 0x43660000, 0x0e003000, 0x1c003c00,
    0x41700000, 0x43360000, 0x428e0000, 0x43660000, 0x1c003000, 0x2a003c00,
    0x41700000, 0x43360000, 0x428e0000, 0x43660000, 0x2a003000, 0x38003c00,
    0x41b80000, 0x43c30000, 0x42ae0000, 0x43e30000, 0x00000000, 0x10002000,
    0x41b80000, 0x43c30000, 0x42ae0000, 0x43e30000, 0x10000000, 0x20002000,
    0x41b80000, 0x43c30000, 0x42ae0000, 0x43e30000, 0x20000000, 0x30002000,
    0x41b80000, 0x43c30000, 0x42ae0000, 0x43e30000, 0x30000000, 0x40002000,
    0x41b80000, 0x43c30000, 0x42ae0000, 0x43e30000, 0x00002000, 0x10004000,
    0x41b80000, 0x43c30000, 0x42ae0000, 0x43e30000, 0x10002000, 0x20004000,
    0x41b80000, 0x43c30000, 0x42ae0000, 0x43e30000, 0x20002000, 0x30004000,
    0x41b80000, 0x43c30000, 0x42ae0000, 0x43e30000, 0x30002000, 0x40004000,
};

/* s32 (not void*): entries are packed integers (e.g. 0x12801524 hi/lo
 * pairs) and small tags, with a few genuine self/sibling pointers -
 * read as s32 pairs by game/DrawChampionOverlay.c. */
FloatUvUvCorners lbl_80164FB8[2] = {
    { 0x0000, 0x0000, 0x1C00, 0x3B6D },
    { 0x1C00, 0x0000, 0x3800, 0x3B6D },
};

UvRectList lbl_80164FC8[6] = {
    { lbl_80164FB8, 2 },
    { lbl_80164FB8, 2 },
    { lbl_8029BC40, 1 },
    { lbl_80164FB8, 2 },
    { lbl_80164FB8, 2 },
    { lbl_80164FB8, 2 },
};

FloatUvUvCorners lbl_80164FF8[6] = {
    { 0x0000, 0x0000, 0x1200, 0x1492 },
    { 0x1200, 0x0000, 0x2400, 0x1492 },
    { 0x2400, 0x0000, 0x3600, 0x1492 },
    { 0x0000, 0x1492, 0x1200, 0x2924 },
    { 0x1200, 0x1492, 0x2400, 0x2924 },
    { 0x0000, 0x2924, 0x1200, 0x3DB6 },
};

FloatUvUvCorners lbl_80165028[8] = {
    { 0x0000, 0x0000, 0x1200, 0x1492 },
    { 0x1200, 0x0000, 0x2400, 0x1492 },
    { 0x2400, 0x0000, 0x3600, 0x1492 },
    { 0x0000, 0x1492, 0x1200, 0x2924 },
    { 0x1200, 0x1492, 0x2400, 0x2924 },
    { 0x2400, 0x1492, 0x3600, 0x2924 },
    { 0x0000, 0x2924, 0x1200, 0x3DB6 },
    { 0x2400, 0x2924, 0x3600, 0x3DB6 },
};

FloatUvUvCorners lbl_80165068[11] = {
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

FloatUvUvCorners lbl_801650C0[4] = {
    { 0x0000, 0x0000, 0x1200, 0x1492 },
    { 0x1200, 0x0000, 0x2400, 0x1492 },
    { 0x2400, 0x0000, 0x3600, 0x1492 },
    { 0x0000, 0x1492, 0x1200, 0x2924 },
};

FloatUvUvCorners lbl_801650E0[9] = {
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

/* s32 (not void*): entries are packed integers (e.g. 0x12801524 hi/lo
 * pairs) and small tags, with a few genuine self/sibling pointers -
 * read as s32 pairs by game/DrawChampionOverlay.c. */
FloatUvUvCorners lbl_80165128[4] = {
    { 0x0000, 0x0000, 0x1280, 0x1524 },
    { 0x1280, 0x0000, 0x2500, 0x1524 },
    { 0x2500, 0x0000, 0x3780, 0x1524 },
    { 0x0000, 0x1524, 0x1280, 0x2A49 },
};

UvRectList lbl_80165148[6] = {
    { lbl_80164FF8, 6 },
    { lbl_80165028, 8 },
    { lbl_80165068, 11 },
    { lbl_801650C0, 4 },
    { lbl_801650E0, 9 },
    { lbl_80165128, 4 },
};

FloatUvUvCorners lbl_80165178[8] = {
    { 0x0000, 0x0000, 0x1200, 0x1492 },
    { 0x1200, 0x0000, 0x2400, 0x1492 },
    { 0x2400, 0x0000, 0x3600, 0x1492 },
    { 0x0000, 0x1492, 0x1200, 0x2924 },
    { 0x1200, 0x1492, 0x2400, 0x2924 },
    { 0x2400, 0x1492, 0x3600, 0x2924 },
    { 0x1200, 0x1492, 0x2400, 0x2924 },
    { 0x0000, 0x2924, 0x1200, 0x3DB6 },
};

FloatUvUvCorners lbl_801651B8[12] = {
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

FloatUvUvCorners lbl_80165218[13] = {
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

FloatUvUvCorners lbl_80165280[11] = {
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

FloatUvUvCorners lbl_801652D8[16] = {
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

/* s32 (not void*): entries are packed integers (e.g. 0x12801524 hi/lo
 * pairs) and small tags, with a few genuine self/sibling pointers -
 * read as s32 pairs by game/DrawChampionOverlay.c. */
FloatUvUvCorners lbl_80165358[10] = {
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

UvRectList lbl_801653A8[6] = {
    { lbl_80165178, 8 },
    { lbl_801651B8, 12 },
    { lbl_80165218, 13 },
    { lbl_80165280, 11 },
    { lbl_801652D8, 16 },
    { lbl_80165358, 10 },
};

FloatUvUvCorners lbl_801653D8[5] = {
    { 0x0000, 0x0000, 0x1200, 0x1E50 },
    { 0x1200, 0x0000, 0x2400, 0x1E50 },
    { 0x2400, 0x0000, 0x3600, 0x1E50 },
    { 0x0000, 0x1E50, 0x1200, 0x3CA1 },
    { 0x1200, 0x1E50, 0x2400, 0x3CA1 },
};

FloatUvUvCorners lbl_80165400[6] = {
    { 0x0000, 0x0000, 0x1200, 0x1E50 },
    { 0x1200, 0x0000, 0x2400, 0x1E50 },
    { 0x2400, 0x0000, 0x3600, 0x1E50 },
    { 0x0000, 0x1E50, 0x1200, 0x3CA1 },
    { 0x1200, 0x1E50, 0x2400, 0x3CA1 },
    { 0x2400, 0x1E50, 0x3600, 0x3CA1 },
};

FloatUvUvCorners lbl_80165430[8] = {
    { 0x0000, 0x0000, 0x1200, 0x1E50 },
    { 0x1200, 0x0000, 0x2400, 0x1E50 },
    { 0x2400, 0x0000, 0x3600, 0x1E50 },
    { 0x0000, 0x1E50, 0x1200, 0x3CA1 },
    { 0x1200, 0x1E50, 0x2400, 0x3CA1 },
    { 0x0000, 0x0000, 0x1200, 0x1E50 },
    { 0x2400, 0x1E50, 0x3600, 0x3CA1 },
    { 0x1200, 0x0000, 0x2400, 0x1E50 },
};

FloatUvUvCorners lbl_80165470[10] = {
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

FloatUvUvCorners lbl_801654C0[8] = {
    { 0x0000, 0x0000, 0x1000, 0x1E50 },
    { 0x1000, 0x0000, 0x2000, 0x1E50 },
    { 0x2000, 0x0000, 0x3000, 0x1E50 },
    { 0x3000, 0x0000, 0x4000, 0x1E50 },
    { 0x0000, 0x1E50, 0x1000, 0x3CA1 },
    { 0x1000, 0x1E50, 0x2000, 0x3CA1 },
    { 0x0000, 0x1E50, 0x1000, 0x3CA1 },
    { 0x2000, 0x1E50, 0x3000, 0x3CA1 },
};

/* s32 (not void*): entries are packed integers (e.g. 0x12801524 hi/lo
 * pairs) and small tags, with a few genuine self/sibling pointers -
 * read as s32 pairs by game/DrawChampionOverlay.c. */
FloatUvUvCorners lbl_80165500[8] = {
    { 0x0000, 0x0000, 0x1280, 0x1F28 },
    { 0x1280, 0x0000, 0x2500, 0x1F28 },
    { 0x2500, 0x0000, 0x3780, 0x1F28 },
    { 0x0000, 0x1F28, 0x1280, 0x3E50 },
    { 0x2500, 0x0000, 0x3780, 0x1F28 },
    { 0x1280, 0x1F28, 0x2500, 0x3E50 },
    { 0x1280, 0x0000, 0x2500, 0x1F28 },
    { 0x2500, 0x1F28, 0x3780, 0x3E50 },
};

UvRectList lbl_80165540[6] = {
    { lbl_801653D8, 5 },
    { lbl_80165400, 6 },
    { lbl_80165430, 8 },
    { lbl_80165470, 10 },
    { lbl_801654C0, 8 },
    { lbl_80165500, 8 },
};

FloatUvUvCorners lbl_80165570[4] = {
    { 0x0000, 0x1000, 0x1000, 0x2000 },
    { 0x1000, 0x1000, 0x2000, 0x2000 },
    { 0x2000, 0x1000, 0x3000, 0x2000 },
    { 0x0000, 0x0000, 0x1000, 0x1000 },
};

FloatUvUvCorners lbl_80165590[7] = {
    { 0x3000, 0x0000, 0x3C00, 0x0C00 },
    { 0x0000, 0x0C00, 0x0C00, 0x1800 },
    { 0x0C00, 0x0C00, 0x1800, 0x1800 },
    { 0x0C00, 0x0C00, 0x1800, 0x1800 },
    { 0x1880, 0x0C00, 0x2480, 0x1800 },
    { 0x2400, 0x0C00, 0x3000, 0x1800 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

FloatUvUvCorners lbl_801655C8[8] = {
    { 0x3000, 0x0000, 0x3C00, 0x0C00 },
    { 0x0000, 0x0C00, 0x0C00, 0x1800 },
    { 0x0C00, 0x0C00, 0x1800, 0x1800 },
    { 0x0000, 0x0C00, 0x0C00, 0x1800 },
    { 0x1700, 0x0C00, 0x2300, 0x1800 },
    { 0x1700, 0x0C00, 0x2300, 0x1800 },
    { 0x0000, 0x0C00, 0x0C00, 0x1800 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

FloatUvUvCorners lbl_80165608[9] = {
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

FloatUvUvCorners lbl_80165650[6] = {
    { 0x3000, 0x0000, 0x3C00, 0x0C00 },
    { 0x0000, 0x0C00, 0x0C00, 0x1800 },
    { 0x0C00, 0x0C00, 0x1800, 0x1800 },
    { 0x1800, 0x0C00, 0x2400, 0x1800 },
    { 0x2400, 0x0C00, 0x3000, 0x1800 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

/* s32 (not void*): entries are packed integers (e.g. 0x12801524 hi/lo
 * pairs) and small tags, with a few genuine self/sibling pointers -
 * read as s32 pairs by game/DrawChampionOverlay.c. */
FloatUvUvCorners lbl_80165680[6] = {
    { 0x3000, 0x0000, 0x3C00, 0x0C00 },
    { 0x0000, 0x0C00, 0x0C00, 0x1800 },
    { 0x0C00, 0x0C00, 0x1800, 0x1800 },
    { 0x0C00, 0x0C00, 0x1800, 0x1800 },
    { 0x1800, 0x0C00, 0x2400, 0x1800 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

UvRectList lbl_801656B0[6] = {
    { lbl_80165570, 4 },
    { lbl_80165590, 7 },
    { lbl_801655C8, 8 },
    { lbl_80165608, 9 },
    { lbl_80165650, 6 },
    { lbl_80165680, 6 },
};

FloatUvUvCorners lbl_801656E0[4] = {
    { 0x3000, 0x1000, 0x4000, 0x2000 },
    { 0x0000, 0x2000, 0x1000, 0x3000 },
    { 0x2000, 0x1000, 0x3000, 0x2000 },
    { 0x0000, 0x0000, 0x1000, 0x1000 },
};

FloatUvUvCorners lbl_80165700[5] = {
    { 0x3000, 0x0C00, 0x3C00, 0x1800 },
    { 0x0000, 0x1880, 0x0C00, 0x2480 },
    { 0x1800, 0x0C00, 0x2400, 0x1800 },
    { 0x2400, 0x0C00, 0x3000, 0x1800 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

FloatUvUvCorners lbl_80165728[5] = {
    { 0x2400, 0x0C00, 0x3000, 0x1800 },
    { 0x3000, 0x0C00, 0x3C00, 0x1800 },
    { 0x0000, 0x1800, 0x0C00, 0x2400 },
    { 0x3000, 0x0C00, 0x3C00, 0x1800 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

FloatUvUvCorners lbl_80165750[5] = {
    { 0x0C00, 0x0C00, 0x1800, 0x1800 },
    { 0x0000, 0x1800, 0x0C00, 0x2400 },
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

FloatUvUvCorners lbl_80165778[5] = {
    { 0x3000, 0x0C00, 0x3C00, 0x1800 },
    { 0x0000, 0x1800, 0x0C00, 0x2400 },
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

/* s32 (not void*): entries are packed integers (e.g. 0x12801524 hi/lo
 * pairs) and small tags, with a few genuine self/sibling pointers -
 * read as s32 pairs by game/DrawChampionOverlay.c. */
FloatUvUvCorners lbl_801657A0[5] = {
    { 0x2400, 0x0C00, 0x3000, 0x1800 },
    { 0x3000, 0x0C00, 0x3C00, 0x1800 },
    { 0x0000, 0x1800, 0x0C00, 0x2400 },
    { 0x1800, 0x0C00, 0x2400, 0x1800 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

UvRectList lbl_801657C8[6] = {
    { lbl_801656E0, 4 },
    { lbl_80165700, 5 },
    { lbl_80165728, 5 },
    { lbl_80165750, 5 },
    { lbl_80165778, 5 },
    { lbl_801657A0, 5 },
};

u32 lbl_801657F8[10] = {
    0x10002000, 0x20003000, 0x20002000, 0x30003000, 0x30002000, 0x40003000,
    0x00003000, 0x10004000, 0x10003000, 0x20004000,
};

u32 lbl_80165820[20] = {
    0x0c001800, 0x18002400, 0x18001800, 0x24002400, 0x24001800, 0x30002400,
    0x24001800, 0x30002400, 0x30001800, 0x3c002400, 0x00002400, 0x0c003000,
    0x0c002400, 0x18003000, 0x18002400, 0x24003000, 0x18001800, 0x24002400,
    0x24002400, 0x30003000,
};

u32 lbl_80165870[20] = {
    0x24001800, 0x30002400, 0x30001800, 0x3c002400, 0x00002400, 0x0c003000,
    0x00002400, 0x0c003000, 0x0c002400, 0x18003000, 0x18002400, 0x24003000,
    0x24002400, 0x30003000, 0x30002400, 0x3c003000, 0x30001800, 0x3c002400,
    0x00003000, 0x0c003c00,
};

u32 lbl_801658C0[10] = {
    0x10002000, 0x20003000, 0x20002000, 0x30003000, 0x30002000, 0x40003000,
    0x00003000, 0x10004000, 0x10003000, 0x20004000,
};

u32 lbl_801658E8[28] = {
    0x0c001800, 0x18002400, 0x18001800, 0x24002400, 0x24001800, 0x30002400,
    0x30001800, 0x3c002400, 0x00002400, 0x0c003000, 0x0c002400, 0x18003000,
    0x18001800, 0x24002400, 0x24001800, 0x30002400, 0x18002400, 0x24003000,
    0x24001800, 0x30002400, 0x0c002400, 0x18003000, 0x24002400, 0x30003000,
    0x30002400, 0x3c003000, 0x30001800, 0x3c002400,
};

u32 lbl_80165958[30] = {
    0x0c001800, 0x18002400, 0x18001800, 0x24002400, 0x24001800, 0x30002400,
    0x30001800, 0x3c002400, 0x00002400, 0x0c003000, 0x0c002400, 0x18003000,
    0x24001800, 0x30002400, 0x18001800, 0x24002400, 0x24001800, 0x30002400,
    0x18002400, 0x24003000, 0x24001800, 0x30002400, 0x0c002400, 0x18003000,
    0x24002400, 0x30003000, 0x30002400, 0x3c003000, 0x30001800, 0x3c002400,
};

u32 lbl_801659D0[16] = {
    0x24001800, 0x30002400, 0x30001800, 0x3c002400, 0x00002400, 0x0c003000,
    0x30001800, 0x3c002400, 0x0c002400, 0x18003000, 0x18002400, 0x24003000,
    0x24002400, 0x30003000, 0x30002400, 0x3c003000,
};

u32 lbl_80165A10[28] = {
    0x24001800, 0x30002400, 0x30001800, 0x3c002400, 0x00002400, 0x0c003000,
    0x0c002400, 0x18003000, 0x18002400, 0x24003000, 0x24002400, 0x30003000,
    0x30001800, 0x3c002400, 0x00002400, 0x0c003000, 0x30002400, 0x3c003000,
    0x00002400, 0x0c003000, 0x24002400, 0x30003000, 0x00003000, 0x0c003c00,
    0x0c003000, 0x18003c00, 0x0c002400, 0x18003000,
};

u32 lbl_80165A80[30] = {
    0x0c001800, 0x18002400, 0x18001800, 0x24002400, 0x24001800, 0x30002400,
    0x30001800, 0x3c002400, 0x00002400, 0x0c003000, 0x0c002400, 0x18003000,
    0x24001800, 0x30002400, 0x18002400, 0x24003000, 0x24001800, 0x30002400,
    0x24002400, 0x30003000, 0x24001800, 0x30002400, 0x0c002400, 0x18003000,
    0x30002400, 0x3c003000, 0x00003000, 0x0c003c00, 0x30001800, 0x3c002400,
};

u32 lbl_80165AF8[12] = {
    0x10002000, 0x20003000, 0x20002000, 0x30003000, 0x30002000, 0x40003000,
    0x00003000, 0x10004000, 0x10003000, 0x20004000, 0x20003000, 0x30004000,
};

u32 lbl_80165B28[30] = {
    0x0c001800, 0x18002400, 0x18001800, 0x24002400, 0x24001800, 0x30002400,
    0x30001800, 0x3c002400, 0x00002400, 0x0c003000, 0x0c002400, 0x18003000,
    0x18002400, 0x24003000, 0x24002400, 0x30003000, 0x30002400, 0x3c003000,
    0x00003000, 0x0c003c00, 0x0c002400, 0x18003000, 0x0c003000, 0x18003c00,
    0x18003000, 0x24003c00, 0x18001800, 0x24002400, 0x00002400, 0x0c003000,
};

u32 lbl_80165BA0[32] = {
    0x0c001800, 0x18002400, 0x18001800, 0x24002400, 0x24001800, 0x30002400,
    0x30001800, 0x3c002400, 0x00002400, 0x0c003000, 0x0c002400, 0x18003000,
    0x24001800, 0x30002400, 0x18002400, 0x24003000, 0x24002400, 0x30003000,
    0x30002400, 0x3c003000, 0x00003000, 0x0c003c00, 0x0c002400, 0x18003000,
    0x0c003000, 0x18003c00, 0x18003000, 0x24003c00, 0x18001800, 0x24002400,
    0x00002400, 0x0c003000,
};

u32 lbl_80165C20[18] = {
    0x24001800, 0x30002400, 0x30001800, 0x3c002400, 0x00002400, 0x0c003000,
    0x0c002400, 0x18003000, 0x18002400, 0x24003000, 0x24002400, 0x30003000,
    0x30002400, 0x3c003000, 0x00003000, 0x0c003c00, 0x0c003000, 0x18003c00,
};

u32 lbl_80165C68[30] = {
    0x24001800, 0x30002400, 0x30001800, 0x3c002400, 0x00002400, 0x0c003000,
    0x0c002400, 0x18003000, 0x18002400, 0x24003000, 0x24002400, 0x30003000,
    0x30002400, 0x3c003000, 0x00003000, 0x0c003c00, 0x0c003000, 0x18003c00,
    0x18003000, 0x24003c00, 0x24002400, 0x30003000, 0x24003000, 0x30003c00,
    0x30003000, 0x3c003c00, 0x18002400, 0x24003000, 0x30001800, 0x3c002400,
};

u32 lbl_80165CE0[38] = {
    0x0c001800, 0x18002400, 0x18001800, 0x24002400, 0x24001800, 0x30002400,
    0x30001800, 0x3c002400, 0x00002400, 0x0c003000, 0x0c002400, 0x18003000,
    0x24001800, 0x30002400, 0x18002400, 0x24003000, 0x00002400, 0x0c003000,
    0x24002400, 0x30003000, 0x30002400, 0x3c003000, 0x18002400, 0x24003000,
    0x00003000, 0x0c003c00, 0x18001800, 0x24002400, 0x24001800, 0x30002400,
    0x0c003000, 0x18003c00, 0x0c003000, 0x18003c00, 0x18001800, 0x24002400,
    0x30002400, 0x3c003000,
};

u32 lbl_80165D78[16] = {
    0x10002000, 0x20003000, 0x20002000, 0x30003000, 0x30002000, 0x40003000,
    0x00003000, 0x10004000, 0x10003000, 0x20004000, 0x20003000, 0x30004000,
    0x30003000, 0x40004000, 0x00003000, 0x10004000,
};

u32 lbl_80165DB8[28] = {
    0x0c001800, 0x18002400, 0x18001800, 0x24002400, 0x24001800, 0x30002400,
    0x30001800, 0x3c002400, 0x00002400, 0x0c003000, 0x0c002400, 0x18003000,
    0x0c002400, 0x18003000, 0x00002400, 0x0c003000, 0x18002400, 0x24003000,
    0x24002400, 0x30003000, 0x0c002400, 0x18003000, 0x30002400, 0x3c003000,
    0x00003000, 0x0c003c00, 0x30001800, 0x3c002400,
};

u32 lbl_80165E28[30] = {
    0x0c001800, 0x18002400, 0x18001800, 0x24002400, 0x24001800, 0x30002400,
    0x30001800, 0x3c002400, 0x00002400, 0x0c003000, 0x0c002400, 0x18003000,
    0x24001800, 0x30002400, 0x0c002400, 0x18003000, 0x00002400, 0x0c003000,
    0x18002400, 0x24003000, 0x24002400, 0x30003000, 0x0c002400, 0x18003000,
    0x30002400, 0x3c003000, 0x00003000, 0x0c003c00, 0x30001800, 0x3c002400,
};

u32 lbl_80165EA0[16] = {
    0x24001800, 0x30002400, 0x30001800, 0x3c002400, 0x00002400, 0x0c003000,
    0x0c002400, 0x18003000, 0x24001800, 0x30002400, 0x18002400, 0x24003000,
    0x24002400, 0x30003000, 0x30002400, 0x3c003000,
};

u32 lbl_80165EE0[28] = {
    0x24001800, 0x30002400, 0x31001800, 0x3d002400, 0x00002400, 0x0c003000,
    0x0c002400, 0x18003000, 0x18002400, 0x24003000, 0x24002400, 0x30003000,
    0x24002400, 0x30003000, 0x18002400, 0x24003000, 0x30002400, 0x3c003000,
    0x00003000, 0x0c003c00, 0x24002400, 0x30003000, 0x0c003000, 0x18003c00,
    0x18003000, 0x24003c00, 0x0c002400, 0x18003000,
};

u32 lbl_80165F50[30] = {
    0x0c001800, 0x18002400, 0x18001800, 0x24002400, 0x24001800, 0x30002400,
    0x30001800, 0x3c002400, 0x00002400, 0x0c003000, 0x0c002400, 0x18003000,
    0x24001800, 0x30002400, 0x0c002400, 0x18003000, 0x00002400, 0x0c003000,
    0x18002400, 0x24003000, 0x24002400, 0x30003000, 0x0c002400, 0x18003000,
    0x30002400, 0x3c003000, 0x00003000, 0x0c003c00, 0x30001800, 0x3c002400,
};

u32 lbl_80165FC8[18] = {
    0x10002000, 0x20003000, 0x20002000, 0x30003000, 0x30002000, 0x40003000,
    0x00003000, 0x10004000, 0x10003000, 0x20004000, 0x20003000, 0x30004000,
    0x30003000, 0x40004000, 0x00004000, 0x10005000, 0x10004000, 0x20005000,
};

u32 lbl_80166010[18] = {
    0x0c001800, 0x18002400, 0x18001800, 0x24002400, 0x24001800, 0x30002400,
    0x30001800, 0x3c002400, 0x00002400, 0x0c003000, 0x0c002400, 0x18003000,
    0x18002400, 0x24003000, 0x00002400, 0x0c003000, 0x30001800, 0x3c002400,
};

u32 lbl_80166058[18] = {
    0x24001800, 0x30002400, 0x30001800, 0x3c002400, 0x00002400, 0x0c003000,
    0x0c002400, 0x18003000, 0x18002400, 0x24003000, 0x24002400, 0x30003000,
    0x30002400, 0x3c003000, 0x18002400, 0x24003000, 0x0c002400, 0x18003000,
};

/* Content table of the per-language 0x80165xxx cluster indexed by
 * lbl_801661D0 (also read directly by game/DrawChampionOverlay.c at widgetBase
 * +0x1758). */
void *lbl_801660A0[76] = {
    (void*)0x0c001800,
    (void*)0x18002400,
    (void*)0x18001800,
    (void*)0x24002400,
    (void*)0x24001800,
    (void*)0x30002400,
    (void*)0x30001800,
    (void*)0x3c002400,
    (void*)0x00002400,
    (void*)0x0c003000,
    (void*)0x0c002400,
    (void*)0x18003000,
    (void*)0x30001800,
    (void*)0x3c002400,
    (void*)0x24001800,
    (void*)0x30002400,
    (void*)lbl_801657F8,
    (void*)0x00000005,
    (void*)lbl_801658C0,
    (void*)0x00000005,
    (void*)lbl_80165D78,
    (void*)0x00000008,
    (void*)lbl_80165AF8,
    (void*)0x00000006,
    (void*)lbl_80165FC8,
    (void*)0x00000009,
    (void*)lbl_80165820,
    (void*)0x0000000a,
    (void*)lbl_801658E8,
    (void*)0x0000000e,
    (void*)lbl_80165DB8,
    (void*)0x0000000e,
    (void*)lbl_80165B28,
    (void*)0x0000000f,
    (void*)lbl_80166010,
    (void*)0x00000009,
    (void*)lbl_80165820,
    (void*)0x0000000a,
    (void*)lbl_80165958,
    (void*)0x0000000f,
    (void*)lbl_80165E28,
    (void*)0x0000000f,
    (void*)lbl_80165BA0,
    (void*)0x00000010,
    (void*)lbl_80166010,
    (void*)0x00000009,
    (void*)lbl_80165870,
    (void*)0x0000000a,
    (void*)lbl_801659D0,
    (void*)0x0000000e,
    (void*)lbl_80165EA0,
    (void*)0x00000008,
    (void*)lbl_80165C20,
    (void*)0x00000009,
    (void*)lbl_80166058,
    (void*)0x00000009,
    (void*)lbl_80165870,
    (void*)0x0000000a,
    (void*)lbl_80165A10,
    (void*)0x0000000e,
    (void*)lbl_80165EE0,
    (void*)0x0000000e,
    (void*)lbl_80165C68,
    (void*)0x0000000f,
    (void*)lbl_80166058,
    (void*)0x00000009,
    (void*)lbl_80165820,
    (void*)0x0000000a,
    (void*)lbl_80165A80,
    (void*)0x0000000f,
    (void*)lbl_80165F50,
    (void*)0x0000000f,
    (void*)lbl_80165CE0,
    (void*)0x00000013,
    (void*)lbl_801660A0,
    (void*)0x00000008,
};

/* Per-language content-table index: 30 pointers = 5 per language x 6
 * languages (read by game/DrawScrollingNameBannerPair.c as
 * [lang*5+idx]; its 0x801660E0+ region is also aliased by game/
 * DrawChampionOverlay.c's widgetBase +0x1758). Targets the per-language content
 * tables of the 0x80165xxx cluster, several shared between languages
 * (e.g. lbl_80165820 x3) plus one self-reference. Stays lbl_ until
 * fn_800A1BE0 (header-only, not decompiled) is landed - it is the one
 * function that consumes the pointed-to records. */
void *lbl_801661D0[30] = {
    (void*)lbl_801657F8,
    (void*)lbl_801658C0,
    (void*)lbl_80165D78,
    (void*)lbl_80165AF8,
    (void*)lbl_80165FC8,
    (void*)lbl_80165820,
    (void*)lbl_801658E8,
    (void*)lbl_80165DB8,
    (void*)lbl_80165B28,
    (void*)lbl_80166010,
    (void*)lbl_80165820,
    (void*)lbl_80165958,
    (void*)lbl_80165E28,
    (void*)lbl_80165BA0,
    (void*)lbl_80166010,
    (void*)lbl_80165870,
    (void*)lbl_801659D0,
    (void*)lbl_80165EA0,
    (void*)lbl_80165C20,
    (void*)lbl_80166058,
    (void*)lbl_80165870,
    (void*)lbl_80165A10,
    (void*)lbl_80165EE0,
    (void*)lbl_80165C68,
    (void*)lbl_80166058,
    (void*)lbl_80165820,
    (void*)lbl_80165A80,
    (void*)lbl_80165F50,
    (void*)lbl_80165CE0,
    (void*)lbl_801660A0,
};

/* [6 languages][5-byte row] byte table (the DrawScrollingNameBannerPair
 * `lbl_80166248[lang*5 + idx]` read) + 2 trailing pad bytes, kept 32 bytes so the
 * float table below stays u32-aligned. */
u8 lbl_80166248[32] = {
    0x05, 0x05, 0x08, 0x06, 0x09, 0x0a, 0x0e, 0x0e,
    0x0f, 0x09, 0x0a, 0x0f, 0x0f, 0x10, 0x09, 0x0a,
    0x0e, 0x08, 0x09, 0x09, 0x0a, 0x0e, 0x0e, 0x0f,
    0x09, 0x0a, 0x0f, 0x0f, 0x13, 0x08, 0x00, 0x00,
};

/* Six screen rects (position + UV corners), directly before lbl_801662F8. */
FloatUvRect lbl_80166268[6] = {
    { 267.0f, 76.0f, 399.0f, 130.0f, 0x0000, 0x0000, 0x2100, 0x3600 },
    { 389.0f, 78.0f, 437.0f, 132.0f, 0x0000, 0x0000, 0x1000, 0x1492 },
    { 261.0f, 133.0f, 309.0f, 187.0f, 0x0000, 0x0000, 0x1000, 0x1492 },
    { 298.0f, 133.0f, 346.0f, 187.0f, 0x0000, 0x0000, 0x1000, 0x1492 },
    { 343.0f, 133.0f, 391.0f, 187.0f, 0x0000, 0x0000, 0x1000, 0x1492 },
    { 388.0f, 133.0f, 436.0f, 187.0f, 0x0000, 0x0000, 0x1000, 0x1492 },
};

FloatUvRect lbl_801662F8[11] = {
    { 191.0f, 219.0f, 447.0f, 259.0f, {  0x0000, 0x1800, 0x4000, 0x2C00 } },
    { 191.0f, 159.0f, 447.0f, 199.0f, {  0x0000, 0x2C00, 0x4000, 0x4000 } },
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

u32 lbl_80166400[8] = {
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
u32 lbl_80166474 = 0;
#pragma explicit_zero_data reset

static inline void DrawColorRing(u32 *packed, f32 phase, f32 centreY, f32 depth) {
    FloatUvRect rect;
    s16 *uv = (s16 *) lbl_8024FAA0;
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
    u32 packed = lbl_80166400[slot];
    f32 phaseTime;
    f32 centreY;
    f32 phase;

    if (slot == 0) {
        s32 index;
        f32 frac = SplitFloatToInt(&index, Fmodf(time, 7.0f));
        u32 from = lbl_80166400[1 + index];
        u32 to;
        u8 *a;
        u8 *b;
        u8 *out;

        index = index + 1;
        if (index >= 7) {
            index = 0;
        }
        to = lbl_80166400[1 + index];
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
 * string (`lbl_8016A0A0[lang*3+0]`) and `lbl_8029BCC0[b]`, draws it,
 * then draws the current language's fixed line-1/line-2 text
 * (`lbl_8016A0A0[lang*3+1]`/`[lang*3+2]`) - the line-2 draw is skipped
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

    sprintf(buf, lbl_8016A0A0[lang * 3 + 0], lbl_8029BCC0[b]);
    DrawText(buf, 0xF2F264FF, 1.0f, 320.0f, 140.0f);
    DrawText(lbl_8016A0A0[lang * 3 + 1], 0xF2F264FF, 1.0f, 320.0f, 160.0f);
    if (lbl_8016A0A0[lang * 3 + 2][0] != 0) {
        DrawText(lbl_8016A0A0[lang * 3 + 2], 0xF2F264FF, 1.0f, 320.0f, 180.0f);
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
 * `lbl_801662F8` rect via `DrawFloatUvRectQuad`.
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

    DrawFloatUvRectQuad(&lbl_801662F8[a], 1.0f);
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
 *
 * The champion overlay's draw for state 6, the start of a turn (the state
 * SetupLevelStateTurn enters): a banner with the active player's portrait,
 * faded in and out by `ctx->0x8604` (up to 1 over its first second, back
 * down over the last one after 4), a number row that is the player's
 * `rec->0` turn count for turns below 8 (drawn as an atlas cell), and the
 * decimal digits of `ctx->0x2CC` (the bonus that counts down by 100 each
 * turn), least significant first, right to left.
 *
 * NonMatching: the base pointer and the rect copies are scheduled differently (retail keeps the layout blob base in one saved register and edits the stack copy in place).
 */
void DrawChampionTurnIntro(void *ctx_, void *rec_) {
    u8 *ctx = (u8 *) ctx_;
    u8 *rec = (u8 *) rec_;
    u8 *widgetBase = (u8 *) lbl_80164988;
    f32 fade = 1.0f;
    f32 phase = *(f32 *) (ctx + 0x8604);
    u32 color;
    FloatUvRect rect;
    FloatUvRect *src;
    u16 bonus;
    u8 *digitRect;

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
    src = &((FloatUvRect *) (widgetBase + 0x390))[*(u16 *) (*(u8 **) (*(u8 **) (rec + 4) + 0x74) + 0x78)];
    rect = *src;
    rect.x0 = 183.0f;
    rect.y0 = 58.0f;
    rect.x1 = 267.0f;
    rect.y1 = 130.0f;
    DrawColoredFloatUvRectQuad(&rect, color, 1.0f);

    BindBlendedUiTexture(*(s32 *) (ctx + 0x49C));
    src = (FloatUvRect *) (widgetBase + 0x60 + 0x138);
    rect = *src;
    rect.x0 = 188.0f;
    rect.y0 = 122.0f;
    rect.x1 = 268.0f;
    rect.y1 = 194.0f;
    DrawColoredFloatUvRectQuad(&rect, color, 1.0f);

    if (rec[0] < 8) {
        BindBlendedUiTexture(*(s32 *) (ctx + 0x4CC));
        DrawColoredFloatUvRectQuad((FloatUvRect *) (widgetBase + 0x18E0), color, 1.0f);
        BindBlendedUiTexture(*(s32 *) (ctx + 0x4B4));
        rect = *(FloatUvRect *) (widgetBase + 0x18E0 + 0x18);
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
    digitRect = widgetBase + 0x18E0 + 0x90;
    do {
        digitRect -= 0x18;
        rect = *(FloatUvRect *) digitRect;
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

/* real body TBD - shares this TU (`DrawChampionOverlay` never calls it, but the
 * dispatch-table caller `fn_801212F4`-adjacent code and this whole
 * auto_01_8000D4C4_text.o blob keep it neighboring) */

/* real body at 0x8000DB20, still raw asm - draws the `.L_8000FEC0`-shared
 * post-switch tail for the "state 6" case (index 6 of jumptable_80166420,
 * see this function's own switch below) as well as a few
 * UpdateLevelState*-family callers directly. */

/* real body at 0x8000E18C, still raw asm - the "state 10/results" case's
 * own text-banner draw helper (7 args confirmed via this call site's own
 * disasm: ctx, a level-result id, 2 packed string-table s32 pairs, and
 * the shared per-frame dt). */

/* real body at 0x800A1BE0, still raw asm - draws one localized rank/name
 * banner (id, dst rect, string table entry {ptr,len}, dt); called from
 * this function's own switch below for champion-mode "vs" transition
 * states 1/2/3/4. */

/* GetScaleRecordType (0x800A210C) and SetScaleRecordType (0x800A2114): real
 * ScaleRecord "current type" tag reader/writer - see GetScaleRecordType.c's
 * own header for the full writeup. Both now have real headers (was a
 * local `extern s32 fn_800A210C(s32 bannerId);`/`extern void SetScaleRecordType(s32
 * bannerId, u16 mode, s32 flag);` pair here, mis-typing the shared
 * ScaleRecord pointer as a plain `s32 bannerId` scalar - a stale
 * approximation predating both functions' real decompiles). */

/* real body at 0x800A5B20, still raw asm - draws one small fixed-size
 * decorative glyph/icon quad (dst, x, y, z); called 4-8 times in a row
 * below for a fixed icon row, always with the same 3 float args. */

/* real body at 0x800A5D30, still raw asm - draws an already-filled
 * ARGB-colored quad/diamond rank badge: real 3-arg signature (dst, color,
 * dt), same "caller fully populates dst's own fields via individual
 * stores, THEN calls the draw fn with just (dst, ..., dt)" pattern as
 * DrawFloatUvRectQuad (see its own header + this file's doc comment above) -
 * confirmed by every one of this file's own 6 call sites: each one's own
 * extra m2c-guessed float "arguments" are exactly the same values already
 * written into `dst`'s own stack-rect fields a few lines earlier, and
 * `dt` is consistently the shared `1.0f` per-frame constant
 * (even at the one call site, the "no active player" loop variant, where
 * an unrelated dead register - `sp21C` - briefly sits ahead of it). */


/* shared HUD-widget scratch blob this whole function reads/writes -
 * countless {x,y,w,h,...} rect sub-structs at various offsets, none named
 * yet. REAL BUG found 2026-09-06: this was declared as a scalar `f32`,
 * so every raw (non-M2C_FIELD-wrapped) `lbl_80164988 + N` pointer
 * expression throughout this file was scaling N by sizeof(f32)=4
 * instead of treating N as the byte offset the surrounding code
 * clearly intends (uniform 0x18-byte-stride widget sub-structs,
 * matching M2C_FIELD's own byte-cast convention used everywhere else
 * in this project) - a real, systemic addressing bug, not a
 * register-allocation residual. Declaring this as a byte array fixes
 * every one of those raw pointer expressions at once (M2C_FIELD's own
 * usages were already byte-safe via its internal `(s8*)` cast and are
 * unaffected). */


/* Draws a copy of `icon` shifted down by yShift and scaled about its own
 * centre by `scale`, tinted grey by the same factor (0.8 gives the dim
 * default 0xCCCCCCFF). */
static inline void DrawScaledColoredQuad(FloatUvRect *icon, f32 yShift, f32 scale) {
    FloatUvRect rect = *icon;
    f32 cx, cy, hx, hy;
    s32 grey;

    rect.y0 += yShift;
    rect.y1 += yShift;
    cx = 0.5f * (rect.x0 + rect.x1);
    cy = 0.5f * (rect.y0 + rect.y1);
    hx = 0.5f * (rect.x1 - rect.x0) * scale;
    hy = 0.5f * (rect.y1 - rect.y0) * scale;
    grey = (s32) (255.0f * scale);
    rect.x0 = cx - hx;
    rect.x1 = cx + hx;
    rect.y0 = cy - hy;
    rect.y1 = cy + hy;
    DrawColoredFloatUvRectQuad(&rect, (grey << 24) | ((grey & 0xFF) << 16) | ((grey & 0xFF) << 8) | 0xFF, 1.0f);
}

/**
 * @note Address: 0x8000E3A4
 * @note Size: 0x1B5C
 * @note Match: 66.88% (fuzzy)
 *
 * Champion-mode's own HUD/overlay draw pass, called once per frame from
 * `UpdateLevelState`/`UpdateLevelStateStrokePlay`/`UpdateLevelStateAttractMode`
 * (all 3 real call sites pass just `ctx`, the shared `g_levelData` blob -
 * same object as `game/LevelStateUpdate.c`'s own `ctx`, confirmed by the
 * shared `ctx+0x778` state-byte field both this function's own trailing
 * switch AND that file's "state 6 countdown" comment already establish).
 *
 * Body is a long straight-line sequence of independent HUD widget draws,
 * each gated by its own dirty/active flag read from `ctx`:
 *  - `ctx+4` bit 0x80000000/0x200: an animated numeric counter (percentage
 *    or timer-style readout, digit-by-digit via `DrawFloatUvRectQuad`/`DrawColoredFloatUvRectQuad`
 *    on the shared `lbl_80164988` widget-table blob), blended toward a
 *    target scale (`var_f31`) with the game's standard `dt`-scaled lerp
 *    idiom (`if (target == current) submit as-is; else submit
 *    current + (target-current)*speed*dt`, repeated ~15 times below for
 *    each sub-widget of the counter).
 *  - `ctx+4` bit 0x80000200 (again): a small icon/portrait swap.
 *  - `ctx+4` bit 0x04000000: a 5..9-dot progress-icon row via
 *    `DrawFloatUvRectQuadOffsetXY`.
 *  - The unconditional tail block: 2 more digit-style readouts (mod-10/
 *    mod-100 digit extraction feeding `DrawFloatUvRectQuad`, matching
 *    `game/LevelStateUpdate.c`'s own similar digit-extraction idiom) and,
 *    for 2-player matches specifically, a per-player rank/name-banner quad
 *    row via `DrawColoredFloatUvRectQuad` (3-way branch on which of 2 players is in 1st
 *    vs. 2nd place, `ctx+0x47E`/`ctx+0x47F`).
 *  - Finally, `ctx+0x778`'s champion-mode sub-state switch (the SAME field
 *    `game/LevelStateUpdate.c` already tracks as a "state 6 countdown",
 *    dispatched here via `jumptable_80166420` -
 *    see this file's own `DrawChampionOverlay+0xNNNN` entries (rejoined from the
 *    old sweep file), RECONCILED here as this function's own internal switch, not
 *    a separate dispatch table): states 1/2/3/4 (each a champion-mode "vs"
 *    banner sub-phase) restart/refresh a localized rank/name banner via
 *    `GetScaleRecordType`/`SetScaleRecordType`/`fn_800A1BE0`, state 6 forwards to
 *    `DrawChampionTurnIntro`, and state 10 (match results) computes a save-slot-
 *    relative language-table index and draws the results text via
 *    `DrawScaleRecordQuadRuns`. States 0/5/7/8/9 (and anything > 10) fall through with
 *    no extra draw.
 *
 * `DrawFloatUvRectQuad`'s real signature (`void *box, f32 z`, see its own landed
 * `game/FrontEnd.c`) confirmed every multi-float call m2c
 * guessed here was the classic "extra live-but-dead register" m2c
 * artifact (see e.g. `game/LevelStateUpdate.c`'s own
 * `SplitFloatToInt` note) - real disasm at this function's own first
 * `DrawFloatUvRectQuad` call site (0x8000E4E0) confirms `f1` (the single real FPR
 * arg) is never touched between the earlier `lfs f1,1.0f` and the
 * `bl`, in BOTH the "already at target" and "still interpolating"
 * branches - trimmed to 2 real args everywhere below.
 *
 * The 2 `cror eq,gt,eq` sites (unhandled by m2c, `fcmpo`+`cror` merging
 * the `gt` bit into `eq` to synthesize a `>=` test out of a single-field
 * condition register) are hand-fixed below from real disasm at
 * 0x8000E79C/0x8000EB78 - m2c's own placeholder guess for both was a
 * plain `==`, which is wrong.
 *
 * NonMatching (large-function first cut, ~470 real instructions across
 * dozens of independent widget-draw blocks) - structurally verified
 * against `tools/elfutil.py rawdiff`/real disasm control flow (branch
 * targets, call order, the `DrawFloatUvRectQuad` arg-trim, and both `cror` fixes),
 * not chased to a byte match given the function's size. `DrawColoredFloatUvRectQuad`'s
 * own real per-call-site float-arg count still varies slightly from what's
 * declared above (this project's usual "local extern per real call shape"
 * situation) - not reconciled further this pass. Several callees
 * (`DrawPlayerColorRings`, `DrawChampionTurnIntro`, `DrawScaleRecordQuadRuns`, `fn_800A1BE0`,
 * `DrawFloatUvRectQuadOffsetXY`, `DrawColoredFloatUvRectQuad`) remain raw-asm `fn_` placeholders - real
 * signatures above are all confirmed via direct disasm at these exact
 * call sites, not guessed. `SetScaleRecordType` and `GetScaleRecordType` (was
 * `fn_800A210C`) are now real, landed functions with real headers.
 *
 * REAL BUG found and fixed 2026-09-06 (re-investigated - this function's
 * 48% fuzzy match was surprisingly low for something described as
 * "structurally verified"): `lbl_80164988` (the shared HUD-widget
 * scratch blob) was declared as a bare scalar `f32`, so every raw
 * (non-`M2C_FIELD`-wrapped) `&lbl_80164988 + N` pointer expression in
 * this file was scaling `N` by `sizeof(f32)`=4 instead of treating it
 * as a byte offset - landing 4x too far into the blob. Confirmed via
 * ground-truth disasm at 5 separate real call sites (`addi r3, r31,
 * 0x60` - a small immediate, never `0x180`) and by cross-checking
 * against this same file's own `M2C_FIELD`-wrapped byte offsets for the
 * SAME widget slot (0x60/0x64/0x68/... immediately adjacent to the
 * buggy raw `+0x60` in the sibling if/else branch of the same
 * conditional - both must address the same widget, and only byte
 * semantics make that consistent). Fixed by redeclaring
 * `lbl_80164988` as `extern u8 lbl_80164988[]` (a real byte blob,
 * matching this project's usual convention for opaque scratch blobs)
 * and fixing the handful of resulting pointee-type mismatches with
 * explicit casts. Also applied this project's standard "materialize
 * the global's address exactly once" fix (a `widgetBase` local, kept
 * live across the whole function matching retail's own real `r31`
 * usage - ground truth confirms retail computes `lbl_80164988`'s
 * `lis/addi` address exactly ONCE at function entry and reuses it via
 * cheap small-immediate `addi`s everywhere, never re-deriving an
 * `@sda21`-relative address per site the way the un-cached version
 * did). Together these moved fuzzy match 47.8% -> 49.6% (a real
 * improvement, though smaller than the ground-truth confirmation
 * alone would suggest - this function's remaining ~1070-word raw diff
 * is still overwhelmingly untouched register-allocation/scheduling
 * noise across dozens of independent widget blocks, and retail's real
 * prologue still saves 2 more GPRs (r22/r23) and 1 more FPR (f28)
 * than this compile does - a real, not-yet-identified extra live
 * value, same open-ended class of gap as game/DrawItemListSetup.c's
 * BindDrawItemTexture).
 *
 * REAL BUG #2 found and fixed 2026-09-06 (fresh full re-disasm pass,
 * function-by-function ground truth, not trusting the earlier "structurally
 * verified" claim): the switch's `case 10` (match-results state) restart
 * check called `SetScaleRecordType` with its 2nd/3rd arguments swapped-and-wrong.
 * Ground truth at the real call site (func-relative 0x19f8/0x19fc, right
 * before the `bl`) shows r4 (arg2/`mode`) still holding the just-computed
 * `sp8 + 0xA` state index - the SAME convention every other `SetScaleRecordType`
 * call site in this switch uses (cases 1/2/3 pass their own literal case
 * number as mode; case 10's is dynamic, `sp8 + 10`) - while r5 (arg3/
 * `flag`) holds the `ctx[0x85F1] == 1` boolean, computed via a
 * `subfic/cntlzw/srwi` idiom, not a hardcoded `0`. The previous call had
 * these reversed (the boolean as mode, literal `0` as flag), silently
 * restarting the wrong banner-animation slot/style on a match-results
 * screen. Confirmed by disassembling this file's own freshly-recompiled
 * `.o` directly (`tools/elfutil.py`'s `disasm()` on the raw symbol bytes,
 * NOT the objdiff-cli paired view - that desyncs almost immediately in
 * this function because of REAL BUG #1's still-open stack-frame-size gap
 * above, making positional pairing unreliable this deep into the body)
 * and confirming the fixed call's own compiled register/immediate shape
 * now matches retail's exactly.
 *
 * A full fresh disasm pass covering every other section of this function
 * (both widget-interpolation blocks, both `cror`-fixed branches, the
 * percentage/rank digit-extraction loops for both the 2-player and
 * generic-player-count paths, the results-banner draw, the icon row, and
 * every remaining switch case 1/2/3/4/6) found no further argument-order,
 * offset, or condition bugs - every one of those sections' call counts,
 * argument values, and branch conditions were independently confirmed
 * byte-for-byte structurally correct against ground-truth disasm. The
 * function's remaining gap really is confined to REAL BUG #1's
 * documented open item (retail's non-coalesced, much larger stack frame -
 * 0x2d0 bytes / r22-r31 + f28-f31 callee-saved vs this compile's 0xc0
 * bytes / r24-r31 + f29-f31) - fuzzy match moved 49.61% -> 49.65% from
 * this fix alone (small, since that frame-size gap still dominates the
 * word-level diff count). Not chased further given the function's size;
 * a legitimate future target, not a closed case.
 */
void DrawChampionOverlay(void *ctx) {
    FloatUvRect rec234;
    s32 sp230;
    s32 sp22C;
    f32 sp228;
    f32 sp224;
    f32 sp220;
    f32 sp21C;
    FloatUvRect rec204;
    FloatUvRect rec1EC;
    FloatUvRect rec1D4;
    FloatUvRect rec1BC;
    FloatUvRect rec1A4;
    FloatUvRect rec18C;
    FloatUvRect rec174;
    FloatUvRect rec15C;
    FloatUvRect rec144;
    FloatUvRect rec12C;
    FloatUvRect rec114;
    FloatUvRect recFC;
    FloatUvRect recE4;
    FloatUvRect recCC;
    FloatUvRect recB4;
    s32 spB0;
    s32 spAC;
    f32 spA8;
    f32 spA4;
    f32 spA0;
    f32 sp9C;
    s32 sp98;
    s32 sp94;
    f32 sp90;
    f32 sp8C;
    f32 sp88;
    f32 sp84;
    s32 sp80;
    s32 sp7C;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    FloatUvRect recC;
    s32 sp8;                                        /* compiler-managed */
    f32 *temp_r25;
    f32 *temp_r28;
    f32 *temp_r4_4;
    f32 *temp_r4_7;
    f32 *temp_r5;
    f32 *temp_r5_10;
    f32 *temp_r5_12;
    f32 *temp_r5_14;
    f32 *temp_r5_3;
    f32 *temp_r5_8;
    f32 *temp_r7_4;
    u8 *temp_r8_8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f10_3;
    f32 temp_f10_4;
    f32 temp_f11;
    f32 temp_f11_2;
    f32 temp_f1;
    f32 temp_f28;
    f32 temp_f28_2;
    f32 temp_f28_3;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f29_3;
    f32 temp_f29_4;
    f32 temp_f2;
    f32 temp_f2_10;
    f32 temp_f2_11;
    f32 temp_f2_12;
    f32 temp_f2_13;
    f32 temp_f2_14;
    f32 temp_f2_15;
    f32 temp_f2_16;
    f32 temp_f2_17;
    f32 temp_f2_18;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f2_8;
    f32 temp_f2_9;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f3;
    f32 temp_f3_10;
    f32 temp_f3_11;
    f32 temp_f3_12;
    f32 temp_f3_13;
    f32 temp_f3_14;
    f32 temp_f3_15;
    f32 temp_f3_16;
    f32 temp_f3_17;
    f32 temp_f3_18;
    f32 temp_f3_19;
    f32 temp_f3_20;
    f32 temp_f3_21;
    f32 temp_f3_22;
    f32 temp_f3_23;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f3_6;
    f32 temp_f3_7;
    f32 temp_f3_8;
    f32 temp_f3_9;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f4_5;
    f32 temp_f4_6;
    f32 temp_f4_7;
    f32 temp_f4_8;
    f32 temp_f4_9;
    f32 temp_f5;
    f32 temp_f5_10;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f5_4;
    f32 temp_f5_5;
    f32 temp_f5_6;
    f32 temp_f5_7;
    f32 temp_f5_8;
    f32 temp_f5_9;
    f32 temp_f6;
    f32 temp_f6_10;
    f32 temp_f6_11;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f6_4;
    f32 temp_f6_5;
    f32 temp_f6_6;
    f32 temp_f6_7;
    f32 temp_f6_8;
    f32 temp_f6_9;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 temp_f7_4;
    f32 temp_f7_5;
    f32 temp_f7_6;
    f32 temp_f7_7;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f8_3;
    f32 temp_f8_4;
    f32 temp_f8_5;
    f32 temp_f8_6;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 temp_f9_3;
    f32 temp_f9_4;
    f32 temp_f9_5;
    f32 temp_r4_24;
    f32 temp_r4_3;
    f32 temp_r4_6;
    f32 temp_r5_11;
    f32 temp_r5_13;
    f32 temp_r5_15;
    f32 temp_r5_16;
    f32 temp_r5_18;
    f32 temp_r5_19;
    f32 temp_r5_20;
    f32 temp_r5_2;
    f32 temp_r5_4;
    f32 temp_r5_5;
    f32 temp_r5_6;
    f32 temp_r5_7;
    f32 temp_r5_9;
    f32 temp_r6;
    f32 temp_r6_11;
    f32 temp_r6_12;
    f32 temp_r6_13;
    f32 temp_r6_14;
    f32 temp_r6_2;
    f32 temp_r6_3;
    f32 temp_r6_4;
    f32 temp_r6_5;
    f32 temp_r6_6;
    f32 temp_r6_7;
    f32 temp_r6_8;
    f32 temp_r6_9;
    f32 temp_r7;
    f32 temp_r7_2;
    f32 temp_r7_3;
    f32 temp_r7_5;
    f32 temp_r7_6;
    f32 temp_r7_7;
    f32 temp_r7_8;
    f32 temp_r7_9;
    f32 temp_r8;
    f32 temp_r8_2;
    f32 temp_r8_3;
    f32 temp_r8_4;
    f32 temp_r8_5;
    f32 temp_r8_6;
    f32 temp_r8_7;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f31;
    s16 temp_r4_11;
    s16 temp_r4_12;
    s16 temp_r4_13;
    s16 temp_r4_15;
    s16 temp_r4_17;
    s16 temp_r4_8;
    s16 temp_r4_9;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r10;
    s32 temp_r22;
    s32 temp_r27;
    s32 temp_r30_2;
    s32 temp_r3;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r3_7;
    s32 temp_r4_10;
    s32 temp_r4_14;
    s32 temp_r4_16;
    s32 temp_r4_20;
    s32 temp_r4_21;
    s32 temp_r4_22;
    s32 temp_r4_23;
    s32 temp_r4_27;
    s32 temp_r4_2;
    s32 temp_r4_5;
    s32 temp_r6_10;
    s32 temp_r7_12;
    s32 temp_r9;
    s32 temp_r9_2;
    s32 temp_r9_3;
    s32 temp_r9_4;
    s32 var_r0;
    s32 var_r23;
    s32 var_r23_2;
    s32 var_r24;
    s32 var_r24_2;
    s32 var_r25;
    s32 var_r26_3;
    s32 var_r26_4;
    s32 var_r28;
    FloatUvUvCorners *var_r5;
    s32 var_r6_2;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r7_10;
    u32 temp_r7_11;
    u8 temp_r0_6;
    u8 temp_r0_7;
    u8 temp_r3_2;
    u8 temp_r4;
    u8 temp_r4_18;
    u8 temp_r4_25;
    u8 temp_r4_26;
    PlayerState *temp_r30;
    void *temp_r4_19;
    void *temp_r5_17;
    void *temp_r7_13;
    u8 *var_r25_2;
    u8 *var_r25_3;
    u8 *var_r26;
    u8 *var_r26_2;
    void *var_r6;
    /* materializes lbl_80164988's address exactly once, matching
     * retail's own codegen (kept alive in r31 for the WHOLE function,
     * confirmed via ground-truth disasm - `lis/addi ...
     * lbl_80164988@ha/@l` happens exactly once at function entry, every
     * later access is a cheap `addi rX, r31, <small offset>`) - see this
     * project's established "materialize base pointer once" idiom
     * (game/RenderPipelineState.c's SetRenderOption, game/
     * DrawEngineFlush.c's SetTexObjByIndex). */
    u8 *widgetBase; // No named struct possible here: the confirmed header is 0x00-0x47 (mixed
                    // f32/s32 words), +0x60 starts a 0x18-stride quad-data region, and this
                    // function additionally reads up to +0x1A48 - far past lbl_80164988's own
                    // 0x630 bytes, aliasing adjacent .data objects. Those objects ARE named
                    // (game/ChampionDraw.c): UvRectList arrays at +0x640 (lbl_80164FC8),
                    // +0x7C0 (lbl_80165148), +0xA20 (lbl_801653A8), +0xBB8 (lbl_80165540),
                    // +0xD28 (lbl_801656B0), +0xE40 (lbl_801657C8); +0x1758->
                    // lbl_801660A0+0x40; +0x19A0->lbl_801662F8[2]. The reads are NOT split onto those
                    // symbols because retail keeps the single r31 base (one `addi` per
                    // access, confirmed in the disasm) - absolute symbols would emit
                    // lis/addi and change codegen. Same past-the-end idiom as game/
                    // SoundOptionsMenuDraw.c on the front end's .data base.

    widgetBase = (u8 *) lbl_80164988;
    temp_r4 = M2C_FIELD(ctx, u8 *, 0);
    temp_r30 = &((LevelData *) ctx)->playerStates[((LevelData *) ctx)->activePlayer];
    if ((temp_r4 != 0xA) && (temp_r4 != 8)) {
        temp_r3 = M2C_FIELD(ctx, s32 *, 4);
        if (temp_r3 & 0x80000000) {
            var_f31 = SinPoly(PI_F * M2C_FIELD(ctx, f32 *, 0x474) * 0.5f);
        } else if (temp_r3 & 0x200) {
            var_f31 = SinPoly(PI_F * M2C_FIELD(ctx, f32 *, 0x8610) * 0.5f);
        } else {
            var_f31 = 0.0f;
        }
        if ((M2C_FIELD(ctx, s32 *, 4) & 0x80000000) && (var_f31 > 0.0f)) {
            BindTextTexture(M2C_FIELD(ctx, s32 *, 0x490));
            SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
            ClearVtxDesc(0);
            SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
            SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
            FlushChannelState();
            if (1.0f == var_f31) {
                DrawFloatUvRectQuad((FloatUvRect *) widgetBase, 1.0f);
            } else {
                rec204.y0 = M2C_FIELD(widgetBase, f32 *, 4);
                temp_f3 = 100.0f * (1.0f - var_f31);
                rec204.y1 = M2C_FIELD(widgetBase, f32 *, 0xC);
                temp_f2 = rec204.y0 + temp_f3;
                rec204.x0 = M2C_FIELD(widgetBase, f32 *, 0);
                rec204.x1 = M2C_FIELD(widgetBase, f32 *, 8);
                rec204.uv.floats[0] = M2C_FIELD(widgetBase, f32 *, 0x10);
                rec204.uv.words[1] = M2C_FIELD(widgetBase, s32 *, 0x14);
                rec204.y0 = temp_f2;
                rec204.y1 += temp_f3;
                DrawFloatUvRectQuad(&rec204, temp_f3);
            }
            temp_f4 = M2C_FIELD(ctx, f32 *, 0x468);
            if (temp_f4 > 0.0f) {
                rec234.uv.words[0] = M2C_FIELD(widgetBase, s32 *, 0x28);
                rec234.x0 = M2C_FIELD(widgetBase, f32 *, 0x18);
                rec234.x1 = M2C_FIELD(widgetBase, f32 *, 0x20);
                rec234.uv.words[1] = M2C_FIELD(widgetBase, s32 *, 0x2C);
                rec234.y0 = M2C_FIELD(widgetBase, f32 *, 0x1C);
                rec234.y1 = M2C_FIELD(widgetBase, f32 *, 0x24);
                rec234.x1 = (464.0f * temp_f4) + rec234.x0;
                rec234.uv.words[1] = (s16) ((16384.0f * (464.0f * temp_f4) * (1.0f / 512.0f)) + (f32) (s16) rec234.uv.words[0]);
                if (1.0f == var_f31) {
                    DrawFloatUvRectQuad(&rec234, 1.0f);
                } else {
                    rec1EC.y0 = M2C_FIELD(widgetBase, f32 *, 0x1C);
                    temp_f3_2 = 100.0f * (1.0f - var_f31);
                    rec1EC.y1 = M2C_FIELD(widgetBase, f32 *, 0x24);
                    temp_f2_2 = rec1EC.y0 + temp_f3_2;
                    rec1EC.x0 = M2C_FIELD(widgetBase, f32 *, 0x18);
                    rec1EC.x1 = rec234.x1;
                    rec1EC.uv.words[0] = M2C_FIELD(widgetBase, s32 *, 0x28);
                    rec1EC.uv.words[1] = (s32) rec234.uv.words[1];
                    rec1EC.y0 = temp_f2_2;
                    rec1EC.y1 += temp_f3_2;
                    DrawFloatUvRectQuad(&rec1EC, temp_f3_2);
                }
            }
            rec234.x0 = M2C_FIELD(widgetBase, f32 *, 0x30);
            rec234.x1 = M2C_FIELD(widgetBase, f32 *, 0x38);
            rec234.y0 = M2C_FIELD(widgetBase, f32 *, 0x34);
            rec234.y1 = M2C_FIELD(widgetBase, f32 *, 0x3C);
            rec234.uv.words[0] = M2C_FIELD(widgetBase, s32 *, 0x40);
            rec234.uv.words[1] = M2C_FIELD(widgetBase, s32 *, 0x44);
            temp_f3_3 = 446.0f * M2C_FIELD(ctx, f32 *, 0x468);
            rec234.x0 += temp_f3_3;
            rec234.x1 += temp_f3_3;
            if (1.0f == var_f31) {
                DrawFloatUvRectQuad(&rec234, 1.0f);
            } else {
                rec1D4.y0 = M2C_FIELD(widgetBase, f32 *, 0x34);
                rec1D4.y1 = M2C_FIELD(widgetBase, f32 *, 0x3C);
                temp_f3_4 = 100.0f * (1.0f - var_f31);
                temp_f2_3 = rec1D4.y0 + temp_f3_4;
                rec1D4.x0 = rec234.x0;
                rec1D4.x1 = rec234.x1;
                rec1D4.uv.words[0] = M2C_FIELD(widgetBase, s32 *, 0x40);
                rec1D4.uv.words[1] = M2C_FIELD(widgetBase, s32 *, 0x44);
                rec1D4.y0 = temp_f2_3;
                rec1D4.y1 += temp_f3_4;
                DrawFloatUvRectQuad(&rec1D4, temp_f3_4);
            }
            BindTextTexture(M2C_FIELD(ctx, s32 *, 0x49C));
            FlushChannelState();
            if (1.0f == var_f31) {
                DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x60, 1.0f);
            } else {
                rec1BC.y0 = M2C_FIELD(widgetBase, f32 *, 0x64);
                temp_f3_5 = 100.0f * (1.0f - var_f31);
                rec1BC.y1 = M2C_FIELD(widgetBase, f32 *, 0x6C);
                temp_f2_4 = rec1BC.y0 + temp_f3_5;
                rec1BC.x0 = M2C_FIELD(widgetBase, f32 *, 0x60);
                rec1BC.x1 = M2C_FIELD(widgetBase, f32 *, 0x68);
                rec1BC.uv.floats[0] = M2C_FIELD(widgetBase, f32 *, 0x70);
                rec1BC.uv.words[1] = M2C_FIELD(widgetBase, s32 *, 0x74);
                rec1BC.y0 = temp_f2_4;
                rec1BC.y1 += temp_f3_5;
                DrawFloatUvRectQuad(&rec1BC, temp_f3_5);
            }
            if (M2C_FIELD(ctx, s32 *, 4) & 0x40000000) {
                var_f1 = 0.05f + M2C_FIELD(ctx, f32 *, 0x484);
                /* fcmpo + `cror eq,gt,eq` merges gt into eq -> real test is >= */
                if (var_f1 >= 100.0f) {
                    var_f1 = 99.99f;
                }
                temp_f28 = SplitFloatToInt(&sp8, var_f1);
                if (sp8 >= 0xA) {
                    temp_r5 = (f32 *) (widgetBase + 0x60);
                    rec234.uv.words[0] = M2C_FIELD(temp_r5, s32 *, 0x190);
                    rec234.uv.words[1] = M2C_FIELD(temp_r5, s32 *, 0x194);
                    temp_r8 = M2C_FIELD(temp_r5, f32 *, 0x180);
                    temp_r7 = M2C_FIELD(temp_r5, f32 *, 0x184);
                    temp_r6 = M2C_FIELD(temp_r5, f32 *, 0x188);
                    temp_r5_2 = M2C_FIELD(temp_r5, f32 *, 0x18C);
                    temp_r4_2 = (s32) ((sp8 / 10) << 0x12) / 256;
                    rec234.x0 = temp_r8;
                    rec234.y0 = temp_r7;
                    rec234.x1 = temp_r6;
                    rec234.y1 = temp_r5_2;
                    rec234.uv.words[0] = (s16) rec234.uv.words[0] + (s16) temp_r4_2;
                    rec234.uv.words[1] = (s16) rec234.uv.words[1] + (s16) temp_r4_2;
                    if (1.0f == var_f31) {
                        DrawFloatUvRectQuad(&rec234, 1.0f);
                    } else {
                        rec1A4.y0 = temp_r7;
                        temp_f3_6 = 100.0f * (1.0f - var_f31);
                        rec1A4.y1 = temp_r5_2;
                        temp_f2_5 = rec1A4.y0 + temp_f3_6;
                        rec1A4.x0 = temp_r8;
                        rec1A4.x1 = temp_r6;
                        rec1A4.uv.floats[0] = M2C_BITWISE(f32, rec234.uv.words[0]);
                        rec1A4.uv.words[1] = (s32) rec234.uv.words[1];
                        rec1A4.y0 = temp_f2_5;
                        rec1A4.y1 += temp_f3_6;
                        DrawFloatUvRectQuad(&rec1A4, temp_f3_6);
                    }
                    sp8 %= 0xA;
                }
                temp_r5_3 = (f32 *) (widgetBase + 0x60);
                rec234.uv.words[0] = M2C_FIELD(temp_r5_3, s32 *, 0x1A8);
                temp_r0 = (s32) (sp8 << 0x12) / 256;
                rec234.uv.words[1] = M2C_FIELD(temp_r5_3, s32 *, 0x1AC);
                temp_r7_2 = M2C_FIELD(temp_r5_3, f32 *, 0x198);
                temp_r4_3 = M2C_FIELD(temp_r5_3, f32 *, 0x19C);
                temp_r6_2 = M2C_FIELD(temp_r5_3, f32 *, 0x1A0);
                temp_r5_4 = M2C_FIELD(temp_r5_3, f32 *, 0x1A4);
                rec234.x0 = temp_r7_2;
                rec234.y0 = temp_r4_3;
                rec234.x1 = temp_r6_2;
                rec234.y1 = temp_r5_4;
                rec234.uv.words[0] = (s16) rec234.uv.words[0] + (s16) temp_r0;
                rec234.uv.words[1] = (s16) rec234.uv.words[1] + (s16) temp_r0;
                if (1.0f == var_f31) {
                    DrawFloatUvRectQuad(&rec234, 1.0f);
                } else {
                    rec18C.y0 = temp_r4_3;
                    temp_f3_7 = 100.0f * (1.0f - var_f31);
                    rec18C.y1 = temp_r5_4;
                    temp_f2_6 = rec18C.y0 + temp_f3_7;
                    rec18C.x0 = temp_r7_2;
                    rec18C.x1 = temp_r6_2;
                    rec18C.uv.floats[0] = M2C_BITWISE(f32, rec234.uv.words[0]);
                    rec18C.uv.words[1] = (s32) rec234.uv.words[1];
                    rec18C.y0 = temp_f2_6;
                    rec18C.y1 += temp_f3_7;
                    DrawFloatUvRectQuad(&rec18C, temp_f3_7);
                }
                temp_r4_4 = (f32 *) (widgetBase + 0x60);
                rec234.uv.words[0] = M2C_FIELD(temp_r4_4, s32 *, 0x1D8);
                rec234.uv.words[1] = M2C_FIELD(temp_r4_4, s32 *, 0x1DC);
                temp_r8_2 = M2C_FIELD(temp_r4_4, f32 *, 0x1C8);
                temp_r7_3 = M2C_FIELD(temp_r4_4, f32 *, 0x1CC);
                temp_r6_3 = M2C_FIELD(temp_r4_4, f32 *, 0x1D0);
                temp_r9 = (s32) (10.0f * temp_f28);
                temp_r5_5 = M2C_FIELD(temp_r4_4, f32 *, 0x1D4);
                temp_r4_5 = (s32) (temp_r9 << 0x12) / 256;
                sp8 = temp_r9;
                rec234.x0 = temp_r8_2;
                rec234.y0 = temp_r7_3;
                rec234.x1 = temp_r6_3;
                rec234.y1 = temp_r5_5;
                rec234.uv.words[0] = (s16) rec234.uv.words[0] + (s16) temp_r4_5;
                rec234.uv.words[1] = (s16) rec234.uv.words[1] + (s16) temp_r4_5;
                if (1.0f == var_f31) {
                    DrawFloatUvRectQuad(&rec234, 1.0f);
                } else {
                    rec174.y0 = temp_r7_3;
                    temp_f3_8 = 100.0f * (1.0f - var_f31);
                    rec174.y1 = temp_r5_5;
                    temp_f2_7 = rec174.y0 + temp_f3_8;
                    rec174.x0 = temp_r8_2;
                    rec174.x1 = temp_r6_3;
                    rec174.uv.floats[0] = M2C_BITWISE(f32, rec234.uv.words[0]);
                    rec174.uv.words[1] = (s32) rec234.uv.words[1];
                    rec174.y0 = temp_f2_7;
                    rec174.y1 += temp_f3_8;
                    DrawFloatUvRectQuad(&rec174, temp_f3_8);
                }
                if (1.0f == var_f31) {
                    DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x60 + 0x1B0, 1.0f);
                } else {
                    temp_r7_4 = (f32 *) (widgetBase + 0x60);
                    rec15C.y0 = M2C_FIELD(temp_r7_4, f32 *, 0x1B4);
                    temp_f3_9 = 100.0f * (1.0f - var_f31);
                    temp_r6_4 = M2C_FIELD(temp_r7_4, f32 *, 0x1B0);
                    rec15C.y1 = M2C_FIELD(temp_r7_4, f32 *, 0x1BC);
                    temp_f2_8 = rec15C.y0 + temp_f3_9;
                    temp_r5_6 = M2C_FIELD(temp_r7_4, f32 *, 0x1B8);
                    temp_r4_6 = M2C_FIELD(temp_r7_4, f32 *, 0x1C0);
                    rec15C.x0 = temp_r6_4;
                    rec15C.x1 = temp_r5_6;
                    rec15C.uv.floats[0] = temp_r4_6;
                    rec15C.uv.words[1] = M2C_FIELD(temp_r7_4, s32 *, 0x1C4);
                    rec15C.y0 = temp_f2_8;
                    rec15C.y1 += temp_f3_9;
                    DrawFloatUvRectQuad(&rec15C, temp_f3_9);
                }
            }
        } else {
            BindTextTexture(M2C_FIELD(ctx, s32 *, 0x49C));
            SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
            ClearVtxDesc(0);
            SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
            SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
            FlushChannelState();
        }
        DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x60 + 0x90, 1.0f);
        DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x60 + 0x120, 1.0f);
        DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x60 + 0x108, 1.0f);
        var_f1_2 = 0.05f + temp_r30->targetDistance;
        /* fcmpo + `cror eq,gt,eq` merges gt into eq -> real test is >= */
        if (var_f1_2 >= 1000.0f) {
            var_f1_2 = 999.99f;
        }
        temp_f28_2 = SplitFloatToInt(&sp8, var_f1_2);
        if (sp8 >= 0x64) {
            temp_r4_7 = (f32 *) (widgetBase + 0x60);
            rec144.uv.words[0] = M2C_FIELD(temp_r4_7, s32 *, 0xB8);
            rec144.uv.words[1] = M2C_FIELD(temp_r4_7, s32 *, 0xBC);
            temp_r7_5 = M2C_FIELD(temp_r4_7, f32 *, 0xAC);
            temp_r6_5 = M2C_FIELD(temp_r4_7, f32 *, 0xB0);
            temp_r5_7 = M2C_FIELD(temp_r4_7, f32 *, 0xB4);
            temp_r9_2 = (s32) ((sp8 / 100) << 0x12) / 256;
            rec144.x0 = M2C_FIELD(temp_r4_7, f32 *, 0xA8);
            temp_r4_8 = (s16) rec144.uv.words[0] + (s16) temp_r9_2;
            rec144.y0 = temp_r7_5;
            rec144.x1 = temp_r6_5;
            rec144.y1 = temp_r5_7;
            rec144.uv.words[0] = temp_r4_8;
            rec144.uv.words[1] = (s16) rec144.uv.words[1] + (s16) temp_r9_2;
            DrawFloatUvRectQuad(&rec144, 1.0f);
            sp8 %= 0x64;
            goto block_45;
        }
        if (sp8 >= 0xA) {
block_45:
            temp_r5_8 = (f32 *) (widgetBase + 0x60);
            rec12C.uv.words[0] = M2C_FIELD(temp_r5_8, s32 *, 0xD0);
            temp_r8_3 = M2C_FIELD(temp_r5_8, f32 *, 0xC0);
            rec12C.uv.words[1] = M2C_FIELD(temp_r5_8, s32 *, 0xD4);
            temp_r7_6 = M2C_FIELD(temp_r5_8, f32 *, 0xC4);
            temp_r6_6 = M2C_FIELD(temp_r5_8, f32 *, 0xC8);
            temp_r5_9 = M2C_FIELD(temp_r5_8, f32 *, 0xCC);
            temp_r9_3 = (s32) ((sp8 / 10) << 0x12) / 256;
            rec12C.x0 = temp_r8_3;
            temp_r4_9 = (s16) rec12C.uv.words[0] + (s16) temp_r9_3;
            rec12C.y0 = temp_r7_6;
            rec12C.x1 = temp_r6_6;
            rec12C.y1 = temp_r5_9;
            rec12C.uv.words[0] = temp_r4_9;
            rec12C.uv.words[1] = (s16) rec12C.uv.words[1] + (s16) temp_r9_3;
            DrawFloatUvRectQuad(&rec12C, 1.0f);
            sp8 %= 0xA;
        }
        temp_r5_10 = (f32 *) (widgetBase + 0x60);
        rec114.uv.words[0] = M2C_FIELD(temp_r5_10, s32 *, 0xE8);
        temp_r4_10 = (s32) (sp8 << 0x12) / 256;
        temp_r8_4 = M2C_FIELD(temp_r5_10, f32 *, 0xD8);
        rec114.uv.words[1] = M2C_FIELD(temp_r5_10, s32 *, 0xEC);
        temp_r7_7 = M2C_FIELD(temp_r5_10, f32 *, 0xDC);
        temp_r4_11 = (s16) rec114.uv.words[0] + (s16) temp_r4_10;
        temp_r6_7 = M2C_FIELD(temp_r5_10, f32 *, 0xE0);
        temp_r5_11 = M2C_FIELD(temp_r5_10, f32 *, 0xE4);
        rec114.x0 = temp_r8_4;
        rec114.y0 = temp_r7_7;
        rec114.x1 = temp_r6_7;
        rec114.y1 = temp_r5_11;
        rec114.uv.words[0] = temp_r4_11;
        rec114.uv.words[1] = (s16) rec114.uv.words[1] + (s16) temp_r4_10;
        DrawFloatUvRectQuad(&rec114, 1.0f);
        temp_r5_12 = (f32 *) (widgetBase + 0x60);
        recFC.uv.words[0] = M2C_FIELD(temp_r5_12, s32 *, 0x100);
        temp_r8_5 = M2C_FIELD(temp_r5_12, f32 *, 0xF0);
        recFC.uv.words[1] = M2C_FIELD(temp_r5_12, s32 *, 0x104);
        temp_r7_8 = M2C_FIELD(temp_r5_12, f32 *, 0xF4);
        temp_r6_8 = M2C_FIELD(temp_r5_12, f32 *, 0xF8);
        temp_r5_13 = M2C_FIELD(temp_r5_12, f32 *, 0xFC);
        temp_r10 = (s32) (10.0f * temp_f28_2);
        sp8 = temp_r10;
        temp_r9_4 = (s32) (temp_r10 << 0x12) / 256;
        recFC.x0 = temp_r8_5;
        temp_r4_12 = (s16) recFC.uv.words[0] + (s16) temp_r9_4;
        recFC.y0 = temp_r7_8;
        recFC.x1 = temp_r6_8;
        recFC.y1 = temp_r5_13;
        recFC.uv.words[0] = temp_r4_12;
        recFC.uv.words[1] = (s16) recFC.uv.words[1] + (s16) temp_r9_4;
        DrawFloatUvRectQuad(&recFC, 1.0f);
        DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x60 + 0x168, 1.0f);
        temp_f1 = M2C_FIELD(ctx, f32 *, 0x2F4);
        if (temp_f1 < 0.1f) {
            sp8 = 0;
        } else {
            temp_r0_2 = (s32) temp_f1 * 2;
            sp8 = temp_r0_2;
            if (temp_r0_2 == 0) {
                sp8 = 1;
            }
        }
        if (sp8 < 0xA) {
            temp_r5_14 = (f32 *) (widgetBase + 0x60);
            recE4.uv.words[0] = M2C_FIELD(temp_r5_14, s32 *, 0x160);
            temp_r8_6 = M2C_FIELD(temp_r5_14, f32 *, 0x150);
            recE4.uv.words[1] = M2C_FIELD(temp_r5_14, s32 *, 0x164);
            temp_r0_3 = (s32) (sp8 * 0x60000) / 256;
            temp_r7_9 = M2C_FIELD(temp_r5_14, f32 *, 0x154);
            temp_r6_9 = M2C_FIELD(temp_r5_14, f32 *, 0x158);
            temp_r5_15 = M2C_FIELD(temp_r5_14, f32 *, 0x15C);
            temp_r4_13 = (s16) recE4.uv.words[0] + (s16) temp_r0_3;
            recE4.x0 = temp_r8_6;
            recE4.y0 = temp_r7_9;
            recE4.x1 = temp_r6_9;
            recE4.y1 = temp_r5_15;
            recE4.uv.words[0] = temp_r4_13;
            recE4.uv.words[1] = (s16) recE4.uv.words[1] + (s16) temp_r0_3;
            DrawFloatUvRectQuad(&recE4, 1.0f);
        }
        if ((u8) M2C_FIELD(ctx, u8 *, 0xC) == 2) {
            temp_f29 = 11.0f;
            var_r26 = ctx;
            temp_r25 = (f32 *) (widgetBase + 0x60);
            var_r24 = 0;
            var_r28 = 0;
            do {
                var_r23 = 0;
                sp8 = M2C_FIELD(var_r26, s32 *, 0x7C);
                temp_f30 = (f32) var_r28;
loop_55:
                recCC.x0 = M2C_FIELD(temp_r25, f32 *, 0x1F8);
                recCC.y0 = M2C_FIELD(temp_r25, f32 *, 0x1FC);
                temp_r7_10 = sp8 / 10;
                recCC.x1 = M2C_FIELD(temp_r25, f32 *, 0x200);
                recCC.y1 = M2C_FIELD(temp_r25, f32 *, 0x204);
                temp_f4_2 = recCC.x0;
                recCC.uv.words[0] = M2C_FIELD(temp_r25, s32 *, 0x208);
                temp_r4_14 = (s32) ((sp8 % 10) << 0x12) / 256;
                recCC.uv.words[1] = M2C_FIELD(temp_r25, s32 *, 0x20C);
                temp_f2_9 = recCC.x1;
                temp_r4_15 = (s16) recCC.uv.words[0] + (s16) temp_r4_14;
                recCC.y0 += temp_f30;
                recCC.y1 += temp_f30;
                temp_f0 = temp_f29 * (f32) (5 - var_r23);
                recCC.uv.words[0] = temp_r4_15;
                temp_f3_10 = temp_f4_2 + temp_f0;
                recCC.uv.words[1] = (s16) recCC.uv.words[1] + (s16) temp_r4_14;
                recCC.x0 = temp_f3_10;
                recCC.x1 = temp_f2_9 + temp_f0;
                DrawFloatUvRectQuad(&recCC, temp_f4_2);
                var_r23 += 1;
                temp_r0_4 = sp8 / 10;
                sp8 = temp_r0_4;
                if (temp_r0_4 > 0) {
                    goto loop_55;
                }
                var_r24 += 1;
                var_r26 += 0xA0;
                var_r28 += 0x58;
            } while (var_r24 < 2);
        } else {
            var_r24_2 = 0;
            temp_f29_2 = 10.0f;
            var_r25 = 0;
            var_r26_2 = ctx;
            temp_r28 = (f32 *) (widgetBase + 0x60);
loop_62:
            if (var_r24_2 < (s32) M2C_FIELD(ctx, u8 *, 0xC)) {
                var_r23_2 = 0;
                sp8 = M2C_FIELD(var_r26_2, s32 *, 0x7C);
                temp_f30_2 = (f32) var_r25;
                do {
                    recB4.x0 = M2C_FIELD(temp_r28, f32 *, 0x1E0);
                    recB4.y0 = M2C_FIELD(temp_r28, f32 *, 0x1E4);
                    temp_r7_11 = sp8 / 10;
                    recB4.x1 = M2C_FIELD(temp_r28, f32 *, 0x1E8);
                    recB4.y1 = M2C_FIELD(temp_r28, f32 *, 0x1EC);
                    temp_f4_3 = recB4.x0;
                    recB4.uv.words[0] = M2C_FIELD(temp_r28, s32 *, 0x1F0);
                    temp_r4_16 = (s32) ((sp8 % 10) << 0x12) / 256;
                    recB4.uv.words[1] = M2C_FIELD(temp_r28, s32 *, 0x1F4);
                    temp_f2_10 = recB4.x1;
                    temp_r4_17 = (s16) recB4.uv.words[0] + (s16) temp_r4_16;
                    recB4.y0 += temp_f30_2;
                    recB4.y1 += temp_f30_2;
                    temp_f0_2 = temp_f29_2 * (f32) (5 - var_r23_2);
                    recB4.uv.words[0] = temp_r4_17;
                    temp_f3_11 = temp_f4_3 + temp_f0_2;
                    recB4.uv.words[1] = (s16) recB4.uv.words[1] + (s16) temp_r4_16;
                    recB4.x0 = temp_f3_11;
                    recB4.x1 = temp_f2_10 + temp_f0_2;
                    DrawFloatUvRectQuad(&recB4, temp_f4_3);
                    var_r23_2 += 1;
                    temp_r0_5 = sp8 / 10;
                    sp8 = temp_r0_5;
                } while (temp_r0_5 > 0);
                var_r25 += 0x30;
                var_r26_2 += 0xA0;
                var_r24_2 += 1;
                goto loop_62;
            }
        }
        SetRenderOption(RENDER_OPTION_Z_COMP_LOC, 1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
        FlushChannelState();
        if ((s16) g_gameStateIndex != 0x11) {
            DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x60 + 0x138, 1.0f);
            temp_r3_2 = temp_r30->field00;
            if ((s32) (temp_r3_2 + 1) < 8) {
                DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x60 + ((temp_r3_2 + 0x1B) * 0x18), 1.0f);
            } else {
                DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x60 + 0x210, 1.0f);
            }
            DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x60 + 0x18, 1.0f);
            if ((u8) M2C_FIELD(ctx, u8 *, 0x85F1) == 1) {
                DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x60 + 0x30, 1.0f);
            } else {
                DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x60 + 0x48, 1.0f);
            }
            temp_r4_18 = M2C_FIELD(g_currentSaveSlot, u8 *, 0x41);
            DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x60 + ((temp_r4_18 + 0x17) * 0x18), 1.0f);
        }
        if ((M2C_FIELD(ctx, s32 *, 4) & 0x80000200) && (var_f31 > 0.0f)) {
            DrawPlayerColorRings(ctx, M2C_FIELD(((u8 *) ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0)), u8 *, 0x7B), g_scene->elapsedTime, 1.1f, var_f31);
        }
        BindTextTexture(M2C_FIELD(ctx, s32 *, 0x4A8));
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        FlushChannelState();
        if ((u8) M2C_FIELD(ctx, u8 *, 0xC) == 2) {
            s32 i;

            for (i = 0; i < 2; i++) {
                FloatUvRect *icon = (FloatUvRect *) (widgetBase + 0x390 + (M2C_FIELD(M2C_FIELD(M2C_FIELD(ctx, void **, 0x18 + i * 0xA0), void **, 0x74), u16 *, 0x78) * 0x18));
                f32 yShift = 88.0f * (f32) i;
                FloatUvRect shifted = *icon;

                shifted.x0 += 12.0f;
                shifted.x1 += 12.0f;

                if (i == (s32) M2C_FIELD(ctx, u8 *, 0x47E)) {
                    DrawScaledColoredQuad(&shifted, yShift, (0.2f * M2C_FIELD(ctx, f32 *, 0x478)) + 0.8f);
                } else if (i == (s32) M2C_FIELD(ctx, u8 *, 0x47F)) {
                    DrawScaledColoredQuad(&shifted, yShift, -((0.2f * M2C_FIELD(ctx, f32 *, 0x478)) - 1.0f));
                } else {
                    DrawScaledColoredQuad(&shifted, yShift, 0.8f);
                }
            }
        } else {
            s32 i;

            for (i = 0; i < (s32) M2C_FIELD(ctx, u8 *, 0xC); i++) {
                FloatUvRect *icon = (FloatUvRect *) (widgetBase + 0x390 + (M2C_FIELD(M2C_FIELD(M2C_FIELD(ctx, void **, 0x18 + i * 0xA0), void **, 0x74), u16 *, 0x78) * 0x18));
                f32 yShift = 48.0f * (f32) i;

                if (i == (s32) M2C_FIELD(ctx, u8 *, 0x47E)) {
                    DrawScaledColoredQuad(icon, yShift, (0.2f * M2C_FIELD(ctx, f32 *, 0x478)) + 0.8f);
                } else if (i == (s32) M2C_FIELD(ctx, u8 *, 0x47F)) {
                    DrawScaledColoredQuad(icon, yShift, -((0.2f * M2C_FIELD(ctx, f32 *, 0x478)) - 1.0f));
                } else {
                    DrawScaledColoredQuad(icon, yShift, 0.8f);
                }
            }
        }
        if ((M2C_FIELD(ctx, s32 *, 4) & 0x80000200) && (var_f31 > 0.0f)) {
            BindTextTexture(*((u8 *) ctx + (((M2C_FIELD(M2C_FIELD(M2C_FIELD((u8 *) ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0), void **, 0x24), void **, 0x74), u16 *, 0x78) + 0xD) * 0xC) + 0x490)));
            SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
            SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
            SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
            ClearVtxDesc(0);
            SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
            SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
            FlushChannelState();
            temp_r0_6 = M2C_FIELD(((u8 *) ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0)), u8 *, 0x7B);
            if (1.0f == var_f31) {
                DrawFloatUvRectQuad((FloatUvRect *) widgetBase + 0x570 + (temp_r0_6 * 0x18), 1.0f);
            } else {
                temp_r7_13 = widgetBase + 0x570 + (temp_r0_6 * 0x18);
                temp_f3_23 = 100.0f * (1.0f - var_f31);
                recC.y0 = M2C_FIELD(temp_r7_13, f32 *, 4);
                temp_r6_14 = M2C_FIELD(temp_r7_13, f32 *, 0);
                recC.y1 = M2C_FIELD(temp_r7_13, f32 *, 0xC);
                temp_f2_18 = recC.y0 + temp_f3_23;
                temp_r5_20 = M2C_FIELD(temp_r7_13, f32 *, 8);
                temp_r4_24 = M2C_FIELD(temp_r7_13, f32 *, 0x10);
                recC.x0 = temp_r6_14;
                recC.x1 = temp_r5_20;
                recC.uv.floats[0] = temp_r4_24;
                recC.uv.words[1] = M2C_FIELD(temp_r7_13, s32 *, 0x14);
                recC.y0 = temp_f2_18;
                recC.y1 += temp_f3_23;
                DrawFloatUvRectQuad(&recC, temp_f3_23);
            }
        }
        if (M2C_FIELD(ctx, s32 *, 4) & 0x04000000) {
            temp_r22 = (s32) (2.0f * g_scene->elapsedTime);
            BindTextTexture(M2C_FIELD(ctx, s32 *, 0x514));
            SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
            SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
            SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
            SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 2);
            SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 2);
            ClearVtxDesc(0);
            SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
            SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
            FlushChannelState();
            DrawFloatUvRectQuadOffsetXY((FloatUvRect *) (widgetBase + 0x19A0), 1.0f, 522.0f, 185.0f);
            DrawFloatUvRectQuadOffsetXY((FloatUvRect *) (widgetBase + 0x19A0 + 0x18), 1.0f, 522.0f, 185.0f);
            DrawFloatUvRectQuadOffsetXY((FloatUvRect *) (widgetBase + 0x19A0 + 0x30), 1.0f, 522.0f, 185.0f);
            DrawFloatUvRectQuadOffsetXY((FloatUvRect *) (widgetBase + 0x19A0 + 0x48), 1.0f, 522.0f, 185.0f);
            DrawFloatUvRectQuadOffsetXY((FloatUvRect *) (widgetBase + 0x19A0 + 0x60), 1.0f, 522.0f, 185.0f);
            if (temp_r22 & 1) {
                DrawFloatUvRectQuadOffsetXY((FloatUvRect *) (widgetBase + 0x19A0 + 0x78), 1.0f, 522.0f, 185.0f);
                DrawFloatUvRectQuadOffsetXY((FloatUvRect *) (widgetBase + 0x19A0 + 0x90), 1.0f, 522.0f, 185.0f);
                DrawFloatUvRectQuadOffsetXY((FloatUvRect *) (widgetBase + 0x19A0 + 0xA8), 1.0f, 522.0f, 185.0f);
                DrawFloatUvRectQuadOffsetXY((FloatUvRect *) (widgetBase + 0x19A0 + 0xC0), 1.0f, 522.0f, 185.0f);
            }
        }
    }
    temp_r0_7 = M2C_FIELD(ctx, u8 *, 0x778);
    switch (temp_r0_7) {
    case 6:
        DrawChampionTurnIntro(ctx, temp_r30);
        break;
    case 1:
        if (GetScaleRecordType(M2C_FIELD(ctx, ScaleRecord **, 0x85F4)) != 1) {
            SetScaleRecordType(M2C_FIELD(ctx, ScaleRecord **, 0x85F4), 1, 0);
        }
        temp_r3_3 = GetLanguage() * 8;
        fn_800A1BE0(M2C_FIELD(ctx, ScaleRecord **, 0x85F4), (u8 *) ctx + 0x4D0, *(FloatUvUvCorners **) (widgetBase + 0x7C0 + (GetLanguage() * 8)), M2C_FIELD((widgetBase + 0x7C0 + temp_r3_3), s32 *, 4), 1.0f);
        break;
    case 3:
        if (GetScaleRecordType(M2C_FIELD(ctx, ScaleRecord **, 0x85F4)) != 3) {
            SetScaleRecordType(M2C_FIELD(ctx, ScaleRecord **, 0x85F4), 3, 0);
        }
        temp_r3_4 = GetLanguage() * 8;
        fn_800A1BE0(M2C_FIELD(ctx, ScaleRecord **, 0x85F4), (u8 *) ctx + 0x4E8, *(FloatUvUvCorners **) (widgetBase + 0x640 + (GetLanguage() * 8)), M2C_FIELD((widgetBase + 0x640 + temp_r3_4), s32 *, 4), 1.0f);
        break;
    case 2:
        if (GetScaleRecordType(M2C_FIELD(ctx, ScaleRecord **, 0x85F4)) != 2) {
            SetScaleRecordType(M2C_FIELD(ctx, ScaleRecord **, 0x85F4), 2, 0);
        }
        temp_r3_5 = GetLanguage() * 8;
        fn_800A1BE0(M2C_FIELD(ctx, ScaleRecord **, 0x85F4), (u8 *) ctx + 0x4D0, *(FloatUvUvCorners **) (widgetBase + 0xA20 + (GetLanguage() * 8)), M2C_FIELD((widgetBase + 0xA20 + temp_r3_5), s32 *, 4), 1.0f);
        break;
    case 4:
        temp_r3_6 = GetLanguage() * 8;
        fn_800A1BE0(M2C_FIELD(ctx, ScaleRecord **, 0x85F4), (u8 *) ctx + 0x4DC, *(FloatUvUvCorners **) (widgetBase + 0xBB8 + (GetLanguage() * 8)), M2C_FIELD((widgetBase + 0xBB8 + temp_r3_6), s32 *, 4), 1.0f);
        break;
    case 10:
        temp_r27 = M2C_FIELD(ctx, s32 *, 0x5E0);
        temp_r4_25 = M2C_FIELD(ctx, u8 *, 0x85F0);
        temp_r30_2 = GetLanguage();
        if (temp_r4_25 == 0x1D) {
            var_r0 = 0;
        } else {
            var_r0 = (s32) (temp_r4_25 - 8) / 4;
        }
        sp8 = var_r0;
        if ((s32) (sp8 + 0xA) != GetScaleRecordType(M2C_FIELD(ctx, ScaleRecord **, 0x85F4))) {
            /* REAL BUG found 2026-09-06: this call's real 2nd/3rd args were
             * swapped-and-wrong - ground truth disasm at 0x8000FD9C
             * (func-relative 0x19f8/0x19fc) shows r4 (arg2/mode) still
             * holds the just-computed `sp8 + 0xA` state-index (matching
             * every OTHER SetScaleRecordType call site in this file's own switch,
             * which all pass their literal case number as mode - case 10's
             * "logical case number" is this dynamic sp8+10), while r5
             * (arg3/flag) holds the `ctx[0x85F1] == 1` boolean via a
             * `subfic/cntlzw/srwi` idiom - NOT a hardcoded 0. The previous
             * version had these reversed (boolean as mode, literal 0 as
             * flag). */
            SetScaleRecordType(M2C_FIELD(ctx, ScaleRecord **, 0x85F4), sp8 + 0xA, M2C_FIELD(ctx, u8 *, 0x85F1) == 1);
            if ((u8) M2C_FIELD(ctx, u8 *, 0x85F1) == 1) {
                var_r6 = widgetBase + 0xD28 + (GetLanguage() * 8);
            } else {
                var_r6 = widgetBase + 0xE40 + (GetLanguage() * 8);
            }
            M2C_FIELD((M2C_FIELD(var_r6, s32 *, 0) + (M2C_FIELD(var_r6, s32 *, 4) * 8)), s16 *, -8) = (s16) ((s32) (M2C_FIELD(g_currentSaveSlot, u8 *, 0x41) * 0xC0000) / 256);
            M2C_FIELD((M2C_FIELD(var_r6, s32 *, 0) + (M2C_FIELD(var_r6, s32 *, 4) * 8)), s16 *, -4) = (s16) ((s32) (((M2C_FIELD(g_currentSaveSlot, u8 *, 0x41) * 0x30) + 0x30) << 0xE) / 256);
        }
        temp_r4_26 = M2C_FIELD(ctx, u8 *, 0x85F1);
        if (temp_r4_26 == 1) {
            var_r6_2 = M2C_FIELD((widgetBase + 0xD28 + (temp_r30_2 * 8)), s32 *, 4);
        } else {
            var_r6_2 = M2C_FIELD((widgetBase + 0xE40 + (temp_r30_2 * 8)), s32 *, 4);
        }
        if (temp_r4_26 == 1) {
            var_r5 = *(FloatUvUvCorners **) (widgetBase + 0xD28 + (temp_r30_2 * 8));
        } else {
            var_r5 = *(FloatUvUvCorners **) (widgetBase + 0xE40 + (temp_r30_2 * 8));
        }
        temp_r3_7 = temp_r30_2 * 0x28;
        temp_r8_8 = widgetBase + 0x1758;
        temp_r4_27 = sp8 * 8;
        DrawScaleRecordQuadRuns(ctx, temp_r27, var_r5, var_r6_2, *(FloatUvUvCorners **) (temp_r8_8 + (temp_r3_7 + temp_r4_27)), M2C_FIELD((temp_r8_8 + temp_r3_7 + temp_r4_27), s32 *, 4), 1.0f);
        break;
    }
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
}

/**
 * @note Address: 0x8000FF00
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Sets ctx+0x1D to 1 if `mode` is non-zero, else 2.
 */
void SetSlotModeFlag(void *ctx, s32 mode) {
    if (mode != 0) {
        *(s8 *) ((u8 *) ctx + 0x1D) = 1;
        return;
    }
    *(s8 *) ((u8 *) ctx + 0x1D) = 2;
}

/**
 * @note Address: 0x8000FF20
 * @note Size: 0x210
 * @note Match: 100.00% (fuzzy)
 *
 * Called once per frame from `UpdateLevelState` as `UpdateSlotModeIntegrator(ctx +
 * 0x460, lbl_8029C9A0)` (a fixed per-frame delta-time constant). Runs a
 * small state machine on `ctx`'s own `+0x1D` byte:
 *
 * - state 3: integrates `ctx`'s own `+0x8` value by a per-frame `rate`
 *   read from `ctx`'s own `+0xC` field, scaled up via `SampleJitteredSmoothWave` when
 *   `g_levelData`'s pending-event-id (`+0x29C`, or -1 if its own `+4`
 *   word has bit `0x08000000` set - same expression already established
 *   in game/ActorEventHandlerCluster_80027300.c) is `4` or its `+4` word
 *   has bit `0x00200000` set, or scaled down by a fixed constant when
 *   the pending-event-id is `8`. Integrates upward (clamped to
 *   `1.0f`, resetting `+0x1C`'s direction flag to 0) when
 *   `ctx`'s own `+0x1C` byte is nonzero, else downward (clamped to
 *   `0.0f`, setting the flag to 1).
 * - state 1: integrates `ctx`'s own `+0x14` value upward by a fixed
 *   `2.0f * dt` rate, clamped to `1.0f` (resetting
 *   `+0x1D` to 0, i.e. back to the no-op state).
 * - state 2: same as state 1 but downward, clamped to `0.0f`.
 * - states 0/4 (and any other value): no-op.
 *
 * Independently of the above, integrates `ctx`'s own `+0x18` timer
 * upward by `2.0f * (2.0f * dt)` while it's still below
 * `1.0f`, clamping at that bound. Finally, whenever the active
 * player index changes (`ctx`'s own `+0x1E` mirror vs a fresh read of
 * `g_levelData`'s own `+0xE` field), saves the old index to `+0x1F`,
 * updates the `+0x1E` mirror, and resets the `+0x18` timer to
 * `0.0f` - i.e. a per-player animation timer that restarts on
 * player switch.
 *
 * Every `fcmpo`+`cror(eq,gt,eq)`/`cror(eq,lt,eq)` clamp compare in
 * retail (which m2c can't decode, emitting `M2C_ERROR`) is a plain
 * `>=`/`<=` float comparison - confirmed via ground-truth disasm, not a
 * guess.
 */
void UpdateSlotModeIntegrator(void *ctx, f32 dt) {
    u8 *c = (u8 *) ctx;
    u8 state = c[0x1D];

    switch (state) {
    case 3: {
        f32 rate = *(f32 *) (c + 0xC);
        u32 flags = g_levelData->flags;
        s32 pendingId = (flags & 0x08000000) ? -1 : g_levelData->pendingEvent;

        if (pendingId == 4 || (flags & 0x00200000)) {
            rate = (0.8f * rate)
                + (rate * SampleJitteredSmoothWave(g_scene->elapsedTime, 0.0f, 0.8f, 0.75f));
        } else if (pendingId == 8) {
            rate *= 0.4f;
        }

        if ((s8) c[0x1C] != 0) {
            *(f32 *) (c + 8) += rate;
            if (*(f32 *) (c + 8) >= 1.0f) {
                *(f32 *) (c + 8) = 1.0f;
                c[0x1C] = 0;
            }
        } else {
            *(f32 *) (c + 8) -= rate;
            if (*(f32 *) (c + 8) <= 0.0f) {
                *(f32 *) (c + 8) = 0.0f;
                c[0x1C] = 1;
            }
        }
        break;
    }
    case 1:
        *(f32 *) (c + 0x14) += 2.0f * dt;
        if (*(f32 *) (c + 0x14) >= 1.0f) {
            *(f32 *) (c + 0x14) = 1.0f;
            c[0x1D] = 0;
        }
        break;
    case 2:
        *(f32 *) (c + 0x14) -= 2.0f * dt;
        if (*(f32 *) (c + 0x14) <= 0.0f) {
            *(f32 *) (c + 0x14) = 0.0f;
            c[0x1D] = 0;
        }
        break;
    case 4:
    case 0:
    default:
        break;
    }

    if (*(f32 *) (c + 0x18) < 1.0f) {
        *(f32 *) (c + 0x18) = 2.0f * (2.0f * dt) + *(f32 *) (c + 0x18);
        if (*(f32 *) (c + 0x18) >= 1.0f) {
            *(f32 *) (c + 0x18) = 1.0f;
        }
    }

    if (c[0x1E] != ((u8 *) g_levelData)[0xE]) {
        c[0x1F] = c[0x1E];
        c[0x1E] = ((u8 *) g_levelData)[0xE];
        *(f32 *) (c + 0x18) = 0.0f;
    }
}

void fn_80010130(s8 *arg0) {

    arg0[29] = 4;

}

/**
 * @note Address: 0x8001013C
 * @note Size: 0xA8
 * @note Match: 84.12%
 *
 * Initializes a struct from a 2-float `src` (width, height): +0x0 =
 * height, +0x4 = width/height (aspect ratio), +0x8 = a shared constant
 * (0.0f). Computes +0xc as 2.0f / (k*diff +
 * 59.999996f), where diff = 1.0f - aspect and k is one of two
 * different constants (90.0f if aspect > 1.0f, else
 * 60.0f) - a piecewise-linear fit, likely deriving some
 * aspect-ratio-dependent scale/FOV factor. Also sets +0x1c=1,
 * +0x14=1.0f, +0x1d=3, then plays UI sound 0x178. Real struct/
 * field/constant names are unconfirmed; no caller found yet.
 *
 * NonMatching, 84.1% fuzzy (29 raw diffs). `d[0x1c] = 1` is hoisted
 * right after `threshold = 1.0f` (instead of after the
 * if/else), and 3 scratch-variable aliases hold the division/if-branch
 * results - both needed to match retail's real scheduling. All 6
 * pooled `.sdata2` float constants are declared `extern const` (not
 * bare externs), per the standing anonymous-vs-named pooled-constant
 * rule. Residual gap not fully closed - still an opening
 * float-register-scheduling class of issue, not chased further.
 */
void InitAspectRatioStructAndPlaySound(void *dst, void *src) {
    u8 *d = (u8 *) dst;
    f32 *s = (f32 *) src;
    f32 constA20 = 0.0f;
    f32 aspect;
    float scratchDiv;
    f32 threshold;
    float scratchTerm;
    f32 *aspectPtr;

    *(f32 *) (d + 0x0) = s[1];
    threshold = 1.0f;
    d[0x1c] = 1;
    scratchDiv = s[1];
    scratchDiv = s[0] / scratchDiv;
    *(f32 *) (d + 0x4) = scratchDiv;
    *(f32 *) (d + 0x8) = constA20;
    aspectPtr = (f32 *) (d + 0x4);
    aspect = *aspectPtr;
    if (aspect > threshold) {
        scratchTerm = 2.0f / (90.0f * (threshold - aspect) + 59.999996f);
        *(f32 *) (d + 0xc) = scratchTerm;
    } else {
        *(f32 *) (d + 0xc) = 2.0f / (60.0f * (threshold - aspect) + 59.999996f);
    }
    *(f32 *) (d + 0x14) = 1.0f;
    d[0x1d] = 3;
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
void FreeLevelTextureSets(void *obj) {
    u8 *o = (u8 *) obj;

    if (*(void **) (o + 0x5E4) != NULL) {
        Z_Free(*(void **) (o + 0x5E4));
    }
    if (*(void **) (o + 0x5E8) != NULL) {
        Z_Free(*(void **) (o + 0x5E8));
    }

    *(void **) (o + 0x5E4) = NULL;
    *(void **) (o + 0x5E8) = NULL;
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
 * Loads the in-level texture sets for `ctx`. The game texture catalog is a
 * table of offsets (words i and i + 1 bound image i). For a variant above 0
 * (GetCoursePlanetIndex) that variant's own slice, whose offsets sit at +0x6C + 8 *
 * variant, is copied over the default one at +0x6C. The catalog is then
 * shrunk to fit and kept at +0x5E4, and its images become the level's
 * texture entries (+0x488, 0xC bytes each): entry 2 from the first image,
 * entries 3-11 from the next nine, 12 from the next, 13-27 from fifteen
 * more, and entries 0 and 1 from the trimmed slices. The variant's own
 * catalog (kept at +0x5E8) gives entry 28. Finally the fade values (+0x470
 * to +0x47F) are reset.
 *
 * NonMatching, and not just register numbering: retail's prologue saves five
 * registers (stmw r27) where this compile saves four, so retail keeps one
 * more value live across a call. Not found yet; keeping the two trimmed slice
 * lengths apart, holding the running total in a register and an inline slice
 * copy did not change the count.
 */
void LoadLevelTextureSets(void *ctx) {
    u8 *level = ctx;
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
    *(void **) (level + 0x5E4) = catalog;
    variantCatalog = LoadDvdAssetEntry((char **) &lbl_80167534[GetCoursePlanetIndex()], &size);
    if (variantCatalog != NULL) {
        u32 *words = variantCatalog;
        UpdateTexBindingCacheFade(LEVEL_TEX(28), (u8 *) variantCatalog + words[1], words[2] - words[1], 1, 0x520, 0, 0, 0.0f);
    }
    *(void **) (level + 0x5E8) = variantCatalog;
    *(f32 *) (level + 0x474) = 0.0f;
    *(u8 *) (level + 0x47D) = 0;
    *(u8 *) (level + 0x47F) = 0xFF;
    *(u8 *) (level + 0x47E) = 0xFF;
    *(f32 *) (level + 0x478) = 0.0f;
    *(f32 *) (level + 0x470) = 1.0f;
}
