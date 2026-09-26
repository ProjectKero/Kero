/* Real definition of g_gameStates[23] (see include/game/GameState.h for the
   full identification writeup and the GameStateIndex enum this table is
   indexed by). This is the top-level MainLoop game-state dispatch table -
   every entry below is a CONFIRMED real relocation, extracted directly from
   decomp-toolkit's own relocation-table analysis of the retail DOL (the
   auto-generated reference object for this span carries a full symbol
   table + relocation entries for every word here - see tools/elfutil.py's
   read_relocations()); nothing here is guessed. Entry order/count (23,
   0-21 real states + one sentinel) and every one of these 64 distinct
   function names were already established by this project's own
   GameState.h/MainLoop.c investigation - this file just supplies the
   actual byte-exact table storage that was still living in the unclaimed
   auto_05_80164600_data blob.

   Most of the 64 distinct init/update/exit targets referenced here are NOT
   yet independently ported to C (still full auto-.text-blob addresses,
   confirmed real names via config/GKREB2/symbols.txt manual renames) - each
   gets its own local `extern void Name(void);` forward declaration in this
   file only (never included elsewhere), since only its ADDRESS is used
   here, matching this project's own established convention for this exact
   situation (see game/sweep_data/sweep_data_8016A5F8.c's own block of
   `extern void fn_XXXX(void);` declarations for the same reason). Where a
   target already has a real, independently-decompiled signature elsewhere
   in the project (e.g. MaybeUpdateLoadingScreenState(s32) in
   game/HubTransitionUpdate.c), this file's own local placeholder
   declaration doesn't conflict with it - each .c file's declarations are
   scoped to itself, and only the address is taken here (stored through its
   own typed slot pointer), never called. */

#include <dolphin/types.h>
#include "game/DrawFloatUvRectQuad.h"
#include "game/GameState.h"
#include "game/ExitLevelState.h"
#include "game/ExitLevelStateStrokePlay.h"
#include "game/InitLevelState.h"
#include "game/InitLevelStateStrokePlay.h"
#include "game/ExitBottleCapState.h"
#include "game/MaybeExitEndingState.h"
#include "game/MaybeExitHolePreviewState.h"
#include "game/MaybeExitLevelStateAttractMode.h"
#include "game/MaybeExitLogoState.h"
#include "game/ExitPicwickState.h"
#include "game/MaybeExitResultsState.h"
#include "game/MaybeExitScorecardState.h"
#include "game/MaybeExitShopState.h"
#include "game/MaybeExitSoundTestState.h"
#include "game/MaybeInitLevelStateAttractMode.h"
#include "game/InitLogoState.h"
#include "game/MaybeInitPicwickState.h"
#include "game/MaybeInitResultsState.h"
#include "game/MaybeInitScorecardState.h"
#include "game/MaybeInitShopState.h"
#include "game/MaybeInitVsArenaState.h"
#include "game/MaybeInitVsSetupState.h"
#include "game/MaybeUpdateLogoState.h"
#include "game/CharacterSelectState.h"
#include "game/CourseSelectState.h"
#include "game/HolePreviewState.h"
#include "game/MaybeUpdateLoadingScreenState.h"
#include "game/Nop_80006238.h"
#include "game/MaybeExitGashaponState.h"
#include "game/ExitLoadingScreenState.h"
#include "game/MaybeExitSaveScreenState.h"
#include "game/MaybeExitSaveSlotSelectState.h"
#include "game/MaybeExitSlideshowState.h"
#include "game/MaybeExitVsArenaState.h"
#include "game/MaybeExitVsSetupState.h"
#include "game/MaybeInitBottleCapState.h"
#include "game/MaybeInitEndingState.h"
#include "game/MaybeInitGashaponState.h"
#include "game/MaybeInitHolePreviewState.h"
#include "game/MaybeInitLoadingScreenState.h"
#include "game/MaybeInitSaveScreenState.h"
#include "game/MaybeInitSaveSlotSelectState.h"
#include "game/MaybeInitSlideshowState.h"
#include "game/MaybeInitSoundTestState.h"
#include "game/MaybeUpdateEndingState.h"
#include "game/MaybeUpdateGashaponState.h"
#include "game/MaybeUpdateSaveScreenState.h"
#include "game/MaybeUpdateSaveSlotSelectState.h"
#include "game/MaybeUpdateSlideshowState.h"
#include "game/MaybeUpdateSoundTestState.h"
#include "game/MaybeUpdateVsArenaState.h"
#include "game/FadeColors.h"
#include "game/GameBoot.h"
#include "game/MaybeUpdateSuddenDeathThrowResult.h"
#include "game/sweep_data/fn_80022934.h"
#include "game/sweep_data/fn_80022B8C.h"
#include "game/sweep_data/fn_8002F8D8.h"
#include "game/sweep_data/fn_8003E518.h"
#include "game/sweep_data/fn_80052798.h"
#include "game/sweep_data/fn_800CC2D4.h"
#include "game/fn_80022718.h"
#include "game/fn_8002299C.h"
#include "game/SetActorReactionKindAndSwitchAnim.h"
#include "game/UpdateChampionResultsBannerSequencer.h"

