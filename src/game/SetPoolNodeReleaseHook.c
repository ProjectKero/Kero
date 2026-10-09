#include <dolphin/types.h>
#include "game/SetPoolNodeReleaseHook.h"

PoolNodeReleaseFunc g_poolNodeReleaseHook;

/**
 * @note Address: 0x8012CB54
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 *
 * Sets the global g_poolNodeReleaseHook to `hook`. Sibling of
 * game/SetPoolNodeListHead.c (same shape, different global).
 */
void SetPoolNodeReleaseHook(PoolNodeReleaseFunc hook) {
    g_poolNodeReleaseHook = hook;
}
