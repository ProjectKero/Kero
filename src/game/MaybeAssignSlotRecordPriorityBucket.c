#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/MaybeAssignSlotRecordPriorityBucket.h"
#include "game/SetSlotRecordField0x1C.h"

/* This function (and its siblings MaybeFindOrReclaimSlotRecordSlot/MaybeDetachSlotRecord/MaybeInitSlotPriorityTracking/
 * MaybeReclaimSlotRecordByIndex/MaybeTeardownSlotRecord landed alongside it) operate on 5 distinct
 * sub-regions of the shared `lbl_8028AEB0` scratch buffer, discovered via
 * direct disasm cross-check (the buffer's real total size, 0xF00, is
 * already established in game/SlotRecordFreeListCluster_80111BEC.c):
 *
 *   [0x000,0x800): 128 x 0x10-byte generic freelist nodes (the already-
 *     landed lbl_8029C660/664/668 subsystem). NOTE: that file's own
 *     `fn_80111C54` currently mis-computes this as 240 nodes
 *     (sizeof(lbl_8028AEB0)/0x10) instead of the real 128 - confirmed via
 *     this buffer's own real ground-truth disasm (fn_80111C54's loop is
 *     ctr=0x10 outer x 8x-unrolled inner = 128, not 240) and by this
 *     region ending exactly where the tables below begin. Fixed there as
 *     part of this same landing (see that file's own updated comment).
 *   [0x800,0x900): 64 x 4-byte "priority bucket chain" nodes, indexed by
 *     a slot record's own self-index (its `unkF4` field's low byte):
 *     u8 prevIdx (0xFF = none/head), u8 nextIdx (0xFF = none/tail), u16
 *     linked (0/1). Records sharing the same `unk10C` priority byte form
 *     a doubly-linked chain here, newest inserted at the head.
 *   [0x900,0xA00): 256 x 1-byte bucket-head table, indexed directly by
 *     priority value (0-255): the self-index of that priority's chain
 *     head (0xFF = no records at this priority).
 *   [0xA00,0xE00): 256 x 4-byte "priority values in use" ascending
 *     doubly-linked list, indexed directly by priority value: u16 next
 *     (offset 0, 0xFFFF = none), u16 prev (offset 2, 0xFFFF = none).
 *     `lbl_8029C66C` is this list's head (the smallest in-use priority
 *     value, 0xFFFF if none).
 *   [0xE00,0xF00): 64 x 4-byte "active records" list (same node layout as
 *     [0x800,0x900), NOT priority-keyed) - `lbl_8029C671`/`lbl_8029C670`
 *     are this list's head/tail self-indices; new records are appended at
 *     the tail (see game/SlotPriorityListCluster_80112898.c).
 */
extern u8 lbl_8028AEB0[0xF00];
extern u16 lbl_8029C66C;

/**
 * @note Address: 0x801121EC
 * @note Size: 0x24C
 * @note Match: 37% (fuzzy)
 *
 * Assigns `ctx` (a slot record) a new priority bucket, `arg1`. If `ctx`'s
 * own bucket-chain entry (in the `lbl_8028AEB0`+0x800 table, keyed by its
 * own self-index) is already linked (unk2==1) and its current priority
 * (`ctx->unk10C`) already equals `arg1`, this is a no-op. Otherwise, if
 * already linked, it's first unlinked from its OLD priority's bucket
 * chain (and, if it was that bucket's sole entry, the old priority value
 * itself is removed from the ascending `lbl_8028AEB0`+0xA00
 * priorities-in-use list). Either way, `ctx` is then inserted at the
 * HEAD of `arg1`'s own bucket chain (creating a fresh chain, and
 * inserting `arg1` into the sorted priorities-in-use list in the correct
 * position, if this is the first record at that priority), `ctx->unk10C`
 * is updated to `arg1`, and `MaybeSetSlotRecordField0x1C` is called to
 * mirror the new priority (and the high 15 bits of `ctx->unk110`) into
 * `ctx`'s own packed +0x1C-equivalent field - the same
 * "((field110>>0xF)&~0xFF000000)|(priorityByte<<0x18)" idiom already
 * established at 4 other call sites in game/fn_801101C0.c.
 *
 * NonMatching, first pass - every field offset/table region confirmed via
 * direct disasm cross-check against this exact buffer's other 5 real
 * users (MaybeFindOrReclaimSlotRecordSlot/MaybeDetachSlotRecord/MaybeInitSlotPriorityTracking/MaybeReclaimSlotRecordByIndex/MaybeTeardownSlotRecord, all
 * landed in this same pass); no permuter/codegen-tuning pass attempted
 * yet given the function's size.
 */
