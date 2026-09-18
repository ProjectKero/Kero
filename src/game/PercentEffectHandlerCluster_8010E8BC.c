#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8011C020.h"
#include "game/PercentEffectHandlerCluster_8010E8BC.h"

/**
 * @file
 * @note Address: 0x8010E8BC (13 functions, each 0x104 bytes, through 0x8010F5F0)
 * @note Match: 79.97% (fuzzy)
 *
 * 13 near-identical event handlers (0x8010E8BC-0x8010F5F0, each exactly
 * 0x104 bytes), immediately following game/AdjustClampedFieldFromEvent.c
 * in the retail layout and sharing that function's own (ctx, event)
 * calling convention (a per-actor context pointer plus a pointer to a
 * 2-word packed event record: event[0]'s high 16 bits are a signed
 * percent-like magnitude, event[1] packs a signed 8-bit adjustment (bits
 * 16-23), a "char code" byte (bits 8-15) and a flags byte (bits 0-7)).
 *
 * Each handler:
 * 1. Tests+sets one specific bit of ctx+0x118 (bits 19-31, one per
 *    handler - together these 13 handlers claim every remaining bit of
 *    that word once a sibling cluster's bits 0-18 are accounted for
 *    elsewhere). The bit's "already set" state is tracked jointly with
 *    ctx+0x114 via `((hi & hiMask)^0) | ((lo & loMask)^0)` - hiMask is
 *    always 0 for this specific 13-handler batch (ctx+0x114 plays no
 *    real role here), so this is effectively a plain "is my bit in
 *    ctx+0x118 already set" latch, but written in the templated 2-word
 *    shape a sibling batch (elsewhere, still unclaimed) presumably uses
 *    with a real ctx+0x114 mask.
 * 2. If the bit was already set, captures event[1]'s low byte (flags)
 *    for step 4; if this is the first time, marks the bit and leaves
 *    flags 0.
 * 3. Computes a signed percent-scaled value from event[0]'s high 16 bits
 *    (as a signed portion, /100) plus/minus event[1]'s signed
 *    bits[16:23] scaled by 0x100 (/100) - the sign of the base value
 *    picks whether the adjustment is added or subtracted.
 * 4. Forwards (ctx+offset, event[0]'s bits[8:15], value, flags,
 *    hasCharCode) to fn_8011C020 (still unclaimed, 0x8011C020) - offset
 *    is one of 13 stride-0x24 slots at ctx+0x218..ctx+0x3EC, i.e. a
 *    13-entry array of small per-effect records this handler-cluster
 *    populates.
 * 5. Sets one more bit, this time in ctx+0x214 - a SEPARATE bitfield
 *    from ctx+0x118's, with its own independent bit assignment order
 *    (does not match the ctx+0x118/slot-offset order above), presumably
 *    "this effect's own result is now valid" per-handler.
 *
 * fn_8011C020's own real 5-argument signature (record, charCode, value,
 * flags, hasThreshold) was confirmed directly from its own disassembly
 * (see include/game/fn_8011C020.h) - m2c's raw per-call-site guess added
 * a spurious, unused 6th argument.
 *
 * Real per-handler identity (which in-game "effect"/status each of the
 * 13 corresponds to) is NOT independently confirmed - kept as opaque
 * fn_ names. NonMatching: MWCC folds this file's literal `hiMask=0`
 * local into a single-bit rlwinm test instead of retail's real
 * and/xor/or/xor/or sequence, and that one upstream register/instruction
 * choice cascades into a full register reshuffle for the rest of the
 * function body (same class of plateau as documented throughout
 * kero_cluster_codegen_techniques) - logic confirmed correct via direct
 * disasm cross-check of every field/offset/mask above, only the exact
 * codegen shape is unmatched. Tried: local-variable masks (folds same
 * way), a function-call-boundary `MaskTest()` helper analogous to
 * MaybeSetSlotOption's `IsZero()` (also gets folded away by the
 * inliner) - neither reproduces retail's un-folded and/xor/or shape.
 */

