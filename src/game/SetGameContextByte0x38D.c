#include <dolphin/types.h>

extern void *g_actorManager;

/**
 * @note Address: 0x8002D474
 * @note Size: 0x14
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Byte-identical shape to MaybeSetGameContextByte0x2F0
 * (game/SetGameContextByte0x2F0.c), offset +0x38D instead.
 */
void MaybeSetGameContextByte0x38D(s32 unused, u8 *end) {
    *(u8 *) (*(u8 **) ((u8 *) g_actorManager + 0xC) + 0x38D) = *(s32 *) (end - 4);
}
