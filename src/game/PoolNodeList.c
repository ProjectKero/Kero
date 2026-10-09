#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/PoolNodeList.h"
#include "game/ReleasePoolNode.h"

/* Real backing storage for g_poolNodeListHead (declared in
 * game/PoolNodeList.h - see that header's own comment for the confirmed
 * address/layout/resource-identity details). A plain 4-byte pointer
 * definition is sufficient to satisfy the file's claimed 0x8-byte .sbss
 * span in splits.txt, same precedent as doom/z_zone.c's mainzone. */
void **g_poolNodeListHead;

/**
 * @note Address: 0x8012A418
 * @note Size: 0x94
 * @note Match: 100% (fuzzy)
 *
 * Intrusive-linked-list link: the append counterpart to
 * UnlinkPoolNode above. If `owner` is non-NULL: sets `node`'s own
 * owner field (+0) to `owner` (leaving +4 untouched) and appends
 * `node` to the end of `owner`'s child list (walking +8 as the head,
 * +4 as the "next" link), or claims it as the sole child if the list
 * was empty. If `owner` is NULL: clears both of `node`'s own +0/+4
 * fields first, then either claims the empty global
 * g_poolNodeListHead slot, or - if the list already has a head - sets
 * `node`'s +0 to the OLD head pointer and appends `node` to the end
 * of the current head's own +8 child chain (new parentless nodes
 * become children of the very first parentless node, not siblings in
 * a flat list).
 */
void LinkPoolNode(void *owner, void *node) {
    Actor *n = node;
    Actor *cur;

    if (owner == NULL) {
        n->next = NULL;
        n->parent = NULL;
        if (g_poolNodeListHead != NULL) {
            cur = *(Actor **) g_poolNodeListHead;
            if (cur == NULL) {
                *(Actor **) g_poolNodeListHead = n;
                return;
            }
            n->parent = cur;
            cur = ((Actor *) g_poolNodeListHead[0])->child;
            while (cur->next != NULL) {
                cur = cur->next;
            }
            cur->next = n;
        }
        return;
    }

    n->parent = owner;
    cur = ((Actor *) owner)->child;
    if (cur != NULL) {
        while (cur->next != NULL) {
            cur = cur->next;
        }
        cur->next = n;
    } else {
        ((Actor *) owner)->child = n;
    }
}

/**
 * @note Address: 0x8012A378
 * @note Size: 0xA0
 * @note Match: 100% (fuzzy)
 *
 * Intrusive-linked-list unlink: `node`'s own fields are +0
 * (owner/parent, NULL for a root node), +4 (next sibling). If `node`
 * has an owner, walks the owner's child list (starting at owner+8) to
 * find `node`'s predecessor and splices it out; if `node` is a root
 * (owner==NULL), walks the global g_poolNodeListHead list instead.
 * Always clears both of `node`'s own +0/+4 fields at the end. The
 * predecessor-search loop must be written as a single combined
 * `while (cur != NULL && cur->next != node)` condition (not a
 * do-while or goto-based loop) to reproduce retail's real shape.
 */
void UnlinkPoolNode(void *node) {
    Actor *n = node;
    Actor *cur;
    Actor *owner = n->parent;

    if (owner != NULL) {
        cur = owner->child;
        if (cur == n) {
            owner->child = n->next;
        } else {
            while (cur != NULL && cur->next != n) {
                cur = cur->next;
            }
            if (cur != NULL) {
                cur->next = n->next;
            }
        }
    } else if (g_poolNodeListHead != NULL) {
        cur = *(Actor **) g_poolNodeListHead;
        while (cur != NULL && cur->next != n) {
            cur = cur->next;
        }
        if (cur != NULL) {
            cur->next = n->next;
        }
    }
    n->next = NULL;
    n->parent = NULL;
}
