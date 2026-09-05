#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/fn_8006CE34.h"
#include "game/MTRandom.h"

extern f32 lbl_8029DE8C, lbl_8029DE94, lbl_8029DE98, lbl_8029DE9C, lbl_8029DEA4;
extern f32 lbl_8029DEA8, lbl_8029DEAC, lbl_8029DEB4, lbl_8029DEB8, lbl_8029DEC4;
extern f32 lbl_8029DEC8, lbl_8029DECC, lbl_8029DED0, lbl_8029DEE8, lbl_8029DEEC;
extern f32 lbl_8029DEFC, lbl_8029DF48, lbl_8029DF4C, lbl_8029DF50, lbl_8029DF54;
extern f32 lbl_8029DF58, lbl_8029DF5C, lbl_8029DF60, lbl_8029DF64, lbl_8029DF68;

/**
 * @note Address: 0x8006CE34
 * @note Size: 0x328
 *
 * Sudden Death throw-result sub-state 2's own "reset visual layout"
 * helper - initializes the caption/board animation-tween fields of the
 * `sub` block (the same `ctx+0x808` working record fn_80069BE0's own
 * dispatch operates on) to their resting positions/colors, and rolls 3
 * pairs of `MTRandom()`-based random offsets (masked to 0x7FFF, scaled by
 * `lbl_8029DEB8`) for what looks like 3 independently-jittered visual
 * elements (score/streak/combo readouts, exact real-world label
 * unconfirmed). Sets `sub->unk9 = 2` / `sub->unkA = 2` (the "current
 * throw-result sub-state"/"caption kind" pair fn_80069BE0's own switch on
 * `sub->unk9` and fn_8006B074's own switch on `ctx->unkA` both read).
 * Real struct shape of `sub` not independently confirmed - kept as raw
 * offset casts, same convention as game/LevelStateUpdateSuddenDeath.c's
 * own top comment. Confirmed via m2c (build/GKREB2/asm/auto_01_8006CCF0_text.s);
 * NonMatching, first cut - not chased to byte-exact given the size of the
 * surrounding cluster.
 */
void fn_8006CE34(void *sub) {
    u8 *s = (u8 *) sub;
    u8 *ctx = (u8 *) g_levelData;
    u32 r0, r1;

    *(u8 *) (s + 9) = 2;
    *(u8 *) (s + 0xA) = 2;
    *(f32 *) (s + 0x82C) = lbl_8029DE98;
    *(f32 *) (s + 0x83C) = lbl_8029DE8C;
    *(f32 *) (s + 0x840) = lbl_8029DED0;
    *(f32 *) (s + 0x830) = lbl_8029DED0;
    *(f32 *) (s + 0x86C) = lbl_8029DF48;
    *(f32 *) (s + 0x87C) = lbl_8029DE98;
    *(f32 *) (s + 0x880) = lbl_8029DE9C;
    *(f32 *) (s + 0x870) = lbl_8029DE9C;
    *(f32 *) (s + 0x84C) = lbl_8029DEC4;
    *(f32 *) (s + 0x85C) = lbl_8029DEC8;
    *(f32 *) (s + 0x860) = lbl_8029DECC;
    *(f32 *) (s + 0x850) = lbl_8029DECC;
    *(f32 *) (s + 0x8A8) = lbl_8029DE94;
    *(f32 *) (s + 0x8B8) = lbl_8029DEA4;
    *(f32 *) (s + 0x8AC) = lbl_8029DEA4;
    *(f32 *) (s + 0x8BC) = lbl_8029DEA4;
    *(f32 *) (s + 0x8C0) = lbl_8029DE9C;
    *(f32 *) (s + 0x8B0) = lbl_8029DE9C;
    *(f32 *) (s + 0x8E8) = lbl_8029DF4C;
    *(f32 *) (s + 0x8F8) = lbl_8029DEA8;
    *(f32 *) (s + 0x8EC) = lbl_8029DF50;
    *(f32 *) (s + 0x8FC) = lbl_8029DEA8;
    *(f32 *) (s + 0x900) = lbl_8029DEAC;
    *(f32 *) (s + 0x8F0) = lbl_8029DEAC;
    *(f32 *) (s + 0x6EC) = lbl_8029DF54;
    *(f32 *) (s + 0x6E8) = lbl_8029DF54;
    *(f32 *) (s + 0x6F8) = lbl_8029DF58;
    *(f32 *) (s + 0x6FC) = lbl_8029DF5C;
    *(f32 *) (s + 0x70C) = lbl_8029DEEC;

    r0 = MTRandom() & 0x7FFF;
    *(f32 *) (s + 0x700) = (lbl_8029DEB8 * (f32) r0) + lbl_8029DEAC;
    r1 = MTRandom() & 0x7FFF;
    *(f32 *) (s + 0x710) = (lbl_8029DEB8 * (f32) r1) + lbl_8029DEAC;

    *(f32 *) (s + 0x72C) = lbl_8029DEE8;
    *(f32 *) (s + 0x73C) = lbl_8029DF60;
    *(f32 *) (s + 0x738) = lbl_8029DF60;
    *(f32 *) (s + 0x748) = lbl_8029DF58;
    *(f32 *) (s + 0x74C) = lbl_8029DF5C;
    *(f32 *) (s + 0x75C) = lbl_8029DEEC;

    r0 = MTRandom() & 0x7FFF;
    *(f32 *) (s + 0x750) = (lbl_8029DEB8 * (f32) r0) + lbl_8029DEAC;
    r1 = MTRandom() & 0x7FFF;
    *(f32 *) (s + 0x760) = (lbl_8029DEB8 * (f32) r1) + lbl_8029DEAC;

    *(f32 *) (s + 0x77C) = lbl_8029DEE8;
    *(f32 *) (s + 0x78C) = lbl_8029DF64;
    *(f32 *) (s + 0x788) = lbl_8029DF64;
    *(f32 *) (s + 0x798) = lbl_8029DF58;
    *(f32 *) (s + 0x79C) = lbl_8029DF5C;
    *(f32 *) (s + 0x7AC) = lbl_8029DEEC;

    r0 = MTRandom() & 0x7FFF;
    *(f32 *) (s + 0x7A0) = (lbl_8029DEB8 * (f32) r0) + lbl_8029DEAC;
    r1 = MTRandom() & 0x7FFF;
    *(f32 *) (s + 0x7B0) = (lbl_8029DEB8 * (f32) r1) + lbl_8029DEAC;

    *(f32 *) (s + 0x7CC) = lbl_8029DEE8;
    *(f32 *) (s + 0x7DC) = lbl_8029DEFC + (f32) (*(u8 *) (s + 0xD) * 0x43);
    *(f32 *) (s + 0x7EC) = lbl_8029DF68;

    if (*(u8 *) (s + 0xD) == *(u8 *) (ctx + (*(u8 *) (ctx + 0xE) * 0xA0) + 0x90)) {
        *(f32 *) (s + 0x950) = lbl_8029DEEC;
        *(f32 *) (s + 0x954) = lbl_8029DED0;
    } else {
        *(f32 *) (s + 0x950) = lbl_8029DEB4;
        *(f32 *) (s + 0x954) = lbl_8029DE9C;
    }

    {
        f32 v = (f32) ((*(u8 *) (ctx + (*(u8 *) (ctx + 0xE) * 0xA0) + 0x90) * 0x43) + 9);
        *(f32 *) (s + 0x8CC) = v;
        *(f32 *) (s + 0x8C8) = v;
    }
}
