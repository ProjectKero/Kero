#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/MaybeDetachSlotRecord.h"
#include "game/MaybeInitSlotPriorityTracking.h"
#include "game/MaybeReclaimSlotRecordByIndex.h"
#include "game/MaybeTeardownSlotRecord.h"
#include "game/IsSlotRecordLinked.h"
#include "game/fn_8011D738.h"
#include "game/fn_8010B094.h"
#include "game/ActorNodeListCluster_80111268.h"
#include "game/SlotRecordFreeListCluster_80111BEC.h"

/**
 * @file
 * 4 more functions in this same shared-`lbl_8028AEB0`-buffer cluster (see
 * game/MaybeAssignSlotRecordPriorityBucket.c's own doc comment for the full discovered layout of
 * that buffer's 5 sub-regions): MaybeInitSlotPriorityTracking is a one-time init routine
 * (a 3rd sibling of fn_80111BEC/fn_80111C54, called immediately after
 * them at their own real caller 0x80109db8); MaybeDetachSlotRecord/MaybeReclaimSlotRecordByIndex/
 * MaybeTeardownSlotRecord all detach a slot record from its priority bucket and hand
 * it back to the "active records" list ([0xE00,0xF00)) - the exact same
 * unlink+append sequence appears 3 times here (reached only by `b` never
 * `bl` in retail, confirmed via disasm), the same real branch-duplication
 * pattern already established in game/SlotRecordFreeListCluster_80111BEC.c's
 * own PUSH_FREELIST_NODE, reproduced here the same way via
 * UNLINK_PRIORITY_BUCKET/APPEND_ACTIVE_LIST.
 *
 * NonMatching (no permuter/codegen-tuning pass run on this batch). Logic
 * confirmed correct via direct disasm cross-check of every field/offset/
 * call-argument above, including 2 real m2c call-argument bugs fixed in
 * MaybeReclaimSlotRecordByIndex (IsSlotRecordLinked's own real 1-arg signature - m2c
 * guessed 0 args, the same "m2c dropped a live incoming-parameter
 * register" bug class already documented throughout this gap).
 */

extern u8 lbl_8028AEB0[0xF00]; /* see game/MaybeAssignSlotRecordPriorityBucket.c's own doc comment */
extern u8 lbl_8027DBB0[0x214]; /* PersistentGameState.c's own real record-count table */
extern void *lbl_8029C5D8;     /* 0x404-byte-stride slot-record array base */
extern u16 lbl_8029C66C;       /* priorities-in-use list head (0xFFFF = empty) */
extern u8 lbl_8029C66E;        /* count of currently-active "kind 0" records */
extern u8 lbl_8029C66F;        /* count of currently-active "kind 1" records */
extern u8 lbl_8029C670;        /* active-records list tail self-index */
extern u8 lbl_8029C671;        /* active-records list head self-index */

/* Unlinks `rec` from whichever priority bucket-chain (indexed by its own
 * +0x10C priority byte) it's currently linked into (tracked via unk2==1
 * at lbl_8028AEB0+0x800+(selfIdx*4)); if `rec` was the SOLE entry in that
 * bucket, also removes the priority VALUE itself from the ascending
 * "priorities in use" list at lbl_8028AEB0+0xA00 (head tracked by
 * lbl_8029C66C). Same logic as game/MaybeAssignSlotRecordPriorityBucket.c's own inline unlink
 * block (kept as a macro here since it's used 3 times in this file, vs.
 * that file's single use). */
