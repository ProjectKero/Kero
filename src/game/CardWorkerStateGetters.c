#include <dolphin/types.h>
#include "game/CardWorkerState.h"
#include "game/DolphinRuntimeState.h"
#include "game/CardWorkerStateGetters.h"
#include "game/CardWorkerThread.h"

/**
 * @note Address: 0x800AFC40
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Returns how many save records the directory cache holds.
 */
s32 GetCardRecordCount(void) {
    return g_cardWorkerState.recordCount;
}

/**
 * @note Address: 0x800AFC18
 * @note Size: 0x28
 * @note Match: 100%
 *
 * The free space on the card in blocks: the free bytes over the sector
 * size cached by the last mount, or 0 before a mount.
 */
s32 GetCardFreeBlockCount(void) {
    u32 divisor = g_cardWorkerState.sectorSize;
    if (divisor != 0) {
        return g_cardWorkerState.freeBytes / divisor;
    }
    return 0;
}

/**
 * @note Address: 0x800AFC08
 * @note Size: 0x10
 * @note Match: 100%
 *
 * How many more files the card's directory has room for, as the last
 * CARDFreeBlocks call left it.
 */
s32 GetCardFreeFileCount(void) {
    return g_cardWorkerState.freeFileCount;
}
