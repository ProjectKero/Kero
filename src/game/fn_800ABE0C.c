#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/ActorManager.h"
#include "game/fn_800ABE0C.h"

extern ActorManager *g_actorManager;
extern f32 lbl_8029ECE0; /* initial/floor value for the max computed below - real role unconfirmed */

/**
 * @note Address: 0x800ABE0C
 * @note Size: 0x4C
 *
 * First-time decompile of a previously fully-unclaimed gap. Walks the
 * linked list at `g_actorManager->field0x18` (each node's own +4
 * is "next", terminated by NULL), taking the running max of each
 * node's own `+0x3C + +0x24` sum against a starting floor
 * (`lbl_8029ECE0`), then folds in one more sample from
 * `g_actorManager->poolNodeListHead`'s own +0x24 field - the root of the
 * intrusive Actor list (see include/game/PoolNodeList.h and
 * include/game/ActorManager.h; NOT a separate "collision tree root" as
 * an earlier pass of this comment assumed - game/AllocRenderSlotFromKey.c/
 * game/FindNearestSteppableNodeY.c/game/InitRenderSlotFromTemplate.c/
 * game/ResolveActorSweepCollision.c merely pass this same Actor-list-root
 * pointer into a compatible collision-tree-shaped API). Real per-field
 * semantics (a Y-extent/height bound, going by the "sum with a local
 * offset, take the max" shape) not independently confirmed.
 *
 * NonMatching, 88.94737% fuzzy match (report.json) - every field
 * offset/branch/constant confirmed against ground-truth disasm; the
 * only 2 real differences are an extra `cror eq,lt,eq` this compile
 * emits before each of the 2 `<=` branches that retail's own `ble`
 * doesn't need (tried: `!(maxVal > v)` and `v >= maxVal` instead of
 * `maxVal <= v` - both regressed further, to 78.4%/87.9%, so reverted)
 * plus the function's own overall size growing by 8 bytes from those 2
 * extra `cror`s - not chased further given 2 failed structural
 * attempts.
 */
f32 fn_800ABE0C(void) {
    void *node = g_actorManager->field0x18;
    f32 maxVal = lbl_8029ECE0;
    void *treeRoot;

    while (node != NULL) {
        f32 v = M2C_FIELD(node, f32 *, 0x3C) + M2C_FIELD(node, f32 *, 0x24);

        if (maxVal <= v) {
            maxVal = v;
        }
        node = M2C_FIELD(node, void **, 4);
    }

    treeRoot = g_actorManager->poolNodeListHead;
    {
        f32 v = M2C_FIELD(treeRoot, f32 *, 0x24);

        if (maxVal <= v) {
            maxVal = v;
        }
    }
    return maxVal;
}
