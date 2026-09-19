#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8010CFB8.h"
#include "game/fn_80113368.h"
#include "game/fn_8011C1CC.h"
#include "dsp/fn_8011BCEC.h"
#include "dsp/SynthAdsr.h"
#include "game/fn_8011D2CC.h"
#include "game/InvokeListEntryKind2.h"
#include "game/SoundRandom.h"
#include "game/ActorEventVoiceHandlerCluster_8010D730.h"

/**
 * @file
 * 12 more per-actor event handlers (0x8010D730-0x8010E8BC), immediately
 * following game/AdjustClampedFieldFromEvent.c and directly preceding
 * game/PercentEffectHandlerCluster_8010E8BC.c - part of the same
 * (ctx, event) dispatcher documented there. Unlike that sibling cluster
 * (13 near-identical percent-adjust handlers), these 12 are heterogeneous:
 * mostly voice/pitch/pan setup helpers that forward into the sound-object
 * table (via fn_8010CCE4, ctx+0x121/0x122 "bank"/"note" ids and
 * inpGetMidiCtrl's rate-table lookup) and the pitch-ramp fields at
 * ctx+0x154-0x1FC also touched by dsp/PitchRampState.c's RampState.
 *
 * Real per-handler identity (which in-game "effect" each corresponds to)
 * is NOT independently confirmed - kept as opaque fn_ names, same
 * situation as the sibling clusters in this gap.
 *
 * Several real m2c call-argument bugs were found and fixed via direct
 * disasm cross-check (same "m2c misattributes a register that merely
 * still holds a live value, as a real argument" bug class documented in
 * PercentEffectHandlerCluster_8010E8BC.c/ActorNodeListCluster_80111268.c):
 * - fn_80113368 takes ONE argument (ctx) per its own confirmed header
 *   (include/game/fn_80113368.h) - m2c's guess in fn_8010E720 added 4
 *   spurious extra arguments (r4-r7 simply still held earlier scratch
 *   values at that call site, confirmed via disasm: r3 is set to ctx via
 *   `mr r3, r28` well before the `bl` and nothing touches r4-r7 in
 *   between that would matter to the callee).
 * - inpGetMidiCtrl takes exactly 3 arguments (s32, u8, u8) per its own
 *   confirmed header (include/dsp/inpGetMidiCtrl.h) - one of fn_8010DEA0's
 *   3 call sites had a spurious 4th argument (a leftover result register
 *   from the PRECEDING call, confirmed dead via disasm).
 * - fn_8011D788 takes exactly 3 arguments (u8, s16 *, s32) - m2c guessed
 *   a spurious 4th argument at both of fn_8010DC48's call sites (disasm
 *   confirms only r3/r4/r5 are ever set before either `bl`; the 4th
 *   "argument" m2c invented was really just the last computed local
 *   value sitting in r6 for an unrelated reason).
 * - fn_8010CCE4 takes ONE argument (u16, per its own confirmed extern
 *   declaration already used in this same file for fn_8010DC48/
 *   fn_8010DFCC) - m2c's guess for the 3 near-identical fn_8010E380/
 *   fn_8010E4B4/fn_8010E5E4 call sites showed ZERO arguments; disasm
 *   confirms the real argument is the exact 16-bit merged
 *   byte3/event[1]-byte1 value already computed for the preceding
 *   `!= 0xFFFF` guard (r3 is never reloaded between that comparison and
 *   the `bl`), so it's hoisted into a named local (`soundId` below) and
 *   passed explicitly.
 * - adsrConvertTimeCents takes ONE argument per its own confirmed header
 *   (include/game/adsrConvertTimeCents.h) - m2c's raw guess for fn_8010DFCC's 2
 *   call sites added a spurious 2nd (f64) argument; disasm confirms only
 *   r3 is ever set before either `bl`.
 *
 * NonMatching (not attempted further - no permuter/codegen-tuning pass
 * was run on this batch). Logic confirmed correct via direct disasm
 * cross-check of every field/offset/global/call-argument above.
 */

/* 14-entry (0x1C-byte) u16 percent-milestone table: a manual descending
 * linear search picks which of 12 brackets (indices 1-12, walking down
 * from index 11) a Q12 fixed-point ratio falls into, then interpolates
 * within the bracket. Shared with fn_8010DAA8 only. */
extern u8 lbl_8025AF40[0x1C];

/* 0x204-byte f32 tables indexed by a byte offset derived from
 * inpGetMidiCtrl's rate-lookup result (>>5, masked to a multiple of 4) -
 * same table family as dsp/inpGetMidiCtrl.h's own "rate/pitch" domain. */
