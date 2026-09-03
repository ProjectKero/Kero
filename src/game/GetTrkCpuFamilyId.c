#include <dolphin/types.h>

/**
 * @note Address: 0x800F6EB0
 * @note Size: 0xC
 *
 * Always returns the constant 0x54. Confirmed sole caller is
 * src/TRK_MINNOW_DOLPHIN/Portable/InitTRKTargetInfo.c, which stores
 * this into byte 1 of a 7-byte TRK target-descriptor struct - per that
 * file's own comment, likely a CPU-family/platform ID. True 100%.
 * Graduated out of the sweep pile.
 */
s32 fn_800F6EB0(void) {
    return 0x54;
}
