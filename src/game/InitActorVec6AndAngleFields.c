#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/InitActorVec6AndAngleFields.h"
#include "game/SetDirectionBasisLookAt.h"
#include "game/QuatMath.h"
#include "game/UnitAxes.h"

/**
 * @note Address: 0x800BCB44
 * @note Size: 0xB0
 * @note Match: 100% (fuzzy)
 *
 * `vec3` (4th argument) is never read by this function's own body - it's
 * forwarded untouched straight into the SetDirectionBasisLookAt call below. Its real
 * value: this function's sole known caller, game/ActorEventHandlerCluster_80028138.c's
 * own OpInitActorVec6AndAngleFields, builds a 6-float local array and
 * passes its first 3 floats as `vec6` and its last 3 floats as `vec3`.
 *
 * Copies `vec6`'s own 3 words into `actor`'s own +0x350/+0x354/+0x358,
 * then self-copies `actor`'s own +0x0/+0x4/+0x8 into its own
 * +0x35c/+0x360/+0x364. Calls SetDirectionBasisLookAt(stack-local 0x30-byte buffer,
 * vec6, vec3, &g_unitAxes[1]), then Mtx33ToQuat(actor+0x380, that
 * stack-local buffer) and Mtx33ToQuat(actor+0x370, actor+0xc). Finally
 * sets actor's own +0x390=0.0f, +0x394=`angle`, +0x2f0=0xe, +0x2f1=0 -
 * the same large "actor init" struct game/fn_800BCBF8.c's own sibling
 * setter touches (a different +0x2f0 mode value, 0x11 there vs 0xe here).
 */
typedef struct Word2 {
    s32 lo, hi;
} Word2;

void InitActorVec6AndAngleFields(void *actor, f32 *vec6, f32 angle, f32 *vec3) {
    u8 *a = (u8 *) actor;
    f32 *yAxis = &g_unitAxes->x;
    f32 stack[12];

    *(Word2 *) (a + 0x350) = *(Word2 *) vec6;
    yAxis += 3;
    *(s32 *) (a + 0x358) = *(s32 *) ((u8 *) vec6 + 8);

    *(Word2 *) (a + 0x35C) = *(Word2 *) a;
    *(s32 *) (a + 0x364) = *(s32 *) (a + 8);

    SetDirectionBasisLookAt((DirectionBasis *) stack, (Vec *) vec6, (Vec *) vec3, (Vec *) yAxis);
    Mtx33ToQuat((Quaternion *) (a + 0x380), *(Mtx33 *) stack);
    Mtx33ToQuat((Quaternion *) (a + 0x370), *(Mtx33 *) (a + 0xC));

    *(f32 *) (a + 0x390) = kZeroInitDefault;
    *(f32 *) (a + 0x394) = angle;
    a[0x2F0] = 0xE;
    a[0x2F1] = 0;
}
