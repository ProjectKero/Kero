#include <dolphin/types.h>
#include <string.h>
#include "game/AllocNextZeroedTableEntry.h"

/**
 * @note Address: 0x800A631C
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * Allocates the next entry from `a`'s own 0x60-byte-stride table
 * (the same table SetActorSpawnRecordFlagBit0x8000/GetBoundsCheckedTableEntry take as their own first
 * argument): reads and increments the table's own `+4` counter, zeroes
 * the entry at `table + counter*0x60 + 0xC`, and returns it.
 */
void *AllocNextZeroedTableEntry(s32 a) {
    u8 *table = (u8 *) a;
    s32 counter = *(s32 *) (table + 4);
    u8 *entry = table + counter * 0x60 + 0xC;

    *(s32 *) (table + 4) = counter + 1;
    memset(entry, 0, 0x60);
    return entry;
}
