#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/ActorEventRecord.h"

/**
 * @note Address: 0x80135184
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * Allocates a zeroed event record set with room for `count` records.
 */
static inline void *AllocFromGameHeap(s32 size) {
    return GameHeapAlloc(size);
}

ActorEventRecordManager *AllocActorEventRecords(s32 count) {
    s32 size = count * 0x42C + 0x530;
    void *buf = AllocFromGameHeap(size);

    if (buf != NULL) {
        ActorEventRecordManager *manager = buf;

        memset(buf, 0, size);
        manager->recordCount = count;
    }
    return buf;
}
