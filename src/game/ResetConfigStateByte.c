#include <dolphin/types.h>

extern u8 lbl_80263D90[0x18];

/**
 * @note Address: 0x80066E54
 * @note Size: 0x10
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * No argument used - resets lbl_80263D90's own byte 0 to 0. 2 direct
 * bl callers found, neither yet identified.
 */
void MaybeResetConfigStateByte(void) {
    lbl_80263D90[0] = 0;
}
