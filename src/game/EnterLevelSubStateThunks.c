#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/SetLevelSubState.h"
#include "game/OpSetLevelSubState4.h"
#include "game/OpSetLevelSubState6.h"


/**
 * @note Address: 0x8002764C / 0x80027670
 * @note Size: 0x24 each
 * @note Match: 100% (fuzzy)
 *
 * A pair of void(void) forwarders each hardcoding one literal state
 * into SetLevelSubState: transitions g_levelData's sub-state field to
 * 4 or 6 respectively. Neither has a confirmed direct `bl` caller
 * (both reached only through data/indirect dispatch).
 */
void OpSetLevelSubState4(ActorEventRecord *record, void *stack) {
    SetLevelSubState(4);
}

void OpSetLevelSubState6(ActorEventRecord *record, void *stack) {
    SetLevelSubState(6);
}
