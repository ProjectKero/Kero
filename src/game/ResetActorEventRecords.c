#include <dolphin/types.h>
#include <string.h>
#include "game/ActorEventRecord.h"
#include "doom/z_zone.h"

/**
 * @note Address: 0x80135088
 * @note Size: 0xFC
 * @note Match: 100.00% (fuzzy)
 *
 * Frees the record set's heap block, drops its handles, clears every
 * record's code list and restores the header's defaults.
 *
 * NonMatching: addressing only - retail reaches the second handle pair
 * through manager + 8 with the 0x4D8 displacement, ours through one
 * pointer to it (indexing handles[i] folds both pairs to constants).
 */
void ResetActorEventRecords(ActorEventRecordManager *manager) {
    s32 i;

    if (manager->scripts != NULL) {
        Z_Free(manager->scripts);
    }
    manager->widgetActive = 0;
    manager->scripts = NULL;
    manager->codes = NULL;
    manager->stringTable = NULL;
    manager->entryOffsets = NULL;
    manager->entryCount = 0;

    {
        for (i = 0; i < 4; i++) {
            if (manager->widgets[i] != NULL) {
                manager->widgets[i] = NULL;
            }
        }
    }

    for (i = 0; i < manager->recordCount; i++) {
        manager->records[i].codes = NULL;
    }

    memset(manager->widgetRects, 0, sizeof(manager->widgetRects));
    manager->widgetRectIndex = 0;
    manager->widgetRects[0].x = 0x40;
    manager->widgetRects[0].y = 0x140;
    manager->widgetRects[0].cols = 0x1A;
    manager->widgetRects[0].rows = 4;
    manager->onWidgetOpen = NULL;
}
