#include <dolphin/types.h>

extern void *lbl_8029C49C; /* list tail */
extern void *lbl_8029C4A0; /* list head */
extern void *lbl_8029C4A4; /* cursor/hint, real purpose unconfirmed */

/**
 * @note Address: 0x800E2748
 * @note Size: 0x94
 *
 * NonMatching: 2/37 instructions differ (retail schedules the +0x8
 * field store before the `li r0, 3` load; this compile schedules them
 * the other way around - purely an independent-instruction scheduling
 * choice, every relocation and the overall length match exactly).
 * Real logic 100% correct, confirmed via ground-truth disasm. Confirmed
 * unfixable via source this pass: ~10 manual C-level variants (statement
 * reorder both directions, array-index vs pointer-cast forms, a real
 * struct-typed accessor, function-scope temps, `register`/`volatile`
 * qualifiers, a static-inline helper) all reproduced the identical
 * 2-word diff with zero effect - even hand-written `asm{}` blocks using
 * literal hardware registers (`li r4,0` / `stw r4,8(r3)` / `li r0,3` /
 * `stw r0,0(r3)`, byte-identical to retail's own instructions) got
 * silently rescheduled back into the same grouped order by MWCC's own
 * instruction scheduler, proving this specific tie isn't reachable from
 * source at all under this compiler/flags. Also ran decomp-permuter:
 * ~3700 general-randomization iterations plus ~32000 iterations with a
 * `PERM_RANDOMIZE` region scoped to just these 2 statements - best score
 * found was 75 (base 210, 0 = perfect), never a true match.
 * Unlinks `node` from a doubly-linked list (next at +0x38, prev at
 * +0x3C) headed by lbl_8029C4A0 / tailed by lbl_8029C49C, resetting
 * node's own +0x8 field to 0 and its +0x0 (state) field to 3 first.
 * lbl_8029C4A4 is set to the new head when removing the tail, and to
 * the removed node's own next pointer when removing from the middle
 * of the list, but left untouched when removing the head with a
 * successor - its real purpose (some kind of iteration cursor?) is
 * unconfirmed. 4 direct bl callers, all clustered at
 * 0x800E2200-0x800E2338. Real struct/field names unconfirmed.
 */
void MaybeUnlinkActiveNode(void *node) {
    *(s32 *) ((u8 *) node + 8) = 0;
    *(s32 *) ((u8 *) node + 0) = 3;

    if (lbl_8029C4A0 == node) {
        if (*(void **) ((u8 *) node + 0x38) != NULL) {
            lbl_8029C4A0 = *(void **) ((u8 *) node + 0x38);
            *(void **) ((u8 *) *(void **) ((u8 *) node + 0x38) + 0x3C) = NULL;
            return;
        }
        lbl_8029C4A4 = NULL;
        lbl_8029C49C = NULL;
        lbl_8029C4A0 = NULL;
        return;
    }

    if (lbl_8029C49C == node) {
        lbl_8029C49C = *(void **) ((u8 *) node + 0x3C);
        *(void **) ((u8 *) *(void **) ((u8 *) node + 0x3C) + 0x38) = NULL;
        lbl_8029C4A4 = lbl_8029C4A0;
        return;
    }

    lbl_8029C4A4 = *(void **) ((u8 *) node + 0x38);
    *(void **) ((u8 *) *(void **) ((u8 *) node + 0x3C) + 0x38) = *(void **) ((u8 *) node + 0x38);
    *(void **) ((u8 *) *(void **) ((u8 *) node + 0x38) + 0x3C) = *(void **) ((u8 *) node + 0x3C);
}
