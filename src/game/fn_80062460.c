#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Mtx44Identity.h"
#include "game/SinCosPoly.h"
#include "game/fn_80062460.h"

extern void *g_actorManager;
extern f32 lbl_8029DC50; /* .sdata2 angular-speed scale */
extern f32 lbl_8029DC54; /* .sdata2 constant written into dst[2][0]/dst[2][1] */
extern Mtx44 lbl_80263D50; /* real Mtx44 - see game/DolphinRuntimeState.c (declared u8[0x40] there) */
extern f32 lbl_8029C0C8; /* see game/OSInternalStateGap1a.c (declared u8[0x8] there) */

/**
 * @note Address: 0x80062460
 * @note Size: 0x80
 *
 * Called once per frame from `UpdateLevelState` with no arguments.
 * Builds a Z-axis (XY-plane) rotation submatrix into `lbl_80263D50`
 * (a real Mtx44, same `Mtx44Identity`+`SinCosPoly` idiom already
 * confirmed in game/BuildRotationMatrices.c's fn_80142080 - standard
 * `dst[0][0]=cos, dst[0][1]=sin, dst[1][0]=-sin, dst[1][1]=cos`) from
 * an angle of `lbl_8029DC50 * *(f32 *) g_actorManager` - i.e. a fixed
 * per-frame angular speed scaling whatever f32 lives at
 * `g_actorManager`'s own offset 0. Additionally stamps a constant
 * (`lbl_8029DC54`) into `dst[2][0]`/`dst[2][1]` (not part of the
 * standard rotation submatrix pattern - real retail behavior,
 * confirmed via disasm, not a guess) and mirrors the same
 * `g_actorManager` offset-0 f32 into `lbl_8029C0C8` (re-read fresh,
 * not cached from the multiply above - matches retail's own separate
 * `lwz`/`lfs`).
 *
 * TRUE 100% (decomp-permuter, base score 55 -> 0 at iteration 101): the
 * `dst[2][0]`/`dst[2][1]` stamp is a single chained assignment
 * (`dst[2][1] = (dst[2][0] = lbl_8029DC54);`) in the real source, not 2
 * separate statements - MWCC reuses the one `lbl_8029DC54` load for both
 * stores that way instead of re-reading it a 2nd time from .sdata2.
 */
void fn_80062460(void) {
    f32 sinV;
    f32 cosV;

    Mtx44Identity(lbl_80263D50);
    SinCosPoly(&sinV, &cosV, lbl_8029DC50 * *(f32 *) g_actorManager);

    lbl_80263D50[0][0] = cosV;
    lbl_80263D50[0][1] = sinV;
    lbl_80263D50[1][0] = -sinV;
    lbl_80263D50[1][1] = cosV;
    lbl_80263D50[2][1] = (lbl_80263D50[2][0] = lbl_8029DC54);

    lbl_8029C0C8 = *(f32 *) g_actorManager;
}
