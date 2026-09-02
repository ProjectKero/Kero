#include <dolphin/types.h>

/**
 * @note Address: 0x800B9098
 * @note Size: 0x8
 *
 * Confirmed via ground-truth disasm (matches this minimal signature
 * exactly: `mr r3, r5; blr`). Trivial pass-through callback returning
 * its 3rd argument unchanged - one of 40 byte-identical instances
 * across 8 repeated 5-slot blocks in the unclaimed 0x800B7C90-0x800B98D8
 * region (see game/ReturnThirdArg.c for the first instance). No direct
 * bl callers found in any instance - table-referenced default
 * implementation for one dispatch-table slot. Real struct/field names
 * unconfirmed.
 */
void *MaybeReturnThirdArg33(s32 a, s32 b, void *c) {
    return c;
}
