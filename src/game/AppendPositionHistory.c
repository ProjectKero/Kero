#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/PositionHistoryExtraData.h"
#include "game/AppendPositionHistory.h"

/**
 * @note Address: 0x8008F338
 * @note Size: 0x38
 * @note Match: 100% (TRUE)
 *
 * Appends `pos` to the ring of positions in `actor`'s extra data and counts
 * it. Same class as AppendActorHistoryEntry (a different counter and ring).
 */
void AppendPositionHistory(Actor *actor, Vec *pos) {
    PositionHistoryExtraData *extra = actor->extraData;
    s8 index = extra->count;

    extra->count = index + 1;
    extra->ring[index] = *pos;
}