extern u8 lbl_8025AF5C[0x204];
extern u8 lbl_8025BD0C[0x204];

/* u8 pan-curve table, already declared+used the same way (direct byte
 * index, `0xC1 - table[idx]`) in src/dsp/PitchRampState.c. */
extern u8 dspScale2IndexTab[0xC2];

extern f32 lbl_8029FBB0;
extern f32 lbl_8029FBB4;
extern f32 lbl_8029FBB8;
extern f32 lbl_8029FBD0;

/* Scratch "current lookup result" record: [0]=result id, [0xC]=computed
 * value, [0x10]=limit. Already declared (as a plain byte buffer) in
 * game/PersistentGameState.c. */
extern u8 lbl_8028AE90[0x20];

/* Still unclaimed. m2c's own raw per-call-site guess (8 args, matching
 * r3-r10) cross-checked directly against fn_8011D584's own prologue: it
 * takes an actor-slot index (r3, scaled by 0xF4 = sizeof(SlotRecord) and
 * added to g_slotRecords), a u16 (r4), a pointer it reads 2 words out of
 * (r5), 4 more scalar fields (r6-r9), and a final byte (r10) - matches. */
extern void fn_8011D584(u8, u16, void *, s32, s32, s32, s32, u8);

/* Still unclaimed; no other caller found in this gap. */
extern s32 fn_8010CBAC(u16 a, void *b);

/* Still unclaimed. Real signature confirmed via its own extern decl
 * already used in this same gap's other callers - returns a pointer to a
 * per-sound-id lookup entry, or NULL. */
extern void *fn_8010CCE4(u16 soundId);

/* Still unclaimed. */
extern void fn_8011D788(u8, s16 *, s32);

void fn_8010DAA8(void *arg0);

/**
 * @note Address: 0x8010D730
 * @note Size: 0x1FC
 * @note Match: 72.89% (fuzzy)
 */
void fn_8010D730(void *arg0, void *arg1) {
    u16 code;
    s32 value;

    code = (u16) ((u32) M2C_FIELD(arg1, u32 *, 0) >> 8U);
    if (fn_8010CBAC(code, lbl_8028AE90) == 0) {
        switch ((u32) M2C_FIELD(arg1, u32 *, 0) >> 0x18U) {
        case 0:
            M2C_FIELD(lbl_8028AE90, u32 *, 0xC) = M2C_FIELD(arg1, u32 *, 4);
            break;
        case 1: {
            u32 amt = M2C_FIELD(arg1, u32 *, 4);
            u8 rem = 0x7F - ((u32) M2C_FIELD(arg0, u32 *, 0x154) >> 0x10U);
            s32 scaled = (amt * rem) / 127;
            M2C_FIELD(lbl_8028AE90, u32 *, 0xC) = (((amt * rem) - scaled) >> 1U) + scaled;
            break;
        }
        case 2: {
            u32 amt = M2C_FIELD(arg1, u32 *, 4);
            u8 rem = (u8) ((u32) M2C_FIELD(arg0, u32 *, 0x154) >> 0x10U);
            s32 scaled = (amt * rem) / 127;
            M2C_FIELD(lbl_8028AE90, u32 *, 0xC) = (((amt * rem) - scaled) >> 1U) + scaled;
            break;
        }
        default:
            M2C_FIELD(lbl_8028AE90, u32 *, 0xC) = 0U;
            break;
        }
        if ((u32) M2C_FIELD(lbl_8028AE90, u32 *, 0xC) >= (u32) M2C_FIELD(lbl_8028AE90, u32 *, 0x10)) {
            M2C_FIELD(lbl_8028AE90, u32 *, 0xC) = M2C_FIELD(lbl_8028AE90, u32 *, 0x10) - 1;
        }
        value = M2C_FIELD(arg0, s32 *, 0x114);
        fn_8011D584((u8) M2C_FIELD(arg0, s32 *, 0xF4), code, lbl_8028AE90,
                    ((M2C_FIELD(arg0, s32 *, 0x118) & 0x100) | (value & 0)) == 0,
                    (((u32) M2C_FIELD(arg0, u32 *, 0x110) >> 0xFU) & ~0xFF000000) | (M2C_FIELD(arg0, u8 *, 0x10C) << 0x18),
                    (u8) M2C_FIELD(arg0, s32 *, 0xF4),
                    ((M2C_FIELD(arg0, s32 *, 0x118) & 0) | (value & 0x800)) == 0,
                    M2C_FIELD(arg0, u8 *, 0x193));
        M2C_FIELD(arg0, s32 *, 0x124) = M2C_FIELD(lbl_8028AE90, s32 *, 0);
        if ((u32) (M2C_FIELD(arg0, s32 *, 0x128) + 0x10000) != 0xFFFF) {
            fn_8010DAA8(arg0);
        }
        M2C_FIELD(arg0, s32 *, 0x118) = M2C_FIELD(arg0, s32 *, 0x118) | 0x20;
        InvokeListEntryKind2(arg0);
    }
}

