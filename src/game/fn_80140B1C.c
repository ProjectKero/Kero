#include <dolphin/types.h>
#include "game/fn_80140B1C.h"

/**
 * @note Address: 0x80140B1C
 * @note Size: 0x30
 *
 * Confirmed via ground-truth disasm. Paired-single (Gekko SIMD) lerp:
 * `dest[i] = a[i] + t * (b[i] - a[i])` for i=0..2 (a real Vec3, NOT 4
 * floats - the `+0x8` loads/stores use quantized-load "single" mode
 * (`W=1`), loading/storing only ONE real float each with a hardware-
 * supplied dummy `1.0` in the unused paired lane, confirmed by matching
 * retail's exact `psq_l ..., 1, qr0` encoding, not the `W=0` "paired"
 * form used for the `+0x0` x/y pair). m2c can't decode `ps_*` math (see
 * kero_ps_math_asm_blocks memory) - hand-transcribed directly from
 * disasm, matching the same `psq_l`/`ps_sub`/`ps_madds0`/`psq_st` shape
 * already established project-wide for this class of function (e.g.
 * game/HubTransitionUpdate.c's own ScaleBoxAboutCenterAndDraw). Sole
 * known caller (game/MaybeUpdateCourseSelectPlanetTilt.c) was missing
 * its own real 4th argument until this landing - the immediately
 * preceding `GetHermiteWeight01(...)` call's result was being discarded
 * as a separate, orphaned statement (an m2c-era dropped-argument bug,
 * same class already documented elsewhere in this project) - now
 * plumbed through as `t`.
 */
void fn_80140B1C(void *dest, void *a, void *b, f32 t) {
    register void *d = dest;
    register void *ra = a;
    register void *rb = b;
    register f32 rt = t;
    register f32 p0, p1, pa, pb;

    asm {
        psq_l p0, 0(ra), 0, 0
        psq_l pa, 0(rb), 0, 0
        psq_l p1, 8(ra), 1, 0
        ps_sub pa, pa, p0
        psq_l pb, 8(rb), 1, 0
        ps_sub pb, pb, p1
        ps_madds0 pa, pa, rt, p0
        ps_madds0 pb, pb, rt, p1
        psq_st pa, 0(d), 0, 0
        psq_st pb, 8(d), 1, 0
    }
}
