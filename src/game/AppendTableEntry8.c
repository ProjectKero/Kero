#include <dolphin/types.h>
#include "game/AppendTableEntry8.h"

/* Same 8-byte-stride table convention as game/GetActorManagerTextureId.c/
 * game/GetArrayElementField0xC.c - `list[idx+1]` is the real data slot for
 * logical index `idx`, and `list[0]`'s own `field4` doubles as the
 * table's running count/next-free-index header. */
typedef struct {
    s32 field0;
    s32 field4;
} TableEntry8;

/**
 * @note Address: 0x8012A508
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Appends `entry` onto the TableEntry8 array at `list` (the sole
 * confirmed caller, game/CreateActorRingShapeRecord.c, passes
 * `g_actorManager->shapeTable`): reads the running count out of
 * `list[0].field4`, stores `entry` into the new slot's `field0` and
 * zeroes its `field4` at `list[index + 1]`, bumps the header count to
 * `index + 1`, clears bit 0x80 of `entry`'s own byte at `+0xc`, and
 * returns the entry's new (pre-increment) logical index - the value
 * game/CreateActorRingShapeRecord.c returns as the new shape's own
 * index.
 */
s32 AppendTableEntry8(void *list, void *entry) {
    TableEntry8 *table = (TableEntry8 *) list;
    s32 index = table[0].field4;

    table[index + 1].field0 = (s32) entry;
    table[index + 1].field4 = 0;
    table[0].field4 = index + 1;

    *((u8 *) entry + 0xc) &= 0x7f;

    return index;
}
