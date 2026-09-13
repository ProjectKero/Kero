#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/ActorManager.h"
#include "game/fn_800ABE0C.h"

extern ActorManager *g_actorManager;
extern f32 lbl_8029ECE0; /* initial/floor value for the max computed below - real role unconfirmed */

/**
 * @note Address: 0x800ABE0C
 * @note Size: 0x4C
 * @note Match: 88.9%
 *
 * First-time decompile of a previously fully-unclaimed gap. Walks the
 * linked list at `g_actorManager->field0x18` (each node's own +4 is
 * "next", terminated by NULL), taking the running max of each node's
 * own `+0x3C + +0x24` sum against a starting floor (`lbl_8029ECE0`),
 * then folds in one more sample from `g_actorManager->poolNodeListHead`'s
 * own +0x24 field (see include/game/ActorManager.h). Real per-field
 * semantics (a Y-extent/height bound, going by the "sum with a local
 * offset, take the max" shape) not independently confirmed.
 *
 * Residual: an extra `cror eq,lt,eq` this compile emits before each of
 * the 2 `<=` branches that retail's own `ble` doesn't need, growing the
 * function by 8 bytes. No C-level rewrite of the 2 comparisons found
 * that removes it.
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
