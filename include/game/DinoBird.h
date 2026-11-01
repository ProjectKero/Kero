#ifndef GAME_DINOBIRD_H
#define GAME_DINOBIRD_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/RenderSlotExtraData.h"
#include "game/Scene.h"
#include "game/DinoBirdExtraData.h"
#include <dolphin/mtx.h>
#include "game/BuildSideBasisFromDirection.h"

/* Camera mode 6: the eye rides a looping spline path of the followed actor's path actor. */
void UpdateSceneViewPathFollow(SceneView *view, f32 dt);

void TickDinoBird(Scene *scene, Actor *actor);
s32 UpdateDinoBirdState(Scene *scene, Actor *unused, DinoBirdExtraData *ctx, RenderSlotExtraData *owner);
s32 UpdateDinoBirdRideState(Scene *scene, Actor *unused, DinoBirdExtraData *ctx, RenderSlotExtraData *owner);
s32 UpdateDinoBirdWaitState(Scene *scene, Actor *unused, DinoBirdExtraData *ctx, RenderSlotExtraData *owner);
s32 UpdateDinoBirdCatchState(Scene *scene, Actor *actor, DinoBirdExtraData *ctx, RenderSlotExtraData *owner);
void AddDinoBirdBonusBubble(Actor *actor, s32 value);
void AddDinoBirdLastSegmentChoice(Actor *actor, s32 value);
void AppendDinoBirdSecondPathPoint(struct Actor *actor, Vec *point, f32 knot);
void AppendDinoBirdPathPoint(struct Actor *actor, Vec *point, f32 knot);
Actor *InitDinoBird(Actor *source, Actor *target);
DirectionBasis *TurnBasisToward(DirectionBasis *basis, Vec *from, Vec *a, Vec *b, f32 turn);

#endif
