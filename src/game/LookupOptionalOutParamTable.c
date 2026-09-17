#include <dolphin/types.h>
#include "game/LookupOptionalOutParamTable.h"

extern u8 lbl_80294FF8[0x408]; /* real backing storage: game/PersistentGameState.c's own `u8 lbl_80294FF8[0x408]` - a 0x10-byte-stride table indexed by `(u8) index`. */

/**
 * @note Address: 0x8011ECD4
 * @note Size: 0x38
 * @note Match: NonMatching (2/14 instructions differ)
 *
 * If `out` is non-NULL, writes `lbl_80294FF8[(u8)index]`'s own `+8`
 * word through it. Always returns that same record's own `+4` word.
 *
 * NonMatching (2/14 real instructions differ, down from an initial 6/14
 * via 3 successive passes - 6->5 via a named `offset` local per use,
 * 5->3 via a separate named table-base pointer local for the 1st use
 * only, found by an isolated decomp-permuter genetic run - PERM_SCORE
 * dropped 25->20, ~34k iterations - then 3->2 by applying that SAME
 * table-base-pointer-local shape to the 2nd use too, closing its own
 * register-bank tie but, in a real zero-sum trade confirmed by hand
 * (declaration-order swap, `+=` vs `= x+`, `&base[offset]` vs `offset+base`
 * all compiled byte-identical), flipping the 2nd use's own final `add`'s
 * operand order to the same tie the 1st use already has - MWCC picks
 * `add rD,rA,rB` register order by its own internal rule, not source
 * form (same class as the project's documented AND/OR operand-order
 * tie-break). ~110k further genetic-permuter iterations (2 reseeded runs)
 * never closed either remaining `add`; both stalled without a 0-score
 * candidate. Remaining gap in each use is that same commutative-`add`
 * register-order tie in the final address materialization.
 */
s32 LookupOptionalOutParamTable(s32 index, s32 *out) {
    if (out != NULL) {
        s32 offset = (u8) index * 0x10 + 8;
        s32 *outPtr = out;
        u8 *base = lbl_80294FF8;
        base = offset + base;
        *outPtr = *(s32 *) base;
    }
    {
        s32 offset = (u8) index * 0x10 + 4;
        u8 *base = lbl_80294FF8;
        base = offset + base;
        return *(s32 *) base;
    }
}