/**
 * @note Address: 0x8010D92C
 * @note Size: 0x17C
 * @note Match: 73.03% (fuzzy)
 */
void fn_8010D92C(void *arg0, void *arg1) {
    s32 rate;
    s8 pct;

    if (((u32) M2C_FIELD(arg1, u32 *, 0) >> 0x18U) & 3) {
        M2C_FIELD(arg0, s32 *, 0x118) = M2C_FIELD(arg0, s32 *, 0x118) | 0x4000;
    } else {
        M2C_FIELD(arg0, s32 *, 0x118) = M2C_FIELD(arg0, s32 *, 0x118) & ~0x4000;
    }

    rate = (u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U;
    if (((u32) M2C_FIELD(arg1, u32 *, 4) >> 8U) & 1) {
        sndConvertMs(&rate);
    } else {
        sndConvertTicks((u32 *) &rate, (s32) arg0);
    }

    if (rate != 0) {
        u32 e0;
        s32 half;

        M2C_FIELD(arg0, s32 *, 0x118) = M2C_FIELD(arg0, s32 *, 0x118) | 0x2000;
        M2C_FIELD(arg0, u32 *, 0x144) = rate;
        e0 = M2C_FIELD(arg1, u32 *, 0);
        half = (u32) M2C_FIELD(arg0, u32 *, 0x144) >> 1U;
        pct = (s8) (e0 >> 8U);
        if (pct < 0) {
            s8 mag = (s8) (e0 >> 0x10U);
            M2C_FIELD(arg0, s8 *, 0x141) = (mag < 0) ? (s8) -mag : mag;
            M2C_FIELD(arg0, s8 *, 0x140) = (s8) -pct;
            M2C_FIELD(arg0, u32 *, 0x148) = half;
        } else {
            s8 mag = (s8) (e0 >> 0x10U);
            if (mag < 0) {
                if (pct == 0) {
                    M2C_FIELD(arg0, s8 *, 0x141) = (s8) -mag;
                    M2C_FIELD(arg0, u32 *, 0x148) = half;
                } else {
                    M2C_FIELD(arg0, s8 *, 0x141) = (s8) (0x64 - mag);
                    pct -= 1;
                    M2C_FIELD(arg0, u32 *, 0x148) = 0U;
                }
            } else {
                M2C_FIELD(arg0, s8 *, 0x141) = mag;
                M2C_FIELD(arg0, u32 *, 0x148) = 0U;
            }
            M2C_FIELD(arg0, s8 *, 0x140) = pct;
        }
        return;
    }

    M2C_FIELD(arg0, s32 *, 0x118) = M2C_FIELD(arg0, s32 *, 0x118) & ~0x2000;
}

/**
 * @note Address: 0x8010DAA8
 * @note Size: 0x1A0
 * @note Match: 71.92% (fuzzy)
 *
 * Manual log-scale bracket search: finds which of 12 percent brackets in
 * lbl_8025AF40 a Q12 fixed-point cur/total (or total/cur) ratio falls
 * into (normalizing the ratio's bit-length into a table row/column pair
 * first), then linearly interpolates within the bracket for a 0-99
 * "percent progress" byte at ctx+0x12E, alongside a coarse "step" value
 * at ctx+0x12C. Not `static` (despite being called only from fn_8010D730
 * within this file historically) - game/fn_801101C0.c (the master
 * (ctx,event) dispatcher for this whole gap) also calls this directly
 * from a different translation unit (case 0x1F), so it needs external
 * linkage.
 */
void fn_8010DAA8(void *arg0) {
    u32 cur = M2C_FIELD(arg0, u32 *, 0x124);
    u32 total = M2C_FIELD(arg0, s32 *, 0x128) & 0xFFFFFF;
    u32 curLo = cur & 0xFFFFFF;
    s32 row;
    s32 idx;
    u32 norm;
    u16 lo, hi;

    if (curLo == total) {
        M2C_FIELD(arg0, s16 *, 0x12C) = (s16) (cur >> 0x18U);
        M2C_FIELD(arg0, s8 *, 0x12E) = 0;
        return;
    }

    if (curLo < total) {
        u32 ratio = (total << 0xC) / curLo;
        row = 0;
        while (row < 0xB && (ratio >> 0xC) >= (u32) (1 << (row + 1))) {
            row++;
        }
        norm = (ratio >> 0xC) / (1u << row);
        idx = 0xB;
        while (norm <= M2C_FIELD(lbl_8025AF40, u16 *, idx * 2)) {
            idx--;
        }
        M2C_FIELD(arg0, s16 *, 0x12C) = (s16) ((cur >> 0x18U) + ((row * 0xC) + idx));
        lo = M2C_FIELD(lbl_8025AF40, u16 *, idx * 2);
        hi = M2C_FIELD(lbl_8025AF40, u16 *, idx * 2 + 2);
        M2C_FIELD(arg0, s8 *, 0x12E) = (s8) (((norm - lo) * 0x64) / (hi - lo));
        return;
    }

    {
        u32 ratio = (curLo << 0xC) / total;
        s32 lim;
        row = 0;
        while (row < 0xB && (ratio >> 0xC) >= (u32) (1 << (row + 1))) {
            row++;
        }
        norm = (ratio >> 0xC) / (1u << row);
        idx = 0xB;
        while (norm <= M2C_FIELD(lbl_8025AF40, u16 *, idx * 2)) {
            idx--;
        }
        lim = (s32) (cur >> 0x18U);
        if ((row * 0xC) + idx > lim) {
            M2C_FIELD(arg0, s8 *, 0x12E) = 0;
            M2C_FIELD(arg0, s16 *, 0x12C) = 0;
            return;
        }
        M2C_FIELD(arg0, s16 *, 0x12C) = (s16) (lim - ((row * 0xC) + idx));
        lo = M2C_FIELD(lbl_8025AF40, u16 *, idx * 2);
        hi = M2C_FIELD(lbl_8025AF40, u16 *, idx * 2 + 2);
        M2C_FIELD(arg0, s8 *, 0x12E) = (s8) (((lo - norm) * 0x64) / (hi - lo));
    }
}

/**
 * @note Address: 0x8010DC48
 * @note Size: 0x258
 * @note Match: 48.37% (fuzzy)
 */
void fn_8010DC48(void *arg0, u32 *arg1) {
    void *entry = fn_8010CCE4((u16) (*arg1 >> 8U));
    s16 sp8, spA, spC, spE, sp10, sp12;

    if (entry == NULL) {
        return;
    }

    if ((*arg1 >> 0x18U) == 0) {
        sp8 = (s16) (((M2C_FIELD(entry, u16 *, 0) >> 8) & 0xFF) | (M2C_FIELD(entry, u16 *, 0) << 8));
        spA = (s16) (((M2C_FIELD(entry, u16 *, 2) >> 8) & 0xFF) | (M2C_FIELD(entry, u16 *, 2) << 8));
        spC = (s16) (((M2C_FIELD(entry, u16 *, 4) >> 8) & 0xFF) | (M2C_FIELD(entry, u16 *, 4) << 8));
        spE = (s16) (((M2C_FIELD(entry, u16 *, 6) >> 8) & 0xFF) | (M2C_FIELD(entry, u16 *, 6) << 8));
        fn_8011D788((u8) M2C_FIELD(arg0, s32 *, 0xF4), &sp8, 0);
    } else {
        s32 base0, base1;
        f32 scale;
        s32 adj0, adj1;

        base0 = (M2C_FIELD(entry, u8 *, 0) | (M2C_FIELD(entry, u8 *, 1) << 8) |
                 (M2C_FIELD(entry, u8 *, 2) << 0x10) | (M2C_FIELD(entry, u8 *, 3) << 0x18));
        base1 = (M2C_FIELD(entry, u8 *, 4) | (M2C_FIELD(entry, u8 *, 5) << 8) |
                 (M2C_FIELD(entry, u8 *, 6) << 0x10) | (M2C_FIELD(entry, u8 *, 7) << 0x18));
        scale = M2C_FIELD(lbl_8025BD0C, f32 *, ((s32) (u16) (((M2C_FIELD(entry, u16 *, 8) >> 8) & 0xFF) |
                                                              (M2C_FIELD(entry, u16 *, 8) << 8)) >> 5) * 4);

        sp8 = (s16) base0;
        spC = (s16) base1;
        sp10 = (s16) (lbl_8029FBB0 * scale);
        sp12 = (s16) (((M2C_FIELD(entry, u16 *, 0xA) >> 8) & 0xFF) | (M2C_FIELD(entry, u16 *, 0xA) << 8));

        adj0 = (M2C_FIELD(entry, u8 *, 0xC) | (M2C_FIELD(entry, u8 *, 0xD) << 8) |
                (M2C_FIELD(entry, u8 *, 0xE) << 0x10) | (M2C_FIELD(entry, u8 *, 0xF) << 0x18));
        adj1 = (M2C_FIELD(entry, u8 *, 0x10) | (M2C_FIELD(entry, u8 *, 0x11) << 8) |
                (M2C_FIELD(entry, u8 *, 0x12) << 0x10) | (M2C_FIELD(entry, u8 *, 0x13) << 0x18));

        if ((u32) (adj0 + 0x80000000) != 0U) {
            sp8 = (s16) (base0 + (s32) (lbl_8029FBB4 * (f32) M2C_FIELD(arg0, u32 *, 0x158) * (f32) adj0));
        }
        if ((u32) (adj1 + 0x80000000) != 0U) {
            spC += (s32) (lbl_8029FBB8 * (f32) M2C_FIELD(arg0, u8 *, 0x12F) * (f32) adj1);
        }
        fn_8011D788((u8) M2C_FIELD(arg0, s32 *, 0xF4), (s16 *) &sp8, 1);
    }
    M2C_FIELD(arg0, s32 *, 0x118) = M2C_FIELD(arg0, s32 *, 0x118) | 0x100;
}

/**
 * @note Address: 0x8010DEA0
 * @note Size: 0x12C
 * @note Match: 39.55% (fuzzy)
 */
void fn_8010DEA0(void *arg0, void *arg1) {
    s32 rateIdx;
    f32 scale;
    s32 sp8, spC;
    s16 sp10, sp12;
    u8 bank = M2C_FIELD(arg0, u8 *, 0x121);
    u8 note = M2C_FIELD(arg0, u8 *, 0x122);

    rateIdx = (inpGetMidiCtrl((u32) M2C_FIELD(arg1, u32 *, 0) >> 0x18U, bank, note) >> 5U) & 0x7FC;
    scale = M2C_FIELD(lbl_8025BD0C, f32 *, rateIdx);
    sp8 = M2C_FIELD(lbl_8025AF5C, u32 *, (inpGetMidiCtrl((u8) ((u32) M2C_FIELD(arg1, u32 *, 0) >> 8U), bank, note) >> 5U) & 0x7FC);
    spC = M2C_FIELD(lbl_8025AF5C, u32 *, (inpGetMidiCtrl((u8) ((u32) M2C_FIELD(arg1, u32 *, 0) >> 0x10U), bank, note) >> 5U) & 0x7FC);
    sp10 = (s16) (0xC1 - dspScale2IndexTab[(u32) (lbl_8029FBD0 * scale)]);
    sp12 = (s16) M2C_FIELD(lbl_8025AF5C, u16 *, (inpGetMidiCtrl((u8) M2C_FIELD(arg1, s32 *, 4), bank, note) >> 5U) & 0x7FC);

    fn_8011D788((u8) M2C_FIELD(arg0, s32 *, 0xF4), (s16 *) &sp8, 2);
    M2C_FIELD(arg0, s32 *, 0x118) = M2C_FIELD(arg0, s32 *, 0x118) | 0x100;
}

/**
 * @note Address: 0x8010DFCC
 * @note Size: 0x27C
 * @note Match: 70.86% (fuzzy)
 */
void fn_8010DFCC(void *arg0, void *arg1) {
    void *entry = fn_8010CCE4((u16) ((u32) M2C_FIELD(arg1, u32 *, 0) >> 8U));
    s16 baseVal;
    s32 adj0, adj1;
    u16 rateRaw, panRaw;
    s32 pitch0, pitch1;
    u32 idx;

    if (entry == NULL) {
        return;
    }

    M2C_FIELD(arg0, s16 *, 0x204) = (s16) ((s8) M2C_FIELD(arg1, u32 *, 4) << 8);
    baseVal = M2C_FIELD(arg0, s16 *, 0x204);
    if (baseVal >= 0) {
        M2C_FIELD(arg0, s16 *, 0x204) = (s16) (baseVal + (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 8U) << 8) / 100));
    } else {
        M2C_FIELD(arg0, s16 *, 0x204) = (s16) (baseVal - (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 8U) << 8) / 100));
    }

    rateRaw = M2C_FIELD(entry, u16 *, 8);
    adj0 = (M2C_FIELD(entry, u8 *, 0xC) | (M2C_FIELD(entry, u8 *, 0xD) << 8) |
            (M2C_FIELD(entry, u8 *, 0xE) << 0x10) | (M2C_FIELD(entry, u8 *, 0xF) << 0x18));
    pitch0 = (M2C_FIELD(entry, u8 *, 0) | (M2C_FIELD(entry, u8 *, 1) << 8) |
              (M2C_FIELD(entry, u8 *, 2) << 0x10) | (M2C_FIELD(entry, u8 *, 3) << 0x18));
    panRaw = M2C_FIELD(entry, u16 *, 0xA);
    pitch1 = (M2C_FIELD(entry, u8 *, 4) | (M2C_FIELD(entry, u8 *, 5) << 8) |
              (M2C_FIELD(entry, u8 *, 6) << 0x10) | (M2C_FIELD(entry, u8 *, 7) << 0x18));
    adj1 = (M2C_FIELD(entry, u8 *, 0x10) | (M2C_FIELD(entry, u8 *, 0x11) << 8) |
            (M2C_FIELD(entry, u8 *, 0x12) << 0x10) | (M2C_FIELD(entry, u8 *, 0x13) << 0x18));

    if ((u32) (adj0 + 0x80000000) != 0U) {
        pitch0 += (s32) (lbl_8029FBB4 * (f32) M2C_FIELD(arg0, u32 *, 0x158) * (f32) adj0);
    }
    if ((u32) (adj1 + 0x80000000) != 0U) {
        pitch1 += (s32) (lbl_8029FBB8 * (f32) M2C_FIELD(arg0, u8 *, 0x12F) * (f32) adj1);
    }

    M2C_FIELD(arg0, s8 *, 0x1DC) = 1;
    M2C_FIELD(arg0, s8 *, 0x202) = 0;
    M2C_FIELD(arg0, s32 *, 0x1F0) = adsrConvertTimeCents(pitch0);
    idx = (((rateRaw >> 8) & 0xFF) | (rateRaw << 8)) >> 2;
    idx &= 0x3FFF;
    M2C_FIELD(arg0, s32 *, 0x1F4) = adsrConvertTimeCents(pitch1);
    if (idx > 0x3FFU) {
        idx = 0x3FF;
    }
    M2C_FIELD(arg0, s16 *, 0x1F8) = (s16) (0xC1 - dspScale2IndexTab[idx]);
    M2C_FIELD(arg0, s32 *, 0x1FC) = (s32) (((panRaw >> 8) & 0xFF) | (panRaw << 8));
    adsrSetup((RampState *) ((u8 *) arg0 + 0x1DC));
    M2C_FIELD(arg0, s32 *, 0x114) = M2C_FIELD(arg0, s32 *, 0x114) | 0x200;
}

