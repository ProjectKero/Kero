#include <dolphin/types.h>
#include "game/fn_800B9B20.h"
#include "game/ResetResourceSlotToUnloaded.h"

extern u8 *lbl_8029C17C; /* base of the 0xC-byte-stride array, see game/GetIndirectArrayField0x8.c's own extern */
extern s32 lbl_8029C180; /* cached slot count, see game/InitResourceSlotTable.c's own extern */

/**
 * @note Address: 0x800B9B20
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * If the lbl_8029C17C resource-slot table has been initialized
 * (non-NULL), resets every one of its `lbl_8029C180` slots via
 * ResetResourceSlotToUnloaded.
 */
void fn_800B9B20(void) {
    s32 i;

    if (lbl_8029C17C != NULL) {
        for (i = 0; i < lbl_8029C180; i++) {
            ResetResourceSlotToUnloaded((s32 *) (lbl_8029C17C + i * 0xC));
        }
    }
}
