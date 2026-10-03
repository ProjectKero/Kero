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
 * target (AimPlayerAtTarget makes the same turn). The includers
 * raise the inline limits with `#pragma inline_max_size`. */
static inline void TurnPlayerTowardTarget(LevelData *level, s32 playerIndex) {
    Actor *frog = level->playerStates[playerIndex].frog;
    Actor *model;
    Mtx44 look;
    Vec toTarget;
    Vec target;
    s32 i;

    target.x = level->aimTarget.x;
    target.y = frog->pos.y;
    target.z = level->aimTarget.z;
    BuildLookAtMtx44(look, &frog->pos, &target, &g_unitAxes[1]);
    SetActorRotFromMtxColumns(frog, look);
    SubVec(&toTarget, &level->aimTarget, &frog->pos);
    level->playerStates[playerIndex].targetDistance = ComputeDistance3D(&toTarget.x);

    model = level->playerStates[playerIndex].parts[0];
    SetActorRotFromMtxColumns(model, look);
    ScaleAddVec(&model->pos, &model->rot[0], -0.5f, &model->pos);
    i = 0;
    while ((model = level->playerStates[playerIndex].parts[i + 1]) != NULL && i < 2) {
        i++;
        SetActorRotFromMtxColumns(model, look);
        ScaleAddVec(&model->pos, &model->rot[0], -0.5f, &model->pos);
    }
}

#endif
