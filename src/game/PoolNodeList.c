#include <dolphin/types.h>
#include "game/PoolNodeList.h"

/* Real size 0x8 (symbols.txt); genuine double indirection confirmed via
 * disasm (`lwz r4, g_poolNodeListHead@sda21` followed by a SEPARATE
 * `lwz r4, 0x0(r4)`) - the global itself holds the address of a location
 * whose contents are the real list-head pointer. */
extern void **g_poolNodeListHead;

/**
 * @note Address: 0x8012A378
 * @note Size: 0xA0
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_801282E4_text.s).
 * Intrusive-linked-list unlink: `node`'s own fields are +0 (owner/parent,
 * NULL for a root node), +4 (next sibling). If `node` has an owner, walks
 * the owner's child list (starting at owner+8) to find `node`'s
 * predecessor and splices it out; if `node` is a root (owner==NULL),
 * walks the global g_poolNodeListHead list instead. Always clears both of
 * `node`'s own +0/+4 fields at the end. 79.5% - retail's owner-list branch
 * has a dead/unreachable extra `b` instruction right after the "cur==node"
 * direct-splice case that doesn't correspond to any C control-flow shape
 * tried so far (plain if/else, goto-based loop, do-while loop with early
 * break) - likely a specific source idiom not yet identified; not chased
 * further given diminishing returns.
 */
void MaybeUnlinkPoolNode(void *node) {
    u8 *n = (u8 *) node;
    u8 *cur;
    u8 *next;
    u8 *owner = *(u8 **) n;

    if (owner != NULL) {
        cur = *(u8 **) (owner + 8);
        if (cur == n) {
            *(u8 **) (owner + 8) = *(u8 **) (n + 4);
        } else {
            do {
                if (cur == NULL) {
                    break;
                }
                next = *(u8 **) (cur + 4);
                if (next == n) {
                    break;
                }
                cur = next;
            } while (1);
            if (cur != NULL) {
                *(u8 **) (cur + 4) = *(u8 **) (n + 4);
            }
        }
    } else if (g_poolNodeListHead != NULL) {
        cur = *(u8 **) g_poolNodeListHead;
    loop2:
        if (cur != NULL) {
            next = *(u8 **) (cur + 4);
            if (next != n) {
                cur = next;
                goto loop2;
            }
        }
        if (cur != NULL) {
            *(u8 **) (cur + 4) = *(u8 **) (n + 4);
        }
    }
    *(u8 **) (n + 4) = NULL;
    *(u8 **) n = NULL;
}

/**
 * @note Address: 0x8012A418
 * @note Size: 0x94
 *
 * Intrusive-linked-list link: the append counterpart to
 * MaybeUnlinkPoolNode above. If `owner` is non-NULL: sets `node`'s own
 * owner field (+0) to `owner` (leaving +4 untouched) and appends `node`
 * to the END of `owner`'s child list (walking +8 as the head, +4 as
 * the "next" link), or claims it as the sole child if the list was
 * empty. If `owner` is NULL: clears both of `node`'s own +0/+4 fields
 * first, then either claims the empty global g_poolNodeListHead slot,
 * or - if the list already has a head - sets `node`'s +0 to the OLD
 * head pointer (not a real "owner" in this branch, just what retail's
 * own real instructions do) and appends `node` to the end of the
 * current head's own +8 child chain (i.e. new parentless nodes become
 * children of the very first parentless node, not siblings in a flat
 * list) - unusual but confirmed via ground-truth disasm
 * (build/GKREB2/asm/auto_01_8012A418_text.s), not a guess. Not yet
 * independently byte-diffed against retail.
 */
void LinkPoolNode(void *owner, void *node) {
    u8 *n = (u8 *) node;
    u8 *cur;

    if (owner == NULL) {
        *(u8 **) (n + 4) = NULL;
        *(u8 **) n = NULL;
        if (g_poolNodeListHead != NULL) {
            cur = *(u8 **) g_poolNodeListHead;
            if (cur == NULL) {
                *(u8 **) g_poolNodeListHead = n;
                return;
            }
            *(u8 **) n = cur;
            cur = *(u8 **) ((u8 *) g_poolNodeListHead[0] + 8);
            while (*(u8 **) (cur + 4) != NULL) {
                cur = *(u8 **) (cur + 4);
            }
            *(u8 **) (cur + 4) = n;
        }
        return;
    }

    *(u8 **) n = (u8 *) owner;
    cur = *(u8 **) ((u8 *) owner + 8);
    if (cur != NULL) {
        while (*(u8 **) (cur + 4) != NULL) {
            cur = *(u8 **) (cur + 4);
        }
        *(u8 **) (cur + 4) = n;
    } else {
        *(u8 **) ((u8 *) owner + 8) = n;
    }
}
