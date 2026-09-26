#include <dolphin/types.h>
#include "game/CosPoly.h"
#include "game/EvaluateEasingCurve.h"
#include "game/SinPoly.h"
#include "game/fabsf.h"

extern f32 kMtxExpandZero; /* 0.0f */
extern f32 kMtxExpandOne;  /* 1.0f */
extern f32 lbl_8029D328;   /* 2.0f */
extern f32 lbl_8029D32C;   /* 3.0f */
extern f32 lbl_8029D330;   /* pi */
extern f32 lbl_8029D334;   /* 0.5f */
extern f32 lbl_8029BFE8;   /* smallest usable duration */

/**
 * @note Address: 0x8004298C
 * @note Size: 0xFC
 *
 * Maps time `t` in a `duration`-long ease onto 0..1 with curve `type`:
 * 0 (and unknown types) linear, 1 smoothstep (3t^2 - 2t^3), 2 sine
 * ease-out, 3 cosine ease-in. Types 0 and 1 run there and back over two
 * durations; `t` wraps after that.
 *
 * NonMatching: the sine/cosine arguments load pi and 0.5 into each
 * other's registers (the same residual as DrawScreenFadeOverlay).
 */
f32 EvaluateEasingCurve(s32 type, f32 t, f32 duration) {
    if (t > duration) {
        f32 period = lbl_8029D328 * duration;

        if (t >= period) {
            t -= period;
        }
    }
    if (fabsf(duration) > lbl_8029BFE8) {
        t = t / duration;
    } else {
        t = kMtxExpandZero;
    }
    switch (type) {
    default:
    case 0:
        if (t > kMtxExpandOne) {
            t = lbl_8029D328 - t;
        }
        break;
    case 1:
        if (t > kMtxExpandOne) {
            t = lbl_8029D328 - t;
        }
        t = (lbl_8029D32C - lbl_8029D328 * t) * (t * t);
        break;
    case 2:
        t = SinPoly(lbl_8029D330 * t * lbl_8029D334);
        break;
    case 3:
        t = kMtxExpandOne - CosPoly(lbl_8029D330 * t * lbl_8029D334);
        break;
    }
    return t;
}
