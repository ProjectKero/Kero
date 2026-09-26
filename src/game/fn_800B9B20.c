#include <dolphin/types.h>
#include "game/fn_800B9B20.h"
#include "game/ResetResourceSlotToUnloaded.h"
#include "game/GetIndirectArrayField0x8.h"

extern s32 lbl_8029C180; /* cached slot count, see game/InitResourceSlotTable.c's own extern */

/**
 * @note Address: 0x800B9B20
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * If the g_resourceSlotTable resource-slot table has been initialized
 * (non-NULL), resets every one of its `lbl_8029C180` slots via
 * ResetResourceSlotToUnloaded.
 */
void fn_800B9B20(void) {
    s32 i;

    if (g_resourceSlotTable != NULL) {
        for (i = 0; i < lbl_8029C180; i++) {
            ResetResourceSlotToUnloaded((s32 *) (g_resourceSlotTable + i * 0xC));
        }
    }
}
