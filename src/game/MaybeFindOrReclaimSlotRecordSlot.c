#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/MaybeFindOrReclaimSlotRecordSlot.h"

/* See game/MaybeAssignSlotRecordPriorityBucket.c's own doc comment for the full discovered layout
 * of the shared `lbl_8028AEB0` buffer's 5 sub-regions (freelist / per-
 * record priority-chain nodes / bucket-head table / priorities-in-use
 * list / active-records list) that this function (and its siblings) walk
 * via raw offsets below. */
extern u8 lbl_8028AEB0[0xF00];
extern u8 lbl_8027DBB0[0x214];
extern void *lbl_8029C5D8; /* 0x404-byte-stride slot-record array base */
extern u16 lbl_8029C66C;   /* priorities-in-use list head (0xFFFF = empty) */
extern u8 lbl_8029C66E;    /* count of currently-active "kind 0" records */
extern u8 lbl_8029C66F;    /* count of currently-active "kind 1" records */
extern u8 lbl_8029C670;    /* active-records list tail self-index */
extern u8 lbl_8029C671;    /* active-records list head self-index */
extern u8 lbl_8029C5E0;    /* global "allocation disabled" flag */

/**
 * @note Address: 0x80112438
 * @note Size: 0x460
 * @note Match: 65% (fuzzy)
 *
 * Finds (or reclaims) a slot-record index for a new record of event type
 * `arg2`, priority `arg0`, "kind" `arg3` (0 or 1, selects between the
 * `lbl_8029C66E`/`lbl_8029C66F` resource-count buckets and their own
 * `lbl_8027DBB0`+0x211/+0x212 per-kind limits), subject to a minimum
 * "how many existing records of this exact event type are already active
 * at priority <= arg0" count of `arg1`.
 *
 * Returns -1 immediately if global allocation is disabled
 * (`lbl_8029C5E0`). Otherwise: if the requested kind's resource count is
 * already at its limit (`lbl_8029C66E`/`F` >= the corresponding
 * `lbl_8027DBB0` limit byte, and the limit is actually enabled - the
 * limit byte is less than the total record count), and `arg0` doesn't
 * already meet that kind's own priority-bypass threshold
 * (`lbl_8027DBB0`+0x211/+0x212), skip the "count existing records of this
 * type" scan entirely and fall through to reclaiming any record (the
 * "fallback" search below). Otherwise, walk the priorities-in-use list
 * (ascending, capped to priorities <= arg0) counting every ACTIVE record
 * (`unk11C`==0, right kind or kind-limit not yet in effect, not already
 * excluded via `unk118`/`unk114`) matching `arg2`'s event type, tracking
 * the lowest-`unk110`-value ("timestamp") match as the reclaim candidate;
 * if that count (regardless of the exclusion filters) reaches `arg1`
 * without ever finding a reclaim candidate, continue counting (ignoring
 * priority) until either `arg1` is met (allocate fresh, below) or the
 * whole list is exhausted (fall through to the fallback search).
 *
 * The "fallback" search (used when the kind limit was already hit, or
 * when the per-type count never reached `arg1`): if the active-records
 * list's head (`lbl_8029C671`) is valid AND the kind limit wasn't in
 * effect, reclaim it directly (LRU-style, the oldest inserted). Otherwise
 * walk the priorities-in-use list once more (still capped to <= arg0,
 * same exclusion filters, but WITHOUT the event-type match requirement
 * this time) for the lowest-timestamp candidate; if none is found, or the
 * candidate's own priority (`unk10C`) is greater than `arg0`, fail (-1).
 *
 * Once a candidate index is chosen: if it's currently linked into the
 * active-records list ([0xE00,0xF00) table), unlink it from there
 * (updating `lbl_8029C671`/`lbl_8029C670` as needed) - this was a
 * previously-freed, reusable record. Otherwise (a genuinely fresh
 * record), decrement whichever kind counter (`lbl_8029C66E`/`F`)
 * `unk11D` says it belonged to. Either way, increment the counter for
 * the NEWLY requested kind (`arg3`), then return the chosen index.
 *
 * NonMatching, first pass - contains no `bl` calls (verified via ground-
 * truth disasm), so every field offset/table region above is directly
 * cross-checked against this exact buffer's other 5 users; no permuter/
 * codegen-tuning pass attempted yet given the function's size.
 */