void fn_8010E8BC(void *arg0, void *arg1) {
    s32 loMask = 0x80000;
    s32 hiMask = 0;
    s32 flagsHi;
    s32 flagsLo;
    s32 value;
    u32 e0;
    s32 base;
    u8 flags;
    u8 charCode;

    flags = 0;
    flagsHi = M2C_FIELD(arg0, s32 *, 0x114);
    flagsLo = M2C_FIELD(arg0, s32 *, 0x118);
    if ((((flagsHi & hiMask) ^ 0) | ((flagsLo & loMask) ^ 0)) == 0) {
        M2C_FIELD(arg0, s32 *, 0x118) = (s32) (flagsLo | loMask);
        M2C_FIELD(arg0, s32 *, 0x114) = flagsHi;
    } else {
        flags = (u8) M2C_FIELD(arg1, u32 *, 4);
    }
    e0 = M2C_FIELD(arg1, u32 *, 0);
    base = (s32) (e0 & 0xFFFF0000) / 100;
    if (base < 0) {
        value = base - (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U) << 8) / 100);
    } else {
        value = base + (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U) << 8) / 100);
    }
    charCode = (u8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 8U);
    fn_8011C020((s8 *) arg0 + 0x218, (u8) (e0 >> 8U), value, flags, charCode != 0);
    M2C_FIELD(arg0, s32 *, 0x214) = (s32) (M2C_FIELD(arg0, s32 *, 0x214) | 1);
}

void fn_8010E9C0(void *arg0, void *arg1) {
    s32 loMask = 0x100000;
    s32 hiMask = 0;
    s32 flagsHi;
    s32 flagsLo;
    s32 value;
    u32 e0;
    s32 base;
    u8 flags;
    u8 charCode;

    flags = 0;
    flagsHi = M2C_FIELD(arg0, s32 *, 0x114);
    flagsLo = M2C_FIELD(arg0, s32 *, 0x118);
    if ((((flagsHi & hiMask) ^ 0) | ((flagsLo & loMask) ^ 0)) == 0) {
        M2C_FIELD(arg0, s32 *, 0x118) = (s32) (flagsLo | loMask);
        M2C_FIELD(arg0, s32 *, 0x114) = flagsHi;
    } else {
        flags = (u8) M2C_FIELD(arg1, u32 *, 4);
    }
    e0 = M2C_FIELD(arg1, u32 *, 0);
    base = (s32) (e0 & 0xFFFF0000) / 100;
    if (base < 0) {
        value = base - (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U) << 8) / 100);
    } else {
        value = base + (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U) << 8) / 100);
    }
    charCode = (u8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 8U);
    fn_8011C020((s8 *) arg0 + 0x23C, (u8) (e0 >> 8U), value, flags, charCode != 0);
    M2C_FIELD(arg0, s32 *, 0x214) = (s32) (M2C_FIELD(arg0, s32 *, 0x214) | 2);
}

void fn_8010EAC4(void *arg0, void *arg1) {
    s32 loMask = 0x200000;
    s32 hiMask = 0;
    s32 flagsHi;
    s32 flagsLo;
    s32 value;
    u32 e0;
    s32 base;
    u8 flags;
    u8 charCode;

    flags = 0;
    flagsHi = M2C_FIELD(arg0, s32 *, 0x114);
    flagsLo = M2C_FIELD(arg0, s32 *, 0x118);
    if ((((flagsHi & hiMask) ^ 0) | ((flagsLo & loMask) ^ 0)) == 0) {
        M2C_FIELD(arg0, s32 *, 0x118) = (s32) (flagsLo | loMask);
        M2C_FIELD(arg0, s32 *, 0x114) = flagsHi;
    } else {
        flags = (u8) M2C_FIELD(arg1, u32 *, 4);
    }
    e0 = M2C_FIELD(arg1, u32 *, 0);
    base = (s32) (e0 & 0xFFFF0000) / 100;
    if (base < 0) {
        value = base - (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U) << 8) / 100);
    } else {
        value = base + (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U) << 8) / 100);
    }
    charCode = (u8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 8U);
    fn_8011C020((s8 *) arg0 + 0x284, (u8) (e0 >> 8U), value, flags, charCode != 0);
    M2C_FIELD(arg0, s32 *, 0x214) = (s32) (M2C_FIELD(arg0, s32 *, 0x214) | 8);
}

void fn_8010EBC8(void *arg0, void *arg1) {
    s32 loMask = 0x400000;
    s32 hiMask = 0;
    s32 flagsHi;
    s32 flagsLo;
    s32 value;
    u32 e0;
    s32 base;
    u8 flags;
    u8 charCode;

    flags = 0;
    flagsHi = M2C_FIELD(arg0, s32 *, 0x114);
    flagsLo = M2C_FIELD(arg0, s32 *, 0x118);
    if ((((flagsHi & hiMask) ^ 0) | ((flagsLo & loMask) ^ 0)) == 0) {
        M2C_FIELD(arg0, s32 *, 0x118) = (s32) (flagsLo | loMask);
        M2C_FIELD(arg0, s32 *, 0x114) = flagsHi;
    } else {
        flags = (u8) M2C_FIELD(arg1, u32 *, 4);
    }
    e0 = M2C_FIELD(arg1, u32 *, 0);
    base = (s32) (e0 & 0xFFFF0000) / 100;
    if (base < 0) {
        value = base - (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U) << 8) / 100);
    } else {
        value = base + (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U) << 8) / 100);
    }
    charCode = (u8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 8U);
    fn_8011C020((s8 *) arg0 + 0x2CC, (u8) (e0 >> 8U), value, flags, charCode != 0);
    M2C_FIELD(arg0, s32 *, 0x214) = (s32) (M2C_FIELD(arg0, s32 *, 0x214) | 0x20);
}

