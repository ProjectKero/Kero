#include <dolphin/types.h>

extern u8 lbl_8029A810[0x1420];

/**
 * @note Address: 0x8013249C
 * @note Size: 0x10
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Byte-identical shape to MaybeSetMessageChannelField0x116C
 * (game/SetMessageChannelField0x116C.c), offset +0x1168 instead. Sole
 * bl caller at 0x800AD9E0, not yet identified.
 */
void MaybeSetMessageChannelField0x1168(s32 value) {
    *(s32 *) (lbl_8029A810 + 0x1168) = value;
}
