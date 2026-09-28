#include <dolphin/types.h>
#include <string.h>
#include "game/ActorEventRecord.h"
#include "doom/z_zone.h"

/**
 * @note Address: 0x80135088
 * @note Size: 0xFC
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
    manager->unk4D4 = 0;
    manager->scripts = NULL;
    manager->codes = NULL;
    manager->stringTable = NULL;
    manager->entryOffsets = NULL;
    manager->entryCount = 0;

    {
        ActorEventHandlePair *pair = manager->handles;

        for (i = 0; i < 2; i++, pair++) {
            if (pair->a != NULL) {
                pair->a = NULL;
            }
            if (pair->b != NULL) {
                pair->b = NULL;
            }
        }
    }

    for (i = 0; i < manager->recordCount; i++) {
        manager->records[i].codes = NULL;
    }

    memset(&manager->unk4EC, 0, 0x40);
    manager->unk52C = 0;
    manager->unk4EC = 0x40;
    manager->unk4EE = 0x140;
    manager->unk4F0 = 0x1A;
    manager->unk4F2 = 4;
    manager->unk4E8 = 0;
}
