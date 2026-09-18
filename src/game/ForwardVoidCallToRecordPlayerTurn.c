#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/RecordPlayerTurn.h"


/**
 * @note Address: 0x8002770C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Entry 139 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Transparent void(void)
 * forwarder to the already-landed RecordPlayerTurn
 * (game/RecordPlayerTurn.c) - both dispatcher args are dead. True
 * 100% - graduated out of the sweep pile (was game/sweep/sweep_8002770C.c).
 */
void ForwardVoidCallToRecordPlayerTurn(ActorEventRecord *record, void *stack) {
    RecordPlayerTurn();
}
