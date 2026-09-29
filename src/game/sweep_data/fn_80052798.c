#include <dolphin/types.h>
#include "game/sweep_data/fn_80052798.h"

extern s32 fn_800527D4(void *a, void *b, void *sub, f32 delta); /* still fully
                                    unclaimed - real signature/leftover-
                                    register args confirmed via disasm
                                    (r3/r4 = a/b untouched from this
                                    caller, r5 = sub, f1 = delta). */

/**
 * @note Address: 0x80052798
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * The one-case switch on the kind byte (a signed char) is what makes retail
 * branch to the call and then jump over it.
 *
 * If `b`'s own +0x74 substruct's own +0 byte equals 1, forwards to
 * fn_800527D4 (still fully unclaimed) with `a`, `b`, that same
 * substruct, and `a`'s own +4 float field. Always returns 0. Was
 * previously unclaimed; not directly called anywhere - only stored as
 * a function-pointer table entry (game/GameStates_2.c's own
 * lbl_801665A8), so its real 2-arg signature (widest evidence: the
 * body itself, since no direct caller exists to disagree) is safe to
 * declare even though the table casts it to `void*`.
 */
s32 fn_80052798(void *a, void *b) {
    void *sub = *(void **) ((u8 *) b + 0x74);
    f32 delta = *(f32 *) ((u8 *) a + 4);

    switch (*(s8 *) sub) {
    case 1:
        fn_800527D4(a, b, sub, delta);
        break;
    }

    return 0;
}