void fn_8010ECCC(void *arg0, void *arg1) {
    s32 loMask = 0x2000000;
    s32 hiMask = 0;
    s32 flagsHi;
    s32 flagsLo;
    s32 value;
    u32 e0;
    s32 base;
    u8 flags;
    u8 charCode;

    flags = 0;
    flagsHi = M2C_FIELD(arg0, s32 *, 0x114);
    flagsLo = M2C_FIELD(arg0, s32 *, 0x118);
    if ((((flagsHi & hiMask) ^ 0) | ((flagsLo & loMask) ^ 0)) == 0) {
        M2C_FIELD(arg0, s32 *, 0x118) = (s32) (flagsLo | loMask);
        M2C_FIELD(arg0, s32 *, 0x114) = flagsHi;
    } else {
        flags = (u8) M2C_FIELD(arg1, u32 *, 4);
    }
    e0 = M2C_FIELD(arg1, u32 *, 0);
    base = (s32) (e0 & 0xFFFF0000) / 100;
    if (base < 0) {
        value = base - (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U) << 8) / 100);
    } else {
        value = base + (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U) << 8) / 100);
    }
    charCode = (u8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 8U);
    fn_8011C020((s8 *) arg0 + 0x2F0, (u8) (e0 >> 8U), value, flags, charCode != 0);
    M2C_FIELD(arg0, s32 *, 0x214) = (s32) (M2C_FIELD(arg0, s32 *, 0x214) | 0x40);
}

void fn_8010EDD0(void *arg0, void *arg1) {
    s32 loMask = 0x1000000;
    s32 hiMask = 0;
    s32 flagsHi;
    s32 flagsLo;
    s32 value;
    u32 e0;
    s32 base;
    u8 flags;
    u8 charCode;

    flags = 0;
    flagsHi = M2C_FIELD(arg0, s32 *, 0x114);
    flagsLo = M2C_FIELD(arg0, s32 *, 0x118);
    if ((((flagsHi & hiMask) ^ 0) | ((flagsLo & loMask) ^ 0)) == 0) {
        M2C_FIELD(arg0, s32 *, 0x118) = (s32) (flagsLo | loMask);
        M2C_FIELD(arg0, s32 *, 0x114) = flagsHi;
    } else {
        flags = (u8) M2C_FIELD(arg1, u32 *, 4);
    }
    e0 = M2C_FIELD(arg1, u32 *, 0);
    base = (s32) (e0 & 0xFFFF0000) / 100;
    if (base < 0) {
        value = base - (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U) << 8) / 100);
    } else {
        value = base + (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U) << 8) / 100);
    }
    charCode = (u8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 8U);
    fn_8011C020((s8 *) arg0 + 0x314, (u8) (e0 >> 8U), value, flags, charCode != 0);
    M2C_FIELD(arg0, s32 *, 0x214) = (s32) (M2C_FIELD(arg0, s32 *, 0x214) | 0x80);
}

void fn_8010EED4(void *arg0, void *arg1) {
    s32 loMask = 0x800000;
    s32 hiMask = 0;
    s32 flagsHi;
    s32 flagsLo;
    s32 value;
    u32 e0;
    s32 base;
    u8 flags;
    u8 charCode;

    flags = 0;
    flagsHi = M2C_FIELD(arg0, s32 *, 0x114);
    flagsLo = M2C_FIELD(arg0, s32 *, 0x118);
    if ((((flagsHi & hiMask) ^ 0) | ((flagsLo & loMask) ^ 0)) == 0) {
        M2C_FIELD(arg0, s32 *, 0x118) = (s32) (flagsLo | loMask);
        M2C_FIELD(arg0, s32 *, 0x114) = flagsHi;
    } else {
        flags = (u8) M2C_FIELD(arg1, u32 *, 4);
    }
    e0 = M2C_FIELD(arg1, u32 *, 0);
    base = (s32) (e0 & 0xFFFF0000) / 100;
    if (base < 0) {
        value = base - (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U) << 8) / 100);
    } else {
        value = base + (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U) << 8) / 100);
    }
    charCode = (u8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 8U);
    fn_8011C020((s8 *) arg0 + 0x35C, (u8) (e0 >> 8U), value, flags, charCode != 0);
    M2C_FIELD(arg0, s32 *, 0x214) = (s32) (M2C_FIELD(arg0, s32 *, 0x214) | 0x200);
}

