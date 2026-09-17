#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/ResetThrowResultLayoutPhase1.h"
#include "game/MTRandom.h"

extern f32 lbl_8029DE8C, lbl_8029DE94, lbl_8029DE98, lbl_8029DE9C, lbl_8029DEA4;
extern f32 lbl_8029DEA8, lbl_8029DEAC, lbl_8029DEB4, lbl_8029DEB8, lbl_8029DEC4;
extern f32 lbl_8029DEC8, lbl_8029DECC, lbl_8029DED0, lbl_8029DEE8, lbl_8029DEEC;
extern f32 lbl_8029DEF0, lbl_8029DF48, lbl_8029DF4C, lbl_8029DF50, lbl_8029DF58;
extern f32 lbl_8029DF5C, lbl_8029DF68, lbl_8029DF6C;

/**
 * @note Address: 0x8006D15C
 * @note Size: 0x340
 * @note Match: 78.5%
 *
 * Attract Mode throw-result sub-state 1's own "reset visual layout"
 * helper - the sibling of ResetThrowResultLayoutPhase2 (sub-state 2's own version, see
 * that file's own comment) chosen instead whenever the working record's
 * `unkB` byte is 0 (see fn_80069BE0's own dispatch). Sets `sub->unk9 = 1`
 * / `sub->unkA = 1`, resets the same caption/board tween fields to their
 * resting layout, then fills a 5-entry, 0x50-byte-stride record array at
 * `sub+0x558` (the same array shape fn_80069BE0's own sub-state-0
 * initializer fills) with a `0xB4 + i*0x43` ramp position and 2
 * `MTRandom()`-jittered offsets per entry - a 5-item "recent throws"
 * board reset. Real struct shape of `sub` not independently confirmed -
 * kept as raw offset casts, same convention as
 * game/LevelStateUpdateAttractMode.c's own top comment. Confirmed via m2c
 * (build/GKREB2/asm/auto_01_8006CCF0_text.s).
 *
 * INVESTIGATED 2026-09-06 (full ground-truth disasm pass, not just
 * register tuning): the m2c first cut had 4 real structural gaps, all
 * fixed here (63.2% -> 78.5% fuzzy match):
 *   1) Retail caches ~13 repeated `.sdata2` float constants into 8
 *      callee-saved FP registers (f24-f31) across the whole function -
 *      the first cut re-read each global fresh at every use, so MWCC
 *      never needed the extra saved registers and the whole frame size
 *      (0x60 vs retail's real 0xC0) diverged from byte 0. Fixed by
 *      caching each 2+-use constant into a local matching retail's own
 *      reuse pattern.
 *   2) The first cut cached `g_levelData` once at function scope; retail
 *      re-reads it fresh independently in the 2 later blocks that use
 *      it (`ctx` is now scoped to each block).
 *   3) `*(u8 *) (rec + slot + 0x85)` compiled to an indexed `lbzx` load
 *      instead of retail's direct-immediate-offset `lbz` - fixed by
 *      materializing `rec + slot` as its own pointer (`recSlot`) first.
 *      The `rec`/`remaining`/`thisOne` naming (and the kind-0..4 logic
 *      itself) is independently cross-confirmed against the identical
 *      block in game/MaybeUpdateSuddenDeathThrowResult.c (the
 *      `PAD_BUTTON_A` case), which spells out the exact same computation
 *      with those exact variable roles.
 *   4) The first cut computed `(f32) pos` twice per loop iteration
 *      (once for `entry+0`, once for `entry+4`); retail computes it once
 *      and stores the same converted value to both offsets.
 * Remaining ~104 raw word diffs are pure register/scheduling residuals
 * (permuter-attempted; every found candidate at the best score replaced
 * the loop-carried `entry` pointer with a fixed pre-loop address for one
 * of the loop's stores - a genuine runtime bug, not a real fix, so
 * rejected). NonMatching.
 */
