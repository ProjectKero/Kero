#include <dolphin/types.h>
#include "game/fn_8011ECD4.h"

extern u8 lbl_80294FF8[0x408]; /* real backing storage: game/PersistentGameState.c's own `u8 lbl_80294FF8[0x408]` - a 0x10-byte-stride table indexed by `(u8) index`. */

/**
 * @note Address: 0x8011ECD4
 * @note Size: 0x38
 * @note Match: 98.21429%
 *
 * If `out` is non-NULL, writes `lbl_80294FF8[(u8)index]`'s own `+8`
 * word through it. Always returns that same record's own `+4` word.
 *
 * NonMatching (5/14 real instructions differ, up from an initial 6/14):
 * logic/offsets fully confirmed, byte-length identical - retail
 * recomputes the entry address separately per use (matching that
 * duplicated shape was needed to get this close at all), and computing
 * each use's own `(u8)index*0x10 + N` into a named `offset` local before
 * adding it to the table base closed 1 of the 6 original mismatches
 * (an operand-order tie in the 2nd use's final `add`). Remaining gap is
 * a pure register-bank tie in each use's own address materialization
 * (which scratch register holds the shifted index vs the table's
 * `@ha+@l` address before the final add) - confirmed via several
 * equivalent rephrasings (raw pointer arithmetic, a separate `u8*`
 * table-base local, an intermediate `s32*` pointer, `<<4` instead of
 * `*0x10`) all compiling to byte-identical output, so this isn't
 * expressible as a source-level tweak; a permuter run is the next step.
 */
s32 fn_8011ECD4(s32 index, s32 *out) {
    if (out != NULL) {
        s32 offset = (u8) index * 0x10 + 8;
        *out = *(s32 *) (offset + lbl_80294FF8);
    }
    {
        s32 offset = (u8) index * 0x10 + 4;
        return *(s32 *) (offset + lbl_80294FF8);
    }
}