void fn_8010EFD8(void *arg0, void *arg1) {
    s32 loMask = 0x20000000;
    s32 hiMask = 0;
    s32 flagsHi;
    s32 flagsLo;
    s32 value;
    u32 e0;
    s32 base;
    u8 flags;
    u8 charCode;

    flags = 0;
    flagsHi = M2C_FIELD(arg0, s32 *, 0x114);
    flagsLo = M2C_FIELD(arg0, s32 *, 0x118);
    if ((((flagsHi & hiMask) ^ 0) | ((flagsLo & loMask) ^ 0)) == 0) {
        M2C_FIELD(arg0, s32 *, 0x118) = (s32) (flagsLo | loMask);
        M2C_FIELD(arg0, s32 *, 0x114) = flagsHi;
    } else {
        flags = (u8) M2C_FIELD(arg1, u32 *, 4);
    }
    e0 = M2C_FIELD(arg1, u32 *, 0);
    base = (s32) (e0 & 0xFFFF0000) / 100;
    if (base < 0) {
        value = base - (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U) << 8) / 100);
    } else {
        value = base + (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U) << 8) / 100);
    }
    charCode = (u8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 8U);
    fn_8011C020((s8 *) arg0 + 0x338, (u8) (e0 >> 8U), value, flags, charCode != 0);
    M2C_FIELD(arg0, s32 *, 0x214) = (s32) (M2C_FIELD(arg0, s32 *, 0x214) | 0x100);
}

void fn_8010F0DC(void *arg0, void *arg1) {
    s32 loMask = 0x40000000;
    s32 hiMask = 0;
    s32 flagsHi;
    s32 flagsLo;
    s32 value;
    u32 e0;
    s32 base;
    u8 flags;
    u8 charCode;

    flags = 0;
    flagsHi = M2C_FIELD(arg0, s32 *, 0x114);
    flagsLo = M2C_FIELD(arg0, s32 *, 0x118);
    if ((((flagsHi & hiMask) ^ 0) | ((flagsLo & loMask) ^ 0)) == 0) {
        M2C_FIELD(arg0, s32 *, 0x118) = (s32) (flagsLo | loMask);
        M2C_FIELD(arg0, s32 *, 0x114) = flagsHi;
    } else {
        flags = (u8) M2C_FIELD(arg1, u32 *, 4);
    }
    e0 = M2C_FIELD(arg1, u32 *, 0);
    base = (s32) (e0 & 0xFFFF0000) / 100;
    if (base < 0) {
        value = base - (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U) << 8) / 100);
    } else {
        value = base + (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U) << 8) / 100);
    }
    charCode = (u8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 8U);
    fn_8011C020((s8 *) arg0 + 0x380, (u8) (e0 >> 8U), value, flags, charCode != 0);
    M2C_FIELD(arg0, s32 *, 0x214) = (s32) (M2C_FIELD(arg0, s32 *, 0x214) | 0x400);
}

void fn_8010F1E0(void *arg0, void *arg1) {
    s32 loMask = 0x80000000;
    s32 hiMask = 0;
    s32 flagsHi;
    s32 flagsLo;
    s32 value;
    u32 e0;
    s32 base;
    u8 flags;
    u8 charCode;

    flags = 0;
    flagsHi = M2C_FIELD(arg0, s32 *, 0x114);
    flagsLo = M2C_FIELD(arg0, s32 *, 0x118);
    if ((((flagsHi & hiMask) ^ 0) | ((flagsLo & loMask) ^ 0)) == 0) {
        M2C_FIELD(arg0, s32 *, 0x118) = (s32) (flagsLo | loMask);
        M2C_FIELD(arg0, s32 *, 0x114) = flagsHi;
    } else {
        flags = (u8) M2C_FIELD(arg1, u32 *, 4);
    }
    e0 = M2C_FIELD(arg1, u32 *, 0);
    base = (s32) (e0 & 0xFFFF0000) / 100;
    if (base < 0) {
        value = base - (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U) << 8) / 100);
    } else {
        value = base + (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U) << 8) / 100);
    }
    charCode = (u8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 8U);
    fn_8011C020((s8 *) arg0 + 0x3A4, (u8) (e0 >> 8U), value, flags, charCode != 0);
    M2C_FIELD(arg0, s32 *, 0x214) = (s32) (M2C_FIELD(arg0, s32 *, 0x214) | 0x800);
}

