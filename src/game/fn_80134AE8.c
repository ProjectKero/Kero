#include <dolphin/types.h>
#include "game/fn_800BAFC4.h"
#include "game/fn_80134AE8.h"

/**
 * @note Address: 0x80134AE8
 * @note Size: 0x44
 * @note Match: 100%
 *
 * If `ownerPtr[flag]`'s own `+0x4D8` pointer field is non-NULL, calls
 * fn_800BAFC4 on it and clears the field.
 */
void fn_80134AE8(void *ownerPtr, s32 flag) {
    u8 *entry = (u8 *) ownerPtr + flag * 4;
    void *field = *(void **) (entry + 0x4D8);

    if (field != NULL) {
        fn_800BAFC4(field);
        *(void **) (entry + 0x4D8) = NULL;
    }
}
