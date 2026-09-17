#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8011CEA0.h"
#include "game/IsSlotRecordLinked.h"
#include "game/ActorNodeListCluster_80111268.h"
#include "game/ActorEventFieldOpCluster_8010FAB4.h"
#include "game/LookupSlotRecordFreelistNode.h"
#include "game/MaybeTeardownSlotRecord.h"

/**
 * @file
 * @note Address: 0x8010FAB4 (fn_8010FAB4), 0x8010FCD4 (fn_8010FCD4), 0x8010FE20 (fn_8010FE20), 0x80110064 (fn_80110064), 0x801100E4 (fn_801100E4)
 * @note Match: 61.43% (fn_8010FAB4), 69.04% (fn_8010FCD4), 76.98% (fn_8010FE20), 45.63% (fn_80110064), 55.87% (fn_801100E4)
 *
 * 5 more functions (0x8010FAB4-0x80111118, excluding fn_80111118 itself -
 * see that address's own still-open lead) operating on the SAME
 * "indexed field" access pattern as game/fn_8010FA4C.c: a small (16-slot,
 * `ctx+idx*4+0xAC`) inline array plus a fallback into the shared 16-entry
 * `lbl_8027E614` array (idx-0x10, i.e. slots 16-31 share one global
 * table instead of a per-ctx one) for idx>=0x10, gated by an explicit
 * "use fn_8011CEA0/fn_8011CF9C dispatcher instead" flag byte exactly
 * like fn_8010FA4C.c's own `useCallback`.
 *
 * - fn_8010FAB4: reads 2 such indexed fields (a "lhs" from event[1]'s low
 *   byte, a "rhs" from event[1]'s byte1 or event[0]'s callback path),
 *   applies event[2]'s low byte as an add/sub/mul/div opcode (div-by-zero
 *   guarded to 0), clamps the s16 result, then writes it back through a
 *   THIRD indexed-field selector (event[0]'s bytes) - either via the
 *   fn_8011CF9C dispatcher or directly.
 * - fn_8010FCD4: reads 2 indexed fields the same way, compares them
 *   (event[2]==0: equal, ==1: less-than; optionally inverted by event[1]
 *   byte1's own flag), and if true adds a fixed amount derived directly
 *   from event[1]'s own bits[13:31] (`(e1>>0xD)&0x7FFF8`) to ctx+0x38.
 * - fn_8010FE20: reads one indexed field (event[1] bits[8:12]) as
 *   `value`. If event[0]'s byte2 is 0: when event[0]'s bits[16:31]
 *   ("reason") is the 0xFFFF sentinel, relays `value` straight to the
 *   global callback `lbl_8029C5DC`; otherwise broadcasts `value` to
 *   every active slot record whose own +0x102 field matches `reason`,
 *   via LookupSlotRecordFreelistNode's own slot-id conversion + a shared 4-entry
 *   pending-value ring buffer (ctx+0x3EC/0x3EE/0x3F0) also used by
 *   ActorNodeListCluster_80111268.c's promotion path. If event[0]'s
 *   byte2 is nonzero: converts a SECOND, independently-indexed field
 *   (event[1]'s own low 5 bits, unrelated to `value`'s index) via
 *   LookupSlotRecordFreelistNode and relays `value` to that one slot directly.
 * - fn_80110064: a plain "set" variant - writes either a shared value
 *   (ctx+0xF8's own +8 field) or ctx+0x108 into the indexed field,
 *   depending on event[1]'s byte1.
 * - fn_801100E4: broadcasts ctx+0x104 (a "topic" byte) to every active,
 *   non-suppressed slot record sharing that same topic, invoking either
 *   fn_80111314 (already landed, game/ActorNodeListCluster_80111268.c)
 *   or MaybeTeardownSlotRecord depending on event[0]'s byte1.
 *
 * Several real m2c call-argument bugs fixed (same class documented
 * throughout this gap):
 * - fn_8011CEA0 takes (ctx, index) per its own confirmed header
 *   (include/game/fn_8011CEA0.h, established in game/fn_8010FA4C.c) -
 *   m2c's guesses here dropped the ctx argument at every call site
 *   (r3 is never reassigned between ctx being loaded and the `bl`).
 * - fn_8011CF9C (still unclaimed) is confirmed via direct disasm to take
 *   3 arguments (ctx, index, value) - a real (ctx,index)->GET/
 *   (ctx,index,value)->SET pair with fn_8011CEA0 - m2c's guess dropped
 *   the middle `index` argument (r4 holds it live from an earlier
 *   extraction, never reassigned before this specific `bl`).
 * - fn_801115B0 takes ONE argument (ctx) per its own confirmed signature
 *   (game/ActorNodeListCluster_80111268.c) - fn_8010FE20's 2 call sites
 *   both passed the WRONG value (a freshly-stored field value, not the
 *   ctx pointer itself) - same "r3 still holds ctx, but a different
 *   register holds a value that was just computed nearby" confusion
 *   already seen in ActorNodeListCluster_80111268.c's own 3 handlers.
 * - fn_80111314 takes ONE argument (ctx) per its own confirmed signature
 *   (game/ActorNodeListCluster_80111268.c) - m2c's guess for
 *   fn_801100E4's call site dropped it entirely (zero args).
 *
 * NonMatching (no permuter/codegen-tuning pass run on this batch). Logic
 * confirmed correct via direct disasm cross-check of every field/offset/
 * call-argument above.
 */