void fn_8010F2E4(void *arg0, void *arg1) {
    s32 loMask = 0x4000000;
    s32 hiMask = 0;
    s32 flagsHi;
    s32 flagsLo;
    s32 value;
    u32 e0;
    s32 base;
    u8 flags;
    u8 charCode;

    flags = 0;
    flagsHi = M2C_FIELD(arg0, s32 *, 0x114);
    flagsLo = M2C_FIELD(arg0, s32 *, 0x118);
    if ((((flagsHi & hiMask) ^ 0) | ((flagsLo & loMask) ^ 0)) == 0) {
        M2C_FIELD(arg0, s32 *, 0x118) = (s32) (flagsLo | loMask);
        M2C_FIELD(arg0, s32 *, 0x114) = flagsHi;
    } else {
        flags = (u8) M2C_FIELD(arg1, u32 *, 4);
    }
    e0 = M2C_FIELD(arg1, u32 *, 0);
    base = (s32) (e0 & 0xFFFF0000) / 100;
    if (base < 0) {
        value = base - (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U) << 8) / 100);
    } else {
        value = base + (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U) << 8) / 100);
    }
    charCode = (u8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 8U);
    fn_8011C020((s8 *) arg0 + 0x260, (u8) (e0 >> 8U), value, flags, charCode != 0);
    M2C_FIELD(arg0, s32 *, 0x214) = (s32) (M2C_FIELD(arg0, s32 *, 0x214) | 4);
}

void fn_8010F3E8(void *arg0, void *arg1) {
    s32 loMask = 0x8000000;
    s32 hiMask = 0;
    s32 flagsHi;
    s32 flagsLo;
    s32 value;
    u32 e0;
    s32 base;
    u8 flags;
    u8 charCode;

    flags = 0;
    flagsHi = M2C_FIELD(arg0, s32 *, 0x114);
    flagsLo = M2C_FIELD(arg0, s32 *, 0x118);
    if ((((flagsHi & hiMask) ^ 0) | ((flagsLo & loMask) ^ 0)) == 0) {
        M2C_FIELD(arg0, s32 *, 0x118) = (s32) (flagsLo | loMask);
        M2C_FIELD(arg0, s32 *, 0x114) = flagsHi;
    } else {
        flags = (u8) M2C_FIELD(arg1, u32 *, 4);
    }
    e0 = M2C_FIELD(arg1, u32 *, 0);
    base = (s32) (e0 & 0xFFFF0000) / 100;
    if (base < 0) {
        value = base - (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U) << 8) / 100);
    } else {
        value = base + (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U) << 8) / 100);
    }
    charCode = (u8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 8U);
    fn_8011C020((s8 *) arg0 + 0x2A8, (u8) (e0 >> 8U), value, flags, charCode != 0);
    M2C_FIELD(arg0, s32 *, 0x214) = (s32) (M2C_FIELD(arg0, s32 *, 0x214) | 0x10);
}

void fn_8010F4EC(void *arg0, void *arg1) {
    s32 loMask = 0x10000000;
    s32 hiMask = 0;
    s32 flagsHi;
    s32 flagsLo;
    s32 value;
    u32 e0;
    s32 base;
    u8 flags;
    u8 charCode;

    flags = 0;
    flagsHi = M2C_FIELD(arg0, s32 *, 0x114);
    flagsLo = M2C_FIELD(arg0, s32 *, 0x118);
    if ((((flagsHi & hiMask) ^ 0) | ((flagsLo & loMask) ^ 0)) == 0) {
        M2C_FIELD(arg0, s32 *, 0x118) = (s32) (flagsLo | loMask);
        M2C_FIELD(arg0, s32 *, 0x114) = flagsHi;
    } else {
        flags = (u8) M2C_FIELD(arg1, u32 *, 4);
    }
    e0 = M2C_FIELD(arg1, u32 *, 0);
    base = (s32) (e0 & 0xFFFF0000) / 100;
    if (base < 0) {
        value = base - (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U) << 8) / 100);
    } else {
        value = base + (((s8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 0x10U) << 8) / 100);
    }
    charCode = (u8) ((u32) M2C_FIELD(arg1, u32 *, 4) >> 8U);
    fn_8011C020((s8 *) arg0 + 0x3C8, (u8) (e0 >> 8U), value, flags, charCode != 0);
    M2C_FIELD(arg0, s32 *, 0x214) = (s32) (M2C_FIELD(arg0, s32 *, 0x214) | 0x1000);
}
