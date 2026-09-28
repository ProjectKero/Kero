#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/GameHeap.h"
#include "game/LoadActorEventScripts.h"

/**
 * @note Address: 0x80134BC4
 * @note Size: 0xB0
 *
 * Installs a course's actor-event script blob (freeing the previous one):
 * `u32 entryCount; u32 entryOffsets[entryCount]; u32 codeCount;
 * s16 codes[codeCount]` padded to 4 bytes, then a u32 and the string table. The
 * manager keeps pointers to each section, and every record is unbound so
 * it rebinds to the new code stream on its next use.
 */
void LoadActorEventScripts(ActorEventRecordManager *manager, u32 *scripts) {
    s32 i;

    if (manager->scripts != NULL) {
        GameHeapFree(manager->scripts);
    }
    manager->scripts = scripts;
    manager->entryOffsets = scripts + 1;
    manager->entryCount = scripts[0];
    scripts = (u32 *) ((u8 *) scripts + scripts[0] * 4 + 4);
    manager->codes = (s16 *) (scripts + 1);
    scripts = (u32 *) ((u8 *) scripts + ((scripts[0] + 1) >> 1 << 2));
    manager->stringTable = scripts + 2;

    for (i = 0; i < manager->recordCount; i++) {
        manager->records[i].codes = NULL;
    }
}
