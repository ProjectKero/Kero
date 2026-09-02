#include <dolphin/types.h>

extern void *lbl_8029C074;

/**
 * @note Address: 0x800285BC
 * @note Size: 0x14
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Real first arg (r3) is dead - truncates the s32 at `end`-4 into
 * lbl_8029C074->0xC's own +0x2F0 byte field. Same lbl_8029C074 global
 * as game/FinishHitReaction.c. No direct bl callers found - likely
 * function-pointer-table referenced.
 */
void MaybeSetGameContextByte0x2F0(s32 unused, u8 *end) {
    *(u8 *) (*(u8 **) ((u8 *) lbl_8029C074 + 0xC) + 0x2F0) = *(s32 *) (end - 4);
}
