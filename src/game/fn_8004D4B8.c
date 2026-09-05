#include <dolphin/types.h>

extern void *g_actorManager;
extern void MaybeReleasePoolNode(s32 unused, void *node); /* real 2-param signature, game/ReleasePoolNode.c - no shared header exists yet, other callers each declare their own local extern (some with extra dead args) */

/**
 * @note Address: 0x8004D4B8
 * @note Size: 0x78
 *
 * Real logic confirmed via ground-truth disasm (found via a cold m2c
 * sweep). Same node-release idiom as game/FinishHitReaction.c's
 * MaybeFinishHitReaction (real r4 at the `bl` still holds the earlier
 * `sub->0x40` load used for the `!= 0` check - that field value itself
 * IS MaybeReleasePoolNode's 2nd argument, not a separate 1-arg call):
 * if ctx->0x74's +0x40 pool-node handle is set, releases it via
 * MaybeReleasePoolNode(g_actorManager->0x48, node) and clears it. Then
 * unconditionally copies sub's own +0x30/+0x34/+0x38 fields into ctx's
 * own +0x38/+0x3c/+0x40, and zeroes sub's own +0x23/+0x26 bytes. 2 bl
 * callers found (0x8001fa24, 0x800225b0), neither independently landed
 * yet - real name/purpose (a HitReaction-cluster sibling given the
 * shared node-release shape and nearby address, but with a reset-to-
 * zero rather than FinishHitReaction's mark-as-2 ending) not confirmed.
 *
 * NonMatching: 3/30 words differ, confined to the +0x30/+0x34 copy -
 * retail batches both loads (r4=+0x30, r3=+0x34) before both stores;
 * this compile loads+stores +0x30 first, then loads+stores +0x34. Tried
 * the usual "2 named locals read before either store" fix (same
 * technique that closed UpdatePadSlot's RawButtonPair gap) - made it
 * WORSE (4 diffs), reverted. Register-scheduling-only residual, not
 * chased further.
 */
void fn_8004D4B8(void *ctx) {
    void *sub = *(void **) ((u8 *) ctx + 0x74);
    void *node = *(void **) ((u8 *) sub + 0x40);

    if (node != NULL) {
        MaybeReleasePoolNode(*(s32 *) ((u8 *) g_actorManager + 0x48), node);
        *(u32 *) ((u8 *) sub + 0x40) = 0;
    }
    *(u32 *) ((u8 *) ctx + 0x38) = *(u32 *) ((u8 *) sub + 0x30);
    *(u32 *) ((u8 *) ctx + 0x3C) = *(u32 *) ((u8 *) sub + 0x34);
    *(u32 *) ((u8 *) ctx + 0x40) = *(u32 *) ((u8 *) sub + 0x38);
    *(u8 *) ((u8 *) sub + 0x23) = 0;
    *(u8 *) ((u8 *) sub + 0x26) = 0;
}
