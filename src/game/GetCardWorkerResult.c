#include <dolphin/types.h>
#include "game/CardWorkerState.h"
#include "game/DolphinRuntimeState.h"
#include "game/GetCardWorkerResult.h"
#include "game/CardWorkerThread.h"

/**
 * @note Address: 0x800AF1C4
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Returns g_cardWorkerState.result: the CARD_RESULT_* code of the last
 * completed card-worker job, or -1 while a job is still outstanding.
 */
s32 GetCardWorkerResult(void) {
    return g_cardWorkerState.result;
}
