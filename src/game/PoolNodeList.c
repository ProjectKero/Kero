#include "game/PoolNodeList.h"
#include "game/SetPoolNodeListHead.h"
#include "game/Actor.h"
#include <stddef.h>
#include <dolphin/types.h>
#include "game/LinkPoolNodeToChain.h"
#include "game/ShapeRecord.h"
#include "game/Scene.h"

Actor **g_actorPool;

/**
 * @note Address: 0x8012A4B4
 * @note Size: 0x44
 * @note Match: 100%
 *
 * `base` is a ShapeTable: appends shape `idx2` (entries[idx2].shape) to
 * the end of shape `idx1`'s face mesh chain (entries[idx1].faceMeshes,
 * linked through faceMesh.next), or makes it the chain if that is empty.
 * Returns the appended shape either way. The sole caller, OpFlagsToChain,
 * reads the returned shape's +0xC byte.
 */
ShapeRecord *LinkPoolNodeToChain(ShapeTable *base, s32 idx1, s32 idx2) {
    ShapeRecord *node = base->entries[idx2].shape;
    ShapeRecord *cur = base->entries[idx1].faceMeshes;

    if (cur == NULL) {
        base->entries[idx1].faceMeshes = node;
        return node;
    }

    while (cur->faceMesh.next != NULL) {
        cur = cur->faceMesh.next;
    }
    cur->faceMesh.next = node;
    return node;
}

/**
 * @note Address: 0x8012A4AC
 * @note Size: 0x8
 * @note Match: 100%
 *
 * Sets the global g_actorPool (the root actor list head, see
 * game/PoolNodeList.h) to `pool`. Sole caller is InitScene, passing
 * `g_scene+0x10`.
 */
void SetActorPool(Actor **pool) {
    g_actorPool = pool;
}

/**
 * @note Address: 0x8012A418
 * @note Size: 0x94
 * @note Match: 100%
 *
 * Intrusive-linked-list link: the append counterpart to
 * UnpoolActor below. If `owner` is non-NULL: sets `node`'s own
 * owner field (+0) to `owner` (leaving +4 untouched) and appends
 * `node` to the end of `owner`'s child list (walking +8 as the head,
 * +4 as the "next" link), or claims it as the sole child if the list
 * was empty. If `owner` is NULL: clears both of `node`'s own +0/+4
 * fields first, then either claims the empty global
 * g_actorPool slot, or - if the list already has a head - sets
 * `node`'s +0 to the OLD head pointer and appends `node` to the end
 * of the current head's own +8 child chain (new parentless nodes
 * become children of the very first parentless node, not siblings in
 * a flat list).
 */
void PoolActor(Actor *owner, Actor *node) {
    Actor *cur;

    if (owner == NULL) {
        node->next = NULL;
        node->parent = NULL;
        if (g_actorPool != NULL) {
            cur = *g_actorPool;
            if (cur == NULL) {
                *g_actorPool = node;
                return;
            }
            node->parent = cur;
            cur = g_actorPool[0]->child;
            while (cur->next != NULL) {
                cur = cur->next;
            }
            cur->next = node;
        }
        return;
    }

    node->parent = owner;
    cur = owner->child;
    if (cur != NULL) {
        while (cur->next != NULL) {
            cur = cur->next;
        }
        cur->next = node;
    } else {
        owner->child = node;
    }
}

/**
 * @note Address: 0x8012A378
 * @note Size: 0xA0
 * @note Match: 100%
 *
 * Intrusive-linked-list unlink: `node`'s own fields are +0
 * (owner/parent, NULL for a root node), +4 (next sibling). If `node`
 * has an owner, walks the owner's child list (starting at owner+8) to
 * find `node`'s predecessor and splices it out; if `node` is a root
 * (owner==NULL), walks the global g_actorPool list instead.
 * Always clears both of `node`'s own +0/+4 fields at the end.
 */
void UnpoolActor(Actor *node) {
    Actor *cur;
    Actor *owner = node->parent;

    if (owner != NULL) {
        cur = owner->child;
        if (cur == node) {
            owner->child = node->next;
        } else {
            while (cur != NULL && cur->next != node) {
                cur = cur->next;
            }
            if (cur != NULL) {
                cur->next = node->next;
            }
        }
    } else if (g_actorPool != NULL) {
        cur = *g_actorPool;
        while (cur != NULL && cur->next != node) {
            cur = cur->next;
        }
        if (cur != NULL) {
            cur->next = node->next;
        }
    }
    node->next = NULL;
    node->parent = NULL;
}