#pragma force_active on

/* Real calling convention for g_gameStates' slots - resolved from MainLoop's
 * dispatch disasm cross-checked against every entry function's own
 * decompiled body (see the resolved note below the table). The convention is
 * uniform PER SLOT (not per function):
 *   init:   void       r3 holds the table base only as an indirect-call
 *                      pointer-load artifact; the boot path's extra r4/r5/r6
 *                      (-1/1/index) are never read by any init function.
 *   update: (s32)      r3 = the elapsed/frame tick count (the one real
 *                      argument); r4/r5/r6 in both the 60Hz and 30Hz paths
 *                      are pointer-load / (elapsed+1)/2-division artifacts,
 *                      never read by any update function.
 *   exit:   void       r3/r4 hold &entry/index only as pointer-load
 *                      artifacts, never read by any exit function.
 * These local externs are address-taking only (the table below stores each
 * through its own typed slot pointer - see game/GameState.h's
 * GameStateInitFunc/GameStateUpdateFunc/GameStateExitFunc - and MainLoop
 * casts to the exact dispatch shape it issues at each call site), so they
 * document the real slot signature rather than being called through
 * directly. */
extern void UpdateLevelState(s32 elapsedFrames);
extern void UpdatePicwickState(s32 elapsedFrames);
extern void MaybeUpdateShopState(s32 elapsedFrames);
extern void MaybeUpdateResultsState(s32 elapsedFrames);
extern void MaybeUpdateScorecardState(s32 elapsedFrames);
extern void UpdateVsSetupState(s32 elapsedFrames);
extern void UpdateBottleCapState(s32 elapsedFrames);
extern void MaybeUpdateLevelStateAttractMode(s32 elapsedFrames);
extern void UpdateLevelStateStrokePlay(s32 elapsedFrames);

/* Every state uses the same slot signatures: init void(void), update
 * void(s32 elapsedFrames), exit void(void). The extra values MainLoop
 * appears to pass are leftovers of its own indirect-call setup; no state
 * function reads them. */
extern void MaybeCheckObjectTrigger(void);
#include "game/fn_80006888.h" /* real 2-arg signature - only ever address-taken here for dispatch-table storage */
#include "game/GameStates_3.h"
extern void fn_80006AA4(void);
extern void UpdateChampionCompletionPhase(void);
extern void UpdateChampionResultsTransitionPhase(void);
extern void fn_80008A8C(void);
extern void UpdateChampionDialogPhase(void);
extern void AdvanceChampionTurn(void);
extern void UpdateChampionSwingPhase(void);
extern void UpdateChampionPowerPhase(void);
extern void UpdateChampionAimPhase(void);
extern void SetupLevelStateTurn(void);
extern void fn_8000E3A4(void);
extern void DispatchActorMovementState(void);
extern void fn_800224DC(void);
extern void fn_80022848(void);
extern void fn_80022850(void);
extern void TeardownChampionMessageTextureCache(void);
extern FloatUvUvCorners lbl_8029BC40[1];

/* Physically split out of game/GameStates.c (2026-09-24, continuing
 * the same recipe as GameStates_2.c's own split) so game/GameBoot.c
 * could claim its own jumptable_8016472C sub-range - see
 * kero_switch_jumptable_ceiling_is_fixable memory. The extern block
 * right above (not part of the shared preamble - these live between
 * this file's own g_gameStates array and lbl_80164714, i.e. still
 * inside GameStates.c's own remaining head) is duplicated here too,
 * since some of this file's own data references them. */

/* Real 8-byte zero gap right before this array - directly after
 * game/GameBoot.c's own claimed jumptable_8016472C sub-range (its
 * compiler-synthesized jump table is only 0x2C bytes, not the whole
 * 0x34 an earlier hand-authored version of this table guessed) -
 * confirmed via a direct retail DOL byte read, not a guess. */
u32 gap_05_80164758_data[2] = {
    0x00000000, 0x00000000,
};