void ResetThrowResultLayoutPhase1(void *sub) {
    u8 *s = (u8 *) sub;
    s32 pos;
    u8 *entry;
    s32 i;
    f32 kBoardEnd;
    f32 kBoardRestY;
    f32 kZero;
    f32 kCaptionOff;
    f32 kBoardOffX;
    f32 kBoardOffY;
    f32 kJitterAdd;
    f32 kA10;
    f32 kA14;
    f32 kA24;
    f32 kMul;
    f32 kA44;

    *(u8 *) (s + 9) = 1;
    *(u8 *) (s + 0xA) = 1;
    kBoardEnd = lbl_8029DE98;
    *(f32 *) (s + 0x82C) = kBoardEnd;
    *(f32 *) (s + 0x83C) = lbl_8029DE8C;
    kBoardRestY = lbl_8029DED0;
    *(f32 *) (s + 0x840) = kBoardRestY;
    *(f32 *) (s + 0x830) = kBoardRestY;
    *(f32 *) (s + 0x84C) = lbl_8029DF48;
    *(f32 *) (s + 0x85C) = kBoardEnd;
    kZero = lbl_8029DE9C;
    *(f32 *) (s + 0x860) = kZero;
    *(f32 *) (s + 0x850) = kZero;
    *(f32 *) (s + 0x86C) = lbl_8029DEC4;
    *(f32 *) (s + 0x87C) = lbl_8029DEC8;
    kCaptionOff = lbl_8029DECC;
    *(f32 *) (s + 0x880) = kCaptionOff;
    *(f32 *) (s + 0x870) = kCaptionOff;
    *(f32 *) (s + 0x888) = lbl_8029DE94;
    kBoardOffX = lbl_8029DEA4;
    *(f32 *) (s + 0x898) = kBoardOffX;
    *(f32 *) (s + 0x88C) = lbl_8029DF50;
    *(f32 *) (s + 0x89C) = kBoardOffX;
    *(f32 *) (s + 0x8A0) = kZero;
    *(f32 *) (s + 0x890) = kZero;
    *(f32 *) (s + 0x8E8) = lbl_8029DF4C;
    kBoardOffY = lbl_8029DEA8;
    *(f32 *) (s + 0x8F8) = kBoardOffY;
    *(f32 *) (s + 0x8EC) = lbl_8029DF6C;
    *(f32 *) (s + 0x8FC) = kBoardOffY;
    kJitterAdd = lbl_8029DEAC;
    *(f32 *) (s + 0x900) = kJitterAdd;
    *(f32 *) (s + 0x8F0) = kJitterAdd;

    entry = s + 0x558;
    pos = 0xB4;
    kA10 = lbl_8029DF58;
    kA14 = lbl_8029DF5C;
    kA24 = lbl_8029DEEC;
    kMul = lbl_8029DEB8;
    kA44 = lbl_8029DEE8;
    for (i = 0; i < 5; i++) {
        f32 posF = (f32) pos;
        *(f32 *) (entry + 4) = posF;
        *(f32 *) (entry + 0) = posF;
        *(f32 *) (entry + 0x10) = kA10;
        *(f32 *) (entry + 0x14) = kA14;
        *(f32 *) (entry + 0x24) = kA24;
        *(f32 *) (entry + 0x18) = (kMul * (f32) (MTRandom() & 0x7FFF)) + kJitterAdd;
        *(f32 *) (entry + 0x28) = (kMul * (f32) (MTRandom() & 0x7FFF)) + kJitterAdd;
        *(f32 *) (entry + 0x44) = kA44;
        pos += 0x43;
        entry += 0x50;
    }

    *(f32 *) (s + 0x7DC) = lbl_8029DEF0 + (f32) (*(u8 *) (s + 0xC) * 0x43);
    *(f32 *) (s + 0x7EC) = lbl_8029DF68;
    *(f32 *) (s + 0x81C) = lbl_8029DEE8;

    {
        u8 *ctx = (u8 *) g_levelData;
        u8 slot = *(u8 *) (s + 0xC);
        u8 *rec = ctx + (*(u8 *) (ctx + 0xE) * 0xA0);
        u8 *recSlot = rec + slot;
        s32 remaining = ((PlayerRecord *) rec)->thrownCount - 1;
        s32 thisOne = *(u8 *) (recSlot + 0x85) - 1;
        s32 kind;

        if (thisOne < 0) {
            kind = 4;
        } else if (thisOne < 3) {
            kind = 0;
        } else if (remaining < 0) {
            kind = 1;
        } else if (remaining == (s32) slot) {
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
        u8 *ctx = (u8 *) g_levelData;
        u8 *rec = ctx + (*(u8 *) (ctx + 0xE) * 0xA0);
        u8 thrownCount = ((PlayerRecord *) rec)->thrownCount;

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
