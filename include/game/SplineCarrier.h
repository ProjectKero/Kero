#ifndef GAME_SPLINECARRIER_H
#define GAME_SPLINECARRIER_H

#include <dolphin/types.h>
#include "game/ActorStateContext.h"
#include "game/Scene.h"
#include "game/DinoBirdExtraData.h"

s32 UpdateDinoBirdState(Scene *scene, void *unused, DinoBirdExtraData *ctx, OwnerStateExtraData *owner);

s32 UpdateDinoBirdRideState(Scene *scene, void *unused, DinoBirdExtraData *ctx, OwnerStateExtraData *owner);

s32 UpdateDinoBirdWaitState(Scene *scene, void *unused, DinoBirdExtraData *ctx, OwnerStateExtraData *owner);

s32 UpdateDinoBirdCatchState(Scene *scene, Actor *actor, DinoBirdExtraData *ctx, OwnerStateExtraData *owner);

#endif
