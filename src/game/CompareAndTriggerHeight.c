#include <dolphin/types.h>
#include "game/fn_80062350.h"


/**
 * @note Address: 0x8006766C
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Compares both args' +0x3C float fields; if a's is less than b's,
 * calls fn_80062350() (no args - r3/r4 leftover from the compare are
 * never referenced by name, m2c found no explicit call-site setup) and
 * returns TRUE, else returns FALSE. fn_80062350 not yet identified.
 */
s32 CompareAndTriggerHeight(void *a, void *b) {
    if (*(f32 *) ((u8 *) a + 0x3C) < *(f32 *) ((u8 *) b + 0x3C)) {
        fn_80062350();
        return 1;
    }
    return 0;
}
