#include <dolphin/types.h>
#include <string.h>
#include "game/AllocAndInitHeapRecordBlock.h"
#include "game/GameHeap.h"

extern const f32 lbl_8029E6FC;
extern const f32 lbl_8029E6E0;

/**
 * @note Address: 0x8008AEE4
 * @note Size: 0x6C
 * @note Match: 100% (fuzzy)
 *
 * Allocates and zeroes a `arg0 * 0x14 + 0x30`-byte block, then sets 3
 * header-ish fields: +0x10 to -0x100, +0x14 to 1/30 (a frame-time-at-
 * 30fps constant seen elsewhere in this project), +0x18 to 1.0f. Struct/
 * field names unconfirmed.
 */
void *AllocAndInitHeapRecordBlock(s32 arg0) {
    s32 size;
    void *p;

    size = (arg0 * 0x14) + 0x30;
    p = GameHeapAlloc(size);
    if (p != NULL) {
        memset(p, 0, size);
        *(s32 *) ((u8 *) p + 0x10) = -0x100;
        *(f32 *) ((u8 *) p + 0x14) = lbl_8029E6FC;
        *(f32 *) ((u8 *) p + 0x18) = lbl_8029E6E0;
    }
    return p;
}
