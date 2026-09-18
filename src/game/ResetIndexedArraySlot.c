#include <dolphin/types.h>
#include "game/ResetIndexedArraySlot.h"
#include "game/FreeIndexedElementArray.h"

/**
 * @note Address: 0x800AE1B8
 * @note Size: 0x50
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Frees and clears the indexed-array pointer at ctx+0x4C (if non-NULL,
 * via MaybeFreeIndexedElementArray), then resets ctx's own +8 (s16) to
 * -1 and +0x50 (s32) to 0. Only one direct `bl` caller found
 * (0x800AD760), not yet identified. Real struct/field names for ctx
 * unconfirmed.
 */
void MaybeResetIndexedArraySlot(void *ctx) {
    void *array = *(void **) ((u8 *) ctx + 0x4C);

    if (array != 0) {
        MaybeFreeIndexedElementArray(array);
        *(void **) ((u8 *) ctx + 0x4C) = 0;
    }
    *(s16 *) ((u8 *) ctx + 8) = -1;
    *(s32 *) ((u8 *) ctx + 0x50) = 0;
}
