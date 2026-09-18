#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/LevelExitDebugFlagAndSoundThunks.h"
#include "game/AlsoForwardToMaybeSetDebugFlagByte0x4.h"


/**
 * @note Address: 0x8002ABF4
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Transparent void(void) forwarder to the already-landed ForwardToMaybeSetDebugFlagByte0x4
 * (game/LevelExitDebugFlagAndSoundThunks.c), which itself forwards to
 * MaybeSetDebugFlagByte0x4 - same "ForwardVoidCallTo<Target>" convention
 * used throughout this project for this shape (see e.g.
 * game/ForwardToMaybeSafeCallFn80109248.c). No direct `bl` caller exists
 * anywhere in .text; confirmed reached only through a data-held function
 * pointer at .data:0x80167180 (part of a large run of void(void)-shaped
 * .text addresses spanning roughly 0x80166C58-0x80167448, itself
 * immediately followed by the confirmed g_stateAssetTable at
 * .data:0x80167448 - see game/LevelState.c). That run is NOT one single
 * uniform table: it contains multiple internally-NULL-terminated
 * sub-runs (e.g. a 7-entry group at 0x80166C58-0x80166C74 matching the
 * SetResultToSmallRandom/OpSetBitFlagInRecordArray1/
 * OpClearBitFlagInRecordArray1 (formerly MaybeClearBitFlagInRecordArray1)
 * cluster's own addresses, followed
 * immediately by an unrelated descending 0x8002Axxx/0x8002 9xxx run) -
 * so this project's real underlying dispatch mechanism for THIS
 * particular table has not been reverse engineered, only the fact that
 * it lives in this data region. Graduated on the strength of the
 * confirmed forwarding target alone.
 */
void AlsoForwardToMaybeSetDebugFlagByte0x4(ActorEventRecord *record, void *stack) {
    ForwardToMaybeSetDebugFlagByte0x4();
}
