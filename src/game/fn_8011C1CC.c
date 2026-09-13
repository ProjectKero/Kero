#include <dolphin/types.h>
#include "game/fn_8011C1CC.h"

extern u8 lbl_80294A30[0x80]; /* real backing storage: game/PersistentGameState.c's own `u8 lbl_80294A30[0x80]` - an 8-channel x 0x10-byte-stride table, same shape as dsp/fn_8011BFE4.c's own lbl_802927F0 but a separate, unrelated table. */
extern u8 lbl_80294AB0[0x40]; /* real backing storage: game/PersistentGameState.c's own `u8 lbl_80294AB0[0x40]` - a flat 0x40-entry table, used when `b` is the sentinel 0xFF (no specific channel), same shape as dsp/fn_8011BFE4.c's own lbl_802949F0 but a separate, unrelated table. */

/**
 * @note Address: 0x8011C1CC
 * @note Size: 0x3C
 * @note Match: 91.33%
 *
 * If `b == 0xFF` (no specific channel), sets `lbl_80294AB0[a]` to `c`;
 * otherwise sets `lbl_80294A30[b*0x10 + a]` to `c`.
 *
 * NonMatching: logic/offsets fully confirmed, byte-length identical -
 * remaining gap is a pure register-allocation tie in the index/mask
 * computation order for the first branch.
 */
void fn_8011C1CC(u8 a, u8 b, u8 c) {
    if (b != 0xFF) {
        lbl_80294A30[a + b * 0x10] = c;
    } else {
        lbl_80294AB0[a] = c;
    }
}
