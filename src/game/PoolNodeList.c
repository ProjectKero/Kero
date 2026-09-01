#include <dolphin/types.h>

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
