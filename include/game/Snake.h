#ifndef GAME_ACTORCODE0C_H
#define GAME_ACTORCODE0C_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include <dolphin/mtx.h>
#include "game/SnakeState.h"
#include "game/Scene.h"

s32 TickGrassBurst(Scene *scene, Actor *actor);
s32 HitSnake(Actor *target, Actor *mover, Vec *moverPos);
s32 TickSnake(Scene *scene, Actor *actor);
void TickSnakeAmbientWait(Scene *scene, Actor *actor, SnakeState *state);
void StartSnakePopUp(Scene *scene, Actor *actor, SnakeState *state);
void SetSnakeLaunch(Actor *actor, f32 launchSpeed, f32 launchLift);
void ResumeSnake(Actor *actor);
void PauseSnake(Actor *actor);
void *InitSnake(Actor *target, Actor *actor, s32 eventIndex, f32 aimX, f32 aimZ);

Actor *GetSnakeTarget(Actor *actor);

void DrawQuadBatchNode(Actor *node, void *item);

#endif
