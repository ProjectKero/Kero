#ifndef GAME_ACTORCODE09_H
#define GAME_ACTORCODE09_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include <dolphin/mtx.h>
#include "game/StepFlickerTexture.h"
#include "game/Scene.h"

void DrawActorCode0FCurveStrip(Actor *node, void *item);
Actor *SpawnActorCode0FWithTextures(Actor *owner, s32 *handles);
Actor *SpawnScaledActorCopy(Actor *source, Actor *b, s32 *slotIds);
void StepFlickerTexture(void *owner, struct FlickerTextureMotion *rec, f32 dt);
s32 HitCloud(Actor *target, Actor *mover, Vec *moverPos);
s32 TickCloud(Scene *scene, Actor *actor);
void DecrementActorCounterByte0x1E_1(Actor *actor);
void IncrementActorCounterByte0x1E_1(Actor *actor);
Actor *InitCloud(Actor *actor, s32 b, s32 order, u16 first, u16 second, u16 third);

#endif
