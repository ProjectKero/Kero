#include <dolphin/types.h>
#include "game/MaybeLerpScreenFadeOverlay.h"

/**
 * @note Address: 0x80140FC4
 * @note Size: 0x30
 *
 * Real paired-single RGBA lerp: `out4 = in4 + (end4 - in4) * t`, computed
 * as 2 lots of `ps_sub`/`ps_madds0` (each paired-single op covers 2
 * floats, 4 floats total). `t` is a genuine 4th argument passed in `f1` -
 * the previously-existing local externs for this function (3 different
 * call sites across game/LevelStateUpdate.c/LevelStateUpdateAttractMode.c/
 * LevelStateUpdateStrokePlay.c, plus this file's own now-superseded header)
 * all dropped it entirely - a real missing-argument bug, found and fixed
 * here and at every one of those call sites (each already has a local `t`
 * in scope with the exact right semantics - elapsed/duration - that was
 * simply never threaded through). See game/MaybeDrawScreenFadeOverlay.c for
 * the confirmed real caller/consumer of the lerped color.
 *
 * Matching.
 */
void MaybeLerpScreenFadeOverlay(register f32 *out4, register f32 *in4, register f32 *end4, register f32 t) {
    register f32 ps0, ps1, ps2, ps3, ps4;
    asm {
        psq_l ps0, 0(in4), 0, 0
        fmr ps4, t
        psq_l ps2, 0(end4), 0, 0
        psq_l ps1, 8(in4), 0, 0
        ps_sub ps2, ps2, ps0
        psq_l ps3, 8(end4), 0, 0
        ps_sub ps3, ps3, ps1
        ps_madds0 ps2, ps2, ps4, ps0
        ps_madds0 ps3, ps3, ps4, ps1
        psq_st ps2, 0(out4), 0, 0
        psq_st ps3, 8(out4), 0, 0
    }
}
