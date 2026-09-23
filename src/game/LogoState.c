#include <dolphin/types.h>
#include <game/GameState.h>
#include "m2c_macros.h"

/**
 * @note Address: 0x80022DAC
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Real g_gameStates entry 1 trio (init/update/exit) - the state right after
 * the loading screen. init is a genuine no-op (confirmed via g_gameStates'
 * own table, .data:0x8016460C). Renamed from "LanguageMenuState": the
 * update tick below has no menu/input-handling logic at all, just a timed
 * auto-transition - this is a logo/splash screen, not a menu.
 */
void InitLogoState(void) {
}

/**
 * @note Address: 0x80022CBC
 * @note Size: 0xE4
 * @note Match: 76.47% (fuzzy)
 *
 * Shared "pending transition" globals (g_gameStateFlags/g_nextGameStateIndex
 * bit 0x1000 = "a state change is requested", see game/GameState.h). Real
 * logic confirmed via m2c - a router keyed on lbl_8029C070 (a u16 written
 * from many unrelated places across the game: scorecard, character select,
 * etc - most likely a reused scratch field carrying a "where to go after
 * the logo" code, not a value this state produces itself) and, once >= 8
 * and outside 2 special ranges, on lbl_8029C090 (written to 0/1/2
 * elsewhere, selects Attract Mode vs Stroke Play vs the default
 * Champion/level state). No button/input reads anywhere in this function -
 * consistent with a logo/splash screen shown for some duration and then
 * auto-advancing to whatever the caller queued up, not a real menu.
 *
 * Residual: retail's real disasm tests
 * `== 7` (movie), `== 0`/`< 7` (course select) and `>= 0x20`/`< 0x25`
 * (results) as 3 independent top-level `if`s (a redundant 2nd `>= 7`
 * compare instead of reusing the first cmpwi's condition register), and
 * places the `==7` body out-of-line after the other two - writing this
 * as an `else if` chain instead reproduces that same block order/layout
 * (course_select, movie, results) and raised the fuzzy score, but the
 * exact redundant-compare shape and final register choice (r0 vs r3 in
 * each `sth`/`ori` pair) don't fully reproduce; not chased further. */
void MaybeUpdateLogoState(s32 elapsedFrames) {
    extern u16 lbl_8029C070;
    extern u8 lbl_8029C090;

    if ((s32) lbl_8029C070 < 7) {
        if ((s32) lbl_8029C070 == 0) {
            g_nextGameStateIndex = GAME_STATE_COURSE_SELECT;
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            return;
        }
    } else if ((s32) lbl_8029C070 == 7) {
        g_nextGameStateIndex = GAME_STATE_SAVE_SCREEN;
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
        return;
    } else if ((s32) lbl_8029C070 < 0x25) {
        if ((s32) lbl_8029C070 >= 0x20) {
            g_nextGameStateIndex = GAME_STATE_RESULTS;
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            return;
        }
    }
    if ((u16) lbl_8029C070 >= 8U) {
        switch ((s32) lbl_8029C090) {
        case 1:
            g_nextGameStateIndex = GAME_STATE_ATTRACT_MODE;
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            break;
        case 2:
            g_nextGameStateIndex = GAME_STATE_STROKE_PLAY;
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            break;
        default:
            g_nextGameStateIndex = GAME_STATE_CHAMPION;
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            break;
        }
    }
}

/**
 * @note Address: 0x80022DA0
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Resets lbl_8029C090 (the logo-state routing byte MaybeUpdateLogoState
 * reads, see its own comment above) to 0.
 */
void MaybeExitLogoState(void) {
    extern u8 lbl_8029C090;

    lbl_8029C090 = 0;
}
