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

extern void MaybeInitLoadingScreenState(void);
extern void MaybeUpdateLoadingScreenState(void);
extern void MaybeExitLoadingScreenState(void);
extern void MaybeInitLogoState(void);
extern void MaybeUpdateLogoState(void);
extern void MaybeExitLogoState(void);
extern void InitLevelState(void);
extern void UpdateLevelState(void);
extern void ExitLevelState(void);
extern void MaybeInitCourseSelectState(void);
extern void MaybeUpdateCourseSelectState(void);
extern void MaybeExitCourseSelectState(void);
extern void MaybeInitPicwickState(void);
extern void UpdatePicwickState(void);
extern void MaybeExitPicwickState(void);
extern void MaybeInitShopState(void);
extern void MaybeUpdateShopState(void);
extern void MaybeExitShopState(void);
extern void MaybeInitSoundTestState(void);
extern void MaybeUpdateSoundTestState(void);
extern void MaybeExitSoundTestState(void);
extern void MaybeInitResultsState(void);
extern void MaybeUpdateResultsState(void);
extern void MaybeExitResultsState(void);
extern void MaybeInitGashaponState(void);
extern void MaybeUpdateGashaponState(void);
extern void MaybeExitGashaponState(void);
extern void MaybeInitScorecardState(void);
extern void MaybeUpdateScorecardState(void);
extern void MaybeExitScorecardState(void);
extern void MaybeInitMovieState(void);
extern void MaybeUpdateMovieState(void);
extern void MaybeExitMovieState(void);
extern void MaybeInitSaveSlotSelectState(void);
extern void MaybeUpdateSaveSlotSelectState(void);
extern void MaybeExitSaveSlotSelectState(void);
extern void MaybeInitSlideshowState(void);
extern void MaybeUpdateSlideshowState(void);
extern void MaybeExitSlideshowState(void);
extern void MaybeInitVsSetupState(void);
extern void UpdateVsSetupState(void);
extern void MaybeExitVsSetupState(void);
/* Real signature is 4-arg (include/game/CharacterSelectState.h) - this
 * 0-arg `void(void)` shape matches every other entry's own local extern
 * here, since all of g_gameStates' entries are stored/cast through the
 * single uniform `GameStateFunc` (`void (*)(void)`) pointer type
 * (game/GameState.h) and only ever invoked through that cast, never
 * called directly with this declaration's own signature. Same
 * intentional pattern as every sibling entry above. */
extern void InitCharacterSelectState(void);
extern void UpdateCharacterSelectState(void);
extern void ExitCharacterSelectState(void);
extern void MaybeInitBottleCapState(void);
extern void UpdateBottleCapState(void);
extern void MaybeExitBottleCapState(void);
extern void MaybeInitLevelStateAttractMode(void);
extern void MaybeUpdateLevelStateAttractMode(void);
extern void MaybeExitLevelStateAttractMode(void);
extern void InitLevelStateStrokePlay(void);
extern void UpdateLevelStateStrokePlay(void);
extern void ExitLevelStateStrokePlay(void);
extern void MaybeInitEndingState(void);
extern void MaybeUpdateEndingState(void);
extern void MaybeExitEndingState(void);
extern void MaybeInitHolePreviewState(void);
extern void MaybeUpdateHolePreviewState(void);
extern void MaybeExitHolePreviewState(void);
extern void MaybeInitVsArenaState(void);
extern void MaybeUpdateVsArenaState(void);
extern void MaybeExitVsArenaState(void);
extern void Nop_80006238(void);

