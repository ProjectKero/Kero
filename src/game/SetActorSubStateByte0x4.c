#include <dolphin/types.h>

/**
 * @note Address: 0x80029184
 * @note Size: 0x14
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Byte-identical shape to MaybeSetActorSubStateByte0x5
 * (game/SetActorSubStateByte0x5.c), offset +4 instead (also a dead
 * first arg).
 */
void MaybeSetActorSubStateByte0x4(s32 unused, u8 *end) {
    *(u8 *) (*(u8 **) (*(u8 **) (end - 8) + 0x74) + 4) = *(s32 *) (end - 4);
}
