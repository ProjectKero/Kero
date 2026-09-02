#include <dolphin/types.h>

extern u8 lbl_80263D90[0x18];

/**
 * @note Address: 0x80066E44
 * @note Size: 0x10
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Pure getter (no argument used) for lbl_80263D90's own +0x10 s32
 * field, pairing with MaybeSetConfigStateWord (game/SetConfigStateWord.c).
 * Sole bl caller at 0x8002ADC0, not yet identified.
 */
s32 MaybeGetConfigStateWord(void) {
    return *(s32 *) (lbl_80263D90 + 0x10);
}
