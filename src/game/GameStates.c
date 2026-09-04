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
extern void MaybeInitLevelState(void);
extern void MaybeUpdateLevelState(void);
extern void MaybeExitLevelState(void);
extern void MaybeInitCourseSelectState(void);
extern void MaybeUpdateCourseSelectState(void);
extern void MaybeExitCourseSelectState(void);
extern void MaybeInitPicwickState(void);
extern void MaybeUpdatePicwickState(void);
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
extern void MaybeInitMovieState2(void);
extern void MaybeUpdateMovieState2(void);
extern void MaybeExitMovieState2(void);
extern void MaybeInitSlideshowState(void);
extern void MaybeUpdateSlideshowState(void);
extern void MaybeExitSlideshowState(void);
extern void MaybeInitVsSetupState(void);
extern void MaybeUpdateVsSetupState(void);
extern void MaybeExitVsSetupState(void);
extern void MaybeInitCharacterSelectState(void);
extern void MaybeUpdateCharacterSelectState(void);
extern void MaybeExitCharacterSelectState(void);
extern void MaybeInitBocapState(void);
extern void MaybeUpdateBocapState(void);
extern void MaybeExitBocapState(void);
extern void MaybeInitLevelStateSuddenDeath(void);
extern void MaybeUpdateLevelStateSuddenDeath(void);
extern void MaybeExitLevelStateSuddenDeath(void);
extern void MaybeInitLevelStateStrokePlay(void);
extern void MaybeUpdateLevelStateStrokePlay(void);
extern void MaybeExitLevelStateStrokePlay(void);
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
    {(void*) MaybeInitLoadingScreenState, (void*) MaybeUpdateLoadingScreenState, (void*) MaybeExitLoadingScreenState}, /* 0 GAME_STATE_LOADING */
    {(void*) MaybeInitLogoState, (void*) MaybeUpdateLogoState, (void*) MaybeExitLogoState}, /* 1 GAME_STATE_LOGO */
    {(void*) MaybeInitLevelState, (void*) MaybeUpdateLevelState, (void*) MaybeExitLevelState}, /* 2 GAME_STATE_CHAMPION */
    {(void*) MaybeInitCourseSelectState, (void*) MaybeUpdateCourseSelectState, (void*) MaybeExitCourseSelectState}, /* 3 GAME_STATE_COURSE_SELECT */
    {(void*) MaybeInitPicwickState, (void*) MaybeUpdatePicwickState, (void*) MaybeExitPicwickState}, /* 4 GAME_STATE_PICWICK */
    {(void*) MaybeInitShopState, (void*) MaybeUpdateShopState, (void*) MaybeExitShopState}, /* 5 GAME_STATE_SHOP */
    {(void*) MaybeInitSoundTestState, (void*) MaybeUpdateSoundTestState, (void*) MaybeExitSoundTestState}, /* 6 GAME_STATE_SOUND_TEST */
    {(void*) MaybeInitResultsState, (void*) MaybeUpdateResultsState, (void*) MaybeExitResultsState}, /* 7 GAME_STATE_RESULTS */
    {(void*) MaybeInitGashaponState, (void*) MaybeUpdateGashaponState, (void*) MaybeExitGashaponState}, /* 8 GAME_STATE_GASHAPON */
    {(void*) MaybeInitScorecardState, (void*) MaybeUpdateScorecardState, (void*) MaybeExitScorecardState}, /* 9 GAME_STATE_SCORECARD */
    {(void*) MaybeInitMovieState, (void*) MaybeUpdateMovieState, (void*) MaybeExitMovieState}, /* 10 GAME_STATE_MOVIE */
    {(void*) MaybeInitMovieState2, (void*) MaybeUpdateMovieState2, (void*) MaybeExitMovieState2}, /* 11 GAME_STATE_MOVIE2 */
    {(void*) MaybeInitSlideshowState, (void*) MaybeUpdateSlideshowState, (void*) MaybeExitSlideshowState}, /* 12 GAME_STATE_SLIDESHOW */
    {(void*) MaybeInitVsSetupState, (void*) MaybeUpdateVsSetupState, (void*) MaybeExitVsSetupState}, /* 13 GAME_STATE_VS_SETUP */
    {(void*) MaybeInitCharacterSelectState, (void*) MaybeUpdateCharacterSelectState, (void*) MaybeExitCharacterSelectState}, /* 14 GAME_STATE_CHARACTER_SELECT */
    {(void*) MaybeInitBocapState, (void*) MaybeUpdateBocapState, (void*) MaybeExitBocapState}, /* 15 GAME_STATE_BOCAP */
    {(void*) MaybeInitLevelStateSuddenDeath, (void*) MaybeUpdateLevelStateSuddenDeath, (void*) MaybeExitLevelStateSuddenDeath}, /* 16 GAME_STATE_SUDDEN_DEATH */
    {(void*) MaybeInitLevelStateStrokePlay, (void*) MaybeUpdateLevelStateStrokePlay, (void*) MaybeExitLevelStateStrokePlay}, /* 17 GAME_STATE_STROKE_PLAY */
    {(void*) MaybeInitEndingState, (void*) MaybeUpdateEndingState, (void*) MaybeExitEndingState}, /* 18 GAME_STATE_ENDING */
    {(void*) MaybeInitHolePreviewState, (void*) MaybeUpdateHolePreviewState, (void*) MaybeExitHolePreviewState}, /* 19 GAME_STATE_HOLE_PREVIEW */
    {(void*) MaybeInitVsArenaState, (void*) MaybeUpdateVsArenaState, (void*) MaybeExitVsArenaState}, /* 20 GAME_STATE_VS_ARENA */
    {(void*) MaybeInitMovieState2, (void*) MaybeUpdateMovieState2, (void*) MaybeExitMovieState2}, /* 21 GAME_STATE_MOVIE2_ALIAS */
    {(void*) Nop_80006238, (void*) Nop_80006238, (void*) Nop_80006238}, /* 22 GAME_STATE_COUNT (sentinel) */
};
