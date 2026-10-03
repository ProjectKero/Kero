#ifndef _GAME_OPTIONSMENU
#define _GAME_OPTIONSMENU

#include <dolphin/types.h>
#include "game/GameSystem.h"

struct FrontEndState;

/* Real per-instance state for the interactive Options menu (phase 4 of
 * g_frontEndPhaseHandlers, see game/FrontEndPhases.c's own top comment),
 * carved out of the same 10-entry hub "item" blob every other phase
 * handler reuses for its own private scratch - only the fields this
 * menu's fields are FrontEndState's (stereoMono..controllerTypeScale,
 * rowScale[5], and the shared scrollPhase the dispatcher advances). 5 selectable
 * rows (cursor 0-4) map 1:1 onto the retail Options screen the user
 * already screenshotted: Sound (Stereo/Mono), BGM volume, SE volume,
 * a 2-choice toggle (Vibration?), and Controller Type (A/B/C) - matching
 * GameSettings' own bgmVolume/seVolume/controllerType fields exactly, plus
 * 2 single-bit fields packed into GameSettings.soundModeOffset (bit 0 =
 * the Stereo/Mono choice already documented there; bit 2, newly found
 * here, is a second on/off toggle GameSettings.h had only guessed might
 * live in its unconfirmed `pad6` bytes - it doesn't, it's this bit). */

/* Real Options-menu update handler (phase 4 of g_frontEndPhaseHandlers,
 * .text:0x80023A8C, size 0x780) - paired with the already-landed draw
 * routine DrawSoundOptionsMenu (game/SoundOptionsMenuDraw.c-to-be,
 * currently still fn_-named at .text:0x80022DEC). Reachable 2 ways,
 * both confirmed by this function's own exit logic: (1) from the real
 * main menu (UpdateMainMenuState, phase 3) pressing the back button with
 * "Options" selected, and (2) directly from FrontEndEntry
 * (phase 7) when resuming the hub from a paused Hole Preview (state 19) -
 * exiting via the confirm button (PAD_BUTTON_A, always -> phase 3/main
 * menu) or the back button (PAD_BUTTON_B, checks g_prevGameStateIndex:
 * if it's still 19/Hole Preview, re-requests state 19 to resume the
 * paused round instead of falling through to the main menu) both save
 * every row back into the real g_gameSettings fields first. NOT a title
 * screen - this is the real, already-screenshotted retail Options menu. */
s32 UpdateSoundOptionsMenu(struct FrontEndState *menuState, PadSlot *pad, f32 elapsedSeconds);

#endif
