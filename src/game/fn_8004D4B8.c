#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/PoolNodeList.h"


/**
 * @note Address: 0x8004D4B8
 * @note Size: 0x78
 * @note Match: 99.67% (fuzzy)
 *
 * Same node-release idiom as game/FinishHitReaction.c's
 * MaybeFinishHitReaction (real r4 at the `bl` still holds the earlier
 * `sub->0x40` load used for the `!= 0` check - that field value itself
 * IS MaybeReleasePoolNode's 2nd argument, not a separate 1-arg call):
 * if ctx->0x74's +0x40 pool-node handle is set, releases it via
 * MaybeReleasePoolNode(g_actorManager->0x48, node) and clears it. Then
 * unconditionally copies sub's own +0x30/+0x34 field pair (adjacent, and
 * genuinely copied together as a single 8-byte struct - retail loads
 * both before storing either) into ctx's own +0x38/+0x3c fields, copies
 * sub's own +0x38 field into ctx's own +0x40, and zeroes sub's own
 * +0x23/+0x26 bytes. 2 bl callers found (0x8001fa24, 0x800225b0),
 * neither independently landed yet - real name/purpose (a HitReaction-
 * cluster sibling given the shared node-release shape and nearby
 * address, but with a reset-to-zero rather than FinishHitReaction's
 * mark-as-2 ending) not confirmed.
 *
 * NonMatching, 2/30 insns (raw_bytes_match): same confirmed
 * `g_actorManager->actorPool`-into-r3-vs-r5 call-argument register
 * tiebreak as game/FinishHitReaction.c's MaybeFinishHitReaction (see
 * that file's own doc comment) - not reachable via source reordering.
 */
typedef struct { u32 a; u32 b; } U32Pair;

void fn_8004D4B8(void *ctx) {
    void *sub = *(void **) ((u8 *) ctx + 0x74);
    void *node = *(void **) ((u8 *) sub + 0x40);

    if (node != NULL) {
        MaybeReleasePoolNode((s32) g_actorManager->actorPool, node, g_actorManager);
        *(u32 *) ((u8 *) sub + 0x40) = 0;
    }
    *(U32Pair *) ((u8 *) ctx + 0x38) = *(U32Pair *) ((u8 *) sub + 0x30);
    *(u32 *) ((u8 *) ctx + 0x40) = *(u32 *) ((u8 *) sub + 0x38);
    *(u8 *) ((u8 *) sub + 0x23) = 0;
    *(u8 *) ((u8 *) sub + 0x26) = 0;
}
