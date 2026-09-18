#include <dolphin/types.h>
#include "game/ToggleRecordFlagAndTeardown.h"
#include "game/fn_80134AE8.h"

/**
 * @note Address: 0x80134AE8
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * If `ownerPtr[flag]`'s own `+0x4D8` pointer field is non-NULL, calls
 * ToggleRecordFlagAndTeardown on it and clears the field.
 */
void fn_80134AE8(void *ownerPtr, s32 flag) {
    u8 *entry = (u8 *) ownerPtr + flag * 4;
    void *field = *(void **) (entry + 0x4D8);

    if (field != NULL) {
        ToggleRecordFlagAndTeardown(field);
        *(void **) (entry + 0x4D8) = NULL;
    }
}
