#include <dolphin/types.h>

extern u8 lbl_80263DA8[0x10];

/**
 * @note Address: 0x8006E2E4
 * @note Size: 0x10
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Byte-identical shape to MaybeResetConfigStateByte
 * (game/ResetConfigStateByte.c), but targets a different, adjacent
 * global (lbl_80263DA8 sits right after lbl_80263D90's own 0x18-byte
 * range). Sole bl caller at 0x8002ACAC, not yet identified.
 */
void MaybeResetConfigStateByte2(void) {
    lbl_80263DA8[0] = 0;
}
