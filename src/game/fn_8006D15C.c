#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/fn_8006D15C.h"
#include "game/MTRandom.h"

extern f32 lbl_8029DE8C, lbl_8029DE94, lbl_8029DE98, lbl_8029DE9C, lbl_8029DEA4;
extern f32 lbl_8029DEA8, lbl_8029DEAC, lbl_8029DEB4, lbl_8029DEB8, lbl_8029DEC4;
extern f32 lbl_8029DEC8, lbl_8029DECC, lbl_8029DED0, lbl_8029DEE8, lbl_8029DEEC;
extern f32 lbl_8029DEF0, lbl_8029DF48, lbl_8029DF4C, lbl_8029DF50, lbl_8029DF58;
extern f32 lbl_8029DF5C, lbl_8029DF68, lbl_8029DF6C;

/**
 * @note Address: 0x8006D15C
 * @note Size: 0x340
 *
 * Sudden Death throw-result sub-state 1's own "reset visual layout"
 * helper - the sibling of fn_8006CE34 (sub-state 2's own version, see
 * that file's own comment) chosen instead whenever the working record's
 * `unkB` byte is 0 (see fn_80069BE0's own dispatch). Sets `sub->unk9 = 1`
 * / `sub->unkA = 1`, resets the same caption/board tween fields to their
 * resting layout, then fills a 5-entry, 0x50-byte-stride record array at
 * `sub+0x558` (the same array shape fn_80069BE0's own sub-state-0
 * initializer fills) with a `0xB4 + i*0x43` ramp position and 2
 * `MTRandom()`-jittered offsets per entry - a 5-item "recent throws"
 * board reset. Real struct shape of `sub` not independently confirmed -
 * kept as raw offset casts, same convention as
 * game/LevelStateUpdateSuddenDeath.c's own top comment. Confirmed via m2c
 * (build/GKREB2/asm/auto_01_8006CCF0_text.s); NonMatching, first cut.
 */
void fn_8006D15C(void *sub) {
    u8 *s = (u8 *) sub;
    u8 *ctx = (u8 *) g_levelData;
    u8 *entry;
    s32 pos;
    s32 i;

    *(u8 *) (s + 9) = 1;
    *(u8 *) (s + 0xA) = 1;
    *(f32 *) (s + 0x82C) = lbl_8029DE98;
    *(f32 *) (s + 0x83C) = lbl_8029DE8C;
    *(f32 *) (s + 0x840) = lbl_8029DED0;
    *(f32 *) (s + 0x830) = lbl_8029DED0;
    *(f32 *) (s + 0x84C) = lbl_8029DF48;
    *(f32 *) (s + 0x85C) = lbl_8029DE98;
    *(f32 *) (s + 0x860) = lbl_8029DE9C;
    *(f32 *) (s + 0x850) = lbl_8029DE9C;
    *(f32 *) (s + 0x86C) = lbl_8029DEC4;
    *(f32 *) (s + 0x87C) = lbl_8029DEC8;
    *(f32 *) (s + 0x880) = lbl_8029DECC;
    *(f32 *) (s + 0x870) = lbl_8029DECC;
    *(f32 *) (s + 0x888) = lbl_8029DE94;
    *(f32 *) (s + 0x898) = lbl_8029DEA4;
    *(f32 *) (s + 0x88C) = lbl_8029DF50;
    *(f32 *) (s + 0x89C) = lbl_8029DEA4;
    *(f32 *) (s + 0x8A0) = lbl_8029DE9C;
    *(f32 *) (s + 0x890) = lbl_8029DE9C;
    *(f32 *) (s + 0x8E8) = lbl_8029DF4C;
    *(f32 *) (s + 0x8F8) = lbl_8029DEA8;
    *(f32 *) (s + 0x8EC) = lbl_8029DF6C;
    *(f32 *) (s + 0x8FC) = lbl_8029DEA8;
    *(f32 *) (s + 0x900) = lbl_8029DEAC;
    *(f32 *) (s + 0x8F0) = lbl_8029DEAC;

    entry = s + 0x558;
    pos = 0xB4;
    for (i = 0; i < 5; i++) {
        *(f32 *) (entry + 4) = (f32) pos;
        *(f32 *) (entry + 0) = (f32) pos;
        *(f32 *) (entry + 0x10) = lbl_8029DF58;
        *(f32 *) (entry + 0x14) = lbl_8029DF5C;
        *(f32 *) (entry + 0x24) = lbl_8029DEEC;
        *(f32 *) (entry + 0x18) = (lbl_8029DEB8 * (f32) (MTRandom() & 0x7FFF)) + lbl_8029DEAC;
        *(f32 *) (entry + 0x28) = (lbl_8029DEB8 * (f32) (MTRandom() & 0x7FFF)) + lbl_8029DEAC;
        *(f32 *) (entry + 0x44) = lbl_8029DEE8;
        pos += 0x43;
        entry += 0x50;
    }

    *(f32 *) (s + 0x7DC) = lbl_8029DEF0 + (f32) (*(u8 *) (s + 0xC) * 0x43);
    *(f32 *) (s + 0x7EC) = lbl_8029DF68;
    *(f32 *) (s + 0x81C) = lbl_8029DEE8;

    {
        u8 slot = *(u8 *) (s + 0xC);
        u8 *player = ctx + (*(u8 *) (ctx + 0xE) * 0xA0);
        s32 a = *(u8 *) (player + 0x8B) - 1;
        s32 b = *(u8 *) (player + slot + 0x85) - 1;
        s32 kind;

        if (b < 0) {
            kind = 4;
        } else if (b < 3) {
            kind = 0;
        } else if (a < 0) {
            kind = 1;
        } else if (a == (s32) slot) {
            kind = 2;
        } else {
            kind = 3;
        }

        if (kind == 4) {
            *(f32 *) (s + 0x950) = lbl_8029DEEC;
            *(f32 *) (s + 0x954) = lbl_8029DED0;
        } else {
            *(f32 *) (s + 0x950) = lbl_8029DEB4;
            *(f32 *) (s + 0x954) = lbl_8029DE9C;
        }
    }

    {
        u8 thrownCount = *(u8 *) (ctx + (*(u8 *) (ctx + 0xE) * 0xA0) + 0x8B);

        if (thrownCount != 0) {
            f32 v = (f32) (((thrownCount - 1) * 0x43) + 9);
            *(f32 *) (s + 0x940) = lbl_8029DEEC;
            *(f32 *) (s + 0x944) = lbl_8029DED0;
            *(f32 *) (s + 0x90C) = v;
            *(f32 *) (s + 0x908) = v;
        } else {
            *(f32 *) (s + 0x940) = lbl_8029DEB4;
            *(f32 *) (s + 0x944) = lbl_8029DE9C;
        }
    }
}
