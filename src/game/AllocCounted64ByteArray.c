#include <dolphin/types.h>
#include <string.h>
#include "m2c_macros.h"
#include "game/GameHeap.h"
#include "game/AllocCounted64ByteArray.h"
#include "game/fn_8012DD0C.h"

static inline s32 *AllocFromGameHeap(s32 size) {
    return GameHeapAlloc(size);
}

/**
 * @note Address: 0x8012DCA8
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * Allocates a `count*0x40+8`-byte buffer via GameHeapAlloc, zeroes it,
 * and on success stores `count` at offset 0.
 */
s32 *AllocCounted64ByteArray(s32 count) {
    s32 size = (count << 6) + 8;
    s32 *buf = AllocFromGameHeap(size);

    if (buf != NULL) {
        memset(buf, 0, size);
        *buf = count;
    }
    return buf;
}

/**
 * @note Address: 0x8012DD0C
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * If *arg1 is non-zero, clears arg0+0x150 and forwards to
 * DrawDepthSortedDraws(arg0, *arg1).
 */
M2C_UNK DrawDepthSortedDraws(void *, u32);

void fn_8012DD0C(void *arg0, u32 *arg1) {
    if (*arg1 != 0U) {
        M2C_FIELD(arg0, s32 *, 0x150) = 0;
        DrawDepthSortedDraws(arg0, *arg1);
    }
}