#define UNLINK_PRIORITY_BUCKET(rec)                                                                     \
    do {                                                                                                  \
        void *_entry = &lbl_8028AEB0[0x800 + ((M2C_FIELD((rec), u32 *, 0xF4) * 4) & 0x3FC)];               \
        if (M2C_FIELD(_entry, u16 *, 2) == 1) {                                                            \
            u8 _prevIdx = M2C_FIELD(_entry, u8 *, 0);                                                      \
            u8 _nextIdx;                                                                                   \
            if (_prevIdx != 0xFF) {                                                                        \
                M2C_FIELD(&lbl_8028AEB0[0x800 + ((_prevIdx * 4) & 0x3FC)], u8 *, 1) = M2C_FIELD(_entry, u8 *, 1); \
            } else {                                                                                       \
                lbl_8028AEB0[0x900 + M2C_FIELD((rec), u8 *, 0x10C)] = M2C_FIELD(_entry, u8 *, 1);          \
            }                                                                                               \
            _nextIdx = M2C_FIELD(_entry, u8 *, 1);                                                          \
            if (_nextIdx != 0xFF) {                                                                        \
                M2C_FIELD(&lbl_8028AEB0[0x800 + ((_nextIdx * 4) & 0x3FC)], u8 *, 0) = M2C_FIELD(_entry, u8 *, 0); \
            } else if (_prevIdx == 0xFF) {                                                                 \
                void *_prio = &lbl_8028AEB0[0xA00 + (M2C_FIELD((rec), u8 *, 0x10C) * 4)];                   \
                u16 _prioNext = M2C_FIELD(_prio, u16 *, 0);                                                 \
                u16 _prioPrev;                                                                              \
                if (_prioNext != 0xFFFF) {                                                                 \
                    M2C_FIELD(&lbl_8028AEB0[0xA00 + ((_prioNext * 4) & 0x3FFFC)], u16 *, 2) = M2C_FIELD(_prio, u16 *, 2); \
                } else {                                                                                    \
                    lbl_8029C66C = M2C_FIELD(_prio, u16 *, 2);                                             \
                }                                                                                            \
                _prioPrev = M2C_FIELD(_prio, u16 *, 2);                                                     \
                if (_prioPrev != 0xFFFF) {                                                                 \
                    M2C_FIELD(&lbl_8028AEB0[0xA00 + ((_prioPrev * 4) & 0x3FFFC)], u16 *, 0) = _prioNext;    \
                }                                                                                            \
            }                                                                                                \
            M2C_FIELD(_entry, u16 *, 2) = 0;                                                                 \
        }                                                                                                     \
    } while (0)

/* Appends `rec` onto the tail of the [0xE00,0xF00) "active records" list
 * (head/tail tracked by lbl_8029C671/lbl_8029C670), if it isn't already
 * linked into it, and decrements whichever kind counter
 * (lbl_8029C66E/lbl_8029C66F, selected by `rec`'s own +0x11D byte) it
 * belonged to. */
#define APPEND_ACTIVE_LIST(rec)                                                                          \
    do {                                                                                                    \
        s32 _self = M2C_FIELD((rec), s32 *, 0xF4);                                                          \
        void *_entry = &lbl_8028AEB0[0xE00 + ((_self * 4) & 0x3FC)];                                        \
        if (M2C_FIELD(_entry, u16 *, 2) == 0) {                                                              \
            M2C_FIELD(_entry, u16 *, 2) = 1;                                                                 \
            if (lbl_8029C671 != 0xFF) {                                                                     \
                M2C_FIELD(_entry, u8 *, 1) = 0xFF;                                                          \
                M2C_FIELD(_entry, u8 *, 0) = lbl_8029C670;                                                  \
                M2C_FIELD(&lbl_8028AEB0[0xE00 + (lbl_8029C670 * 4)], u8 *, 1) = (u8) _self;                 \
            } else {                                                                                         \
                lbl_8029C671 = (u8) _self;                                                                  \
                M2C_FIELD(_entry, u8 *, 1) = 0xFF;                                                          \
                M2C_FIELD(_entry, u8 *, 0) = 0xFF;                                                          \
            }                                                                                                 \
            lbl_8029C670 = (u8) _self;                                                                     \
            if (M2C_FIELD((rec), u8 *, 0x11D) != 0) {                                                       \
                lbl_8029C66F -= 1;                                                                          \
            } else {                                                                                         \
                lbl_8029C66E -= 1;                                                                          \
            }                                                                                                 \
        }                                                                                                      \
    } while (0)