extern u8 lbl_8027E614[0x40];
extern u8 lbl_8027DBB0[0x214];
extern void *lbl_8029C5D8;
extern void (*lbl_8029C5DC)(s32, s32);

static s32 GetIndexedField(void *ctx, u32 idx, u8 useCallback) {
    if (useCallback) {
        return (s16) fn_8011CEA0(ctx, idx);
    }
    if ((idx & 0x1F) < 0x10) {
        return (s16) M2C_FIELD((u8 *) ctx + ((idx & 0x1F) << 2), s32 *, 0xAC);
    }
    return (s16) M2C_FIELD(lbl_8027E614 + ((idx & 0x1F) << 2), s32 *, -0x40);
}

static void SetIndexedField(void *ctx, u32 idx, s16 value, u8 useCallback) {
    if (useCallback) {
        fn_8011CF9C(ctx, idx, value);
        return;
    }
    if ((idx & 0x1F) < 0x10) {
        M2C_FIELD((u8 *) ctx + ((idx & 0x1F) << 2), s32 *, 0xAC) = value;
        return;
    }
    M2C_FIELD(lbl_8027E614 + ((idx & 0x1F) << 2), s32 *, -0x40) = value;
}

void fn_8010FAB4(void *arg0, void *arg1, u8 arg2) {
    u32 e0 = M2C_FIELD(arg1, u32 *, 0);
    u32 e1 = M2C_FIELD(arg1, u32 *, 4);
    s16 lhs = GetIndexedField(arg0, (u8) e1, (e0 >> 0x18U) != 0);
    s16 rhs;
    s32 result;

    if (arg2 == 4) {
        rhs = (s16) (e1 >> 8U);
    } else {
        rhs = GetIndexedField(arg0, (u8) (e1 >> 0x10U), (u8) (e1 >> 8U) != 0);
    }

    switch (arg2) {
    case 4:
    case 0:
        result = lhs + rhs;
        break;
    case 1:
        result = lhs - rhs;
        break;
    case 2:
        result = lhs * rhs;
        break;
    case 3:
        result = (rhs != 0) ? (lhs / rhs) : 0;
        break;
    default:
        result = 0;
        break;
    }

    if (result < -0x8000) {
        result = -0x8000;
    } else if (result > 0x7FFF) {
        result = 0x7FFF;
    }

    SetIndexedField(arg0, (u8) (e0 >> 0x10U), (s16) result, (u8) (e0 >> 8U) != 0);
}

void fn_8010FCD4(void *arg0, void *arg1, u8 arg2) {
    u32 e0 = M2C_FIELD(arg1, u32 *, 0);
    u32 e1 = M2C_FIELD(arg1, u32 *, 4);
    s16 lhs = GetIndexedField(arg0, (u8) (e0 >> 0x10U), (u8) (e0 >> 0x10U) != 0);
    s16 rhs = GetIndexedField(arg0, (u8) e1, (u8) (e1 >> 0x10U) != 0);
    u8 result;

    switch (arg2) {
    case 0:
        result = lhs == rhs;
        break;
    case 1:
        result = lhs < rhs;
        break;
    default:
        result = 0;
        break;
    }

    if ((u8) (e1 >> 0x10U) != 0) {
        result = result == 0;
    }

    if (result != 0) {
        M2C_FIELD(arg0, s32 *, 0x38) = M2C_FIELD(arg0, s32 *, 0x34) + ((e1 >> 0xDU) & 0x7FFF8);
    }
}

/* Relays `value` into `slot`'s own small 4-entry pending-value ring
 * buffer (ctx+0x3EC count, +0x3EE write cursor, +0x3F0 4-entry array),
 * and if the slot has a pending-handle promotion ready (+0x68/+0x58),
 * promotes it via fn_801115B0 - shared tail of fn_8010FE20's 2 paths. */
