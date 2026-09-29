#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildLookAtMtx44.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/GameState.h"
#include "game/PsVec.h"
#include "game/SharedConstants.h"
#include "game/UnitAxes.h"
#include "game/AimPlayerAtTarget.h"

/* Sets `actor`'s rotation basis from the columns of `m`. */
static inline void SetActorRotFromMtxColumns(Actor *actor, Mtx44 m) {
    actor->rot[0].x = m[0][0];
    actor->rot[0].y = m[1][0];
    actor->rot[0].z = m[2][0];
    actor->rot[1].x = m[0][1];
    actor->rot[1].y = m[1][1];
    actor->rot[1].z = m[2][1];
    actor->rot[2].x = m[0][2];
    actor->rot[2].y = m[1][2];
    actor->rot[2].z = m[2][2];
}

/**
 * @note Address: 0x80008FAC
 * @note Size: 0x280
 *
 * Turns player `playerIndex` to face the level's target (ctx+0x2DC, at the
 * frog's own height): the frog (field0x24) gets the look-at rotation and
 * the player's targetDistance is updated; the character (field0x18[0])
 * and its two attached parts, when present, get the same rotation and step
 * half a unit along their own x axis.
 */
void AimPlayerAtTarget(void *ctx_, s32 playerIndex) {
    u8 *ctx = (u8 *) ctx_;
    PlayerRecord *players = (PlayerRecord *) ctx;
    Actor *frog = players[playerIndex].field0x24;
    Vec target;
    AlignedMtx44 look;
    Vec toTarget;
    Actor *model;

    target.x = *(f32 *) (ctx + 0x2DC);
    target.y = frog->pos.y;
    target.z = *(f32 *) (ctx + 0x2E4);
    BuildLookAtMtx44(look.m, &frog->pos, &target, &g_unitAxes[1]);
    SetActorRotFromMtxColumns(frog, look.m);
    SubVec(&toTarget, (Vec *) (ctx + 0x2DC), &frog->pos);
    players[playerIndex].targetDistance = ComputeDistance3D(&toTarget.x);

    model = players[playerIndex].field0x18[0];
    SetActorRotFromMtxColumns(model, look.m);
    ScaleAddVec(&model->pos, &model->rot[0], lbl_8029C8F0, &model->pos);
    if ((model = players[playerIndex].field0x18[1]) != NULL) {
        SetActorRotFromMtxColumns(model, look.m);
        ScaleAddVec(&model->pos, &model->rot[0], lbl_8029C8F0, &model->pos);
    }
    if ((model = players[playerIndex].field0x18[2]) != NULL) {
        SetActorRotFromMtxColumns(model, look.m);
        ScaleAddVec(&model->pos, &model->rot[0], lbl_8029C8F0, &model->pos);
    }
}