GameStateEntry g_gameStates[23] = {
    {(GameStateFunc) MaybeInitLoadingScreenState, (GameStateFunc) MaybeUpdateLoadingScreenState, (GameStateFunc) MaybeExitLoadingScreenState}, /* 0 GAME_STATE_LOADING */
    {(GameStateFunc) MaybeInitLogoState, (GameStateFunc) MaybeUpdateLogoState, (GameStateFunc) MaybeExitLogoState}, /* 1 GAME_STATE_LOGO */
    {(GameStateFunc) InitLevelState, (GameStateFunc) UpdateLevelState, (GameStateFunc) ExitLevelState}, /* 2 GAME_STATE_CHAMPION */
    {(GameStateFunc) MaybeInitCourseSelectState, (GameStateFunc) MaybeUpdateCourseSelectState, (GameStateFunc) MaybeExitCourseSelectState}, /* 3 GAME_STATE_COURSE_SELECT */
    {(GameStateFunc) MaybeInitPicwickState, (GameStateFunc) UpdatePicwickState, (GameStateFunc) MaybeExitPicwickState}, /* 4 GAME_STATE_PICWICK */
    {(GameStateFunc) MaybeInitShopState, (GameStateFunc) MaybeUpdateShopState, (GameStateFunc) MaybeExitShopState}, /* 5 GAME_STATE_SHOP */
    {(GameStateFunc) MaybeInitSoundTestState, (GameStateFunc) MaybeUpdateSoundTestState, (GameStateFunc) MaybeExitSoundTestState}, /* 6 GAME_STATE_SOUND_TEST */
    {(GameStateFunc) MaybeInitResultsState, (GameStateFunc) MaybeUpdateResultsState, (GameStateFunc) MaybeExitResultsState}, /* 7 GAME_STATE_RESULTS */
    {(GameStateFunc) MaybeInitGashaponState, (GameStateFunc) MaybeUpdateGashaponState, (GameStateFunc) MaybeExitGashaponState}, /* 8 GAME_STATE_GASHAPON */
    {(GameStateFunc) MaybeInitScorecardState, (GameStateFunc) MaybeUpdateScorecardState, (GameStateFunc) MaybeExitScorecardState}, /* 9 GAME_STATE_SCORECARD */
    {(GameStateFunc) MaybeInitMovieState, (GameStateFunc) MaybeUpdateMovieState, (GameStateFunc) MaybeExitMovieState}, /* 10 GAME_STATE_MOVIE */
    {(GameStateFunc) MaybeInitSaveSlotSelectState, (GameStateFunc) MaybeUpdateSaveSlotSelectState, (GameStateFunc) MaybeExitSaveSlotSelectState}, /* 11 GAME_STATE_SAVE_SLOT_SELECT */
    {(GameStateFunc) MaybeInitSlideshowState, (GameStateFunc) MaybeUpdateSlideshowState, (GameStateFunc) MaybeExitSlideshowState}, /* 12 GAME_STATE_SLIDESHOW */
    {(GameStateFunc) MaybeInitVsSetupState, (GameStateFunc) UpdateVsSetupState, (GameStateFunc) MaybeExitVsSetupState}, /* 13 GAME_STATE_VS_SETUP */
    {(GameStateFunc) InitCharacterSelectState, (GameStateFunc) UpdateCharacterSelectState, (GameStateFunc) ExitCharacterSelectState}, /* 14 GAME_STATE_CHARACTER_SELECT */
    {(GameStateFunc) MaybeInitBottleCapState, (GameStateFunc) UpdateBottleCapState, (GameStateFunc) MaybeExitBottleCapState}, /* 15 GAME_STATE_BOTTLE_CAP */
    {(GameStateFunc) MaybeInitLevelStateAttractMode, (GameStateFunc) MaybeUpdateLevelStateAttractMode, (GameStateFunc) MaybeExitLevelStateAttractMode}, /* 16 GAME_STATE_ATTRACT_MODE */
    {(GameStateFunc) InitLevelStateStrokePlay, (GameStateFunc) UpdateLevelStateStrokePlay, (GameStateFunc) ExitLevelStateStrokePlay}, /* 17 GAME_STATE_STROKE_PLAY */
    {(GameStateFunc) MaybeInitEndingState, (GameStateFunc) MaybeUpdateEndingState, (GameStateFunc) MaybeExitEndingState}, /* 18 GAME_STATE_ENDING */
    {(GameStateFunc) MaybeInitHolePreviewState, (GameStateFunc) MaybeUpdateHolePreviewState, (GameStateFunc) MaybeExitHolePreviewState}, /* 19 GAME_STATE_HOLE_PREVIEW */
    {(GameStateFunc) MaybeInitVsArenaState, (GameStateFunc) MaybeUpdateVsArenaState, (GameStateFunc) MaybeExitVsArenaState}, /* 20 GAME_STATE_VS_ARENA */
    {(GameStateFunc) MaybeInitSaveSlotSelectState, (GameStateFunc) MaybeUpdateSaveSlotSelectState, (GameStateFunc) MaybeExitSaveSlotSelectState}, /* 21 GAME_STATE_SAVE_SLOT_DELETE */
    {(GameStateFunc) Nop_80006238, (GameStateFunc) Nop_80006238, (GameStateFunc) Nop_80006238}, /* 22 GAME_STATE_COUNT (sentinel) */
};