s32 MaybeFindOrReclaimSlotRecordSlot(u8 arg0, s32 arg1, s16 arg2, s32 arg3) {
    u32 kindLimited;
    s32 matchCount;
    s32 best;

    if (lbl_8029C5E0 != 0) {
        return -1;
    }

    if ((u8) arg3 != 0) {
        kindLimited = ((lbl_8029C66F >= lbl_8027DBB0[0x212]) && (lbl_8027DBB0[0x210] > lbl_8027DBB0[0x212])) ? 1U : 0U;
        if (lbl_8027DBB0[0x212] > (u8) arg1) {
            goto scanExisting;
        }
    } else {
        kindLimited = ((lbl_8029C66E >= lbl_8027DBB0[0x211]) && (lbl_8027DBB0[0x210] > lbl_8027DBB0[0x211])) ? 1U : 0U;
        if (lbl_8027DBB0[0x211] > (u8) arg1) {
            goto scanExisting;
        }
    }
    goto fallback;

scanExisting: {
    u16 prio = lbl_8029C66C;

    matchCount = 0;
    best = -1;

    while (prio != 0xFFFF && (s32) arg0 >= (s32) prio && best == -1) {
        u8 idx = lbl_8028AEB0[0x900 + prio];

        while (idx != 0xFF) {
            void *rec = (u8 *) lbl_8029C5D8 + (idx * 0x404);

            if ((u16) arg2 == M2C_FIELD(rec, u16 *, 0x100)) {
                matchCount++;
                if ((M2C_FIELD(rec, u8 *, 0x11C) == 0) &&
                    ((kindLimited == 0U) || ((u8) arg3 == M2C_FIELD(rec, u8 *, 0x11D))) &&
                    ((((M2C_FIELD(rec, s32 *, 0x118) & 2) ^ 0) | ((M2C_FIELD(rec, s32 *, 0x114) & 0) ^ 0)) == 0)) {
                    if (best != -1) {
                        if (M2C_FIELD(rec, u32 *, 0x110) < M2C_FIELD((u8 *) lbl_8029C5D8 + (best * 0x404), u32 *, 0x110)) {
                            best = (s32) idx;
                        }
                    } else {
                        best = (s32) idx;
                    }
                }
            }
            idx = M2C_FIELD(&lbl_8028AEB0[0x800 + (idx * 4)], u8 *, 1);
        }
        prio = M2C_FIELD(&lbl_8028AEB0[0xA00 + (prio * 4)], u16 *, 0);
    }

    if (matchCount < (s32) (u8) arg1) {
        while (prio != 0xFFFF && matchCount < (s32) (u8) arg1) {
            u8 idx = lbl_8028AEB0[0x900 + prio];

            while (idx != 0xFF) {
                if ((u16) arg2 == M2C_FIELD((u8 *) lbl_8029C5D8 + (idx * 0x404), u16 *, 0x100)) {
                    matchCount++;
                }
                idx = M2C_FIELD(&lbl_8028AEB0[0x800 + (idx * 4)], u8 *, 1);
            }
            prio = M2C_FIELD(&lbl_8028AEB0[0xA00 + (prio * 4)], u16 *, 0);
        }
        if (matchCount < (s32) (u8) arg1) {
            goto fallback;
        }
        goto found;
    }
    goto found;
}

fallback:
    if ((lbl_8029C671 != 0xFF) && (kindLimited == 0U)) {
        best = (s32) lbl_8029C671;
        goto found;
    }
    {
        u16 prio = lbl_8029C66C;

        if ((s32) arg0 < (s32) prio) {
            return -1;
        }
        best = -1;

        while (prio != 0xFFFF && (s32) arg0 >= (s32) prio && best == -1) {
            u8 idx = lbl_8028AEB0[0x900 + prio];

            while (idx != 0xFF) {
                void *rec = (u8 *) lbl_8029C5D8 + (idx * 0x404);

                if ((M2C_FIELD(rec, u8 *, 0x11C) == 0) &&
                    ((kindLimited == 0U) || ((u8) arg3 == M2C_FIELD(rec, u8 *, 0x11D))) &&
                    ((((M2C_FIELD(rec, s32 *, 0x118) & 2) ^ 0) | ((M2C_FIELD(rec, s32 *, 0x114) & 0) ^ 0)) == 0)) {
                    if (best != -1) {
                        if (M2C_FIELD((u8 *) lbl_8029C5D8 + (best * 0x404), u32 *, 0x110) > M2C_FIELD(rec, u32 *, 0x110)) {
                            best = (s32) idx;
                        }
                    } else {
                        best = (s32) idx;
                    }
                }
                idx = M2C_FIELD(&lbl_8028AEB0[0x800 + (idx * 4)], u8 *, 1);
            }
            prio = M2C_FIELD(&lbl_8028AEB0[0xA00 + (prio * 4)], u16 *, 0);
        }

        if (best == -1) {
            return -1;
        }
        if (M2C_FIELD((u8 *) lbl_8029C5D8 + (best * 0x404), u8 *, 0x10C) > arg0) {
            return -1;
        }
    }

found:
    if (best == -1) {
        return -1;
    }
    {
        void *entry = &lbl_8028AEB0[0xE00 + (best * 4)];

        if (M2C_FIELD(entry, u16 *, 2) == 1) {
            u8 prevIdx = M2C_FIELD(entry, u8 *, 0);
            u8 nextIdx;

            if (prevIdx != 0xFF) {
                M2C_FIELD(&lbl_8028AEB0[0xE00 + (prevIdx * 4)], u8 *, 1) = M2C_FIELD(entry, u8 *, 1);
            } else {
                lbl_8029C671 = M2C_FIELD(entry, u8 *, 1);
            }

            nextIdx = M2C_FIELD(entry, u8 *, 1);
            if (nextIdx != 0xFF) {
                M2C_FIELD(&lbl_8028AEB0[0xE00 + (nextIdx * 4)], u8 *, 0) = prevIdx;
            }
            if (best == (s32) lbl_8029C670) {
                lbl_8029C670 = prevIdx;
            }
            M2C_FIELD(entry, u16 *, 2) = 0;
        } else if (M2C_FIELD((u8 *) lbl_8029C5D8 + (best * 0x404), u8 *, 0x11D) != 0) {
            lbl_8029C66F -= 1;
        } else {
            lbl_8029C66E -= 1;
        }

        if ((u8) arg3 != 0) {
            lbl_8029C66F += 1;
        } else {
            lbl_8029C66E += 1;
        }
        return best;
    }
}
