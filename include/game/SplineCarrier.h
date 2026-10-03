#ifndef GAME_SPLINECARRIER_H
#define GAME_SPLINECARRIER_H

#include <dolphin/types.h>
#include "game/ActorStateContext.h"
#include "game/Scene.h"
#include "game/SplineCarrierContext.h"

s32 UpdateSplineCarrierState(Scene *scene, void *unused, SplineCarrierContext *ctx, OwnerStateExtraData *owner);

s32 UpdateSplineCarrierRideState(Scene *scene, void *unused, SplineCarrierContext *ctx, OwnerStateExtraData *owner);

s32 UpdateSplineCarrierWaitState(Scene *scene, void *unused, SplineCarrierContext *ctx, OwnerStateExtraData *owner);

s32 UpdateSplineCarrierCatchState(Scene *scene, Actor *actor, SplineCarrierContext *ctx, OwnerStateExtraData *owner);

#endif
