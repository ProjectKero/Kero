#include <dolphin/types.h>

extern void MaybeWaitForFlagByte0x281(void);

/**
 * @note Address: 0x8011E210
 * @note Size: 0x20
 *
 * Transparent void(void) forwarder to the confirmed
 * MaybeWaitForFlagByte0x281 (game/WaitForFlagByte0x281.c). No
 * confirmed caller found yet. True 100%. Graduated out of the sweep
 * pile.
 */
void Thunk_8011E210(void) {
    MaybeWaitForFlagByte0x281();
}

/**
 * @note Address: 0x8011E230
 * @note Size: 0x4
 *
 * Retail-contiguous sibling of Thunk_8011E210 above: a real no-op
 * stub. No confirmed caller found yet. True 100%.
 */
void Nop_8011E230(void) {
}
