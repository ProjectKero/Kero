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
   in the project (e.g. UpdateFrontEndState(s32) in
   game/FrontEnd.c), this file's own local placeholder
   declaration doesn't conflict with it - each .c file's declarations are
   scoped to itself, and only the address is taken here (stored through its
   own typed slot pointer), never called. */

#include <dolphin/types.h>
#include "game/DispatchActorMovementState.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/GameState.h"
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
#include "game/sweep_data/UpdateRenderSlotNode.h"
#include "game/sweep_data/UpdateMotionNode.h"
#include "game/sweep_data/DispatchActorTick.h"
#include "game/sweep_data/fn_80052798.h"
#include "game/sweep_data/TickPositionedSoundEmitter.h"
#include "game/TickCollisionTreeSiblings.h"
#include "game/TickActorTrailPools.h"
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


/* Every state uses the same slot signatures: init void(void), update
 * void(s32 elapsedFrames), exit void(void). The extra values MainLoop
 * appears to pass are leftovers of its own indirect-call setup; no state
 * function reads them. */
#include "game/GameStates_3.h"
#include "game/DrawQuad.h"
extern void UpdateChampionCompletionPhase(void);
extern void UpdateChampionResultsTransitionPhase(void);
extern void fn_80008A8C(void);
extern void UpdateChampionDialogPhase(void);
extern void AdvanceChampionTurn(void);
extern void UpdateChampionSwingPhase(void);
extern void UpdateChampionPowerPhase(void);
extern void UpdateChampionAimPhase(void);
extern void SetupLevelStateTurn(void);
extern void TeardownChampionTexBindingCache(void);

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
    (void*)UpdateSuddenDeathThrowResult,
    (void*)UpdateChampionResultsBannerSequencer,
    (void*)TeardownChampionTexBindingCache,
    (void*)UpdateChampionResultsTransitionPhase,
    (void*)UpdateChampionCompletionPhase,
};

u32 lbl_801647A4[8] = {
    0x01400140, 0x01400141, 0x01400142, 0x01400143, 0x01400140, 0x01410140,
    0x01400140, 0x01400000,
};

TexturedRect lbl_801647C4[6] = {
    { 0x00CC, 0x00C4, 0x010C, 0x00F4, 0x0000, 0x0000, 0x1000, 0x1800 },
    { 0x010C, 0x00C4, 0x0197, 0x00F4, 0x1000, 0x0000, 0x1200, 0x1800 },
    { 0x0197, 0x00C4, 0x01AF, 0x00F4, 0x1200, 0x0000, 0x1800, 0x1800 },
    { 0x00CC, 0x00C4, 0x010C, 0x00F4, 0x1800, 0x0000, 0x2800, 0x1800 },
    { 0x010C, 0x00C4, 0x0197, 0x00F4, 0x2800, 0x0000, 0x2A00, 0x1800 },
    { 0x0197, 0x00C4, 0x01AF, 0x00F4, 0x2A00, 0x0000, 0x3000, 0x1800 },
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
