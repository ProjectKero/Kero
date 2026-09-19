#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <dolphin/mtx.h>
#include "game/Mtx44Identity.h"
#include "game/SinCosPoly.h"
#include "game/fn_80062460.h"

extern Mtx44 lbl_80263D50; /* real Mtx44 - see game/DolphinRuntimeState.c (declared u8[0x40] there) */
extern f32 lbl_8029C0C8; /* see game/OSInternalStateGap1a.c (declared u8[0x8] there) */

/**
 * @note Address: 0x80062460
 * @note Size: 0x80
 * @note Match: 100% (fuzzy)
 *
 * Called once per frame from UpdateLevelState: rebuilds lbl_80263D50 as a
 * Z rotation by 0.2 * g_actorManager->field0x00.
 */
void fn_80062460(void) {
    f32 sinV;
    f32 cosV;

    Mtx44Identity(lbl_80263D50);
    SinCosPoly(&sinV, &cosV, 0.2f * g_actorManager->field0x00);

    lbl_80263D50[0][0] = cosV;
    lbl_80263D50[0][1] = sinV;
    lbl_80263D50[1][0] = -sinV;
    lbl_80263D50[1][1] = cosV;
    lbl_80263D50[2][1] = (lbl_80263D50[2][0] = 0.5f);

    lbl_8029C0C8 = g_actorManager->field0x00;
}
