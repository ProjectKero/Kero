#include <dolphin/types.h>
#include "game/CardWorkerState.h"
#include "game/DolphinRuntimeState.h"
#include "game/CardWorkerStateGetters.h"
#include "game/CardWorkerThread.h"

/**
 * @note Address: 0x800AFC40
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Trivial getter for g_cardWorkerState's own `recordCount` field (+0x64)
 * - the number of valid entries in the 0x5B40-stride save-record array
 * pointed to by `records` (+0x60), maintained by the DELETE job (see
 * game/CardWorkerJobs.c's SubmitCardDeleteJob). One of a small
 * cluster of pure getters (no argument used) into this same struct (see
 * this file's siblings GetConfigField0x30.c/GetCardJobSize.c). No
 * direct bl callers found - likely function-pointer-table referenced.
 */
s32 GetCardRecordCount(void) {
    return g_cardWorkerState.recordCount;
}

/**
 * @note Address: 0x800AFC18
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Retail-contiguous with GetCardFreeBlockCount above and
 * GetCardRecordCount below - same g_cardWorkerState struct, same
 * "no argument used" pure-getter shape. Divides `freeBytes` (+0x34) by
 * `sectorSize` (+0x3c) - both transient CARDFreeBlocks()/
 * CARDGetSectorSize() out-params cached by a MOUNT job (see
 * game/CardWorkerThread.c) - giving a free-space count in sector units,
 * returning 0 instead of dividing by zero. No direct bl callers found -
 * likely function-pointer-table referenced, same as its siblings.
 */
s32 GetCardFreeSectorCount(void) {
    u32 divisor = g_cardWorkerState.sectorSize;
    if (divisor != 0) {
        return (u32) g_cardWorkerState.freeBytes / divisor;
    }
    return 0;
}

/**
 * @note Address: 0x800AFC08
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Trivial getter for g_cardWorkerState's own `freeBlockCount` field
 * (+0x38) - the transient CARDFreeBlocks() block-count out-param cached
 * by a MOUNT/FORMAT/DELETE job (see game/CardWorkerThread.c's own
 * CardWorkerThreadMain). One of a small cluster of pure getters (no
 * argument used) into this same struct (see this file's siblings
 * GetConfigField0x30.c/GetCardJobSize.c). No direct bl callers found
 * - likely function-pointer-table referenced.
 */
s32 GetCardFreeBlockCount(void) {
    return g_cardWorkerState.freeBlockCount;
}
