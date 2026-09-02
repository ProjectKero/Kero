#include <dolphin/types.h>

/**
 * @note Address: 0x80029170
 * @note Size: 0x14
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Real first arg (r3) is dead. Writes the s32 at `end`-4, truncated to
 * a byte, into `*(void**)(end-8)`'s own +0x74 field's own +5 byte.
 * Same +0x74 indirection as game/GetActorSubStateFlagByte.c. No
 * direct bl callers found - likely function-pointer-table referenced.
 */
void MaybeSetActorSubStateByte0x5(s32 unused, u8 *end) {
    *(u8 *) (*(u8 **) (*(u8 **) (end - 8) + 0x74) + 5) = *(s32 *) (end - 4);
}