/**
 * @note Address: 0x80112898
 * @note Size: 0x1C4
 * @note Match: 65% (fuzzy)
 *
 * Fully detaches slot record `ctx`: marks it list-state 2 (detached, via
 * fn_801116B8), unlinks it from its priority bucket, clears its own
 * +0x34 "active" flag and +0x10C priority byte, appends it onto the
 * [0xE00,0xF00) active-records list (freeing up its priority-bucket slot
 * for reuse), and finally marks its own self-index (+0xF4) invalid
 * (-1) - the mirror image of game/MaybeAssignSlotRecordPriorityBucket.c's own insertion.
 */
void MaybeDetachSlotRecord(void *ctx) {
    fn_801116B8(ctx, 2);
    UNLINK_PRIORITY_BUCKET(ctx);
    M2C_FIELD(ctx, s32 *, 0x34) = 0;
    M2C_FIELD(ctx, u8 *, 0x10C) = 0;
    APPEND_ACTIVE_LIST(ctx);
    M2C_FIELD(ctx, s32 *, 0xF4) = -1;
}

/**
 * @note Address: 0x80112A5C
 * @note Size: 0x2A0
 * @note Match: 42% (fuzzy)
 *
 * One-time init for this whole priority-tracking cluster - a 3rd sibling
 * of fn_80111BEC/fn_80111C54 (game/SlotRecordFreeListCluster_80111BEC.c),
 * called immediately after them at their own shared real caller
 * (0x80109db8: `bl fn_80111BEC; bl fn_80111C54; bl MaybeInitSlotPriorityTracking`, no
 * register args). Builds the [0xE00,0xF00) active-records list as a
 * single fully-linked chain over every real record (0..count-1, `count`
 * = `lbl_8027DBB0`+0x210), head=0/tail=count-1 (`lbl_8029C671`/
 * `lbl_8029C670`); clears every record's own [0x800,0x900) priority-chain
 * "linked" flag; clears the whole [0x900,0xA00) bucket-head table to
 * 0xFF (empty); and resets the kind counters/priorities-in-use list head
 * (`lbl_8029C66E`/`F`/`lbl_8029C66C`).
 *
 * Retail computes the true last node's own "next" field
 * (`lbl_8028AEB0[0xE00 + count*4 - 3]`, i.e. node[count-1]'s +1 byte)
 * UNCONDITIONALLY, without checking `count > 0` first - reproduced here
 * exactly (real slot-record counts are never actually 0 in practice, so
 * this never underflows for real).
 *
 * Real loops are MWCC-unrolled 8x in retail (same class as
 * fn_80111C54's own loop); reproduced here as plain loops, NOT expected
 * to match byte-for-byte.
 */
void MaybeInitSlotPriorityTracking(void) {
    u8 count = lbl_8027DBB0[0x210];
    s32 i;

    for (i = 0; i < count; i++) {
        void *node = &lbl_8028AEB0[0xE00 + (i * 4)];
        M2C_FIELD(node, u8 *, 0) = (u8) (i - 1);
        M2C_FIELD(node, u8 *, 1) = (u8) (i + 1);
        M2C_FIELD(node, u16 *, 2) = 1;
    }

    lbl_8028AEB0[0xE00] = 0xFF;
    lbl_8029C671 = 0;
    M2C_FIELD(&lbl_8028AEB0[0xE00 + (count * 4)], u8 *, -3) = 0xFF;
    lbl_8029C670 = (u8) (count - 1);

    for (i = 0; i < count; i++) {
        M2C_FIELD(&lbl_8028AEB0[0x800 + (i * 4)], u16 *, 2) = 0;
    }

    for (i = 0; i < 0x100; i++) {
        lbl_8028AEB0[0x900 + i] = 0xFF;
    }

    lbl_8029C66F = 0;
    lbl_8029C66C = 0xFFFF;
    lbl_8029C66E = 0;
}

