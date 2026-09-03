#include <dolphin/types.h>
#include <game/GameState.h>
#include "m2c_macros.h"

/* Real g_gameStates entry 1 trio (init/update/exit) - the state right after
 * the loading screen. init is a genuine no-op (confirmed via g_gameStates'
 * own table, .data:0x8016460C). Renamed from "LanguageMenuState": the
 * update tick below has no menu/input-handling logic at all, just a timed
 * auto-transition - this is a logo/splash screen, not a menu. */
void MaybeInitLogoState(void) {
}

/* Shared "pending transition" globals (g_gameStateFlags/g_nextGameStateIndex
 * bit 0x1000 = "a state change is requested", see game/GameState.h). Real
 * logic confirmed via m2c - a router keyed on lbl_8029C070 (a u16 written
 * from many unrelated places across the game: scorecard, character select,
 * etc - most likely a reused scratch field carrying a "where to go after
 * the logo" code, not a value this state produces itself) and, once >= 8
 * and outside 2 special ranges, on lbl_8029C090 (written to 0/1/2
 * elsewhere, selects Sudden Death vs Stroke Play vs the default
 * Champion/level state). No button/input reads anywhere in this function -
 * consistent with a logo/splash screen shown for some duration and then
 * auto-advancing to whatever the caller queued up, not a real menu. */
void MaybeUpdateLogoState(void) {
    extern u16 lbl_8029C070;
    extern u8 lbl_8029C090;

    if ((s32) lbl_8029C070 == 7) {
        g_nextGameStateIndex = GAME_STATE_MOVIE;
        g_gameStateFlags |= 0x1000;
        return;
    }
    if ((s32) lbl_8029C070 < 7) {
        if ((s32) lbl_8029C070 == 0) {
            g_nextGameStateIndex = GAME_STATE_COURSE_SELECT;
            g_gameStateFlags |= 0x1000;
            return;
        }
    } else if ((s32) lbl_8029C070 < 0x25) {
        if ((s32) lbl_8029C070 >= 0x20) {
            g_nextGameStateIndex = GAME_STATE_RESULTS;
            g_gameStateFlags |= 0x1000;
            return;
        }
    }
    if ((u16) lbl_8029C070 >= 8U) {
        switch ((s32) lbl_8029C090) {
        case 1:
            g_nextGameStateIndex = GAME_STATE_SUDDEN_DEATH;
            g_gameStateFlags |= 0x1000;
            break;
        case 2:
            g_nextGameStateIndex = GAME_STATE_STROKE_PLAY;
            g_gameStateFlags |= 0x1000;
            break;
        default:
            g_nextGameStateIndex = GAME_STATE_CHAMPION;
            g_gameStateFlags |= 0x1000;
            break;
        }
    }
}

void MaybeExitLogoState(void) {
    extern u8 lbl_8029C090;

    lbl_8029C090 = 0;
}
