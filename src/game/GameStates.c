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
extern void MaybeUpdateLoadingScreenState(s32 elapsedFrames);
extern void UpdateLevelState(s32 elapsedFrames);
extern void MaybeInitCourseSelectState(void);
extern void MaybeUpdateCourseSelectState(s32 elapsedFrames);
extern void ExitCourseSelectState(void);
extern void UpdatePicwickState(s32 elapsedFrames);
extern void MaybeUpdateShopState(s32 elapsedFrames);
extern void MaybeUpdateResultsState(s32 elapsedFrames);
extern void MaybeUpdateScorecardState(s32 elapsedFrames);
extern void UpdateVsSetupState(s32 elapsedFrames);
extern void InitCharacterSelectState(void);
extern void UpdateCharacterSelectState(s32 elapsedFrames);
extern void ExitCharacterSelectState(void);
extern void UpdateBottleCapState(s32 elapsedFrames);
extern void MaybeUpdateLevelStateAttractMode(s32 elapsedFrames);
extern void UpdateLevelStateStrokePlay(s32 elapsedFrames);
extern void MaybeUpdateHolePreviewState(s32 elapsedFrames);

/* (Formerly: "FIXME: the signatures of all these functions are chaotic. Look
 * at how they are called in MainLoop and fix. It appears that they each take
 * 2/4 arguments.")
 * RESOLVED: the slot signatures are uniform per slot (init: void, update:
 * (s32), exit: void) - see the note above the local externs. The apparent
 * "2/4 arguments" in MainLoop's dispatch are register artifacts of the
 * indirect-call pointer loads and the 30Hz (elapsed+1)/2 division, not real
 * arguments: no state function reads any of them (verified against each
 * entry function's decompiled body - the only genuine argument is update's
 * r3 elapsed-tick count). */
GameStateEntry g_gameStates[23] = {
    {MaybeInitLoadingScreenState, MaybeUpdateLoadingScreenState, ExitLoadingScreenState}, /* 0 GAME_STATE_LOADING */
    {InitLogoState, MaybeUpdateLogoState, MaybeExitLogoState}, /* 1 GAME_STATE_LOGO */
    {InitLevelState, UpdateLevelState, ExitLevelState}, /* 2 GAME_STATE_CHAMPION */
    {MaybeInitCourseSelectState, MaybeUpdateCourseSelectState, ExitCourseSelectState}, /* 3 GAME_STATE_COURSE_SELECT */
    {MaybeInitPicwickState, UpdatePicwickState, ExitPicwickState}, /* 4 GAME_STATE_PICWICK */
    {MaybeInitShopState, MaybeUpdateShopState, MaybeExitShopState}, /* 5 GAME_STATE_SHOP */
    {MaybeInitSoundTestState, MaybeUpdateSoundTestState, MaybeExitSoundTestState}, /* 6 GAME_STATE_SOUND_TEST */
    {MaybeInitResultsState, MaybeUpdateResultsState, MaybeExitResultsState}, /* 7 GAME_STATE_RESULTS */
    {MaybeInitGashaponState, MaybeUpdateGashaponState, MaybeExitGashaponState}, /* 8 GAME_STATE_GASHAPON */
    {MaybeInitScorecardState, MaybeUpdateScorecardState, MaybeExitScorecardState}, /* 9 GAME_STATE_SCORECARD */
    {MaybeInitSaveScreenState, MaybeUpdateSaveScreenState, MaybeExitSaveScreenState}, /* 10 GAME_STATE_SAVE_SCREEN */
    {MaybeInitSaveSlotSelectState, MaybeUpdateSaveSlotSelectState, MaybeExitSaveSlotSelectState}, /* 11 GAME_STATE_SAVE_SLOT_SELECT */
    {MaybeInitSlideshowState, MaybeUpdateSlideshowState, MaybeExitSlideshowState}, /* 12 GAME_STATE_SLIDESHOW */
    {MaybeInitVsSetupState, UpdateVsSetupState, MaybeExitVsSetupState}, /* 13 GAME_STATE_VS_SETUP */
    {InitCharacterSelectState, UpdateCharacterSelectState, ExitCharacterSelectState}, /* 14 GAME_STATE_CHARACTER_SELECT */
    {MaybeInitBottleCapState, UpdateBottleCapState, ExitBottleCapState}, /* 15 GAME_STATE_BOTTLE_CAP */
    {MaybeInitLevelStateAttractMode, MaybeUpdateLevelStateAttractMode, MaybeExitLevelStateAttractMode}, /* 16 GAME_STATE_ATTRACT_MODE */
    {InitLevelStateStrokePlay, UpdateLevelStateStrokePlay, ExitLevelStateStrokePlay}, /* 17 GAME_STATE_STROKE_PLAY */
    {MaybeInitEndingState, MaybeUpdateEndingState, MaybeExitEndingState}, /* 18 GAME_STATE_ENDING */
    {MaybeInitHolePreviewState, MaybeUpdateHolePreviewState, MaybeExitHolePreviewState}, /* 19 GAME_STATE_HOLE_PREVIEW */
    {MaybeInitVsArenaState, MaybeUpdateVsArenaState, MaybeExitVsArenaState}, /* 20 GAME_STATE_VS_ARENA */
    {MaybeInitSaveSlotSelectState, MaybeUpdateSaveSlotSelectState, MaybeExitSaveSlotSelectState}, /* 21 GAME_STATE_SAVE_SLOT_DELETE */
    {Nop_80006238, (GameStateUpdateFunc) Nop_80006238, Nop_80006238}, /* 22 GAME_STATE_COUNT (sentinel) */
};

