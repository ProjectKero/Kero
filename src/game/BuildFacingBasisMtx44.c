#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/BuildFacingBasisMtx44.h"
#include "game/PsVec.h"
#include "game/UnitAxes.h"
#include "game/Vec3NormalizeH.h"
#include "game/fabsf.h"

extern const f32 lbl_8029ED48; /* 0.0f */
extern const f32 kRenderSlotDefaultScale; /* 1.0f */

/**
 * @note Address: 0x800B08E8
 * @note Size: 0x114
 * @note Match: 100% (fuzzy)
 *
 * Row 2 is the horizontal part of whichever of the actor's second and third
 * basis rows points less up (so it is never nearly vertical), normalised;
 * row 1 is the world up axis; row 0 is row 1 crossed with row 2; row 3 is
 * (0, 0, 0, 1).
 */
void BuildFacingBasisMtx44(Mtx44 dst, Actor *actor) {
    if (fabsf(actor->rot[1].y) > fabsf(actor->rot[2].y)) {
        dst[2][0] = actor->rot[2].x;
        dst[2][1] = lbl_8029ED48;
        dst[2][2] = actor->rot[2].z;
        dst[2][3] = lbl_8029ED48;
    } else {
        dst[2][0] = actor->rot[1].x;
        dst[2][1] = lbl_8029ED48;
        dst[2][2] = actor->rot[1].z;
    }
    NormalizeVec3(dst[2]);
    dst[1][0] = g_unitAxes[1].x;
    dst[1][1] = g_unitAxes[1].y;
    dst[1][2] = g_unitAxes[1].z;
    dst[1][3] = lbl_8029ED48;
    dst[3][0] = lbl_8029ED48;
    dst[3][1] = lbl_8029ED48;
    dst[3][2] = lbl_8029ED48;
    dst[3][3] = kRenderSlotDefaultScale;
    CrossVec((Vec *) dst[1], (Vec *) dst[2], (Vec *) dst[0]);
}
