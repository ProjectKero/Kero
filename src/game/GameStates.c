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
   scoped to itself, and only the address is taken here (cast to void*),
   never called. */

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
#include "game/fn_800111F4.h"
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
 * through the opaque GameStateFunc pointer, and MainLoop casts to this exact
 * shape at each call site), so they document the real slot signature rather
 * than being called through directly. */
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
    {(GameStateFunc) MaybeInitLoadingScreenState, (GameStateFunc) MaybeUpdateLoadingScreenState, (GameStateFunc) ExitLoadingScreenState}, /* 0 GAME_STATE_LOADING */
    {(GameStateFunc) InitLogoState, (GameStateFunc) MaybeUpdateLogoState, (GameStateFunc) MaybeExitLogoState}, /* 1 GAME_STATE_LOGO */
    {(GameStateFunc) InitLevelState, (GameStateFunc) UpdateLevelState, (GameStateFunc) ExitLevelState}, /* 2 GAME_STATE_CHAMPION */
    {(GameStateFunc) MaybeInitCourseSelectState, (GameStateFunc) MaybeUpdateCourseSelectState, (GameStateFunc) ExitCourseSelectState}, /* 3 GAME_STATE_COURSE_SELECT */
    {(GameStateFunc) MaybeInitPicwickState, (GameStateFunc) UpdatePicwickState, (GameStateFunc) ExitPicwickState}, /* 4 GAME_STATE_PICWICK */
    {(GameStateFunc) MaybeInitShopState, (GameStateFunc) MaybeUpdateShopState, (GameStateFunc) MaybeExitShopState}, /* 5 GAME_STATE_SHOP */
    {(GameStateFunc) MaybeInitSoundTestState, (GameStateFunc) MaybeUpdateSoundTestState, (GameStateFunc) MaybeExitSoundTestState}, /* 6 GAME_STATE_SOUND_TEST */
    {(GameStateFunc) MaybeInitResultsState, (GameStateFunc) MaybeUpdateResultsState, (GameStateFunc) MaybeExitResultsState}, /* 7 GAME_STATE_RESULTS */
    {(GameStateFunc) MaybeInitGashaponState, (GameStateFunc) MaybeUpdateGashaponState, (GameStateFunc) MaybeExitGashaponState}, /* 8 GAME_STATE_GASHAPON */
    {(GameStateFunc) MaybeInitScorecardState, (GameStateFunc) MaybeUpdateScorecardState, (GameStateFunc) MaybeExitScorecardState}, /* 9 GAME_STATE_SCORECARD */
    {(GameStateFunc) MaybeInitSaveScreenState, (GameStateFunc) MaybeUpdateSaveScreenState, (GameStateFunc) MaybeExitSaveScreenState}, /* 10 GAME_STATE_SAVE_SCREEN */
    {(GameStateFunc) MaybeInitSaveSlotSelectState, (GameStateFunc) MaybeUpdateSaveSlotSelectState, (GameStateFunc) MaybeExitSaveSlotSelectState}, /* 11 GAME_STATE_SAVE_SLOT_SELECT */
    {(GameStateFunc) MaybeInitSlideshowState, (GameStateFunc) MaybeUpdateSlideshowState, (GameStateFunc) MaybeExitSlideshowState}, /* 12 GAME_STATE_SLIDESHOW */
    {(GameStateFunc) MaybeInitVsSetupState, (GameStateFunc) UpdateVsSetupState, (GameStateFunc) MaybeExitVsSetupState}, /* 13 GAME_STATE_VS_SETUP */
    {(GameStateFunc) InitCharacterSelectState, (GameStateFunc) UpdateCharacterSelectState, (GameStateFunc) ExitCharacterSelectState}, /* 14 GAME_STATE_CHARACTER_SELECT */
    {(GameStateFunc) MaybeInitBottleCapState, (GameStateFunc) UpdateBottleCapState, (GameStateFunc) ExitBottleCapState}, /* 15 GAME_STATE_BOTTLE_CAP */
    {(GameStateFunc) MaybeInitLevelStateAttractMode, (GameStateFunc) MaybeUpdateLevelStateAttractMode, (GameStateFunc) MaybeExitLevelStateAttractMode}, /* 16 GAME_STATE_ATTRACT_MODE */
    {(GameStateFunc) InitLevelStateStrokePlay, (GameStateFunc) UpdateLevelStateStrokePlay, (GameStateFunc) ExitLevelStateStrokePlay}, /* 17 GAME_STATE_STROKE_PLAY */
    {(GameStateFunc) MaybeInitEndingState, (GameStateFunc) MaybeUpdateEndingState, (GameStateFunc) MaybeExitEndingState}, /* 18 GAME_STATE_ENDING */
    {(GameStateFunc) MaybeInitHolePreviewState, (GameStateFunc) MaybeUpdateHolePreviewState, (GameStateFunc) MaybeExitHolePreviewState}, /* 19 GAME_STATE_HOLE_PREVIEW */
    {(GameStateFunc) MaybeInitVsArenaState, (GameStateFunc) MaybeUpdateVsArenaState, (GameStateFunc) MaybeExitVsArenaState}, /* 20 GAME_STATE_VS_ARENA */
    {(GameStateFunc) MaybeInitSaveSlotSelectState, (GameStateFunc) MaybeUpdateSaveSlotSelectState, (GameStateFunc) MaybeExitSaveSlotSelectState}, /* 21 GAME_STATE_SAVE_SLOT_DELETE */
    {(GameStateFunc) Nop_80006238, (GameStateFunc) Nop_80006238, (GameStateFunc) Nop_80006238}, /* 22 GAME_STATE_COUNT (sentinel) */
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
extern void fn_80006888(void);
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

