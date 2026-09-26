#include <dolphin/types.h>
#include "game/Scene.h"
#include "game/PoolNodeList.h"

/**
 * @note Address: 0x8002F4A4
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Sole caller is OpForwardActorInitValue37, one of the per-actor-type
 * dispatch table's forwarding wrappers.
 */
void ReleasePoolNodeFromScene(s32 arg0) {
    MaybeReleasePoolNode((s32) g_scene->actorPool, (void *) arg0, g_scene);
}
