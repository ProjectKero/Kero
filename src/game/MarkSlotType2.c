#include <dolphin/types.h>
#include "game/TryEnterState2AndResetFields.h"


/**
 * @note Address: 0x800BED98
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * If TryEnterState2AndResetFields(ctx's own field +0xC) returns
 * nonzero, sets ctx's own field +0 to 2.
 */
void MarkSlotType2(void *ctx) {
    if (TryEnterState2AndResetFields((void *) *(s32 *) ((u8 *) ctx + 0xC)) != 0) {
        *(s32 *) ctx = 2;
    }
}