void *lbl_80164760[17] = {
    (void*)0x0809130a,
    (void*)0x0a0b0b0e,
    (void*)0x0e0c0d10,
    (void*)0x1011110f,
    (void*)0x0f121617,
    (void*)SetupLevelStateTurn,
    (void*)UpdateChampionAimPhase,
    (void*)UpdateChampionPowerPhase,
    (void*)UpdateChampionSwingPhase,
    (void*)AdvanceChampionTurn,
    (void*)UpdateChampionDialogPhase,
    (void*)fn_80008A8C,
    (void*)MaybeUpdateSuddenDeathThrowResult,
    (void*)UpdateChampionResultsBannerSequencer,
    (void*)TeardownChampionMessageTextureCache,
    (void*)UpdateChampionResultsTransitionPhase,
    (void*)UpdateChampionCompletionPhase,
};

u32 lbl_801647A4[8] = {
    0x01400140, 0x01400141, 0x01400142, 0x01400143, 0x01400140, 0x01410140,
    0x01400140, 0x01400000,
};

u32 lbl_801647C4[24] = {
    0x00cc00c4, 0x010c00f4, 0x00000000, 0x10001800, 0x010c00c4, 0x019700f4,
    0x10000000, 0x12001800, 0x019700c4, 0x01af00f4, 0x12000000, 0x18001800,
    0x00cc00c4, 0x010c00f4, 0x18000000, 0x28001800, 0x010c00c4, 0x019700f4,
    0x28000000, 0x2a001800, 0x019700c4, 0x01af00f4, 0x2a000000, 0x30001800,
};

u32 lbl_80164824[3] = {
    0x00000102, 0x00030405, 0x00000000,
};

u32 lbl_80164830[8] = {
    0xffffffff, 0x0000ffff, 0xff0000ff, 0x00ff00ff, 0xfa6640ff, 0x80e6f5ff,
    0xf0f080ff, 0xe880f0ff,
};

Color4f lbl_80164850 = {0.0f, 0.0f, 0.0f, 0.3f};

Color4f lbl_80164860 = {0.0f, 0.0f, 0.0f, 0.0f};

void *jumptable_80164870[20] = {
    (void*)((u8*)fn_80006888 + 0x28),
    (void*)((u8*)fn_80006888 + 0x30),
    (void*)((u8*)fn_80006888 + 0x38),
    (void*)((u8*)fn_80006888 + 0x40),
    (void*)((u8*)fn_80006888 + 0x4c),
    (void*)((u8*)fn_80006888 + 0x88),
    (void*)((u8*)fn_80006888 + 0x9c),
    (void*)((u8*)fn_80006888 + 0xb4),
    (void*)((u8*)fn_80006888 + 0xd0),
    (void*)((u8*)fn_80006888 + 0xdc),
    (void*)((u8*)fn_80006888 + 0xe8),
    (void*)((u8*)fn_80006888 + 0xf4),
    (void*)((u8*)fn_80006888 + 0x108),
    (void*)((u8*)fn_80006888 + 0x118),
    (void*)((u8*)fn_80006888 + 0x128),
    (void*)((u8*)fn_80006888 + 0x130),
    (void*)((u8*)fn_80006888 + 0x138),
    (void*)((u8*)fn_80006888 + 0x60),
    (void*)((u8*)fn_80006888 + 0x74),
    (void*)((u8*)fn_80006888 + 0x158),
};

void *jumptable_801648C0[18] = {
    (void*)((u8*)fn_80006AA4 + 0x478),
    (void*)((u8*)fn_80006AA4 + 0x178),
    (void*)((u8*)fn_80006AA4 + 0x228),
    (void*)((u8*)fn_80006AA4 + 0x300),
    (void*)((u8*)fn_80006AA4 + 0x3a8),
    (void*)((u8*)fn_80006AA4 + 0x39c),
    (void*)((u8*)fn_80006AA4 + 0x3c0),
    (void*)((u8*)fn_80006AA4 + 0x3c0),
    (void*)((u8*)fn_80006AA4 + 0x3c0),
    (void*)((u8*)fn_80006AA4 + 0x3c0),
    (void*)((u8*)fn_80006AA4 + 0x3c0),
    (void*)((u8*)fn_80006AA4 + 0x3c0),
    (void*)((u8*)fn_80006AA4 + 0x3a8),
    (void*)((u8*)fn_80006AA4 + 0x3c0),
    (void*)((u8*)fn_80006AA4 + 0x3c0),
    (void*)((u8*)fn_80006AA4 + 0x3c0),
    (void*)((u8*)fn_80006AA4 + 0x3c0),
    (void*)((u8*)fn_80006AA4 + 0x3c0),
};

