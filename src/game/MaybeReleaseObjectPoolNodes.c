#include <dolphin/types.h>
#include "game/MaybeReleaseObjectPoolNodes.h"
#include "game/MaybeReleasePoolNodeChain.h"
#include "game/GameHeap.h"
#include "game/MaybeInitObjectPoolNodes.h"
#include "game/fn_8006E440.h"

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

/**
 * @note Address: 0x800A14D4
 * @note Size: 0x38
 *
 * Was a completely unclaimed 0x38-byte gap, found while chasing
 * game/ShopState.c's own MaybeInitShopState callees. Zeroes `node`'s own
 * +0x3C4/+0x3C8 fields (a pair of pointer-sized slots - same offsets
 * MaybeReleaseObjectPoolNodes above frees via GameHeapFree), then
 * forwards to the still-unclaimed `fn_8006E440(node, count)` and
 * always returns 1. `actorManager` is a genuine dead argument (see
 * MaybeReleaseObjectPoolNodes's own header). Real per-field meaning of
 * node+0x3C4/+0x3C8 and fn_8006E440's own body are unconfirmed - out
 * of scope this pass. Address-contiguous with
 * MaybeReleaseObjectPoolNodes above, fused into this file.
 *
 * TRUE 100% (raw_bytes_match-confirmed via tools/elfutil.py rawdiff against
 * the retail obj split; configure.py already declared this Matching -
 * this header's own "NonMatching, not yet chased" wording was stale).
 */
s32 MaybeInitObjectPoolNodes(s32 actorManager, void *node, s32 count) {

    *(u32 *) ((u8 *) node + 0x3C4) = 0;
    *(u32 *) ((u8 *) node + 0x3C8) = 0;
    fn_8006E440(node, count);
    return 1;
}
