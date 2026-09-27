#include <dolphin/types.h>
#include <dolphin/card.h>
#include "game/GetCardXferred.h"

extern CARDControl __CARDBlock[2];

/**
 * @note Address: 0x800E4FF4
 * @note Size: 0x18
 * @note Match: 100% (fuzzy)
 *
 * Returns __CARDBlock[index].xferred (CARDControl's own "for
 * statistics" field, +0xB8) - a lock-guarded 2-slot resource pool
 * array (see dolphin/card/CARDBios.c's __CARDGetControlBlock). The
 * base/offset computation is split across 2 statements
 * (`card = __CARDBlock; card = card + index;`) rather than folded
 * into one expression - required to reproduce retail's exact register
 * allocation.
 */
u32 GetCardXferred(s32 index) {
    CARDControl *card = __CARDBlock; // FIXME: is this really not just __CARDBlock[index].xferred?? Hard to believe
    card = card + index;
    return card->xferred;
}
