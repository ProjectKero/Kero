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
 * `node`'s own +0/+4 fields at the end.
 *
 * TRUE 100% via diff_symbol. The predecessor-search loop is a real
 * `while (cur != NULL && cur->next != node) cur = cur->next;` (a
 * single combined `&&` condition, no `next` temp and no explicit
 * `break`) - NOT a do-while or goto-based loop with 2 separate break
 * conditions (both tried and rejected: they produce the checks in the
 * wrong order/an extra embedded test). Writing the loop as one `while`
 * condition with short-circuit `&&` reproduces retail's real shape
 * exactly, including the dead/unreachable `b` right after the
 * "cur==node" direct-splice case - that's the classic `while(cond)
 * body` compiler idiom's loop-entry "goto test" jump, which a do-while
 * or goto-loop shape never emits.
 *
 * File itself stays NonMatching in configure.py despite both functions
 * here being individually byte-perfect: g_poolNodeListHead has no real
 * backing storage definition anywhere (just bare `extern`s here and in
 * SetPoolNodeListHead.c), so compiling this file from src instead of
 * linking retail's passthrough object leaves the symbol undefined at
 * full-link time. Needs a real 0x8-byte definition (layout of the 2nd
 * word unconfirmed) before the file can flip to Matching.
 */
void MaybeUnlinkPoolNode(void *node) {
    u8 *n = (u8 *) node;
    u8 *cur;
    u8 *owner = *(u8 **) n;

    if (owner != NULL) {
        cur = *(u8 **) (owner + 8);
        if (cur == n) {
            *(u8 **) (owner + 8) = *(u8 **) (n + 4);
        } else {
            while (cur != NULL && *(u8 **) (cur + 4) != n) {
                cur = *(u8 **) (cur + 4);
            }
            if (cur != NULL) {
                *(u8 **) (cur + 4) = *(u8 **) (n + 4);
            }
        }
    } else if (g_poolNodeListHead != NULL) {
        cur = *(u8 **) g_poolNodeListHead;
        while (cur != NULL && *(u8 **) (cur + 4) != n) {
            cur = *(u8 **) (cur + 4);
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
 * (build/GKREB2/asm/auto_01_8012A418_text.s), not a guess. TRUE 100%
 * via diff_symbol (see MaybeUnlinkPoolNode's own comment above for why
 * the file stays NonMatching in configure.py despite this).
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
