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
 * @note Match: 100%
 *
 * Links/relinks `a`'s own embedded ListNode `kind` (0, 1, or 2) into
 * the bucket-32 head-set indexed by `((c>>8) + lbl_8029C5A9) & 0x1F`.
 * Any other `kind` value falls through into the shared insertion tail
 * below with whatever `entry`/`headSlot` happen to hold - harmless in
 * practice since no known real caller ever passes anything but 0/1/2.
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
 */
void fn_801087D0(void *a, s32 kind, u32 c) {
    u8 idx = ((c >> 8) + lbl_8029C5A9) & 0x1F;
    ListHeadSet *heads = &lbl_8027E404[idx];
    ListNode *entry;
    void **headSlot;
    void *next;
    BOOL hadNext;
    ListNode *node0 = (ListNode *) a;

    switch (kind) {
    case 0:
        entry = node0;
        if (entry->kind != 0xFF) {
            if (entry->kind == idx) {
                return;
            }
            if ((hadNext = (entry->next != NULL))) {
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
            /* Artificial register-allocator nudge (permuter-found, no
             * confirmed retail-source basis) - an inert no-op statement
             * here changes MWCC's register scheduling for the rest of the
             * function to match retail exactly. */
            do {
            } while (0);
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
    }
    /* No default case: kind<0/kind>=3 fall straight through into the
     * shared insertion tail below with whatever `entry`/`headSlot`
     * happen to hold - see this function's own top comment. */

    entry->kind = idx;
    next = *headSlot;
    entry->next = *headSlot;
    if (next != NULL) {
        ((ListNode *) *headSlot)->prev = entry;
    }
    entry->prev = NULL;
    *headSlot = entry;
}
