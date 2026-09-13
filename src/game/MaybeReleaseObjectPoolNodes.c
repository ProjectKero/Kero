#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/MaybeReleaseObjectPoolNodes.h"
#include "game/MaybeReleasePoolNodeChain.h"
#include "game/GameHeap.h"
#include "game/MaybeInitObjectPoolNodes.h"
#include "game/fn_8006E440.h"

extern ActorManager *g_actorManager;

/**
 * @note Address: 0x800A145C
 * @note Size: 0x78
 * @note Match: 100%
 *
 * If `node`'s own +0x3C0 field (a pool node chain head) is non-NULL,
 * releases the whole chain via MaybeReleasePoolNodeChain(g_actorManager's
 * own +0x48 field, ...) and clears it. `node`'s own +0x3C4/+0x3C8
 * fields, if non-NULL, are each freed directly via GameHeapFree and
 * cleared. `actorManager` is a genuine dead argument - the real chain
 * owner is loaded fresh from the g_actorManager global instead.
 */
void MaybeReleaseObjectPoolNodes(s32 actorManager, void *node) {
    u8 *n = (u8 *) node;

    if (*(void **) (n + 0x3C0) != NULL) {
        MaybeReleasePoolNodeChain((s32) g_actorManager->actorPool, *(void **) (n + 0x3C0));
        *(void **) (n + 0x3C0) = NULL;
    }
    if (*(void **) (n + 0x3C4) != NULL) {
        GameHeapFree(*(void **) (n + 0x3C4));
        *(void **) (n + 0x3C4) = NULL;
    }
    if (*(void **) (n + 0x3C8) != NULL) {
        GameHeapFree(*(void **) (n + 0x3C8));
        *(void **) (n + 0x3C8) = NULL;
    }
}

/**
 * @note Address: 0x800A14D4
 * @note Size: 0x38
 * @note Match: 100%
 *
 * Zeroes `node`'s own +0x3C4/+0x3C8 fields, then forwards to
 * fn_8006E440(node, count) and always returns 1. `actorManager` is a
 * genuine dead argument.
 */
s32 MaybeInitObjectPoolNodes(s32 actorManager, void *node, s32 count) {

    *(u32 *) ((u8 *) node + 0x3C4) = 0;
    *(u32 *) ((u8 *) node + 0x3C8) = 0;
    fn_8006E440(node, count);
    return 1;
}
