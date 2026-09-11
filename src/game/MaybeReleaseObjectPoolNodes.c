#include <dolphin/types.h>
#include "game/MaybeReleaseObjectPoolNodes.h"
#include "game/MaybeReleasePoolNodeChain.h"
#include "game/GameHeap.h"

extern void *g_actorManager;

/**
 * @note Address: 0x800A145C
 * @note Size: 0x78
 *
 * Release counterpart of the immediately-address-adjacent
 * game/MaybeInitObjectPoolNodes.c (which zeroes these same 2 of these 3
 * fields at init time). If `node`'s own +0x3C0 field (a pool node chain
 * head) is non-NULL, releases the whole chain via
 * MaybeReleasePoolNodeChain(g_actorManager's own +0x48 field, ...) - the
 * same "actorManager" argument every other MaybeReleasePoolNode(Chain)
 * caller in this project passes, re-derived from the global rather than
 * from this function's own (unread) `actorManager` parameter - then
 * clears the field. `node`'s own +0x3C4/+0x3C8 fields, if non-NULL, are
 * each freed directly via GameHeapFree and cleared (the "GameHeapFree(ptr);
 * ptr = 0;" idiom, see include/game/GameHeap.h). `actorManager` is a
 * genuine dead argument (loaded fresh from the g_actorManager global
 * instead), matching MaybeInitObjectPoolNodes's own confirmed-dead first
 * parameter.
 *
 * TRUE 100% (raw_bytes_match-confirmed IDENTICAL, first cut - no register/
 * scheduling gap needed chasing).
 */
void MaybeReleaseObjectPoolNodes(s32 actorManager, void *node) {
    u8 *n = (u8 *) node;

    if (*(void **) (n + 0x3C0) != NULL) {
        MaybeReleasePoolNodeChain(*(s32 *) ((u8 *) g_actorManager + 0x48), *(void **) (n + 0x3C0));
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
