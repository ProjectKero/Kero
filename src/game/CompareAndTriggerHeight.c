#include <dolphin/types.h>
#include "game/fn_80062350.h"
#include "game/CompareAndTriggerHeight.h"


/**
 * @note Address: 0x8006766C
 * @note Size: 0x3C
 * @note Match: 100.00% (fuzzy)
 *
 * Compares both args' +0x3C float fields; if a's is less than b's, calls
 * fn_80062350(a) (the real leftover r3 value from the compare, per that
 * function's own confirmed real signature - see game/fn_80062300.c) and
 * returns TRUE, else returns FALSE.
 */
s32 CompareAndTriggerHeight(void *a, void *b) {
    if (*(f32 *) ((u8 *) a + 0x3C) < *(f32 *) ((u8 *) b + 0x3C)) {
        fn_80062350(a);
        return 1;
    }
    return 0;
}
