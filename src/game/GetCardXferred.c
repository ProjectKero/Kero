#include <dolphin/types.h>
#include <dolphin/card.h>
#include "game/GetCardXferred.h"
#include "../dolphin/card/__card.h"

/**
 * @note Address: 0x800E4FF4
 * @note Size: 0x18
 * @note Match: 100%
 *
 * Returns __CARDBlock[index].xferred (CARDControl's own "for
 * statistics" field, +0xB8) - a lock-guarded 2-slot resource pool
 * array (see dolphin/card/CARDBios.c's __CARDGetControlBlock).
 */
u32 GetCardXferred(s32 index) {
    return __CARDBlock[index].xferred;
}
