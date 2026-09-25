#include <dolphin/types.h>
#include "game/fn_8012A53C.h"
#include "game/GameHeap.h"

/* Same 8-byte-stride table convention as game/AppendTableEntry8.c -
 * `list[idx+1]` is the real data slot for logical index `idx`, and
 * `list[0]`'s own `field4` doubles as the table's running count. */
typedef struct {
    s32 field0;
    s32 field4;
} TableEntry8;

/**
 * @note Address: 0x8012A53C
 * @note Size: 0x88
 * @note Match: 100.00% (fuzzy)
 *
 * Releases every entry of the TableEntry8 array at `a` (the sole
 * confirmed caller, game/MaybeResetActorManager.c, passes
 * `base->shapeTable`): for each of `list[0].field4` live slots, if the
 * slot's `field0` pointer's own byte at `+0xc` has bit 0x40 set, frees
 * it via GameHeapFree; either way, zeroes the slot's `field0`/`field4`.
 * Finally resets the header count `list[0].field4` to 0.
 */
void fn_8012A53C(s32 a) {
    s32 i;
    TableEntry8 *list = (TableEntry8 *) a;

    for (i = 0; i < list[0].field4; i++) {
        void *entry = (void *) list[i + 1].field0;

        if (*((u8 *) entry + 0xc) & 0x40) {
            GameHeapFree(entry);
        }

        list[i + 1].field0 = 0;
        list[i + 1].field4 = 0;
    }

    list[0].field4 = 0;
}
