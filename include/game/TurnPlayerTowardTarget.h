#ifndef _GAME_TURNPLAYERTOWARDTARGET
#define _GAME_TURNPLAYERTOWARDTARGET

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/BuildLookAtMtx44.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/GameState.h"
#include "game/PsVec.h"
#include "game/SetActorRotFromMtxColumns.h"
#include "game/SharedConstants.h"
#include "game/UnitAxes.h"

/* Stroke play's turn of a player's frog and its attached parts toward the aim
 * target at `ctx+0x2DC` (AimPlayerAtTarget makes the same turn). The includers
 * raise the inline limits with `#pragma inline_max_size`. */
static inline void TurnPlayerTowardTarget(void *ctx_, s32 playerIndex) {
    u8 *ctx = (u8 *) ctx_;
    PlayerRecord *players = (PlayerRecord *) ctx_;
    Actor *frog = players[playerIndex].field0x24;
    Actor *model;
    Mtx44 look;
    Vec toTarget;
    Vec target;
    s32 i;

    target.x = *(f32 *) (ctx + 0x2DC);
    target.y = frog->pos.y;
    target.z = *(f32 *) (ctx + 0x2E4);
    BuildLookAtMtx44(look, &frog->pos, &target, &g_unitAxes[1]);
    SetActorRotFromMtxColumns(frog, look);
    SubVec(&toTarget, (Vec *) (ctx + 0x2DC), &frog->pos);
    players[playerIndex].targetDistance = ComputeDistance3D(&toTarget.x);

    model = players[playerIndex].field0x18[0];
    SetActorRotFromMtxColumns(model, look);
    ScaleAddVec(&model->pos, &model->rot[0], lbl_8029E8C0, &model->pos);
    i = 0;
    while ((model = players[playerIndex].field0x18[i + 1]) != NULL && i < 2) {
        i++;
        SetActorRotFromMtxColumns(model, look);
        ScaleAddVec(&model->pos, &model->rot[0], lbl_8029E8C0, &model->pos);
    }
}

#endif
