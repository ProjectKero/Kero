#include <dolphin/types.h>
#include "game/ConfigState.h"
#include "game/DolphinRuntimeState.h"


/**
 * @note Address: 0x80066E64
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * If `lbl_80263D90.active` is clear, returns 0. Otherwise returns
 * `lbl_80263D90.threshold >= lbl_80263D90.baseline` (a plain signed
 * comparison, real 0/1 boolean).
 */
s32 CompareConfigStateWords(s32 arg) {
    s32 a;
    s32 b;

    if (lbl_80263D90.active == 0) {
        return 0;
    }
    a = lbl_80263D90.threshold;
    b = lbl_80263D90.baseline;
    return a >= b;
}
