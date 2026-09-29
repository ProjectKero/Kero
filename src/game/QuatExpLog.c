#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Atan2Poly.h"
#include "game/CosPoly.h"
#include "game/FastSqrt.h"
#include "game/FloatEpsilon.h"
#include "game/QuatExpLog.h"
#include "game/SharedConstants.h"
#include "game/SinPoly.h"

extern const f32 lbl_8029C898; /* 0.0f */

/**
 * @note Address: 0x80142768
 * @note Size: 0xF8
 * @note Match: 100% (fuzzy)
 *
 * exp of the pure quaternion whose vector part is `q`'s x/y/z (its w is
 * ignored): with `len` the length of that vector, the result is
 * (v * sin(len) / len, cos(len)), or (v, cos(len)) when `len` is too small
 * to divide by.
 */
Quaternion *QuatExp(Quaternion *dst, Quaternion *q) {
    f32 len = FastSqrt(q->x * q->x + q->y * q->y + q->z * q->z);
    f32 scale;

    if (len > kFloatEpsilon) {
        scale = SinPoly(len) / len;
    } else {
        scale = kFloatOne;
    }
    dst->x = q->x * scale;
    dst->y = q->y * scale;
    dst->z = q->z * scale;
    dst->w = CosPoly(len);
    return dst;
}

/**
 * @note Address: 0x80142860
 * @note Size: 0xF0
 * @note Match: 100% (fuzzy)
 *
 * log of a unit quaternion: the vector part scaled by atan2(len, w) / len,
 * where `len` is its length (left unscaled by 0 when `len` is not
 * positive), with w set to 0.
 */
Quaternion *QuatLog(Quaternion *dst, Quaternion *q) {
    f32 len = FastSqrt(q->x * q->x + q->y * q->y + q->z * q->z);
    f32 angle = Atan2Poly(len, q->w);

    if (len > lbl_8029C898) {
        len = angle / len;
    }
    dst->x = q->x * len;
    dst->y = q->y * len;
    dst->z = q->z * len;
    dst->w = lbl_8029C898;
    return dst;
}
