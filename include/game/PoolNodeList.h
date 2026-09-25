#ifndef GAME_POOLNODELIST_H
#define GAME_POOLNODELIST_H

#include <dolphin/types.h>

/* real address 0x8029C860, .sbss, size 0x8 (only the first 4 bytes are
 * confirmed used - the pointer itself; the remaining 4 bytes' purpose is
 * unconfirmed - same "claimed span wider than the one confirmed field"
 * shape as game/GameHeap.h's own g_gameHeap). Genuine double indirection
 * confirmed via disasm (`lwz r4, g_poolNodeListHead@sda21` followed by a
 * SEPARATE `lwz r4, 0x0(r4)`): the global itself holds the ADDRESS of a
 * location whose contents are the real list-head pointer. That location
 * is `g_actorManager+0x10` (see game/InitActorManager.c, which sets it
 * via SetPoolNodeListHead), making this the head of the intrusive
 * owner/next-sibling/child-head list (own fields at +0/+4/+8) of
 * currently-active, ownerless ("root") Actor objects - the same Actor
 * struct game/AllocActor.c allocates and links via LinkPoolNode below,
 * and game/ReleaseActorPoolNode.c releases; confirmed by AllocActor.c's
 * own comment ("LinkPoolNode... treating initData as an optional owner
 * node") and ReleaseActorPoolNode.c's own comment ("*nodeRef is the
 * actor object itself"). */
extern void **g_poolNodeListHead;

void UnlinkPoolNode(void *node);
void LinkPoolNode(void *owner, void *node);
void MaybeReleasePoolNode(s32 unused, void *node, void *unused2);

#endif
