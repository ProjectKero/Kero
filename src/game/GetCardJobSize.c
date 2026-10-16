#include <dolphin/types.h>
#include "game/CardWorkerState.h"
#include "game/DolphinRuntimeState.h"
#include "game/GetCardJobSize.h"
#include "game/CardWorkerThread.h"

/**
 * @note Address: 0x800AE754
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Returns the size of the pending card job (see CardWorkerState.jobSize).
 */
s32 GetCardJobSize(void) {
    return g_cardWorkerState.jobSize;
}
