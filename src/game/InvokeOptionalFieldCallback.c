#include <dolphin/types.h>
#include "game/MotionNodeState.h"

typedef void (*Callback)(void *);

/**
 * @note Address: 0x8005A32C
 * @note Size: 0x38
 * @note Match: 92.79% (fuzzy)
 *
 * Invokes `b+0x10`'s own +0x24 function-pointer field (if set) with
 * `*a` as its sole argument - a generic "call this object's registered
 * callback, if any" pattern. Real struct/field names unconfirmed; its only
 * caller is UpdateMotionNode (kind 26).
 *
 * NonMatching, 12/56 raw diffs, all confined to one thing: MWCC folds
 * `b+0x10` then `+0x24` into a single `lwz r12,0x34(r4)` (constant-
 * offset folding), where retail keeps the real `addi r4,r4,0x10` as
 * its own separate instruction before the `lwz r12,0x24(r4)`. Tried
 * mutating the parameter directly, and routing it through a
 * `static inline` helper (both known project tricks for this exact
 * class of gap) - `-inline auto`/-O4 folds the offset either way, so
 * this specific fold isn't source-controllable here. Ran the permuter
 * twice: an initial ~4400-iteration pass found nothing, and a longer
 * ~24,000-iteration re-run (2026-09-06, testing whether this was a
 * false-negative short run like 2 other files this session) also found
 * ZERO improvement over the entire run - a genuinely confirmed plateau,
 * not just an under-tested one. Logic/operands otherwise fully
 * confirmed correct via disasm.
 */
void InvokeOptionalFieldCallback(CollisionNode *a, MotionNodeState *b) {
    u8 *base = (u8 *) b + 0x10;
    Callback func = *(Callback *) (base + 0x24);

    if (func != NULL) {
        func(*(void **) a);
    }
}
