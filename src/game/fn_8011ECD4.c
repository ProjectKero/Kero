#include <dolphin/types.h>
#include "game/fn_8011ECD4.h"

extern u8 lbl_80294FF8[0x408]; /* real backing storage: game/PersistentGameState.c's own `u8 lbl_80294FF8[0x408]` - a 0x10-byte-stride table indexed by `(u8) index`. */

/**
 * @note Address: 0x8011ECD4
 * @note Size: 0x38
 * @note Match: 97.14%
 *
 * If `out` is non-NULL, writes `lbl_80294FF8[(u8)index]`'s own `+8`
 * word through it. Always returns that same record's own `+4` word.
 *
 * NonMatching: logic/offsets fully confirmed, byte-length identical -
 * remaining gap is a pure register-allocation tie in the entry-address
 * computation (recomputing it per use, matching retail's own real
 * branch-duplicated shape, was needed to get this close).
 */
s32 fn_8011ECD4(s32 index, s32 *out) {
    if (out != NULL) {
        *out = *(s32 *) (lbl_80294FF8 + (u8) index * 0x10 + 8);
    }
    return *(s32 *) (lbl_80294FF8 + (u8) index * 0x10 + 4);
}
