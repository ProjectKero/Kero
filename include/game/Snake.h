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
void TickPieceBurstWait(Scene *scene, Actor *actor, SnakeState *state);
void SpawnPieceBurst(Scene *scene, Actor *actor, SnakeState *state);
void SetSnakeLaunch(Actor *actor, f32 a, f32 b);
void DecrementActorCounterByte0x1D_3(Actor *actor);
void IncrementActorCounterByte0x1D_3(Actor *actor);
void *InitSnake(void *source, void *node, s32 arg2, f32 farg0, f32 farg1);

#endif
