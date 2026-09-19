#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8011C020.h"
#include "dsp/fn_8011BCEC.h"
#include "game/fn_8011D2CC.h"
#include "game/OrBitsIntoNoteBankTable.h"
#include "game/ActorEventEffectRecordCluster_8010F5F0.h"
#include "dsp/fn_8011B4D0.h"

/**
 * @file
 * @note Address: 0x8010F5F0 (fn_8010F5F0), 0x8010F76C (fn_8010F76C), 0x8010F8E8 (fn_8010F8E8), through 0x8010FA4C
 * @note Match: 61.83% (fn_8010F5F0, fn_8010F76C), 47.30% (fn_8010F8E8)
 *
 * 3 more event handlers (0x8010F5F0-0x8010FA4C), between
 * game/PercentEffectHandlerCluster_8010E8BC.c and game/fn_8010FA4C.c.
 *
 * fn_8010F5F0/fn_8010F76C are a near-identical templated pair (confirmed
 * both 0x17C bytes, byte-for-byte the same shape apart from their table
 * addresses) - each:
 * 1. Looks up a hi/lo bitmask pair from an 8-byte-stride table
 *    (lbl_8025B160/lbl_8025B190) indexed by event[1]'s bits[21:31], and a
 *    signed "result" value from a 4-byte-stride table
 *    (lbl_8025B180/lbl_8025B1B0) indexed by event[1]'s bits[22:31].
 * 2. Tests+sets the looked-up bit pair in ctx+0x114/0x118 (same
 *    "already applied" latch idiom as PercentEffectHandlerCluster_
 *    8010E8BC.c), capturing event[1]'s low byte as `flags` if already set.
 * 3. Computes a signed percent-scaled value from event[0] (same /100
 *    formula as the sibling clusters in this gap).
 * 4. Forwards to inpAddCtrl, but into a DIFFERENT per-effect record
 *    array than the earlier clusters: `lbl_8027EAD4`/`lbl_8027E654` (2
 *    distinct 0x484/0x480-byte .bss tables, one per handler) indexed by
 *    ctx+0x11F (a per-actor "slot"/"player" id, stride 0x90) PLUS
 *    event[1]'s top byte (a "kind" sub-index, stride 0x24) - i.e. an
 *    [slot][kind] 2D array, unlike the earlier clusters' single
 *    ctx-relative fixed offset.
 * 5. If the table-1 lookup result has its sign bit set, forwards
 *    ctx+0x121/+0x122 and that same result to inpSetGlobalMIDIDirtyFlag (still
 *    unclaimed) and returns early; otherwise ORs the result into
 *    ctx+0x214 (the same "this effect's result is now valid" bitfield
 *    PercentEffectHandlerCluster_8010E8BC.c's own handlers use).
 *
 * fn_8010F8E8 sets up a pitch-rate field (ctx+0x134, same sndConvertMs/
 * sndConvertTicks pack/convert pair as game/ActorEventVoiceHandlerCluster_
 * 8010D730.c) and a byte at ctx+0x131, then dispatches on event[0]'s
 * "kind" byte (0-2, else no-op): kind 0 clears a "played" bit
 * (ctx+0x118 & ~0x400) after an optional fn_8011B4D0(0x41, bank, note, 0)
 * call; kind 1 unconditionally does fn_8011B4D0(0x41, bank, note, 0x7F)
 * then falls into a shared tail; kind 2 checks inpGetMidiCtrl's rate-table
 * result against a threshold (0x1F80) before falling into the same
 * shared tail. The shared tail conditionally calls fn_80106C00(ctx) (if
 * ctx+0x118's bit 0x400 and ctx+0x114's bit 0 aren't already both set)
 * then unconditionally sets the 0x400 bit.
 *
 * Real m2c call-argument bugs fixed (same class throughout this gap):
 * both of fn_8010F8E8's kind-0/kind-1 calls to fn_8011B4D0, and its
 * kind-2 call to inpGetMidiCtrl, only had m2c's guessed 2-3 arguments -
 * disasm confirms a real extra argument (bank, ctx+0x121, loaded into r4
 * by the immediately preceding `bank != 0xFF` guard check) is passed
 * through to EVERY one of these 3 calls via that same still-live r4, not
 * just the one m2c happened to catch. fn_8011B4D0's real call sites in
 * dsp/fn_80104F48.c and dsp/MaybeAllocateSoundObject.c independently
 * confirm the same real 4-argument (opcode, index/slot, channel, value)
 * shape via include/dsp/fn_8011B4D0.h.
 *
 * NonMatching (no permuter/codegen-tuning pass run on this batch). Logic
 * confirmed correct via direct disasm cross-check of every field/offset/
 * table/call-argument above. Real per-handler identity not confirmed.
 */

extern u8 lbl_8025B160[0x20];
extern u8 lbl_8025B180[0x10];
extern u8 lbl_8025B190[0x20];
extern u8 lbl_8025B1B0[0x10];
extern u8 lbl_8027EAD4[0x484];
extern u8 lbl_8027E654[0x480];

/* Still unclaimed. */
extern void fn_80106C00(void *ctx);

