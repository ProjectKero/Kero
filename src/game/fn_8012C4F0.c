#include <dolphin/types.h>
#include "game/fn_8012C4F0.h"

/**
 * @note Address: 0x8012C4F0
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Unconditionally adds `context` into each of `record`'s own
 * variable-size sub-entries' `+0xE` u16 field (a texture-page/glyph-
 * index fixup). `record`'s own `+0xE` count field gives the number of
 * sub-entries starting at `record+0x20`; each sub-entry's own `+0x20`
 * field gives its own byte size, used to advance to the next one.
 */
void fn_8012C4F0(void *record, u16 context) {
    s32 i = 0;
    u8 *entry = (u8 *) record + 0x20;

    while (i < *(u16 *) ((u8 *) record + 0xE)) {
        *(u16 *) (entry + 0xE) += context;
        i++;
        entry += *(u32 *) (entry + 0x20);
    }
}
