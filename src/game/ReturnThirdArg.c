#include <dolphin/types.h>

/**
 * @note Address: 0x800B7C90
 * @note Size: 0x8
 *
 * Confirmed via ground-truth disasm (matches this minimal signature
 * exactly: `mr r3, r5; blr`). Trivial pass-through callback returning
 * its 3rd argument unchanged - one of 40 byte-identical instances
 * across 8 repeated 5-slot blocks (see this file's siblings 2-40), no
 * direct bl callers found in any instance - table-referenced default
 * implementation for one dispatch-table slot. Real struct/field names
 * unconfirmed.
 */
void *MaybeReturnThirdArg(s32 a, s32 b, void *c) {
    return c;
}
