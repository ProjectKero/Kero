#include <dolphin/types.h>
#include "game/ReturnThirdArg13.h"

/**
 * @note Address: 0x800B8290
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 *
 * Trivial pass-through callback returning its 3rd argument unchanged
 * (`mr r3, r5; blr`) - one of 40 byte-identical instances across 8
 * repeated 5-slot blocks in the 0x800B7C90-0x800B98D8 region, a
 * table-referenced default implementation for one dispatch-table slot.
 */
void *ReturnThirdArg13(s32 a, s32 b, void *c) {
    return c;
}
