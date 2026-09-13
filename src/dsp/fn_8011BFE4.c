#include <dolphin/types.h>
#include "dsp/fn_8011BFE4.h"

extern u8 lbl_802927F0[0x80]; /* real backing storage: game/PersistentGameState.c's own `u8 lbl_802927F0[0x80]` - an 8-channel x 0x10-byte-stride table (only offset 0 confirmed here). */
extern u8 lbl_802949F0[0x40]; /* real backing storage: game/PersistentGameState.c's own `u8 lbl_802949F0[0x40]` - a flat 0x40-entry table, used when `channel` is the sentinel 0xFF (no specific channel). */

/**
 * @note Address: 0x8011BFE4
 * @note Size: 0x3C
 * @note Match: 85.33%
 *
 * If `channel == 0xFF` (no specific channel), sets
 * `lbl_802949F0[index]` to 2; otherwise sets
 * `lbl_802927F0[channel*0x10 + index]` to 2.
 *
 * NonMatching: logic/offsets fully confirmed - retail computes the
 * `channel==0xFF` case's address unconditionally, before the compare
 * even runs, then branches past recomputing it when that path is taken;
 * only reproduced up to a residual register-allocation tie in the else
 * arm's own address computation (tried both an if/else and this
 * ternary-pointer form - the ternary got closest, matching retail's own
 * early-hoist scheduling).
 */
void fn_8011BFE4(u8 index, u8 channel) {
    u8 *dest = (channel != 0xFF) ? &lbl_802927F0[channel * 0x10 + index] : &lbl_802949F0[index];

    *dest = 2;
}
