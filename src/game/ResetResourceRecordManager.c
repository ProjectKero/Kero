#include <dolphin/types.h>
#include <string.h>
#include "game/ResetResourceRecordManager.h"
#include "game/GameHeap.h"
#include "game/ResetResourceSlotToUnloaded.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/AllocWidgetRecord.h"

/**
 * @note Address: 0x800BB788
 * @note Size: 0x12C
 * @note Match: 90.60% (fuzzy)
 *
 * Releases the current widget record manager, if any (freeing every
 * active record's buffers, unloading its resource slot and freeing the
 * manager), then allocates a zeroed manager with room for `count`
 * records and installs it as `g_widgetRecordManager`. Callers
 * (game/GameBoot.c, game/FrontEnd.c) pass 4.
 *
 * Retail branches on `mgr` three times in a row, the shape an inlined
 * helper leaves behind; the rest is a register tie.
 */
WidgetRecordManager *ResetResourceRecordManager(s32 count) {
    WidgetRecordManager *mgr = g_widgetRecordManager;
    WidgetRecordManager *result;
    s32 size;

    if (mgr != NULL) {
        s32 i;

        for (i = 0; mgr->activeMask != 0; i++) {
            if (mgr->activeMask & (1 << i)) {
                WidgetRecord *record = &mgr->records[i];

                g_widgetRecordManager->activeMask &= ~(1 << record->slotIndex);

                if (record->buffer1 != NULL) {
                    GameHeapFree(record->buffer1);
                    record->buffer1 = NULL;
                }

                if (record->buffer2 != NULL) {
                    if (record->flags2 & 1) {
                        GameHeapFree(record->buffer2);
                    }
                    record->buffer2 = NULL;
                }
            }
        }

        ResetResourceSlotToUnloaded(mgr->resourceSlot);
        GameHeapFree(mgr);
        g_widgetRecordManager = NULL;
    }

    size = count * 0xD0 + 0x10;
    result = GameHeapAlloc(size);
    if (result != NULL) {
        memset(result, 0, size);
        result->count = count;
        result->resourceSlot = (s32 *) fn_800B9B10(0);
        g_widgetRecordManager = result;
    }

    return result;
}
