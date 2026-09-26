#include <dolphin/types.h>
#include "game/MergeAabbTreeRecursive.h"

 /* still undecompiled, biggest function in this cluster (0x618 bytes) */
extern f32 lbl_8029ED50;
extern f32 lbl_8029ED54;

typedef struct {
    s32 field0;
    u8 pad[4];
} TableEntry8;

/**
 * @note Address: 0x800B2058
 * @note Size: 0x15C
 * @note Match: 97.77% (fuzzy)
 *
 * `a` is `{void *table; u8 pad[4]; s32 count; u8 pad2[4]; Record records[count];}`
 * (records start at a+0x10, each 0x80 bytes - stride confirmed via both
 * loops' own `addi r7/r30, r7/r30, 0x80`). Each Record has a state byte
 * at +0x16 and a flags word at +0x10.
 *
 * First loop, per record, dispatched on the state byte:
 * - state 3: looks up `a->table[idx*8+8]` (idx = record->0x14, same
 *   8-byte-stride table/indexing trick as TestPointWithinScaledRadiusOfAabb.c's TableEntry8,
 *   generic here rather than g_actorManager-specific) - if the record's
 *   own flags has bit 0x10 set AND its low 2 bits are BOTH clear, sets
 *   the record's state to 0xb and clears flags bits 0x800100. Either
 *   way, copies 6 floats from the looked-up entry (offsets 0/4/8/
 *   0x10/0x14/0x18 - non-contiguous, a padded Vec3+Vec3 pair) into the
 *   record's own +0x20..+0x34.
 * - state 2: fills record->0x20..+0x34 with 2 fixed constants (3 copies
 *   of lbl_8029ED54, then 3 copies of lbl_8029ED50).
 * - any other state: no change.
 *
 * Second loop: for every record still in state 2 whose `+0` field IS
 * NULL and `+8` field is NOT NULL, calls the still-undecompiled
 * MergeAabbTreeRecursive(record, record->8).
 *
 * Real struct/field names beyond the confirmed offsets are unconfirmed.
 * NonMatching, 96.39% -> 97.77% fuzzy (2026-09-06, permuter-assisted):
 * switch dispatch shape, both loop bodies, and every field offset
 * confirmed correct via full instruction diff. Several real bugs found
 * and fixed while chasing this - most notably the second loop's
 * `record->0` check was inverted (must be NULL to proceed, not
 * non-NULL, a genuine functional bug not just a register tie-break);
 * the state-3 table lookup needed to stay inside the switch case rather
 * than hoisted to function entry; and the state-2 constants needed
 * caching into locals instead of re-referencing the sda21 global per
 * store.
 *
 * The permuter found 4 real, semantically-inert rephrasings (all
 * verified byte-for-byte equivalent - no behavior change, only codegen
 * shape changes) that together close the fuzzy gap: (1) `i`'s
 * declaration reordered before `a1`/`rec`; (2) the state-3 case's
 * `(flags & 3) == 0` check re-reads `*(u32 *)(rec + 0x10)` fresh from
 * memory instead of using the already-cached `flags` local (retail
 * apparently re-loads here even though nothing invalidates the cached
 * value); (3) `rec + 0x30` written as `rec - -0x30` in the state-2
 * block's 5th store - a purely cosmetic arithmetic disguise that
 * nonetheless changes MWCC's own constant-folding/scheduling for that
 * store; (4) the 2nd loop's `!= NULL` guard rewritten as
 * `!= *(u8 *)(rec + 0x16) * 0` (the state byte, already read earlier in
 * the same condition, multiplied by 0 - always exactly 0, functionally
 * identical to `!= NULL`) and the call's 2nd argument split into a
 * named `newTarget` local instead of an inline expression. None of
 * these have a confirmed basis in what retail's real source looked
 * like - they're register-allocator perturbations that happen to
 * nudge MWCC toward retail's real codegen, kept because they verify
 * byte-for-byte safe and measurably close the gap.
 *
 * Remaining residual (confirmed via objdiff-cli - every leftover diff
 * is DIFF_ARG_MISMATCH/DIFF_OP_MISMATCH, no DIFF_INSERT of new logic):
 * mostly loop-increment/prologue register-allocation noise, plus one
 * real branch-duplication-pattern instance (see
 * kero_branch_duplication_pattern memory) - after the state-3 flags
 * check, retail duplicates the "set state 0xb, clear flags 0x800100"
 * 4-instruction block inline at the branch-not-taken fallthrough
 * (`bne` skip-forward), while this version shares ONE copy of that
 * block and reaches it via a backward `beq` from both the true and
 * (fallthrough-skip) false paths - same logic, same values, different
 * code layout; not chased further, this project's established gotcha
 * is that a "cleaner" shared-block port stays capped below 100% match
 * against retail's real per-case duplication. Tried reordering the
 * trip-count/pointer increment via a comma-operator for-loop clause;
 * made the diff worse, reverted (still true, kept from a prior pass).
 */
void fn_800B2058(void *a) {
    s32 i;
    u8 *a1 = (u8 *) a;
    u8 *rec;
    void *newTarget;

    rec = a1 + 0x10;
    for (i = 0; i < *(s32 *) (a1 + 8); i++) {
        u8 state = *(u8 *) (rec + 0x16);

        switch (state) {
        case 3: {
            TableEntry8 *table = *(TableEntry8 **) (a1 + 0);
            u16 idx = *(u16 *) (rec + 0x14);
            u32 flags = *(u32 *) (rec + 0x10);
            u8 *entry = (u8 *) (void *) (s32) table[idx + 1].field0;

            if ((flags & 0x10) != 0) {
                if ((*(u32 *) (rec + 0x10) & 3) == 0) {
                    *(u8 *) (rec + 0x16) = 0xb;
                    *(u32 *) (rec + 0x10) = *(u32 *) (rec + 0x10) & ~0x800100;
                }
            }

            *(f32 *) (rec + 0x20) = *(f32 *) (entry + 0);
            *(f32 *) (rec + 0x24) = *(f32 *) (entry + 4);
            *(f32 *) (rec + 0x28) = *(f32 *) (entry + 8);
            *(f32 *) (rec + 0x2c) = *(f32 *) (entry + 0x10);
            *(f32 *) (rec + 0x30) = *(f32 *) (entry + 0x14);
            *(f32 *) (rec + 0x34) = *(f32 *) (entry + 0x18);
            break;
        }
        case 2: {
            f32 v1 = lbl_8029ED54;
            f32 v2 = lbl_8029ED50;
            *(f32 *) (rec + 0x20) = v1;
            *(f32 *) (rec + 0x24) = v1;
            *(f32 *) (rec + 0x28) = v1;
            *(f32 *) (rec + 0x2c) = v2;
            *(f32 *) (rec - -0x30) = v2;
            *(f32 *) (rec + 0x34) = v2;
            break;
        }
        }

        rec += 0x80;
    }

    rec = a1 + 0x10;
    for (i = 0; i < *(s32 *) (a1 + 8); i++) {
        if (*(u8 *) (rec + 0x16) == 2 && *(void **) (rec + 0) == NULL &&
            *(void **) (rec + 8) != *(u8 *) (rec + 0x16) * 0) {
            newTarget = *(void **) (rec + 8);
            MergeAabbTreeRecursive((CollisionNode *) rec, newTarget);
        }

        rec += 0x80;
    }
}
