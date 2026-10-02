#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/GameState.h"
#include "game/LevelTransitionParams.h"
#include "game/PlayUISound.h"
#include "game/ResetThrowResultLayoutPhase1.h"
#include "game/StartThrowResultScreen.h"
#include "game/ResetThrowResultBoardLayout.h"

extern const f32 lbl_8029DE90, lbl_8029DE9C, lbl_8029DEAC, lbl_8029DEBC, lbl_8029DEC4;
extern const f32 lbl_8029DED4, lbl_8029DED8, lbl_8029DEDC, lbl_8029DEE0, lbl_8029DEE4;

/**
 * @note Address: 0x8006CCF0
 * @note Size: 0x144
 * @note Match: 100% (fuzzy)
 *
 * Starts the throw-result screen on the record `sub` (ctx+0x808 of the
 * attract/level state): clears its +0xB..+0xD bytes, has ResetThrowResultBoardLayout set up
 * its later phase, then either resets the layout through
 * ResetThrowResultLayoutPhase1 (when the active player's record has byte
 * +0x14 set, or the level was left for reason 2, 4 or 5) or lays out the
 * caption board at its resting positions. Finally sets up the pad's repeat
 * state, marks the screen started (+8 = 1) and plays UI sound 0x187. Real
 * struct shape of `sub` not confirmed - kept as raw offset casts like its
 * siblings in game/ResetThrowResultLayoutPhases.c.
 *
 * The active player's sub-record (the 0xA0-byte records start at
 * g_levelData+0x14 in this view) is indexed as an array of 0xA0-byte rows:
 * that spelling keeps the +0x14 as a displacement like retail. NonMatching
 * only for the int-to-float bias double, which lives in the pool shared
 * with the neighbouring throw-result functions.
 */
void StartThrowResultScreen(void *sub) {
    u8 *s = (u8 *) sub;
    u8 *rec;

    s[0xD] = 0;
    s[0xC] = 0;
    s[0xB] = 0;
    ResetThrowResultBoardLayout(sub);
    rec = ((u8 (*)[0xA0]) ((u8 *) g_levelData + 0x14))[*((u8 *) g_levelData + 0xE)];
    if (rec[0] != 0 ||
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
