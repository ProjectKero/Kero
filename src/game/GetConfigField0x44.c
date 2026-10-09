#include <dolphin/types.h>
#include "game/CardWorkerState.h"
#include "game/DolphinRuntimeState.h"
#include "game/GetConfigField0x44.h"
#include "game/CardWorkerThread.h"

/**
 * @note Address: 0x800AE754
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Trivial getter for g_cardWorkerState's own `jobSize` field (+0x44) -
 * one of a small cluster of pure getters (no argument used) into this
 * same struct (see this file's siblings GetConfigField0x30.c/
 * GetConfigFields0x38To0x64.c). Real struct/field layout confirmed by
 * game/CardWorkerThread.c/game/CardWorkerJobs.c/
 * game/StopCardWorkerThread.c - see include/game/CardWorkerState.h's
 * own doc comment for `jobSize`'s exact (still not fully pinned down)
 * meaning. No direct bl callers found - likely function-pointer-table
 * referenced.
 */
s32 GetConfigField0x44(void) {
    return g_cardWorkerState.jobSize;
}
