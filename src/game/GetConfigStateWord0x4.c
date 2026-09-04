#include <dolphin/types.h>
#include "game/GetConfigStateWord0x4.h"

extern u8 lbl_80263D90[0x18];

/**
 * @note Address: 0x80066E98
 * @note Size: 0x10
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Pure getter for lbl_80263D90's own +4 s32 field. Real signature has an
 * s32 argument (see game/GetConfigStateWord0x4.h) even though this body
 * never reads it - the real caller sets up a genuine r3 argument before
 * the `bl`. 2 direct bl callers found, neither yet identified.
 */
s32 MaybeGetConfigStateWord0x4(s32 arg) {
    return *(s32 *) (lbl_80263D90 + 4);
}
