#include <dolphin/types.h>
#include "game/fn_8011EF10.h"

extern u8 lbl_8029C730; /* real backing storage: a small ring-buffer slot cursor, distinct from game/DebugMarker.c's own g_debugMarkerPhase (0x8029C6EE) - no other confirmed consumer yet. */
extern void *lbl_8029C72C; /* real backing storage: base pointer to a 4-slot, 0x280-byte-stride ring buffer this function indexes into - no other confirmed consumer yet. */

/**
 * @note Address: 0x8011EF10
 * @note Size: 0x30
 *
 * Confirmed via ground-truth disasm. Sole known caller game/DebugMarker.c's
 * own MaybeRunDebugMarkerCallback passes this function's return value
 * straight through as MaybeSendDspCommand's own address argument.
 * Computes `(lbl_8029C730 + 2) % 4` (a real MOD 4, confirmed by manually
 * re-deriving retail's own signed-modulo correction sequence instruction
 * by instruction - NOT mod 3 despite the surface resemblance to a 0-2
 * cursor, and NOT reducible to a plain `& 3` either: that compiles to a
 * single `rlwinm`, not retail's multi-instruction signed-correction
 * shape, so the source genuinely uses `%` on a promoted-to-int operand)
 * and returns `lbl_8029C72C + that_index * 0x280` - the address of the
 * slot "2 ahead" of the current cursor (mod 4) in a 4-slot ring buffer.
 * Real struct/field names, lbl_8029C72C's own writer, and lbl_8029C730's
 * real range are unconfirmed.
 */
s32 fn_8011EF10(void) {
    u8 index = (lbl_8029C730 + 2) % 4;

    return (s32) ((u8 *) lbl_8029C72C + index * 0x280);
}
