#ifndef GAME_ACTORCODE09_H
#define GAME_ACTORCODE09_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include <dolphin/mtx.h>
#include "game/Scene.h"

struct FlickerTextureAnimation;

void DrawLightningBolt(Actor *node, void *item);
Actor *SpawnCloudLightning(Actor *owner, s32 *handles);
Actor *SpawnScaledActorCopy(Actor *source, Actor *model, s32 *slotIds);
void StepFlickerTexture(void *owner, struct FlickerTextureAnimation *rec, f32 dt);
s32 HitCloud(Actor *target, Actor *mover, Vec *moverPos);
s32 TickCloud(Scene *scene, Actor *actor);
void ResumeCloud(Actor *actor);
void PauseCloud(Actor *actor);
Actor *InitCloud(Actor *actor, s32 eventCode, s32 order, u16 first, u16 second, u16 third);

#endif
