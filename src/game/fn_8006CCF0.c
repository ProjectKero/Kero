#include <dolphin/types.h>
#include "game/ConfigurePadRepeatState.h"
#include "game/GameState.h"
#include "game/LevelTransitionParams.h"
#include "game/PlayUISound.h"
#include "game/ResetThrowResultLayoutPhase1.h"
#include "game/fn_8006CCF0.h"
#include "game/fn_8006D70C.h"

extern const f32 lbl_8029DE90, lbl_8029DE9C, lbl_8029DEAC, lbl_8029DEBC, lbl_8029DEC4;
extern const f32 lbl_8029DED4, lbl_8029DED8, lbl_8029DEDC, lbl_8029DEE0, lbl_8029DEE4;
extern const f32 lbl_8029DEE8;

static inline PlayerRecord *GetActivePlayerRecord(void) {
    return &((PlayerRecord *) g_levelData)[((u8 *) g_levelData)[0xE]];
}

/**
 * @note Address: 0x8006CCF0
 * @note Size: 0x144
 * @note Match: 98.3% (fuzzy)
 *
 * Starts the throw-result screen on the record `sub` (ctx+0x808 of the
 * attract/level state): clears its +0xB..+0xD bytes, has fn_8006D70C set up
 * its later phase, then either resets the layout through
 * ResetThrowResultLayoutPhase1 (when the active player's record has byte
 * +0x14 set, or the level was left for reason 2, 4 or 5) or lays out the
 * caption board at its resting positions. Finally sets up the pad's repeat
 * state, marks the screen started (+8 = 1) and plays UI sound 0x187. Real
 * struct shape of `sub` not confirmed - kept as raw offset casts like its
 * siblings in game/ResetThrowResultLayoutPhases.c.
 *
 * NonMatching: retail reaches the active player's byte +0x14 with a plain
 * `add` of the scaled index and a 0x14 displacement, here MWCC folds the
 * 0x14 into an indexed load (every spelling of the record pointer tried
 * gives the same fold); and the int-to-float bias double lives in the
 * pool shared with the neighbouring throw-result functions.
 */
void fn_8006CCF0(void *sub) {
    u8 *s = (u8 *) sub;

    s[0xD] = 0;
    s[0xC] = 0;
    s[0xB] = 0;
    fn_8006D70C(sub);
    if (GetActivePlayerRecord()->field0x14 != 0 ||
        (u8) (g_levelTransitionParams.exitReason - 4) <= 1 || g_levelTransitionParams.exitReason == 2) {
        ResetThrowResultLayoutPhase1(sub);
    } else {
        s[9] = 0;
        *(f32 *) (s + 0x82C) = lbl_8029DEBC;
        *(f32 *) (s + 0x83C) = lbl_8029DED8;
        *(f32 *) (s + 0x840) = lbl_8029DE90;
        *(f32 *) (s + 0x830) = lbl_8029DE90;
        *(f32 *) (s + 0x84C) = lbl_8029DEC4;
        *(f32 *) (s + 0x85C) = lbl_8029DEDC;
        *(f32 *) (s + 0x860) = lbl_8029DE9C;
        *(f32 *) (s + 0x850) = lbl_8029DE9C;
        *(f32 *) (s + 0x86C) = lbl_8029DEC4;
        *(f32 *) (s + 0x87C) = lbl_8029DEE0;
        *(f32 *) (s + 0x880) = lbl_8029DEAC;
        *(f32 *) (s + 0x870) = lbl_8029DEAC;
        *(f32 *) (s + 0x7DC) = lbl_8029DEE4;
        *(f32 *) (s + 0x7EC) = lbl_8029DED4 + (f32) (s[0xB] * 0x35);
        *(f32 *) (s + 0x81C) = lbl_8029DEE8;
    }
    ConfigurePadRepeatState(1, 0xF, 8, 4);
    s[8] = 1;
    PlayUISound(0x187);
}
