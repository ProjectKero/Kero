#include <dolphin/types.h>
#include "game/CardWorkerState.h"
#include "game/DolphinRuntimeState.h"
#include "game/GetConfigFields0x38To0x64.h"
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
 * this file's siblings GetConfigField0x30.c/GetConfigField0x44.c). No
 * direct bl callers found - likely function-pointer-table referenced.
 */
s32 GetConfigField0x64(void) {
    return g_cardWorkerState.recordCount;
}

/**
 * @note Address: 0x800AFC18
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Retail-contiguous with game/GetConfigField0x38.c above and
 * game/GetConfigField0x64.c below - same g_cardWorkerState struct, same
 * "no argument used" pure-getter shape. Divides `freeBytes` (+0x34) by
 * `sectorSize` (+0x3c) - both transient CARDFreeBlocks()/
 * CARDGetSectorSize() out-params cached by a MOUNT job (see
 * game/CardWorkerThread.c) - giving a free-space count in sector units,
 * returning 0 instead of dividing by zero. No direct bl callers found -
 * likely function-pointer-table referenced, same as its siblings.
 */
s32 GetConfigFieldRatio0x34Over0x3C(void) {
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
 * GetConfigField0x30.c/GetConfigField0x44.c). No direct bl callers found
 * - likely function-pointer-table referenced.
 */
s32 GetConfigField0x38(void) {
    return g_cardWorkerState.freeBlockCount;
}
