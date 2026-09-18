#include <dolphin/types.h>
#include "game/GetBoundsCheckedTableEntry.h"

/**
 * @note Address: 0x800A62EC
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Bounds-checked accessor into `a`'s own 0x60-byte-stride table (the
 * same table SetActorSpawnRecordFlagBit0x8000/AllocNextZeroedTableEntry take as their own first argument):
 * returns 0 if `b` is negative or >= the table's own `+4` counter,
 * otherwise returns `a + b*0x60 + 0xC` (entry `b`). `c` is a genuinely
 * dead parameter, never read by this function's own body - confirmed
 * via disasm (only r3/r4 are ever touched).
 */
s32 GetBoundsCheckedTableEntry(s32 a, s32 b, void *c) {
    if (b < 0 || b >= *(s32 *) (a + 4)) {
        return 0;
    }
    return a + b * 0x60 + 0xC;
}