/**
 * @note Address: 0x80112CFC
 * @note Size: 0x218
 * @note Match: 73.81% (fuzzy)
 *
 * Forcibly reclaims slot record `index` (a no-op if `index` is the
 * 16-bit -1 sentinel, same convention as fn_80111D34/AllocAndInitSlotRecord):
 * detaches it (via IsSlotRecordLinked + fn_8011D738, if currently linked
 * into the DSP voice-task pool - same cross-subsystem idiom
 * game/AllocAndInitSlotRecord.c's own doc comment already establishes), re-stamps
 * its own +0xF4 self-index, then runs the exact same detach sequence as
 * MaybeDetachSlotRecord above, and finally clears its own +0x11C byte.
 *
 * m2c's raw output rendered the `IsSlotRecordLinked` call with 0
 * arguments; disasm (0x80112d2c) shows the incoming r3 (=`index`) is
 * never reassigned before this `bl` - the same "m2c dropped a live
 * incoming-parameter register" bug class documented throughout this gap.
 * Fixed to the real, already-landed 1-arg signature
 * (`u32 IsSlotRecordLinked(s32 index)`, game/IsSlotRecordLinked.c).
 */
void MaybeReclaimSlotRecordByIndex(s32 index) {
    void *rec;

    if ((u32) (index + 0x10000) == 0xFFFF) {
        return;
    }

    if (IsSlotRecordLinked(index) != 0U) {
        fn_8011D738((u8) index);
    }

    rec = (u8 *) lbl_8029C5D8 + (index * 0x404);
    M2C_FIELD(rec, s32 *, 0xF4) = index;
    fn_801116B8(rec, 2);
    UNLINK_PRIORITY_BUCKET(rec);
    M2C_FIELD(rec, s32 *, 0x34) = 0;
    M2C_FIELD(rec, u8 *, 0x10C) = 0;
    APPEND_ACTIVE_LIST(rec);
    M2C_FIELD(rec, s32 *, 0xF4) = -1;
    M2C_FIELD(rec, u8 *, 0x11C) = 0;
}

/**
 * @note Address: 0x80112F14
 * @note Size: 0x234
 * @note Match: 71% (fuzzy)
 *
 * Fully tears down slot record `index`: if it's currently "active"
 * (+0x34 != 0), unlinks it (fn_80111D34), clears its +0x118 bits 0-1 and
 * +0x114 (the same list-state fields game/AllocAndInitSlotRecord.c's own doc
 * comment establishes), zeroes +0x110, then runs the exact same detach
 * sequence as MaybeDetachSlotRecord/MaybeReclaimSlotRecordByIndex above. Regardless of the +0x34
 * check, if its own +0x11C byte is set, forwards `index` to the still-
 * unclaimed fn_8010B094; finally always forwards `index` to fn_8011D738.
 *
 * Real 1-arg signature confirmed both by this function's own prologue
 * (`index` read directly, no narrowing) and by its confirmed real caller
 * game/ActorEventFieldOpCluster_8010FAB4.c (a loop index `i`).
 */
void MaybeTeardownSlotRecord(u32 index) {
    void *rec = (u8 *) lbl_8029C5D8 + (index * 0x404);

    if (M2C_FIELD(rec, u32 *, 0x34) != 0) {
        fn_80111D34(rec);
        M2C_FIELD(rec, s32 *, 0x118) = (s32) (M2C_FIELD(rec, s32 *, 0x118) & ~3);
        M2C_FIELD(rec, s32 *, 0x114) = (s32) (M2C_FIELD(rec, s32 *, 0x114) & ~0);
        M2C_FIELD(rec, s32 *, 0x110) = 0;
        fn_801116B8(rec, 2);
        UNLINK_PRIORITY_BUCKET(rec);
        M2C_FIELD(rec, s32 *, 0x34) = 0;
        M2C_FIELD(rec, u8 *, 0x10C) = 0;
        APPEND_ACTIVE_LIST(rec);
        M2C_FIELD(rec, s32 *, 0xF4) = -1;
    }

    if (M2C_FIELD(rec, u8 *, 0x11C) != 0) {
        fn_8010B094(index);
    }
    fn_8011D738((u8) index);
}
