#ifndef GAME_SPAWNGIMMICKMODELS_H
#define GAME_SPAWNGIMMICKMODELS_H

#include <dolphin/types.h>
#include "game/Actor.h"

void SpawnGimmickModels(void);
void InitMysterySpace(Actor *ctx, Actor *link, f32 radius);
void InitMysterySpaceNoDecal(Actor *ctx, f32 radius);

/* 1-indexed value table read by SetMysterySpacePrize. */
extern Actor *g_gimmickModelActors[18];

#endif
