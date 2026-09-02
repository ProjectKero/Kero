#include <dolphin/types.h>

extern u8 lbl_80263D90[0x18];

/**
 * @note Address: 0x80066E34
 * @note Size: 0x10
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Real first arg (r3) is dead - trivial setter for lbl_80263D90's own
 * +0x10 s32 field. Part of a small cluster of getters/setters into
 * this same 0x18-byte struct (see siblings GetConfigStateWord.c/
 * ResetConfigStateByte.c/GetConfigStateWord0x4.c). 4 direct bl callers
 * found, none yet identified. Real struct/field names unconfirmed.
 */
void MaybeSetConfigStateWord(s32 unused, s32 value) {
    *(s32 *) (lbl_80263D90 + 0x10) = value;
}
