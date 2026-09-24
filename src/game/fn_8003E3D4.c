#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/fn_8003E3D4.h"
#include "game/ResetLevelExitGlobalsGroupB.h"

/**
 * @note Address: 0x8003E3D4
 * @note Size: 0x68
 * @note Match: 88.46% (3 of 26 instructions differ)
 *
 * Previously fully-unclaimed. ~16 real call sites project-wide, always
 * as `fn_8003E3D4(ctx, x)` where `x` is a real, confirmed DEAD argument
 * (ground-truth disasm shows the real body never reads it at all - see
 * this file's own header). Walks `ctx`'s own intrusive child list
 * (rooted at `ctx+8`, next-sibling at each node's own +4 - the exact
 * same owner/next-sibling/child-head shape game/PoolNodeList.c's own
 * LinkPoolNode/UnlinkPoolNode already confirm) looking for the first
 * child whose `type` (+0x16) is `0xC` (12) - the SAME "type 12" this
 * session's own game/InitCtxSubtypeAndAllocExtraData.c landing found the
 * real construction path for. Note retail never null-checks the list
 * head before this first read - reproduced as-is (a plain `while (node)`
 * loop that breaks on a type match, not a compound `&&` condition, is
 * what's needed to match retail's real branch layout). If no such child
 * exists, returns 0. If found: returns
 * `MaybeResetActorCounterByte0x1EToOne_1(node)` when the node's own
 * `subtype` (+0x17) is `0xA` (10), otherwise returns 0 without calling
 * it.
 *
 * Remaining 3-instruction residual is a real branch-order tiebreak on
 * the final subtype dispatch (retail branches TO the call on a match;
 * every equivalent if/ternary/early-return C shape tried here instead
 * branches AROUND it) - not chased further given the size.
 */
s32 fn_8003E3D4(void *ctx, void *unused) {
    u8 *node = *(u8 **) ((u8 *) ctx + 8);

    while (node != NULL) {
        if (node[0x16] == 0xC) {
            break;
        }
        node = *(u8 **) (node + 4);
    }

    if (node == NULL) {
        return 0;
    }

    if ((s8) node[0x17] == 0xA) {
        return MaybeResetActorCounterByte0x1EToOne_1((Actor *) node);
    }

    return 0;
}