/* ---- formerly game/sweep_data/sweep_data_80164714.c (same retail translation unit) ---- */

/* Real relocation-resolved claim of a sub-range of the former
 * auto_05_80164714_data unclaimed .data span (see
 * src/game/ActorInitValueHandlers.c / HubTransitionHandlers.c /
 * BannerLocalizedText.c / LanguagePreviewStrings.c for the real
 * structures independently identified elsewhere in this same
 * original span - this file covers what's left AROUND those).
 * Every relocation entry here (`void*` array elements pointing at a
 * real named function or data symbol, with a real byte addend where
 * the target is a switch-statement jump table landing mid-function)
 * is a CONFIRMED real R_PPC_ADDR32 relocation extracted directly
 * from decomp-toolkit's own auto-generated reference object for this
 * span (tools/elfutil.py's read_relocations()) - not guessed. Several
 * `jumptable_*` entries are real switch-jump-tables for functions
 * not yet ported to C (their case count/targets are a genuine new
 * data point about those functions' real control flow). Words with
 * NO relocation are plain data (verified: not a pointer at that
 * word) - represented as `u32` (portable 32-bit words, correct for
 * any target endianness) since individual field-level semantics for
 * this non-pointer data were not recoverable in the time available
 * (checked for a consistent record stride and for embedded text;
 * found one real string table - see lbl_80164714 below - but
 * nothing else - see the per-symbol names/sizes below, which ARE
 * decomp-toolkit's own real confirmed symbol boundaries, not
 * arbitrary chunking). Also cross-referenced every symbol name
 * against the whole existing codebase for an already-known real
 * type/accessor before finalizing - see individual symbol comments
 * below where one was found and retyped accordingly.
 *
 * Every local `extern void Name(void);` below is a pure address-taking
 * placeholder for a `(void*)Name` (or `(void*)((u8*)Name + offset)`)
 * relocation-table entry, never actually called through this
 * declaration - so it doesn't matter that several of these targets'
 * real, independently-decompiled signatures elsewhere take real
 * arguments; only the address is ever used here. Same convention as
 * game/ActorInitValueHandlers.c's own top comment for the same
 * pattern. */


extern void MaybeCheckObjectTrigger(void);
#include "game/fn_80006888.h" /* real 2-arg signature - only ever address-taken here for dispatch-table storage */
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
extern u8 lbl_8029BC40[];

/* Real localized-asset-filename language-suffix table (found via this
 * file's own string scan - each entry is a real 4-byte, NUL-padded ASCII
 * suffix): "_en"/"_sp"/"_fr"/"_ge"/"_it", almost certainly appended to a
 * base filename to pick a per-language DVD asset (matches this project's
 * other confirmed EN/ES/FR/DE/IT localization tables, e.g.
 * g_sysMessageStringTable in game/MessageStrings.c). Entry 0 is a real
 * 4-byte NUL run, not a language code - likely a "no suffix"/default slot.
 * CONFIRMED as this exact address+content by game/MaybeFormatLangSuffixedFilename.c
 * (an independently m2c-derived TRUE 100% function that reads this same
 * 6-entry table by index) - that file now `extern`s this real global
 * instead of duplicating it as an address-less local static. */
char lbl_80164714[6][4] = {
    "", "_en", "_sp", "_fr", "_ge", "_it",
};