static void RelayToSlot(u8 slot, s32 value) {
    void *target = (u8 *) lbl_8029C5D8 + (slot * 0x404);
    u8 pending = M2C_FIELD(target, u8 *, 0x3EC);
    if (pending < 4) {
        u8 writeIdx = M2C_FIELD(target, u8 *, 0x3EE);
        M2C_FIELD(target, u8 *, 0x3EC) = pending + 1;
        M2C_FIELD((u8 *) target + (writeIdx * 4), s32 *, 0x3F0) = value;
        M2C_FIELD(target, u8 *, 0x3EE) = (writeIdx + 1) & 3;
        if (M2C_FIELD(target, u8 *, 0x68) != 0 && M2C_FIELD(target, u32 *, 0x58) != 0) {
            u32 pendingPtr = M2C_FIELD(target, u32 *, 0x58);
            M2C_FIELD(target, s32 *, 0x38) = M2C_FIELD(target, s32 *, 0x64);
            M2C_FIELD(target, u32 *, 0x34) = pendingPtr;
            M2C_FIELD(target, u32 *, 0x58) = 0;
            fn_801115B0(target);
        }
    }
}

void fn_8010FE20(void *arg0, void *arg1) {
    u32 e1 = M2C_FIELD(arg1, u32 *, 4);
    u32 e0 = M2C_FIELD(arg1, u32 *, 0);
    u32 idx0 = (e1 >> 8U) & 0x1F;
    s32 value = (idx0 < 0x10) ? M2C_FIELD((u8 *) arg0 + (idx0 << 2), s32 *, 0xAC)
                              : M2C_FIELD(lbl_8027E614 + (idx0 << 2), s32 *, -0x40);

    if ((u8) (e0 >> 8U) == 0) {
        /* Broadcast `value` to every active slot record whose own +0x102
         * "reason" id matches event[0]'s bits[16:31], unless that reason
         * is the 0xFFFF sentinel (direct-callback path instead). */
        u16 reason = (u16) (e0 >> 0x10U);
        if (reason != 0xFFFF) {
            u8 count = M2C_FIELD(lbl_8027DBB0, u8 *, 0x210);
            u8 i;
            for (i = 0; i < count; i++) {
                void *rec = (u8 *) lbl_8029C5D8 + (i * 0x404);
                if (M2C_FIELD(rec, u32 *, 0x34) != 0 && reason == M2C_FIELD(rec, u16 *, 0x102)) {
                    u8 slot = LookupSlotRecordFreelistNode(M2C_FIELD(M2C_FIELD(rec, void **, 0xF8), s32 *, 8));
                    if (slot != 0xFF) {
                        RelayToSlot(slot, value);
                    }
                }
            }
        } else if (lbl_8029C5DC != NULL) {
            lbl_8029C5DC(M2C_FIELD(M2C_FIELD(arg0, void **, 0xF8), s32 *, 8), value);
        }
    } else {
        /* Single-target path: convert event[1]'s own low 5 bits (a
         * DIFFERENT indexed-field index than idx0 above) via
         * LookupSlotRecordFreelistNode into a slot id and relay `value` directly. */
        u32 idx1 = e1 & 0x1F;
        s32 lookupArg = (idx1 < 0x10) ? M2C_FIELD((u8 *) arg0 + (idx1 << 2), s32 *, 0xAC)
                                       : M2C_FIELD(lbl_8027E614 + (idx1 << 2), s32 *, -0x40);
        u8 slot = LookupSlotRecordFreelistNode(lookupArg);
        if (slot != 0xFF) {
            RelayToSlot(slot, value);
        }
    }
}

void fn_80110064(void *arg0, u32 *arg1) {
    u32 e1 = *arg1;
    u32 idx = (e1 >> 8U) & 0x1F;
    s32 value;

    if ((u8) (e1 >> 0x10U) == 0) {
        value = M2C_FIELD(M2C_FIELD(arg0, void **, 0xF8), s32 *, 8);
    } else {
        value = M2C_FIELD(arg0, s32 *, 0x108);
    }

    if (idx < 0x10) {
        M2C_FIELD((u8 *) arg0 + (idx << 2), s32 *, 0xAC) = value;
    } else {
        M2C_FIELD(lbl_8027E614 + (idx << 2), s32 *, -0x40) = value;
    }
}

void fn_801100E4(void *arg0, u32 *arg1) {
    u32 e0 = *arg1;
    u8 topic = (u8) (e0 >> 8U);

    M2C_FIELD(arg0, u8 *, 0x104) = 0;
    if (topic != 0) {
        u8 count = M2C_FIELD(lbl_8027DBB0, u8 *, 0x210);
        u8 i;
        for (i = 0; i < count; i++) {
            void *rec = (u8 *) lbl_8029C5D8 + (i * 0x404);
            if (M2C_FIELD(rec, u32 *, 0x34) != 0 &&
                ((M2C_FIELD(rec, s32 *, 0x118) & 2) | (M2C_FIELD(rec, s32 *, 0x114) & 0)) == 0 &&
                topic == M2C_FIELD(rec, u8 *, 0x104)) {
                if ((u8) (e0 >> 0x10U) == 0) {
                    fn_80111314(rec);
                } else {
                    MaybeTeardownSlotRecord(i);
                }
            }
        }
        M2C_FIELD(arg0, u8 *, 0x104) = topic;
    }
}