void MaybeAssignSlotRecordPriorityBucket(void *ctx, u8 arg1) {
    u32 selfIdx = M2C_FIELD(ctx, u32 *, 0xF4);
    u8 selfByte = (u8) selfIdx;
    void *entry = &lbl_8028AEB0[0x800 + ((selfIdx * 4) & 0x3FC)];
    u8 oldHead;

    if (M2C_FIELD(entry, u16 *, 2) == 1) {
        u8 oldPriority = M2C_FIELD(ctx, u8 *, 0x10C);

        if (oldPriority == arg1) {
            return;
        }

        {
            u8 prevIdx = M2C_FIELD(entry, u8 *, 0);
            u8 nextIdx;

            if (prevIdx != 0xFF) {
                M2C_FIELD(&lbl_8028AEB0[0x800 + ((prevIdx * 4) & 0x3FC)], u8 *, 1) = M2C_FIELD(entry, u8 *, 1);
            } else {
                lbl_8028AEB0[0x900 + oldPriority] = M2C_FIELD(entry, u8 *, 1);
            }

            nextIdx = M2C_FIELD(entry, u8 *, 1);
            if (nextIdx != 0xFF) {
                M2C_FIELD(&lbl_8028AEB0[0x800 + ((nextIdx * 4) & 0x3FC)], u8 *, 0) = M2C_FIELD(entry, u8 *, 0);
            } else if (prevIdx == 0xFF) {
                void *prio = &lbl_8028AEB0[0xA00 + (oldPriority * 4)];
                u16 prioNext = M2C_FIELD(prio, u16 *, 0);
                u16 prioPrev;

                if (prioNext != 0xFFFF) {
                    M2C_FIELD(&lbl_8028AEB0[0xA00 + ((prioNext * 4) & 0x3FFFC)], u16 *, 2) = M2C_FIELD(prio, u16 *, 2);
                } else {
                    lbl_8029C66C = M2C_FIELD(prio, u16 *, 2);
                }

                prioPrev = M2C_FIELD(prio, u16 *, 2);
                if (prioPrev != 0xFFFF) {
                    M2C_FIELD(&lbl_8028AEB0[0xA00 + ((prioPrev * 4) & 0x3FFFC)], u16 *, 0) = prioNext;
                }
            }

            M2C_FIELD(entry, u16 *, 2) = 0;
        }
    }

    M2C_FIELD(entry, u16 *, 2) = 1;
    oldHead = lbl_8028AEB0[0x900 + arg1];
    M2C_FIELD(entry, u8 *, 0) = 0xFF;
    M2C_FIELD(entry, u8 *, 1) = oldHead;

    if (oldHead != 0xFF) {
        M2C_FIELD(&lbl_8028AEB0[0x800 + ((oldHead * 4) & 0x3FC)], u8 *, 0) = selfByte;
    } else if (lbl_8029C66C == 0xFFFF) {
        lbl_8029C66C = arg1;
        M2C_FIELD(&lbl_8028AEB0[0xA00 + (arg1 * 4)], u16 *, 0) = 0xFFFF;
        M2C_FIELD(&lbl_8028AEB0[0xA00 + (arg1 * 4)], u16 *, 2) = 0xFFFF;
    } else if ((s32) arg1 < (s32) lbl_8029C66C) {
        u16 oldHeadVal = lbl_8029C66C;

        M2C_FIELD(&lbl_8028AEB0[0xA00 + (arg1 * 4)], u16 *, 0) = oldHeadVal;
        M2C_FIELD(&lbl_8028AEB0[0xA00 + (arg1 * 4)], u16 *, 2) = 0xFFFF;
        M2C_FIELD(&lbl_8028AEB0[0xA00 + (oldHeadVal * 4)], u16 *, 2) = arg1;
        lbl_8029C66C = arg1;
    } else {
        u16 cur = lbl_8029C66C;
        u16 prev = cur;

        while (cur != 0xFFFF && (s32) cur <= (s32) arg1) {
            prev = cur;
            cur = M2C_FIELD(&lbl_8028AEB0[0xA00 + ((cur * 4) & 0x3FFFC)], u16 *, 0);
        }

        M2C_FIELD(&lbl_8028AEB0[0xA00 + ((prev * 4) & 0x3FFFC)], u16 *, 0) = arg1;
        M2C_FIELD(&lbl_8028AEB0[0xA00 + (arg1 * 4)], u16 *, 2) = prev;
        M2C_FIELD(&lbl_8028AEB0[0xA00 + (arg1 * 4)], u16 *, 0) = cur;
        if (cur != 0xFFFF) {
            M2C_FIELD(&lbl_8028AEB0[0xA00 + ((cur * 4) & 0x3FFFC)], u16 *, 2) = arg1;
        }
    }

    lbl_8028AEB0[0x900 + arg1] = selfByte;
    M2C_FIELD(ctx, u8 *, 0x10C) = arg1;
    MaybeSetSlotRecordField0x1C(
        (s32) selfByte,
        (((u32) M2C_FIELD(ctx, s32 *, 0x110) >> 0xF) & ~0xFF000000) | (arg1 << 0x18));
}
