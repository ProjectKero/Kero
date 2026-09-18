#include <dolphin/types.h>
#include "game/fn_8011EF10.h"

extern u8 lbl_8029C730; /* real backing storage: a small ring-buffer slot cursor, distinct from game/DebugMarker.c's own g_debugMarkerPhase (0x8029C6EE) - no other confirmed consumer yet. */
extern void *lbl_8029C72C; /* real backing storage: base pointer to a 4-slot, 0x280-byte-stride ring buffer this function indexes into - no other confirmed consumer yet. */

/**
 * @note Address: 0x8011EF10
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Computes `(lbl_8029C730 + 2) % 4` (a real MOD 4, confirmed via retail's
 * own signed-modulo correction sequence - NOT mod 3, despite the surface
 * resemblance to a 0-2 cursor) and returns `lbl_8029C72C + index*0x280` -
 * the address of the slot "2 ahead" of the current cursor in a 4-slot,
 * 0x280-byte-stride ring buffer.
 */
s32 fn_8011EF10(void) {
    u8 index = (lbl_8029C730 + 2) % 4;

    return (s32) ((u8 *) lbl_8029C72C + index * 0x280);
}
