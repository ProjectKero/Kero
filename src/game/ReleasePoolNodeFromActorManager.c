#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/PoolNodeList.h"

/**
 * @note Address: 0x8002F4A4
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Sole caller is OpForwardActorInitValue37, one of the per-actor-type
 * dispatch table's forwarding wrappers.
 */
void ReleasePoolNodeFromActorManager(s32 arg0) {
    MaybeReleasePoolNode((s32) g_actorManager->actorPool, (void *) arg0, g_actorManager);
}
