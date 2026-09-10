#include <dolphin/types.h>
#include "game/ActorEventRecord.h"

extern void MaybeRecordPlayerTurn(void);

/**
 * @note Address: 0x8002770C
 * @note Size: 0x20
 *
 * Entry 139 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Transparent void(void)
 * forwarder to the already-landed MaybeRecordPlayerTurn
 * (game/MaybeRecordPlayerTurn.c) - both dispatcher args are dead. True
 * 100% - graduated out of the sweep pile (was game/sweep/sweep_8002770C.c).
 */
void Thunk_8002770C(ActorEventRecord *record, void *list) {
    MaybeRecordPlayerTurn();
}
