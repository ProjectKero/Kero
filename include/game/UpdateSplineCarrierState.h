#ifndef GAME_UPDATESPLINECARRIERSTATE_H
#define GAME_UPDATESPLINECARRIERSTATE_H

#include <dolphin/types.h>
#include "game/ActorStateContext.h"
#include "game/ActorTick.h"
#include "game/SplineCarrierContext.h"

s32 UpdateSplineCarrierState(ActorTick *tick, void *unused, SplineCarrierContext *ctx, OwnerStateExtraData *owner);

s32 UpdateSplineCarrierRideState(ActorTick *tick, void *unused, SplineCarrierContext *ctx, OwnerStateExtraData *owner);

s32 UpdateSplineCarrierWaitState(ActorTick *tick, void *unused, SplineCarrierContext *ctx, OwnerStateExtraData *owner);

s32 UpdateSplineCarrierCatchState(ActorTick *tick, Actor *actor, SplineCarrierContext *ctx, OwnerStateExtraData *owner);

#endif
