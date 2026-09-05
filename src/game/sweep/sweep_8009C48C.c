/* Landed 2026-09, TRUE 100% (13-entry callback-table investigation,
 * follow-up pass). This is table entry index 3 (0-based)
 * of the 13-entry function-pointer table at .data:0x8016F000-0x8016F034
 * documented in sweep_8009AA3C.c's comment, and the largest/most
 * significant entry decompiled so far - the "create/select a save slot"
 * handler.
 *
 * Real behavior, confirmed via disasm + the already-real
 * game/GameSettings.h / game/SaveSlotState.h headers: arg1's own
 * +8 bitfield carries a D-pad-style left/right (bits 0x400001/0x800002)
 * that cycles arg0's own "selected slot" byte (+3) through 0-3, and a
 * "confirm" bit (0x100) that - once arg1's +4 "busy" bit (0x400) and a
 * separate "cancel" bit (+8's 0x200) are both clear - repoints the
 * global `g_currentSaveSlot` (game/SaveSlotState.h) at slot N's own
 * sub-block of the shared g_saveDataBuffer 4-slot save-data buffer
 * (`g_saveDataBuffer + N*0x100 + 0x18`, same slot layout fn_8009C960
 * validates). If the selected slot's own "KD" magic bit isn't already
 * set in g_saveDataBuffer+0x11, it zero-initializes that slot's 0x100-byte
 * block with real GameSettings field values (soundModeOffset/bgmVolume/
 * seVolume/controllerType copied straight from the live g_gameSettings
 * global) and a "KD" magic word (0x4B44) + fixed size fields; either way
 * it also seeds a fresh RTC-based random state (`g_saveDataBuffer+4` via
 * MTRandom(), `+8`/`+0xC` via a 64-bit `OSGetTime() / (hwreg>>2)`
 * conversion through the runtime's own `__div2i` helper) the FIRST time
 * any slot is ever touched (arg0's own +0x6A "first touch" flag). Ends
 * by publishing the new slot as `lbl_8029C03C` (a second global pointer
 * alias for the same struct - not yet named/homed) and returning one of
 * several sub-state codes (0xE/0xF/2) depending on arg0's own +0x68 mode
 * byte and whether any pending config-write flags are set.
 *
 * MTRandom()/OSGetTime()/OSGetSoundMode() are called with m2c-guessed
 * argument counts that DON'T match their real (already-landed) zero-arg
 * signatures - confirmed via disasm that the apparent "arguments" m2c
 * inferred are just live registers left over from prior unrelated code,
 * not real call arguments (same class of m2c misread documented in
 * sweep_8009B8C4.c for MaybeGetConfigField0x38).
 *
 * 2026-09 second follow-up (closed to TRUE 100%): two real bugs, not
 * tie-breaks:
 *
 *   1. `if ((temp_r3_2 & 0x100) == 0) { return -1; }` was a real early
 *      return, but ground-truth disasm shows retail's own -1 return
 *      here is NOT independent - it's a direct branch into the shared
 *      `li r3,-1` instruction that also serves the function's own
 *      default fallthrough at the very end (the "confirm bit already
 *      set" case's -1 is a distinct, separately-materialized return
 *      elsewhere; only THIS one gets merged). Restructuring so the
 *      "confirm bit set" body is the positive-condition `if` (inlined
 *      directly, matching retail's fallthrough) and the -1 case is a
 *      single trailing `return -1;` at the very end let the compiler's
 *      own tail-merging find that same shared instruction - closed 141
 *      of the previous 149 word mismatches by itself. Same class as
 *      this project's documented "single trailing return, not multiple
 *      early return SAMEVALUE" lever, just realized through positive-
 *      condition nesting rather than literally deleting a duplicate
 *      `return`.
 *   2. The remaining 8-word gap was the previously-documented
 *      "selected slot" byte register swap (temp_r29 in r29 for retail,
 *      r30 for this compile) - responded to reordering `temp_r29`'s
 *      declaration relative to a second, later-introduced `temp_r30`
 *      local (needs `temp_r30` declared FIRST, immediately before
 *      `temp_r29`, both block-scoped to the `if (temp_r3_2 & 0x100)`
 *      body they're only live in - function-top declaration order had
 *      no effect, block-scoped order did). This closed 4 of the 8
 *      remaining words.
 *
 * The final 4-word residual (`1 << temp_r29`'s cached result reused for
 * both the "slot already initialized" test and the later `|=` bit-set -
 * retail and this compile picked opposite registers for the literal `1`
 * vs. the loaded flags byte feeding the `and.`) did not respond to any
 * manual operand-order or statement-order permutation. Found via a real
 * decomp-permuter run (score 20 -> 0 at iteration 1570, tools/permuter_work/
 * fn_8009C48C/output-0-1): dropping the named `temp_r30` local entirely
 * and writing `(1 << temp_r29)` inline at both use sites (recomputing the
 * shift rather than caching it) reproduces retail's exact register
 * choice - MWCC's own CSE still collapses the two syntactic recomputations
 * into the same one-shift codegen retail has, it just makes a different
 * register assignment than when the value came from an explicit named
 * local. Fully verified TRUE 100% via raw_bytes_match AND rawdiff
 * (IDENTICAL) post-fix. */