/**
 * @note Address: 0x8010E248
 * @note Size: 0x9C
 * @note Match: 78.79% (fuzzy)
 */
void fn_8010E248(void *arg0, void *arg1) {
    u32 rate = (u32) M2C_FIELD(arg1, u32 *, 0) >> 0x10U;
    s32 amt;

    M2C_FIELD(arg0, u32 *, 0x188) = rate;
    sndConvertMs((s32 *) ((u8 *) arg0 + 0x188));
    M2C_FIELD(arg0, s32 *, 0x170) = (M2C_FIELD(arg1, u32 *, 0) << 8) & 0xFF0000;
    amt = (s8) M2C_FIELD(arg1, s32 *, 4) << 0x10;
    M2C_FIELD(arg0, s32 *, 0x180) = M2C_FIELD(arg0, s32 *, 0x170) + amt;
    if (M2C_FIELD(arg0, u32 *, 0x188) != 0) {
        M2C_FIELD(arg0, s32 *, 0x178) = amt / (s32) rate;
    } else {
        M2C_FIELD(arg0, s32 *, 0x178) = amt;
    }
    M2C_FIELD(arg0, s32 *, 0x114) = M2C_FIELD(arg0, s32 *, 0x114) | 0x2000;
}

/**
 * @note Address: 0x8010E2E4
 * @note Size: 0x9C
 * @note Match: 78.79% (fuzzy)
 */