void *jumptable_80164908[31] = {
    (void*)((u8*)UpdateChampionSwingPhase + 0x9bc),
    (void*)((u8*)UpdateChampionSwingPhase + 0x4b8),
    (void*)((u8*)UpdateChampionSwingPhase + 0x9c4),
    (void*)((u8*)UpdateChampionSwingPhase + 0x9c4),
    (void*)((u8*)UpdateChampionSwingPhase + 0x9bc),
    (void*)((u8*)UpdateChampionSwingPhase + 0x9c4),
    (void*)((u8*)UpdateChampionSwingPhase + 0x600),
    (void*)((u8*)UpdateChampionSwingPhase + 0x9c4),
    (void*)((u8*)UpdateChampionSwingPhase + 0x858),
    (void*)((u8*)UpdateChampionSwingPhase + 0x9c4),
    (void*)((u8*)UpdateChampionSwingPhase + 0x858),
    (void*)((u8*)UpdateChampionSwingPhase + 0x9c4),
    (void*)((u8*)UpdateChampionSwingPhase + 0x9c4),
    (void*)((u8*)UpdateChampionSwingPhase + 0x880),
    (void*)((u8*)UpdateChampionSwingPhase + 0x8e0),
    (void*)((u8*)UpdateChampionSwingPhase + 0x8e0),
    (void*)((u8*)UpdateChampionSwingPhase + 0x8e0),
    (void*)((u8*)UpdateChampionSwingPhase + 0x8e0),
    (void*)((u8*)UpdateChampionSwingPhase + 0x9c4),
    (void*)((u8*)UpdateChampionSwingPhase + 0x83c),
    (void*)((u8*)UpdateChampionSwingPhase + 0x858),
    (void*)((u8*)UpdateChampionSwingPhase + 0x858),
    (void*)((u8*)UpdateChampionSwingPhase + 0x9c4),
    (void*)((u8*)UpdateChampionSwingPhase + 0x9c4),
    (void*)((u8*)UpdateChampionSwingPhase + 0x83c),
    (void*)((u8*)UpdateChampionSwingPhase + 0x858),
    (void*)((u8*)UpdateChampionSwingPhase + 0x9c4),
    (void*)((u8*)UpdateChampionSwingPhase + 0x9c4),
    (void*)((u8*)UpdateChampionSwingPhase + 0x9c4),
    (void*)((u8*)UpdateChampionSwingPhase + 0x9c4),
    (void*)((u8*)UpdateChampionSwingPhase + 0x960),
};

u32 gap_05_80164984_data[1] = {
    0x00000000,
};

u32 lbl_80164988[396] = { // 0x630-byte UI data blob read by game/fn_8000E3A4.c's `widgetBase` (0x00-0x47 header words + 0x18-stride quad data from +0x60); not a cleanly nameable struct - that function also reads up to +0x1A48, past this object, into adjacent .data (see its own comment there).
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
 * read as s32 pairs by game/fn_8000E3A4.c. */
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
 * read as s32 pairs by game/fn_8000E3A4.c. */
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
 * read as s32 pairs by game/fn_8000E3A4.c. */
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
 * read as s32 pairs by game/fn_8000E3A4.c. */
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
 * read as s32 pairs by game/fn_8000E3A4.c. */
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
 * read as s32 pairs by game/fn_8000E3A4.c. */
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
 * lbl_801661D0 (also read directly by game/fn_8000E3A4.c at widgetBase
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
 * languages (read by game/MaybeDrawScrollingNameBannerPair.c as
 * [lang*5+idx]; its 0x801660E0+ region is also aliased by game/
 * fn_8000E3A4.c's widgetBase +0x1758). Targets the per-language content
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

/* [6 languages][5-byte row] byte table (the MaybeDrawScrollingNameBannerPair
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

void *jumptable_80166420[11] = {
    (void*)((u8*)fn_8000E3A4 + 0x1b1c),
    (void*)((u8*)fn_8000E3A4 + 0x182c),
    (void*)((u8*)fn_8000E3A4 + 0x18f4),
    (void*)((u8*)fn_8000E3A4 + 0x1890),
    (void*)((u8*)fn_8000E3A4 + 0x1958),
    (void*)((u8*)fn_8000E3A4 + 0x1b1c),
    (void*)((u8*)fn_8000E3A4 + 0x181c),
    (void*)((u8*)fn_8000E3A4 + 0x1b1c),
    (void*)((u8*)fn_8000E3A4 + 0x1b1c),
    (void*)((u8*)fn_8000E3A4 + 0x1b1c),
    (void*)((u8*)fn_8000E3A4 + 0x1994),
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

