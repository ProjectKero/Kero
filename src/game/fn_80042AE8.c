#include <dolphin/types.h>

extern s32 MTRandomSmall(void);

/**
 * @note Address: 0x80042AE8
 * @note Size: 0x30
 *
 * Returns -1 or 1 based on MTRandomSmall's low bit - a random sign.
 *
 * True 100%.
 */
s32 fn_80042AE8(void) {
    return (MTRandomSmall() & 1) ? 1 : -1;
}
