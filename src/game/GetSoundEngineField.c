#include <dolphin/types.h>
#include "game/SoundEngineState.h"

/**
 * @note Address: 0x80025D9C
 * @note Size: 0x24
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Copies g_soundEngineState's own +0x7C field into ctx+0x10, or 0 if
 * g_soundEngineState is NULL (sound engine not yet initialized). No direct
 * `bl` callers found - likely referenced only through a function-
 * pointer table. Real struct/field names unconfirmed.
 */
void MaybeGetSoundEngineField(void *ctx) {
    if (g_soundEngineState != NULL) {
        *(s32 *) ((u8 *) ctx + 0x10) = *(s32 *) ((u8 *) g_soundEngineState + 0x7C);
    } else {
        *(s32 *) ((u8 *) ctx + 0x10) = 0;
    }
}