void fn_8010E2E4(void *arg0, void *arg1) {
    u32 rate = (u32) M2C_FIELD(arg1, u32 *, 0) >> 0x10U;
    s32 amt;

    M2C_FIELD(arg0, u32 *, 0x18C) = rate;
    sndConvertMs((s32 *) ((u8 *) arg0 + 0x18C));
    M2C_FIELD(arg0, s32 *, 0x174) = (M2C_FIELD(arg1, u32 *, 0) << 8) & 0xFF0000;
    amt = (s8) M2C_FIELD(arg1, s32 *, 4) << 0x10;
    M2C_FIELD(arg0, s32 *, 0x184) = M2C_FIELD(arg0, s32 *, 0x174) + amt;
    if (M2C_FIELD(arg0, u32 *, 0x18C) != 0) {
        M2C_FIELD(arg0, s32 *, 0x17C) = amt / (s32) rate;
    } else {
        M2C_FIELD(arg0, s32 *, 0x17C) = amt;
    }
    M2C_FIELD(arg0, s32 *, 0x114) = M2C_FIELD(arg0, s32 *, 0x114) | 0x2000;
}

/**
 * @note Address: 0x8010E380
 * @note Size: 0x134
 * @note Match: 82.31% (fuzzy)
 */
void fn_8010E380(void *arg0, void *arg1) {
    u8 amt = (u8) ((u32) M2C_FIELD(arg1, u32 *, 0) >> 8U);
    u32 vol;
    u16 soundId;

    if ((u8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 8U) == 0) {
        u32 base = M2C_FIELD(arg0, u32 *, 0x154);
        s32 scaled = (base * amt) / 127;
        M2C_FIELD(arg0, u32 *, 0x154) = (((base * amt) - scaled) >> 1U) + scaled;
    } else {
        s32 base = M2C_FIELD(arg0, s32 *, 0x158);
        s32 scaled = (base * amt) / 127;
        M2C_FIELD(arg0, u32 *, 0x154) = (((base * amt) - scaled) >> 1U) + scaled;
    }
    M2C_FIELD(arg0, u32 *, 0x154) = M2C_FIELD(arg0, u32 *, 0x154) + (M2C_FIELD(arg1, u32 *, 0) & 0xFF0000);
    if (M2C_FIELD(arg0, u32 *, 0x154) > 0x7F0000U) {
        M2C_FIELD(arg0, u32 *, 0x154) = 0x7F0000U;
    }
    vol = M2C_FIELD(arg0, u32 *, 0x154);

    soundId = (u16) ((((u32) M2C_FIELD(arg1, u32 *, 0) >> 0x18U) & 0xFF) | (M2C_FIELD(arg1, u32 *, 4) << 8));
    if (soundId != (u16) -1) {
        u8 *table = (u8 *) fn_8010CCE4(soundId);
        if (table != NULL) {
            u32 row = vol >> 0x10U;
            if (row < 0x7FU) {
                u8 lo = table[row];
                vol = ((u16) vol * (table[row + 1] - lo)) + ((lo << 0x10) & 0xFF0000);
            } else {
                vol = table[row] << 0x10;
            }
        }
    }
    M2C_FIELD(arg0, u32 *, 0x154) = vol;
    M2C_FIELD(arg0, s32 *, 0x114) = M2C_FIELD(arg0, s32 *, 0x114) | 0x1000;
}

