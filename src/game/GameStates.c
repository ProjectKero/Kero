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
#include "game/MaybeExitBottleCapState.h"
#include "game/MaybeExitEndingState.h"
#include "game/MaybeExitHolePreviewState.h"
#include "game/MaybeExitLevelStateAttractMode.h"
#include "game/MaybeExitLogoState.h"
#include "game/MaybeExitPicwickState.h"
#include "game/MaybeExitResultsState.h"
#include "game/MaybeExitScorecardState.h"
#include "game/MaybeExitShopState.h"
#include "game/MaybeExitSoundTestState.h"
#include "game/MaybeInitLevelStateAttractMode.h"
#include "game/MaybeInitLogoState.h"
#include "game/MaybeInitPicwickState.h"
#include "game/MaybeInitResultsState.h"
#include "game/MaybeInitScorecardState.h"
#include "game/MaybeInitShopState.h"
#include "game/MaybeInitVsArenaState.h"
#include "game/MaybeInitVsSetupState.h"
#include "game/MaybeUpdateLogoState.h"
#include "game/Nop_80006238.h"
#include "game/MaybeExitGashaponState.h"
#include "game/MaybeExitLoadingScreenState.h"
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

extern void MaybeUpdateLoadingScreenState(void);
extern void UpdateLevelState(void);
extern void MaybeInitCourseSelectState(void);
extern void MaybeUpdateCourseSelectState(void);
extern void MaybeExitCourseSelectState(void);
extern void UpdatePicwickState(void);
extern void MaybeUpdateShopState(void);
extern void MaybeUpdateResultsState(void);
extern void MaybeUpdateScorecardState(void);
extern void UpdateVsSetupState(void);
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
extern void UpdateBottleCapState(void);
extern void MaybeUpdateLevelStateAttractMode(void);
extern void UpdateLevelStateStrokePlay(void);
extern void MaybeUpdateHolePreviewState(void);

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
    {(GameStateFunc) MaybeInitSaveScreenState, (GameStateFunc) MaybeUpdateSaveScreenState, (GameStateFunc) MaybeExitSaveScreenState}, /* 10 GAME_STATE_SAVE_SCREEN */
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
