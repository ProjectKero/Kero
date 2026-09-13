#include <dolphin/types.h>
#include "game/fn_801087D0.h"

/* A single embedded list-membership node - `a` embeds 3 of these back to
 * back (kind 0 at +0x0, kind 1 at +0xC, kind 2 at +0x18), each tracking
 * which of 32 kind-bucketed head sets (lbl_8027E404) it's currently
 * linked into via its own `kind` byte (0xFF = not currently linked to
 * anything). */
typedef struct ListNode {
    void *next; /* +0x0 */
    void *prev; /* +0x4 */
    u8 pad8[1]; /* +0x8 - unconfirmed */
    u8 kind;    /* +0x9 - which head-set slot this node is currently linked into, 0xFF = unlinked */
    u8 pad2[2]; /* +0xA - unconfirmed */
} ListNode; /* 0xC bytes */

/* One 32-entry array element (lbl_8027E404[idx]) - 3 independent list
 * heads sharing the same bucket index, one per ListNode "kind" (0/1/2).
 * Real field order confirmed via disasm (head0 first, then head2, then
 * head1 - not sequential by kind number). */
typedef struct ListHeadSet {
    void *head0; /* +0x0 - heads the list ListNode kind 0 (a+0x0) links into */
    void *head2; /* +0x4 - heads the list ListNode kind 2 (a+0x18) links into */
    void *head1; /* +0x8 - heads the list ListNode kind 1 (a+0xC) links into */
} ListHeadSet; /* 0xC bytes */

extern ListHeadSet lbl_8027E404[32];
extern u8 lbl_8029C5A9; /* real role unconfirmed - added into `c>>8` to compute the bucket index */

/**
 * @note Address: 0x801087D0
 * @note Size: 0x150
 *
 * First-time decompile of a previously fully-unclaimed gap, via m2c +
 * ground-truth disasm cross-check. Links/relinks `a`'s own embedded
 * ListNode `kind` (0, 1, or 2) into the bucket-32 head-set indexed by
 * `((c>>8) + lbl_8029C5A9) & 0x1F`. Any other `kind` value is a real,
 * clean no-op early return (confirmed via disasm - retail genuinely has
 * 2 separate `blr`/`bgelr` instructions for `kind<0`/`kind>=3`, not a
 * shared fallthrough; an earlier reading of a raw disasm dump before
 * this file existed had mistaken this for reading an uninitialized
 * register, corrected once `elfutil.py diff_symbol` ground truth was
 * checked directly). No known real caller ever passes anything but
 * 0/1/2 - see game/InvokeListEntryKind2.c/InvokeListEntryKinds0And1.c/
 * ResetTimestampsAndInvokeListEntryKinds0And1.c.
 *
 * kind 0/1: if the node's own `kind` byte already equals the target
 * bucket's kind, no-op (already correctly linked). If unlinked
 * (kind==0xFF), skip straight to insertion. Else, detach it from
 * whatever list it's currently in first (standard doubly-linked-list
 * unlink, using its OWN old `kind` byte to find which head-set slot to
 * fix up if it was the head), then insert.
 *
 * kind 2: simpler - only inserts if fully unlinked (kind==0xFF); if
 * already linked to ANYTHING (including list 2 itself), this is a pure
 * no-op with no detach.
 *
 * Insertion is always a doubly-linked-list push-to-front: stamps the
 * node's own `kind` byte to the new bucket kind, links it in as the new
 * head, and fixes up the old head's `prev` pointer if there was one.
 *
 * NonMatching, 87.0% fuzzy match (report.json) on this first pass -
 * every real instruction/branch/field-offset matches; the whole
 * remaining diff traces back to one early register-preference tie
 * (`idx` lands in r8 here, r6 in retail) that cascades through nearly
 * every later instruction's own operand register without changing any
 * actual logic (raw_bytes_match confirms 74 differing words, almost all
 * pure register renames of an otherwise-identical instruction). Tried:
 * widening `idx` to s32, splitting its computation into 2 statements,
 * dropping the intermediate `heads`/`base` pointer locals in favor of
 * inline array indexing, and restructuring the switch into an if/else
 * chain matching retail's exact real branch order (to also try closing
 * a real, confirmed-via-disasm secondary gap: retail has 2 separate
 * `blr`/`bgelr` early returns for out-of-range `kind`, this compile
 * merges them into one shared return) - every one of these regressed
 * significantly (down to as low as 16.6%) rather than helping, so all
 * were reverted. A permuter run is the natural next step given the
 * residual's shape (a single early-tie cascade, the same class this
 * project's own permuter runs have cracked before).
 */
void fn_801087D0(void *a, s32 kind, u32 c) {
    u8 idx = ((c >> 8) + lbl_8029C5A9) & 0x1F;
    ListHeadSet *heads = &lbl_8027E404[idx];
    ListNode *entry;
    void **headSlot;

    switch (kind) {
    case 0:
        entry = (ListNode *) a;
        if (entry->kind != 0xFF) {
            if (entry->kind == idx) {
                return;
            }
            if (entry->next != NULL) {
                ((ListNode *) entry->next)->prev = entry->prev;
            }
            if (entry->prev != NULL) {
                *(void **) entry->prev = entry->next;
            } else {
                lbl_8027E404[entry->kind].head0 = entry->next;
            }
        }
        headSlot = &heads->head0;
        break;
    case 1:
        entry = (ListNode *) ((u8 *) a + 0xC);
        if (entry->kind != 0xFF) {
            if (entry->kind == idx) {
                return;
            }
            if (entry->next != NULL) {
                ((ListNode *) entry->next)->prev = entry->prev;
            }
            if (entry->prev != NULL) {
                *(void **) entry->prev = entry->next;
            } else {
                lbl_8027E404[entry->kind].head1 = entry->next;
            }
        }
        headSlot = &heads->head1;
        break;
    case 2:
        entry = (ListNode *) ((u8 *) a + 0x18);
        if (entry->kind != 0xFF) {
            return;
        }
        headSlot = &heads->head2;
        break;
    default:
        return; /* real retail early return, confirmed via disasm - kind<0 and kind>=3 each have their own real `blr`/`bgelr`, not a shared fallthrough */
    }

    entry->kind = idx;
    entry->next = *headSlot;
    if (*headSlot != NULL) {
        ((ListNode *) *headSlot)->prev = entry;
    }
    entry->prev = NULL;
    *headSlot = entry;
}
