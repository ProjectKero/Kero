#include <dolphin/types.h>
#include "game/MusicStreamState.h"

/**
 * @note Address: 0x800CDA60
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * No argument used - sets g_musicStreamState's own +4 byte field to the
 * constant 1. Real struct/field names unconfirmed.
 */
void MaybeSetDebugFlagByte0x4(void) {
    g_musicStreamState.cancelFlag = 1;
}
