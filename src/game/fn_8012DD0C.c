#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8012DD0C.h"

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
