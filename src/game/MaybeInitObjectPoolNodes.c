#include <dolphin/types.h>
#include "game/MaybeInitObjectPoolNodes.h"

/**
 * @note Address: 0x800A14D4
 * @note Size: 0x38
 *
 * Was a completely unclaimed 0x38-byte gap, found while chasing
 * game/ShopState.c's own MaybeInitShopState callees. Zeroes `node`'s own
 * +0x3C4/+0x3C8 fields (a pair of pointer-sized slots - same offsets a
 * neighboring, still-unclaimed function frees via GameHeapFree, going by
 * direct disasm of fn_800A150C right after this one in the same blob),
 * then forwards to the still-unclaimed `fn_8006E440(node, count)` and
 * always returns 1. `actorManager` is a genuine dead argument (see this
 * file's own header). Real per-field meaning of node+0x3C4/+0x3C8 and
 * fn_8006E440's own body are unconfirmed - out of scope this pass.
 *
 * NonMatching, honest first-cut: control flow/field-offsets/call-args
 * confirmed via direct disasm, exact -O4 instruction scheduling not yet
 * chased.
 */
s32 MaybeInitObjectPoolNodes(s32 actorManager, void *node, s32 count) {
    extern void fn_8006E440(void *node, s32 count); /* purpose unconfirmed, out of scope this pass */

    *(u32 *) ((u8 *) node + 0x3C4) = 0;
    *(u32 *) ((u8 *) node + 0x3C8) = 0;
    fn_8006E440(node, count);
    return 1;
}