/**
 * @note Address: 0x8010E4B4
 * @note Size: 0x130
 * @note Match: 85.97% (fuzzy)
 */
void fn_8010E4B4(void *arg0, void *arg1) {
    s32 startVol = M2C_FIELD(arg0, s32 *, 0x154);
    s32 rate = (u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U;
    s32 steps;
    u32 e0;
    u32 endVol;
    u16 soundId;

    if (((u32) M2C_FIELD(arg1, u32 *, 4) >> 8U) & 1) {
        sndConvertMs(&rate);
    } else {
        sndConvertTicks((u32 *) &rate, (s32) arg0);
    }
    steps = sndConvert2Ms(rate);
    if (steps == 0) {
        steps = 1;
    }

    e0 = M2C_FIELD(arg1, u32 *, 0);
    endVol = ((u32) (M2C_FIELD(arg0, s32 *, 0x154) * (u8) (e0 >> 8U)) >> 7U) + (e0 & 0xFF0000);
    if (endVol > 0x7F0000U) {
        endVol = 0x7F0000U;
    }

    soundId = (u16) (((e0 >> 0x18U) & 0xFF) | (M2C_FIELD(arg1, u32 *, 4) << 8));
    if (soundId != (u16) -1) {
        u8 *table = (u8 *) fn_8010CCE4(soundId);
        if (table != NULL) {
            u32 row = endVol >> 0x10U;
            if (row < 0x7FU) {
                u8 lo = table[row];
                endVol = (endVol * (table[row + 1] - lo)) + ((lo << 0x10) & 0xFF0000);
            } else {
                endVol = table[row] << 0x10;
            }
        }
    }

    M2C_FIELD(arg0, s32 *, 0x198) = (s32) endVol;
    M2C_FIELD(arg0, s32 *, 0x19C) = startVol;
    M2C_FIELD(arg0, s32 *, 0x194) = ((s32) endVol - startVol) / steps;
    M2C_FIELD(arg0, s32 *, 0x154) = startVol;
    M2C_FIELD(arg0, s32 *, 0x118) = M2C_FIELD(arg0, s32 *, 0x118) | 0x8000;
}

/**
 * @note Address: 0x8010E5E4
 * @note Size: 0x13C
 * @note Match: 88.16% (fuzzy)
 */
void fn_8010E5E4(void *arg0, void *arg1) {
    s32 rate = (u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U;
    s32 steps;
    u32 e0;
    u32 endVol;
    u16 soundId;

    if (((u32) M2C_FIELD(arg1, u32 *, 4) >> 8U) & 1) {
        sndConvertMs(&rate);
    } else {
        sndConvertTicks((u32 *) &rate, (s32) arg0);
    }
    steps = sndConvert2Ms(rate);
    if (steps == 0) {
        steps = 1;
    }

    e0 = M2C_FIELD(arg1, u32 *, 0);
    endVol = ((u32) (M2C_FIELD(arg0, s32 *, 0x154) * (u8) (e0 >> 8U)) >> 7U) + (e0 & 0xFF0000);
    if (endVol > 0x7F0000U) {
        endVol = 0x7F0000U;
    }

    soundId = (u16) (((e0 >> 0x18U) & 0xFF) | (M2C_FIELD(arg1, u32 *, 4) << 8));
    if (soundId != (u16) -1) {
        u8 *table = (u8 *) fn_8010CCE4(soundId);
        if (table != NULL) {
            u32 row = endVol >> 0x10U;
            if (row < 0x7FU) {
                u8 lo = table[row];
                endVol = (endVol * (table[row + 1] - lo)) + ((lo << 0x10) & 0xFF0000);
            } else {
                endVol = table[row] << 0x10;
            }
        }
    }

    M2C_FIELD(arg0, s32 *, 0x198) = (s32) endVol;
    M2C_FIELD(arg0, s32 *, 0x19C) = 0;
    M2C_FIELD(arg0, s32 *, 0x194) = (s32) endVol / steps;
    M2C_FIELD(arg0, s32 *, 0x154) = 0;
    M2C_FIELD(arg0, s32 *, 0x118) = M2C_FIELD(arg0, s32 *, 0x118) | 0x8000;
}

/**
 * @note Address: 0x8010E720
 * @note Size: 0x19C
 * @note Match: 75.19% (fuzzy)
 */
void fn_8010E720(void *arg0, void *arg1) {
    u32 e1 = M2C_FIELD(arg1, u32 *, 4);
    u8 lo, hi;
    u8 amt;
    u16 result;
    u32 span;

    if ((u8) (e1 >> 8U) == 0) {
        u32 e0 = M2C_FIELD(arg1, u32 *, 0);
        u8 a = (u8) (e0 >> 8U);
        u8 b = (u8) (e0 >> 0x18U);
        if (a > b) {
            lo = b;
            hi = a;
        } else {
            lo = a;
            hi = b;
        }
    } else {
        u32 e0 = M2C_FIELD(arg1, u32 *, 0);
        s16 center = M2C_FIELD(arg0, u16 *, 0x12C);
        s32 down = center - (u8) (e0 >> 8U);
        s32 up = center + (e0 >> 0x18U);
        s32 loVal = (down < 0) ? 0 : ((down > 0x7F) ? 0x7F : down);
        s32 hiVal = (up < 0) ? 0 : ((up > 0x7F) ? 0x7F : up);
        lo = (u8) loVal;
        hi = (u8) hiVal;
    }

    if ((u8) e1 != 0) {
        amt = (sndRand() % 201) - 0x64;
    } else {
        amt = (u8) ((u32) M2C_FIELD(arg1, u32 *, 0) >> 0x10U);
    }

    result = sndRand();
    span = (hi - lo) + 1;
    {
        u32 e0new = ((amt << 0x10) & 0xFF0000) | 0x19 | ((lo + (result % span)) << 8);
        M2C_FIELD(arg1, u32 *, 0) = e0new;
        M2C_FIELD(arg1, u32 *, 4) = 0U;
        M2C_FIELD(arg0, u16 *, 0x12C) = (u16) (((u32) e0new >> 8U) & 0x7F);
        M2C_FIELD(arg0, s8 *, 0x12E) = (s8) (e0new >> 0x10U);
        if (fn_80113368(arg0) != 0U) {
            inpSetMidiLastNote(M2C_FIELD(arg0, u8 *, 0x121), M2C_FIELD(arg0, u8 *, 0x122), (u8) M2C_FIELD(arg0, u16 *, 0x12C));
        }
    }
    M2C_FIELD(arg1, u32 *, 0) = 4U;
    fn_8010CFB8(arg0, (u32 *) arg1);
}
