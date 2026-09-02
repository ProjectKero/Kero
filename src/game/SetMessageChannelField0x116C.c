#include <dolphin/types.h>

extern u8 lbl_8029A810[0x1420];

/**
 * @note Address: 0x8013248C
 * @note Size: 0x10
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Setter for lbl_8029A810's own +0x116C s32 field - the shared
 * message/UI GX-state blob (see [[kero_message_channel_params]]
 * memory). Sole bl caller at 0x800AD9E8, not yet identified.
 */
void MaybeSetMessageChannelField0x116C(s32 value) {
    *(s32 *) (lbl_8029A810 + 0x116C) = value;
}