#include <dolphin/types.h>
#include <string.h>
#include "m2c_macros.h"
#include "game/GameSettings.h"
#include "game/SaveSlotState.h"
#include "game/MTRandom.h"
#include "dolphin/os/OSTime.h"
#include "dolphin/os/OSRtc.h"

void MaybePlayUISound(s32 soundId);
s32 fn_800E66A8(s32, s32 *, s32 *);
s64 __div2i(s64 a, s64 b);
extern u8 g_saveDataBuffer[0x418];
extern void *lbl_8029C03C;

s32 fn_8009C48C(void *arg0, void *arg1) {
    s32 spC;
    s32 sp8;
    s16 temp_r0;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r4;
    s32 temp_r5;
    s32 var_r3;
    s64 temp_ret;
    u8 temp_r5_2;

    if (M2C_FIELD(arg0, u8 *, 2) == 0) {
        temp_r0 = M2C_FIELD(arg0, s16 *, 0x72);
        switch (temp_r0) {
        case 4:
            M2C_FIELD(arg0, s32 *, 4) = M2C_FIELD(arg0, s32 *, 4) | 0x10000;
            M2C_FIELD(arg0, u8 *, 0x6A) = 1U;
            break;
        case 1:
            M2C_FIELD(arg0, u8 *, 0x6A) = 1U;
            M2C_FIELD(arg0, u8 *, 0x68) = 3U;
            break;
        case 5:
            M2C_FIELD(arg0, s32 *, 4) = M2C_FIELD(arg0, s32 *, 4) | 0x40000;
            M2C_FIELD(arg0, u8 *, 0x68) = 2U;
            M2C_FIELD(arg0, u8 *, 0x6A) = 1U;
            break;
        case 6:
            M2C_FIELD(arg0, s32 *, 4) = M2C_FIELD(arg0, s32 *, 4) | 0x80000;
            M2C_FIELD(arg0, u8 *, 0x68) = 1U;
            break;
        case 7:
            M2C_FIELD(arg0, s32 *, 4) = M2C_FIELD(arg0, s32 *, 4) | 0x100000;
            M2C_FIELD(arg0, u8 *, 0x68) = 1U;
            break;
        }
        M2C_FIELD(arg0, s32 *, 4) = M2C_FIELD(arg0, s32 *, 4) | 0xB;
        if ((M2C_FIELD(arg0, u8 *, 0x6A) == 0) && (M2C_FIELD(arg0, u8 *, 0x70) != 0)) {
            M2C_FIELD(arg0, s32 *, 4) = M2C_FIELD(arg0, s32 *, 4) | 4;
        }
        M2C_FIELD(arg0, u8 *, 2) = M2C_FIELD(arg0, u8 *, 2) + 1;
    }
    temp_r5 = M2C_FIELD(arg1, s32 *, 8);
    var_r4 = 0;
    if (temp_r5 & 0x400001) {
        var_r4 = -1;
    }
    if (temp_r5 & 0x800002) {
        var_r4 = 1;
    }
    if (var_r4 != 0) {
        var_r4 += M2C_FIELD(arg0, u8 *, 3);
        if (var_r4 < 0) {
            var_r4 = 3;
        } else if (var_r4 > 3) {
            var_r4 = 0;
        }
        M2C_FIELD(arg0, u8 *, 3) = (u8) var_r4;
        MaybePlayUISound(0x177);
    }
    temp_r3 = fn_800E66A8(0, &sp8, &spC);
    switch (temp_r3) {
    case -1:
        var_r3 = 0;
        break;
    case -128:
    case -3:
        var_r3 = 3;
        break;
    case -2:
        var_r3 = 2;
        break;
    case 0:
        var_r3 = 1;
        M2C_FIELD(arg0, s32 *, 0x7C) = sp8;
        M2C_FIELD(arg0, s32 *, 0x84) = spC;
        break;
    default:
        var_r3 = 0;
        break;
    }
    if ((var_r3 != 0) && ((s32) M2C_FIELD(arg0, u8 *, 0x68) != var_r3)) {
        return 0;
    }
    if (M2C_FIELD(arg1, s32 *, 4) & 0x400) {
        M2C_FIELD(arg0, s8 *, 0x63) = 1;
        return -1;
    }
    M2C_FIELD(arg0, s8 *, 0x63) = 0;
    temp_r3_2 = M2C_FIELD(arg1, s32 *, 8);
    if (temp_r3_2 & 0x200) {
        return 3;
    }
    if (temp_r3_2 & 0x100) {
        s32 temp_r29;

        temp_r29 = M2C_FIELD(arg0, u8 *, 3);
        g_currentSaveSlot = g_saveDataBuffer + (temp_r29 << 8) + 0x18;
        if (M2C_FIELD(arg0, u8 *, 0x68) != 1) {
            M2C_FIELD(arg0, u8 *, 0x6A) = 1U;
        }
        if (M2C_FIELD(arg0, u8 *, 0x60) != 0) {
            if ((M2C_FIELD(arg0, u8 *, 0x6A) == 0) && (M2C_FIELD(g_saveDataBuffer, u8 *, 0x11) & (1 << M2C_FIELD(arg0, u8 *, 3)))) {
                MaybePlayUISound(0x179);
                return 0xC;
            }
            MaybePlayUISound(0x17C);
            return -1;
        }
        if (M2C_FIELD(arg0, u8 *, 0x6A) != 0) {
            memset(g_saveDataBuffer, 0, 0x418);
            temp_ret = __div2i(OSGetTime(), (s64) (*(u32 *) 0x800000F8 >> 2));
            M2C_FIELD(g_saveDataBuffer, u32 *, 0xC) = (u32) temp_ret;
            M2C_FIELD(g_saveDataBuffer, u32 *, 8) = (u32) (temp_ret >> 32);
            M2C_FIELD(g_saveDataBuffer, s32 *, 4) = MTRandom();
        }
        if (!(M2C_FIELD(g_saveDataBuffer, u8 *, 0x11) & (1 << temp_r29))) {
            memset(g_currentSaveSlot, 0, 0x100);
            M2C_FIELD(g_currentSaveSlot, s8 *, 4) = 0;
            M2C_FIELD(g_currentSaveSlot, s8 *, 6) = 1;
            M2C_FIELD(g_currentSaveSlot, s16 *, 0) = 0x4B44;
            M2C_FIELD(g_currentSaveSlot, s16 *, 2) = 0x104;
            M2C_FIELD(g_currentSaveSlot, s32 *, 0x70) = 0x7D0;
            M2C_FIELD(g_currentSaveSlot, s16 *, 0x44) = 3;
            M2C_FIELD(g_currentSaveSlot, u16 *, 0x3E) = g_gameSettings.soundModeOffset;
            M2C_FIELD(g_currentSaveSlot, u8 *, 0xB6) = g_gameSettings.bgmVolume;
            M2C_FIELD(g_currentSaveSlot, u8 *, 0xB7) = g_gameSettings.seVolume;
            M2C_FIELD(g_currentSaveSlot, u8 *, 0xC8) = g_gameSettings.controllerType;
            M2C_FIELD(g_currentSaveSlot, s32 *, 0x78) = 0;
            M2C_FIELD(arg0, s8 *, 0x6E) = 1;
        } else {
            M2C_FIELD(arg0, u8 *, 0x6A) = 0U;
        }
        MaybePlayUISound(0x179);
        if (OSGetSoundMode() != 0U) {
            M2C_FIELD(g_currentSaveSlot, u16 *, 0x3E) = M2C_FIELD(g_currentSaveSlot, u16 *, 0x3E) | 1;
        } else {
            M2C_FIELD(g_currentSaveSlot, u16 *, 0x3E) = M2C_FIELD(g_currentSaveSlot, u16 *, 0x3E) & ~1;
        }
        M2C_FIELD(g_saveDataBuffer, u8 *, 0x11) = M2C_FIELD(g_saveDataBuffer, u8 *, 0x11) | (1 << temp_r29);
        M2C_FIELD(g_saveDataBuffer, u8 *, 0x12) = temp_r29;
        M2C_FIELD(g_saveDataBuffer, u8 *, 0x10) = g_gameSettings.language;
        lbl_8029C03C = g_currentSaveSlot;
        temp_r5_2 = M2C_FIELD(arg0, u8 *, 0x6A);
        if ((temp_r5_2 == 0) && (M2C_FIELD(arg0, u8 *, 0x68) == 1)) {
            M2C_FIELD(g_saveDataBuffer, u8 *, 0x13) = 0U;
            return 2;
        }
        M2C_FIELD(g_saveDataBuffer, u8 *, 0x13) = temp_r5_2;
        if ((M2C_FIELD(arg0, s32 *, 4) & 0x1F0000) || (M2C_FIELD(arg0, u8 *, 0x68) != 1)) {
            return 0xF;
        }
        return 0xE;
    }
    return -1;
}
