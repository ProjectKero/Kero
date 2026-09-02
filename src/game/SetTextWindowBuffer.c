#include <dolphin/types.h>
#include "game/Message.h"

/**
 * @note Address: 0x800CEBF4
 * @note Size: 0x34
 *
 * True 100%. Tiny setter: stores SetTextBuffer(arg1)'s return value into
 * *arg0. Graduated out of game/sweep/sweep_800CEBF4.c once named.
 */
void MaybeSetTextWindowBuffer(s32 *arg0, s32 arg1) {
    *arg0 = (s32) SetTextBuffer(arg1);
}
