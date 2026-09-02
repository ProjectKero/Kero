#include <dolphin/types.h>

extern u8 lbl_80263D90[0x18];

/**
 * @note Address: 0x80066E98
 * @note Size: 0x10
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Pure getter (no argument used) for lbl_80263D90's own +4 s32 field.
 * 2 direct bl callers found, neither yet identified.
 */
s32 MaybeGetConfigStateWord0x4(void) {
    return *(s32 *) (lbl_80263D90 + 4);
}