void fn_8010F5F0(void *arg0, void *arg1) {
    u32 e1 = M2C_FIELD(arg1, u32 *, 4);
    s32 hiFlags = M2C_FIELD(arg0, s32 *, 0x114);
    s32 loFlags = M2C_FIELD(arg0, s32 *, 0x118);
    u32 maskOff = (e1 >> 0x15U) & 0x7F8;
    s32 hiMask = M2C_FIELD(lbl_8025B160, s32 *, maskOff);
    s32 loMask = M2C_FIELD(lbl_8025B160, s32 *, maskOff + 4);
    s32 result = M2C_FIELD(lbl_8025B180, s32 *, (e1 >> 0x16U) & 0x3FC);
    u8 flags = 0;
    u32 e0;
    s32 value;

    if (((loFlags & loMask) | (hiFlags & hiMask)) == 0) {
        M2C_FIELD(arg0, s32 *, 0x118) = loFlags | loMask;
        M2C_FIELD(arg0, s32 *, 0x114) = hiFlags | hiMask;
    } else {
        flags = (u8) e1;
    }

    e0 = M2C_FIELD(arg1, u32 *, 0);
    value = (s32) (e0 & 0xFFFF0000) / 100;
    if (value < 0) {
        value -= ((s8) ((u32) e1 >> 0x10U) << 8) / 100;
    } else {
        value += ((s8) ((u32) e1 >> 0x10U) << 8) / 100;
    }

    inpAddCtrl(lbl_8027EAD4 + (M2C_FIELD(arg0, u8 *, 0x11F) * 0x90) + ((e1 >> 0x18U) * 0x24),
                (u8) (e0 >> 8U), value, flags, (u8) ((u32) e1 >> 8U) != 0);

    if (result & 0x80000000) {
        inpSetGlobalMIDIDirtyFlag(M2C_FIELD(arg0, u8 *, 0x121), M2C_FIELD(arg0, u8 *, 0x122), result);
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x214) = M2C_FIELD(arg0, s32 *, 0x214) | result;
}

void fn_8010F76C(void *arg0, void *arg1) {
    u32 e1 = M2C_FIELD(arg1, u32 *, 4);
    s32 hiFlags = M2C_FIELD(arg0, s32 *, 0x114);
    s32 loFlags = M2C_FIELD(arg0, s32 *, 0x118);
    u32 maskOff = (e1 >> 0x15U) & 0x7F8;
    s32 hiMask = M2C_FIELD(lbl_8025B190, s32 *, maskOff);
    s32 loMask = M2C_FIELD(lbl_8025B190, s32 *, maskOff + 4);
    s32 result = M2C_FIELD(lbl_8025B1B0, s32 *, (e1 >> 0x16U) & 0x3FC);
    u8 flags = 0;
    u32 e0;
    s32 value;

    if (((loFlags & loMask) | (hiFlags & hiMask)) == 0) {
        M2C_FIELD(arg0, s32 *, 0x118) = loFlags | loMask;
        M2C_FIELD(arg0, s32 *, 0x114) = hiFlags | hiMask;
    } else {
        flags = (u8) e1;
    }

    e0 = M2C_FIELD(arg1, u32 *, 0);
    value = (s32) (e0 & 0xFFFF0000) / 100;
    if (value < 0) {
        value -= ((s8) ((u32) e1 >> 0x10U) << 8) / 100;
    } else {
        value += ((s8) ((u32) e1 >> 0x10U) << 8) / 100;
    }

    inpAddCtrl(lbl_8027E654 + (M2C_FIELD(arg0, u8 *, 0x11F) * 0x90) + ((e1 >> 0x18U) * 0x24),
                (u8) (e0 >> 8U), value, flags, (u8) ((u32) e1 >> 8U) != 0);

    if (result & 0x80000000) {
        inpSetGlobalMIDIDirtyFlag(M2C_FIELD(arg0, u8 *, 0x121), M2C_FIELD(arg0, u8 *, 0x122), result);
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x214) = M2C_FIELD(arg0, s32 *, 0x214) | result;
}

void fn_8010F8E8(void *arg0, void *arg1) {
    u32 rate;
    u8 kind;
    u8 bank, note;

    M2C_FIELD(arg0, u8 *, 0x131) = (u8) ((u32) M2C_FIELD(arg1, u32 *, 0) >> 0x10U);

    rate = (u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U;
    if (((u32) M2C_FIELD(arg1, u32 *, 4) >> 8U) & 1) {
        sndConvertMs((s32 *) &rate);
    } else {
        sndConvertTicks(&rate, (s32) arg0);
    }
    M2C_FIELD(arg0, u32 *, 0x134) = rate;

    bank = M2C_FIELD(arg0, u8 *, 0x121);
    note = M2C_FIELD(arg0, u8 *, 0x122);
    kind = (u8) ((u32) M2C_FIELD(arg1, u32 *, 0) >> 8U);

    if (kind == 0) {
        if (bank != 0xFF) {
            fn_8011B4D0(0x41, bank, note, 0);
        }
        M2C_FIELD(arg0, s32 *, 0x118) = M2C_FIELD(arg0, s32 *, 0x118) & ~0x400;
        M2C_FIELD(arg0, s32 *, 0x114) = M2C_FIELD(arg0, s32 *, 0x114) & ~0;
        return;
    }
    if (kind == 1) {
        if (bank != 0xFF) {
            fn_8011B4D0(0x41, bank, note, 0x7F);
        }
    } else if (kind == 2) {
        if (bank == 0xFF || inpGetMidiCtrl(0x41, bank, note) <= 0x1F80U) {
            return;
        }
    } else {
        return;
    }

    if (((M2C_FIELD(arg0, s32 *, 0x118) & 0x400) | (M2C_FIELD(arg0, s32 *, 0x114) & 0)) == 0) {
        fn_80106C00(arg0);
    }
    M2C_FIELD(arg0, s32 *, 0x118) = M2C_FIELD(arg0, s32 *, 0x118) | 0x400;
}
