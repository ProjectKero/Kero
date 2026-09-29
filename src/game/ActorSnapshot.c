#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ActorSnapshot.h"
#include "game/AlignedMtx44.h"
#include "game/AnimSkeleton.h"
#include "game/QuatMath.h"
#include "game/QuatToMtx44.h"

extern const f32 lbl_8029C8D8; /* 0.0f */
extern const f32 lbl_8029C8DC; /* 1.0f */

/**
 * @note Address: 0x800071FC
 * @note Size: 0x114
 * @note Match: 100% (fuzzy)
 *
 * Puts the actor back as `snapshot` recorded it: the render slot's pose,
 * animation, flags and root motion (posing the skeleton at the restored
 * animation time), the actor's position and its basis rows, which are the
 * columns of the matrix of the recorded quaternion.
 */
void RestoreActorSnapshot(ActorSnapshot *snapshot, Actor *actor, RenderSlotExtraData *extra) {
    AlignedMtx44 m;

    extra->pose = snapshot->pose;
    extra->animIndex = snapshot->animIndex;
    extra->animTime = snapshot->animTime;
    extra->flags = snapshot->flags;
    extra->rootPos = snapshot->rootPos;
    extra->rootDelta = snapshot->rootDelta;
    PoseAnimSkeleton(extra->skeleton, extra->animIndex & 0x7FFF, extra->animTime);
    actor->pos = snapshot->pos;
    QuatToMtx44(m.m, (f32 *) &snapshot->rot);
    actor->rot[0].x = m.m[0][0];
    actor->rot[0].y = m.m[1][0];
    actor->rot[0].z = m.m[2][0];
    actor->rot[1].x = m.m[0][1];
    actor->rot[1].y = m.m[1][1];
    actor->rot[1].z = m.m[2][1];
    actor->rot[2].x = m.m[0][2];
    actor->rot[2].y = m.m[1][2];
    actor->rot[2].z = m.m[2][2];
}

/**
 * @note Address: 0x80007310
 * @note Size: 0x110
 * @note Match: 100% (fuzzy)
 *
 * Records the actor's pose in `snapshot`; RestoreActorSnapshot's inverse. The
 * basis goes through a matrix whose columns are the actor's basis rows.
 */
void SaveActorSnapshot(ActorSnapshot *snapshot, Actor *actor, RenderSlotExtraData *extra) {
    AlignedMtx44 m;

    snapshot->pose = extra->pose;
    snapshot->animIndex = extra->animIndex;
    snapshot->animTime = extra->animTime;
    snapshot->flags = extra->flags;
    snapshot->rootPos = extra->rootPos;
    snapshot->rootDelta = extra->rootDelta;
    snapshot->pos = actor->pos;
    m.m[0][0] = actor->rot[0].x;
    m.m[0][1] = actor->rot[1].x;
    m.m[0][2] = actor->rot[2].x;
    m.m[0][3] = lbl_8029C8D8;
    m.m[1][0] = actor->rot[0].y;
    m.m[1][1] = actor->rot[1].y;
    m.m[1][2] = actor->rot[2].y;
    m.m[1][3] = lbl_8029C8D8;
    m.m[2][0] = actor->rot[0].z;
    m.m[2][1] = actor->rot[1].z;
    m.m[2][2] = actor->rot[2].z;
    m.m[2][3] = lbl_8029C8D8;
    m.m[3][0] = lbl_8029C8D8;
    m.m[3][1] = lbl_8029C8D8;
    m.m[3][2] = lbl_8029C8D8;
    m.m[3][3] = lbl_8029C8DC;
    Mtx44ToQuat(&snapshot->rot, m.m);
}