void *jumptable_8016472C[13] = {
    (void*)((u8*)RunBootSequence + 0x1b4),
    (void*)((u8*)RunBootSequence + 0x1d0),
    (void*)((u8*)RunBootSequence + 0x1e0),
    (void*)((u8*)RunBootSequence + 0x278),
    (void*)((u8*)RunBootSequence + 0x2c0),
    (void*)((u8*)RunBootSequence + 0x2d8),
    (void*)((u8*)RunBootSequence + 0x2f0),
    (void*)((u8*)RunBootSequence + 0x300),
    (void*)((u8*)RunBootSequence + 0x310),
    (void*)((u8*)RunBootSequence + 0x324),
    (void*)((u8*)RunBootSequence + 0x334),
    (void*)0x00000000,
    (void*)0x00000000,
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

u32 lbl_80164988[396] = { // FIXME: this is the `widgetBase` struct of UI data from fn_8000E3A4. 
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

void *lbl_80164FB8[16] = {
    (void*)0x00000000,
    (void*)0x1c003b6d,
    (void*)0x1c000000,
    (void*)0x38003b6d,
    (void*)lbl_80164FB8,
    (void*)0x00000002,
    (void*)lbl_80164FB8,
    (void*)0x00000002,
    (void*)lbl_8029BC40,
    (void*)0x00000001,
    (void*)lbl_80164FB8,
    (void*)0x00000002,
    (void*)lbl_80164FB8,
    (void*)0x00000002,
    (void*)lbl_80164FB8,
    (void*)0x00000002,
};

u32 lbl_80164FF8[12] = {
    0x00000000, 0x12001492, 0x12000000, 0x24001492, 0x24000000, 0x36001492,
    0x00001492, 0x12002924, 0x12001492, 0x24002924, 0x00002924, 0x12003db6,
};

u32 lbl_80165028[16] = {
    0x00000000, 0x12001492, 0x12000000, 0x24001492, 0x24000000, 0x36001492,
    0x00001492, 0x12002924, 0x12001492, 0x24002924, 0x24001492, 0x36002924,
    0x00002924, 0x12003db6, 0x24002924, 0x36003db6,
};

u32 lbl_80165068[22] = {
    0x00000000, 0x10001400, 0x10000000, 0x20001400, 0x20000000, 0x30001400,
    0x10000000, 0x20001400, 0x30000000, 0x40001400, 0x30001400, 0x40002800,
    0x00001400, 0x10002800, 0x20000000, 0x30001400, 0x00002800, 0x10003c00,
    0x00000000, 0x10001400, 0x20001400, 0x30002800,
};

u32 lbl_801650C0[8] = {
    0x00000000, 0x12001492, 0x12000000, 0x24001492, 0x24000000, 0x36001492,
    0x00001492, 0x12002924,
};

u32 lbl_801650E0[18] = {
    0x00000000, 0x10001492, 0x10000000, 0x20001492, 0x20000000, 0x30001492,
    0x30000000, 0x40001492, 0x00001492, 0x10002924, 0x10001492, 0x20002924,
    0x20001492, 0x30002924, 0x30001492, 0x40002924, 0x00002924, 0x10003db6,
};

void *lbl_80165128[20] = {
    (void*)0x00000000,
    (void*)0x12801524,
    (void*)0x12800000,
    (void*)0x25001524,
    (void*)0x25000000,
    (void*)0x37801524,
    (void*)0x00001524,
    (void*)0x12802a49,
    (void*)lbl_80164FF8,
    (void*)0x00000006,
    (void*)lbl_80165028,
    (void*)0x00000008,
    (void*)lbl_80165068,
    (void*)0x0000000b,
    (void*)lbl_801650C0,
    (void*)0x00000004,
    (void*)lbl_801650E0,
    (void*)0x00000009,
    (void*)lbl_80165128,
    (void*)0x00000004,
};

u32 lbl_80165178[16] = {
    0x00000000, 0x12001492, 0x12000000, 0x24001492, 0x24000000, 0x36001492,
    0x00001492, 0x12002924, 0x12001492, 0x24002924, 0x24001492, 0x36002924,
    0x12001492, 0x24002924, 0x00002924, 0x12003db6,
};

u32 lbl_801651B8[24] = {
    0x00000000, 0x12001492, 0x12000000, 0x24001492, 0x24000000, 0x36001492,
    0x00001492, 0x12002924, 0x12001492, 0x24002924, 0x24001492, 0x36002924,
    0x00002924, 0x12003db6, 0x12001492, 0x24002924, 0x24000000, 0x36001492,
    0x00002924, 0x12003db6, 0x12002924, 0x24003db6, 0x24002924, 0x36003db6,
};

u32 lbl_80165218[26] = {
    0x20002800, 0x30003c00, 0x00000000, 0x10001400, 0x10000000, 0x20001400,
    0x20000000, 0x30001400, 0x10000000, 0x20001400, 0x30000000, 0x40001400,
    0x00001400, 0x10002800, 0x20000000, 0x30001400, 0x30000000, 0x40001400,
    0x10001400, 0x20002800, 0x20000000, 0x30001400, 0x20001400, 0x30002800,
    0x10002800, 0x20003c00,
};

u32 lbl_80165280[22] = {
    0x00000000, 0x12001492, 0x12000000, 0x24001492, 0x24000000, 0x36001492,
    0x00001492, 0x12002924, 0x12001492, 0x24002924, 0x00002924, 0x12003db6,
    0x12002924, 0x24003db6, 0x12001492, 0x24002924, 0x00001492, 0x12002924,
    0x12002924, 0x24003db6, 0x24002924, 0x36003db6,
};

u32 lbl_801652D8[32] = {
    0x00000000, 0x10001492, 0x10000000, 0x20001492, 0x20000000, 0x30001492,
    0x30000000, 0x40001492, 0x00001492, 0x10002924, 0x10001492, 0x20002924,
    0x20001492, 0x30002924, 0x30001492, 0x40002924, 0x00002924, 0x10003db6,
    0x20001492, 0x30002924, 0x10002924, 0x20003db6, 0x30001492, 0x40002924,
    0x00002924, 0x10003db6, 0x10002924, 0x20003db6, 0x20002924, 0x30003db6,
    0x30002924, 0x40003db6,
};

void *lbl_80165358[32] = {
    (void*)0x00000000,
    (void*)0x12801524,
    (void*)0x12800000,
    (void*)0x25001524,
    (void*)0x25000000,
    (void*)0x37801524,
    (void*)0x00001524,
    (void*)0x12802a49,
    (void*)0x12801524,
    (void*)0x25002a49,
    (void*)0x25001524,
    (void*)0x37802a49,
    (void*)0x12800000,
    (void*)0x25001524,
    (void*)0x25001524,
    (void*)0x37802a49,
    (void*)0x00002a49,
    (void*)0x12803f6d,
    (void*)0x12802a49,
    (void*)0x25003f6d,
    (void*)lbl_80165178,
    (void*)0x00000008,
    (void*)lbl_801651B8,
    (void*)0x0000000c,
    (void*)lbl_80165218,
    (void*)0x0000000d,
    (void*)lbl_80165280,
    (void*)0x0000000b,
    (void*)lbl_801652D8,
    (void*)0x00000010,
    (void*)lbl_80165358,
    (void*)0x0000000a,
};

u32 lbl_801653D8[10] = {
    0x00000000, 0x12001e50, 0x12000000, 0x24001e50, 0x24000000, 0x36001e50,
    0x00001e50, 0x12003ca1, 0x12001e50, 0x24003ca1,
};

u32 lbl_80165400[12] = {
    0x00000000, 0x12001e50, 0x12000000, 0x24001e50, 0x24000000, 0x36001e50,
    0x00001e50, 0x12003ca1, 0x12001e50, 0x24003ca1, 0x24001e50, 0x36003ca1,
};

u32 lbl_80165430[16] = {
    0x00000000, 0x12001e50, 0x12000000, 0x24001e50, 0x24000000, 0x36001e50,
    0x00001e50, 0x12003ca1, 0x12001e50, 0x24003ca1, 0x00000000, 0x12001e50,
    0x24001e50, 0x36003ca1, 0x12000000, 0x24001e50,
};

u32 lbl_80165470[20] = {
    0x00000000, 0x10001e50, 0x10000000, 0x20001e50, 0x00000000, 0x10001e50,
    0x20000000, 0x30001e50, 0x30000000, 0x40001e50, 0x00001e50, 0x10003ca1,
    0x20000000, 0x30001e50, 0x20000000, 0x30001e50, 0x10001e50, 0x20003ca1,
    0x20001e50, 0x30003ca1,
};

u32 lbl_801654C0[16] = {
    0x00000000, 0x10001e50, 0x10000000, 0x20001e50, 0x20000000, 0x30001e50,
    0x30000000, 0x40001e50, 0x00001e50, 0x10003ca1, 0x10001e50, 0x20003ca1,
    0x00001e50, 0x10003ca1, 0x20001e50, 0x30003ca1,
};

void *lbl_80165500[28] = {
    (void*)0x00000000,
    (void*)0x12801f28,
    (void*)0x12800000,
    (void*)0x25001f28,
    (void*)0x25000000,
    (void*)0x37801f28,
    (void*)0x00001f28,
    (void*)0x12803e50,
    (void*)0x25000000,
    (void*)0x37801f28,
    (void*)0x12801f28,
    (void*)0x25003e50,
    (void*)0x12800000,
    (void*)0x25001f28,
    (void*)0x25001f28,
    (void*)0x37803e50,
    (void*)lbl_801653D8,
    (void*)0x00000005,
    (void*)lbl_80165400,
    (void*)0x00000006,
    (void*)lbl_80165430,
    (void*)0x00000008,
    (void*)lbl_80165470,
    (void*)0x0000000a,
    (void*)lbl_801654C0,
    (void*)0x00000008,
    (void*)lbl_80165500,
    (void*)0x00000008,
};

u32 lbl_80165570[8] = {
    0x00001000, 0x10002000, 0x10001000, 0x20002000, 0x20001000, 0x30002000,
    0x00000000, 0x10001000,
};

u32 lbl_80165590[14] = {
    0x30000000, 0x3c000c00, 0x00000c00, 0x0c001800, 0x0c000c00, 0x18001800,
    0x0c000c00, 0x18001800, 0x18800c00, 0x24801800, 0x24000c00, 0x30001800,
    0x00000000, 0x0c000c00,
};

u32 lbl_801655C8[16] = {
    0x30000000, 0x3c000c00, 0x00000c00, 0x0c001800, 0x0c000c00, 0x18001800,
    0x00000c00, 0x0c001800, 0x17000c00, 0x23001800, 0x17000c00, 0x23001800,
    0x00000c00, 0x0c001800, 0x00000000, 0x0c000c00,
};

u32 lbl_80165608[18] = {
    0x30000000, 0x3c000c00, 0x00000c00, 0x0c001800, 0x0c000c00, 0x18001800,
    0x00000c00, 0x0c001800, 0x18000c00, 0x24001800, 0x24000c00, 0x30001800,
    0x24000c00, 0x30001800, 0x30000c00, 0x3c001800, 0x00000000, 0x0c000c00,
};

u32 lbl_80165650[12] = {
    0x30000000, 0x3c000c00, 0x00000c00, 0x0c001800, 0x0c000c00, 0x18001800,
    0x18000c00, 0x24001800, 0x24000c00, 0x30001800, 0x00000000, 0x0c000c00,
};

void *lbl_80165680[24] = {
    (void*)0x30000000,
    (void*)0x3c000c00,
    (void*)0x00000c00,
    (void*)0x0c001800,
    (void*)0x0c000c00,
    (void*)0x18001800,
    (void*)0x0c000c00,
    (void*)0x18001800,
    (void*)0x18000c00,
    (void*)0x24001800,
    (void*)0x00000000,
    (void*)0x0c000c00,
    (void*)lbl_80165570,
    (void*)0x00000004,
    (void*)lbl_80165590,
    (void*)0x00000007,
    (void*)lbl_801655C8,
    (void*)0x00000008,
    (void*)lbl_80165608,
    (void*)0x00000009,
    (void*)lbl_80165650,
    (void*)0x00000006,
    (void*)lbl_80165680,
    (void*)0x00000006,
};

u32 lbl_801656E0[8] = {
    0x30001000, 0x40002000, 0x00002000, 0x10003000, 0x20001000, 0x30002000,
    0x00000000, 0x10001000,
};

u32 lbl_80165700[10] = {
    0x30000c00, 0x3c001800, 0x00001880, 0x0c002480, 0x18000c00, 0x24001800,
    0x24000c00, 0x30001800, 0x00000000, 0x0c000c00,
};

u32 lbl_80165728[10] = {
    0x24000c00, 0x30001800, 0x30000c00, 0x3c001800, 0x00001800, 0x0c002400,
    0x30000c00, 0x3c001800, 0x00000000, 0x0c000c00,
};

u32 lbl_80165750[10] = {
    0x0c000c00, 0x18001800, 0x00001800, 0x0c002400, 0x0c001800, 0x18002400,
    0x18001800, 0x24002400, 0x00000000, 0x0c000c00,
};

u32 lbl_80165778[10] = {
    0x30000c00, 0x3c001800, 0x00001800, 0x0c002400, 0x0c001800, 0x18002400,
    0x18001800, 0x24002400, 0x00000000, 0x0c000c00,
};

void *lbl_801657A0[22] = {
    (void*)0x24000c00,
    (void*)0x30001800,
    (void*)0x30000c00,
    (void*)0x3c001800,
    (void*)0x00001800,
    (void*)0x0c002400,
    (void*)0x18000c00,
    (void*)0x24001800,
    (void*)0x00000000,
    (void*)0x0c000c00,
    (void*)lbl_801656E0,
    (void*)0x00000004,
    (void*)lbl_80165700,
    (void*)0x00000005,
    (void*)lbl_80165728,
    (void*)0x00000005,
    (void*)lbl_80165750,
    (void*)0x00000005,
    (void*)lbl_80165778,
    (void*)0x00000005,
    (void*)lbl_801657A0,
    (void*)0x00000005,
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

u32 lbl_80166248[44] = {
    0x05050806, 0x090a0e0e, 0x0f090a0f, 0x0f10090a, 0x0e080909, 0x0a0e0e0f,
    0x090a0f0f, 0x13080000, 0x43858000, 0x42980000, 0x43c78000, 0x43020000,
    0x00000000, 0x21003600, 0x43c28000, 0x429c0000, 0x43da8000, 0x43040000,
    0x00000000, 0x10001492, 0x43828000, 0x43050000, 0x439a8000, 0x433b0000,
    0x00000000, 0x10001492, 0x43950000, 0x43050000, 0x43ad0000, 0x433b0000,
    0x00000000, 0x10001492, 0x43ab8000, 0x43050000, 0x43c38000, 0x433b0000,
    0x00000000, 0x10001492, 0x43c20000, 0x43050000, 0x43da0000, 0x433b0000,
    0x00000000, 0x10001492,
};

u32 lbl_801662F8[66] = {
    0x433f0000, 0x435b0000, 0x43df8000, 0x43818000, 0x00001800, 0x40002c00,
    0x433f0000, 0x431f0000, 0x43df8000, 0x43470000, 0x00002c00, 0x40004000,
    0x41b80000, 0x41b80000, 0x42ae0000, 0x42ae0000, 0x00000000, 0x20002000,
    0x41f80000, 0x00000000, 0x429e0000, 0x41c00000, 0x18002000, 0x30002c00,
    0x41f80000, 0x42ac0000, 0x429e0000, 0x42dc0000, 0x18002c00, 0x30003800,
    0x00000000, 0x41f80000, 0x41c00000, 0x429e0000, 0x00002000, 0x0c003800,
    0x42ac0000, 0x41f80000, 0x42dc0000, 0x429e0000, 0x0c002000, 0x18003800,
    0x421c0000, 0x00000000, 0x428e0000, 0x41c00000, 0x20000000, 0x30000c00,
    0x421c0000, 0x42ac0000, 0x428e0000, 0x42dc0000, 0x30000000, 0x40000c00,
    0x00000000, 0x421c0000, 0x41c00000, 0x428e0000, 0x20000c00, 0x2c001c00,
    0x42ac0000, 0x421c0000, 0x42dc0000, 0x428e0000, 0x2c000c00, 0x38001c00,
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

u32 lbl_80166450[10] = {
    0x3f800000, 0x00000000, 0x00000000, 0x00000000, 0x3f800000, 0x00000000,
    0x00000000, 0x00000000, 0x3f800000, 0x00000000,
};

void *jumptable_80166478[7] = {
    (void*)((u8*)fn_800111F4 + 0x44),
    (void*)((u8*)fn_800111F4 + 0x58),
    (void*)((u8*)fn_800111F4 + 0x6c),
    (void*)((u8*)fn_800111F4 + 0x80),
    (void*)((u8*)fn_800111F4 + 0x94),
    (void*)((u8*)fn_800111F4 + 0xa8),
    (void*)((u8*)fn_800111F4 + 0xb8),
};

u32 gap_05_80166494_data[1] = {
    0x00000000,
};

void *jumptable_80166498[34] = {
    (void*)((u8*)DispatchActorMovementState + 0x1e4),
    (void*)((u8*)DispatchActorMovementState + 0x5b8),
    (void*)((u8*)DispatchActorMovementState + 0x5d0),
    (void*)((u8*)DispatchActorMovementState + 0x238),
    (void*)((u8*)DispatchActorMovementState + 0x1e4),
    (void*)((u8*)DispatchActorMovementState + 0x5d8),
    (void*)((u8*)DispatchActorMovementState + 0x268),
    (void*)((u8*)DispatchActorMovementState + 0x794),
    (void*)((u8*)DispatchActorMovementState + 0xa84),
    (void*)((u8*)DispatchActorMovementState + 0x220),
    (void*)((u8*)DispatchActorMovementState + 0x228),
    (void*)((u8*)DispatchActorMovementState + 0x230),
    (void*)((u8*)DispatchActorMovementState + 0x240),
    (void*)((u8*)DispatchActorMovementState + 0x240),
    (void*)((u8*)DispatchActorMovementState + 0x254),
    (void*)((u8*)DispatchActorMovementState + 0x254),
    (void*)((u8*)DispatchActorMovementState + 0x28c),
    (void*)((u8*)DispatchActorMovementState + 0x57c),
    (void*)((u8*)DispatchActorMovementState + 0x584),
    (void*)((u8*)DispatchActorMovementState + 0x58c),
    (void*)((u8*)DispatchActorMovementState + 0x594),
    (void*)((u8*)DispatchActorMovementState + 0x594),
    (void*)((u8*)DispatchActorMovementState + 0x5a8),
    (void*)((u8*)DispatchActorMovementState + 0x5b0),
    (void*)((u8*)DispatchActorMovementState + 0x778),
    (void*)((u8*)DispatchActorMovementState + 0x284),
    (void*)((u8*)DispatchActorMovementState + 0x780),
    (void*)((u8*)DispatchActorMovementState + 0x79c),
    (void*)((u8*)DispatchActorMovementState + 0x7a4),
    (void*)((u8*)DispatchActorMovementState + 0x780),
    (void*)((u8*)DispatchActorMovementState + 0xa84),
    (void*)((u8*)DispatchActorMovementState + 0x27c),
    (void*)((u8*)DispatchActorMovementState + 0x268),
    (void*)((u8*)DispatchActorMovementState + 0x7ac),
};

void *jumptable_80166520[34] = {
    (void*)((u8*)fn_800224DC + 0x78),
    (void*)((u8*)fn_800224DC + 0x1dc),
    (void*)((u8*)fn_800224DC + 0x1d8),
    (void*)((u8*)fn_800224DC + 0x1cc),
    (void*)((u8*)fn_800224DC + 0x78),
    (void*)((u8*)fn_800224DC + 0x1f0),
    (void*)((u8*)fn_800224DC + 0x70),
    (void*)((u8*)fn_800224DC + 0x1f0),
    (void*)((u8*)fn_800224DC + 0xb0),
    (void*)((u8*)fn_800224DC + 0x80),
    (void*)((u8*)fn_800224DC + 0x124),
    (void*)((u8*)fn_800224DC + 0x10c),
    (void*)((u8*)fn_800224DC + 0xa0),
    (void*)((u8*)fn_800224DC + 0xa8),
    (void*)((u8*)fn_800224DC + 0xf4),
    (void*)((u8*)fn_800224DC + 0xdc),
    (void*)((u8*)fn_800224DC + 0x15c),
    (void*)((u8*)fn_800224DC + 0x168),
    (void*)((u8*)fn_800224DC + 0x17c),
    (void*)((u8*)fn_800224DC + 0x184),
    (void*)((u8*)fn_800224DC + 0x190),
    (void*)((u8*)fn_800224DC + 0x1a0),
    (void*)((u8*)fn_800224DC + 0x1b8),
    (void*)((u8*)fn_800224DC + 0x1c0),
    (void*)((u8*)fn_800224DC + 0x78),
    (void*)((u8*)fn_800224DC + 0x14c),
    (void*)((u8*)fn_800224DC + 0x154),
    (void*)((u8*)fn_800224DC + 0x154),
    (void*)((u8*)fn_800224DC + 0x154),
    (void*)((u8*)fn_800224DC + 0x154),
    (void*)((u8*)fn_800224DC + 0xb0),
    (void*)((u8*)fn_800224DC + 0x78),
    (void*)((u8*)fn_800224DC + 0x70),
    (void*)((u8*)fn_800224DC + 0x1e8),
};

void *lbl_801665A8[13] = {
    (void*)0x00000000,
    (void*)fn_80022850,
    (void*)fn_80022848,
    (void*)fn_80022B8C,
    (void*)fn_8002299C,
    (void*)fn_80022934,
    (void*)0x00000000,
    (void*)fn_8002F8D8,
    (void*)0x00000000,
    (void*)fn_80052798,
    (void*)MaybeCheckObjectTrigger,
    (void*)fn_8003E518,
    (void*)fn_800CC2D4,
};

void *jumptable_801665DC[14] = {
    (void*)((u8*)fn_80022718 + 0x94),
    (void*)((u8*)fn_80022718 + 0x94),
    (void*)((u8*)fn_80022718 + 0x44),
    (void*)((u8*)fn_80022718 + 0x50),
    (void*)((u8*)fn_80022718 + 0x44),
    (void*)((u8*)fn_80022718 + 0x5c),
    (void*)((u8*)fn_80022718 + 0x5c),
    (void*)((u8*)fn_80022718 + 0x94),
    (void*)((u8*)fn_80022718 + 0x5c),
    (void*)((u8*)fn_80022718 + 0x50),
    (void*)((u8*)fn_80022718 + 0x5c),
    (void*)((u8*)fn_80022718 + 0x5c),
    (void*)((u8*)fn_80022718 + 0x50),
    (void*)((u8*)fn_80022718 + 0x5c),
};

void *jumptable_80166614[16] = {
    (void*)((u8*)fn_80022B8C + 0xf4),
    (void*)((u8*)fn_80022B8C + 0x54),
    (void*)((u8*)fn_80022B8C + 0x74),
    (void*)((u8*)fn_80022B8C + 0x84),
    (void*)((u8*)fn_80022B8C + 0xf4),
    (void*)((u8*)fn_80022B8C + 0x84),
    (void*)((u8*)fn_80022B8C + 0xa0),
    (void*)((u8*)fn_80022B8C + 0xa0),
    (void*)((u8*)fn_80022B8C + 0xa8),
    (void*)((u8*)fn_80022B8C + 0xb8),
    (void*)((u8*)fn_80022B8C + 0xc8),
    (void*)((u8*)fn_80022B8C + 0xd8),
    (void*)((u8*)fn_80022B8C + 0xe8),
    (void*)((u8*)fn_80022B8C + 0x64),
    (void*)((u8*)fn_80022B8C + 0x54),
    (void*)((u8*)fn_80022B8C + 0x64),
};

u32 gap_05_80166654_data[1] = {
    0x00000000,
};
