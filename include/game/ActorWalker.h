#ifndef GAME_ACTORWALKER_H
#define GAME_ACTORWALKER_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include <dolphin/mtx.h>
#include "game/Scene.h"
#include "game/RenderSlotExtraData.h"

void UpdateFollowerActor(Actor *actor, RenderSlotExtraData *extra, f32 dt);
void UpdateWalkerPose(Actor *actor, RenderSlotExtraData *extra, f32 dt);
void SetTargetIdAndFlag(void *ctx, s8 id);
void UpdateActorWalker(Actor *actor, RenderSlotExtraData *extra, f32 dt);

/* Whether the actor's current animation (3 to 6) has reached its model's
 * marker time; -1 for any other animation. */
s32 IsModelAnimPastMarker(Actor *actor);

/* Moves `actor` to `*pos`, adjusted against the level's collision; `pos`
 * (the actor's own pos, or where it wants to go) receives the result. */
void SettleYOnGround(Actor *actor, Vec *pos);

void SetActorExtraDataFields0x114And0x7E(void *actor, s16 field0x114, s16 field0x7E);
void SteerActorWithStick(Actor *node, s32 stickX, s32 stickY, SceneView *view);

#endif
