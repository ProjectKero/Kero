#ifndef GAME_FRONTEND_H
#define GAME_FRONTEND_H

#include <dolphin/types.h>
#include "game/DrawQuad.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/GameSystem.h"
#include "game/FrontEndState.h"
#include "game/FrontEndPhase.h"
#include "game/FrontEndLayout.h"
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"
#include "game/LocalizedText.h"
#include "game/LanguageMenu.h"

s32 FrontEndIdle(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);
s32 FrontEndFirstBoot(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);

void DrawSoundOptionsMenu(struct FrontEndState *menuState);

void DrawLanguageSelectMenu(TextureCacheEntry *cache, LanguageMenuState *menuState);

void DrawBootSplashBackground(TextureCacheEntry *cache);

void SetGameLanguage(s32 language);

s32 GetLanguage(void);

void ResetLanguageToDefault(void);

s32 FrontEndAwaitSaveSlotSelectLoad(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);

/* The Options menu's update handler (phase 4 of g_frontEndPhaseHandlers),
 * drawn by DrawSoundOptionsMenu. Its state is FrontEndState's
 * (stereoMono..controllerLayoutScale, itemScale[5], and the shared
 * scrollPhase the dispatcher advances). The 5 rows (cursor 0-4) are Sound
 * (Stereo/Mono), BGM volume, SE volume, the Vibration toggle, and
 * Controller Type (A/B/C) - GameSettings' bgmVolume/seVolume/
 * controllerLayout fields plus two bits of GameSettings.optionFlags
 * (bit 0 the Stereo/Mono choice, bit 2 a second on/off toggle).
 * Reached from the main menu (UpdateMainMenuState, phase 3) with "Options"
 * selected, or from FrontEndEntry (phase 7) when resuming from a paused
 * Hole Preview (state 19). The confirm button (PAD_BUTTON_A) always
 * returns to phase 3; the back button (PAD_BUTTON_B) re-requests state 19
 * if g_prevGameStateIndex is still 19, resuming the paused round, else
 * returns to the main menu. Both save every row back into g_gameSettings
 * first. */
s32 UpdateSoundOptionsMenu(struct FrontEndState *menuState, PadSlot *pad, f32 elapsedSeconds);

s32 UpdateLanguageSettingScreen(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);

/* The interactive 2-way language-toggle widget (LanguageSelectMenu), used
 * by both the one-time boot prompt (GameBoot) and a second screen
 * (OptionsLanguageSetting) that may not be reachable.
 * Returns 0 while running, 1 once confirmed. */
s32 UpdateLanguageSelectMenu(PadSlot *pad, LanguageMenuState *menuState, f32 elapsedSeconds);

/* The interactive main menu is phase 3 of g_frontEndPhaseHandlers; its
 * state is FrontEndState's: `initialized`, `cursor` (0 "Start a game",
 * 1 "Delete a saved game", 2 "Options"), `promptScale`, the first three `itemScale` and `xHeld` (hold X for the
 * Help overlay, the same convention the options menu uses).
 *
 * The main menu's update handler is interactive from its first frame:
 * `initialized` is a one-time float/cursor setup flag, not a sub-state.
 *
 * PAD_BUTTON_A (the "confirm" SFX, 0x179) goes to phase `cursor < 2 ? 5 : 4`:
 * cursor 2 ("Options") opens the Options menu (phase 4), while cursor 0
 * ("Start a game") and cursor 1 ("Delete a saved game") both go to phase 5
 * (FrontEndAwaitSaveSlotSelectLoad), which then queues game state 11 or 21
 * by the same cursor. States 11 and 21 share their init/update/exit
 * handlers (InitSaveSlotSelectState/UpdateSaveSlotSelectState/
 * ExitSaveSlotSelectState); InitSaveSlotSelectState records
 * `isState21 = (g_gameStateIndex == 0x15)` and the shared code branches on
 * it. State 21 enters the Memory Card Manager (game/SaveSlotSelect.c's
 * `MemoryCardConfigHandler` table), whose phase 12 shows "Erase Ribbit King
 * save data?" (English message 11 of a 4-language x 19-message table,
 * picked by GetLanguage).
 *
 * PAD_BUTTON_B (the "back" SFX, 0x17B), from any cursor position, returns
 * phase 2 (ConfirmMainMenuSelection, a delay gate that calls
 * StartNewGameSetup once its timer elapses, unless canceled with
 * PAD_BUTTON_START, which routes back to phase 3) - a "quick start a new
 * game" shortcut independent of the highlighted item.
 */
s32 UpdateMainMenuState(struct FrontEndState *menuState, PadSlot *pad, f32 elapsedSeconds);

s32 UpdateTitleScreenState(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);

/* The phase handlers in g_frontEndPhaseHandlers. */
s32 FrontEndForwardToTitleScreen(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);

s32 RunFrontEndLoadSequence(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);

void StartBootFinalLoadFade(void);

void StartBootSplashExitFade(void);

void UpdateFrontEndState(s32 tickCount);

s32 FrontEndEntry(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);

void ExitFrontEndState(void);

void InitFrontEndState(void);

extern TexturedRect g_frontEndBackgroundRect;    /* the shared background's left 512 px */

/* [0] the background's right strip, [1] the menu frame,
 * [2]/[3] an item's icon (not selected/selected),
 * [4 + 2 * item] its box, +1 when selected */
extern TexturedRect g_frontEndMenuRects[10];

extern FloatUvRect g_frontEndTitleBox;           /* DrawPulsingTitleBox's box */

extern TexturedRect g_frontEndLoadingRectEarly;  /* loading screen, steps 0-4 */

extern TexturedRect g_frontEndLoadingRectLate;   /* loading screen, steps 5 on */

/* Both panels sit at {202,46,442,94} and differ only in which half of a
 * shared texture strip they show: the highlight crossfades between them. */
extern TexturedRect g_languageSelectBgRects[2];         /* each choice's panel */

extern TexturedRect g_languageSelectCursorRects[4];     /* [2 * choice] its highlighted label, +1 its plain one */

extern TexturedRect g_languageSelectChoiceRects[2];     /* each choice's label */

extern TexturedRect g_languageSelectDecorRects[4];

extern TexturedRect g_bootSplashRect;                   /* DrawBootSplashBackground's quad */

extern TexturedRect g_soundOptionsRects[49];            /* each selectable pair: [n] selected, [n + 1] not */

extern TexturedRect g_controllerIconRects[8];

extern u8 g_controllerIconIndices[3][6];                /* per controller type: its 6 icons */

extern s16 g_controllerIconPositions[6][2];             /* {x, y} of each icon */

#endif
