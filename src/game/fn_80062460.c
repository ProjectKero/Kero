#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <dolphin/mtx.h>
#include "game/Mtx44Identity.h"
#include "game/SinCosPoly.h"
#include "game/fn_80062460.h"

extern f32 kZeroPointTwo; /* .sdata2 angular-speed scale */
extern f32 kZeroPointFive; /* .sdata2 constant written into dst[2][0]/dst[2][1] */
extern Mtx44 lbl_80263D50; /* real Mtx44 - see game/DolphinRuntimeState.c (declared u8[0x40] there) */
extern f32 lbl_8029C0C8; /* see game/OSInternalStateGap1a.c (declared u8[0x8] there) */

/**
 * @note Address: 0x80062460
 * @note Size: 0x80
 * @note Match: 100% (fuzzy)
 *
 * Called once per frame from `UpdateLevelState` with no arguments.
 * Builds a Z-axis (XY-plane) rotation submatrix into `lbl_80263D50`
 * (a real Mtx44: `dst[0][0]=cos, dst[0][1]=sin, dst[1][0]=-sin,
 * dst[1][1]=cos`) from an angle of `kZeroPointTwo * *(f32 *)
 * g_actorManager` - a fixed per-frame angular speed scaling whatever
 * f32 lives at `g_actorManager`'s own offset 0. Additionally stamps
 * `kZeroPointFive` into `dst[2][0]`/`dst[2][1]` (not part of
 * the standard rotation submatrix pattern, but real retail behavior)
 * and mirrors the same `g_actorManager` offset-0 f32 into
 * `lbl_8029C0C8`. The `dst[2][0]`/`dst[2][1]` stamp is a single
 * chained assignment (`dst[2][1] = (dst[2][0] = kZeroPointFive);`), not
 * 2 separate statements - do not split it.
 */
void fn_80062460(void) {
    f32 sinV;
    f32 cosV;

    Mtx44Identity(lbl_80263D50);
    SinCosPoly(&sinV, &cosV, kZeroPointTwo * g_actorManager->field0x00);

    lbl_80263D50[0][0] = cosV;
    lbl_80263D50[0][1] = sinV;
    lbl_80263D50[1][0] = -sinV;
    lbl_80263D50[1][1] = cosV;
    lbl_80263D50[2][1] = (lbl_80263D50[2][0] = kZeroPointFive);

    lbl_8029C0C8 = g_actorManager->field0x00;
}
