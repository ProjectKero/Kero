#include <dolphin/types.h>
#include "game/Message.h"

/**
 * @note Address: 0x800CEBF4
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Tiny setter: stores SetFontAtlas(arg1)'s return value into *arg0.
 */
void MaybeSetTextWindowBuffer(s32 *arg0, s32 arg1) {
    *arg0 = (s32) SetFontAtlas(arg1);
}
