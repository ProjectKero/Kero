#include <dolphin/types.h>
#include "game/SetCornerShotCorner.h"
#include "game/CornerShot.h"
#include "game/MTRandom.h"
#include "game/RandomAndFloatSplitUtils.h"

/**
 * @note Address: 0x800830CC
 * @note Size: 0xAC
 * @note Match: 100% (fuzzy)
 *
 * Sets `g_cornerShot.corner`: `a == -1` picks a random value
 * in [0,4); `a == -2` picks a random value in [4,8); `a == -3` picks a
 * random value in [0,8); anything else stores `a` directly (truncated
 * to a byte).
 */
void SetCornerShotCorner(s32 a) {
    if (a == -1) {
        g_cornerShot.corner = (u8) (MTRandomSmall() % 4);
    } else if (a == -2) {
        g_cornerShot.corner = (u8) ((MTRandomSmall() % 4) + 4);
    } else if (a == -3) {
        g_cornerShot.corner = (u8) (MTRandomSmall() % 8);
    } else {
        g_cornerShot.corner = (u8) a;
    }
}
