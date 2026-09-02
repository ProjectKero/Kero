#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_actorManager;
extern void MaybeReleasePoolNodeChain(s32 a, void *node);

/**
 * @note Address: 0x8002B7D8
 * @note Size: 0x2C
 *
 * Real logic confirmed via ground-truth disasm. Byte-for-byte identical
 * shape to game/ForwardPoolFieldToReleaseNode.c, forwarding to the
 * already-named-but-unimplemented MaybeReleasePoolNodeChain instead
 * (likely the same 2-param, first-arg-unused ABI as MaybeReleasePoolNode
 * - see game/ReleasePoolNode.c - but not independently confirmed).
 */
void MaybeForwardPoolFieldToReleaseNodeChain(ActorEventRecord *dest, s32 *list) {
    MaybeReleasePoolNodeChain(*(s32 *) ((u8 *) g_actorManager + 0x48), (void *) list[-1]);
}
