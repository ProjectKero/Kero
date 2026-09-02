#include <dolphin/types.h>
#include "game/SoundEngineState.h"

/**
 * @note Address: 0x80025D9C
 * @note Size: 0x24
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Copies lbl_8029C038's own +0x7C field into ctx+0x10, or 0 if
 * lbl_8029C038 is NULL (sound engine not yet initialized). No direct
 * `bl` callers found - likely referenced only through a function-
 * pointer table. Real struct/field names unconfirmed.
 */
void MaybeGetSoundEngineField(void *ctx) {
    if (lbl_8029C038 != NULL) {
        *(s32 *) ((u8 *) ctx + 0x10) = *(s32 *) ((u8 *) lbl_8029C038 + 0x7C);
    } else {
        *(s32 *) ((u8 *) ctx + 0x10) = 0;
    }
}
