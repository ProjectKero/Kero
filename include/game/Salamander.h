#ifndef GAME_SALAMANDER_H
#define GAME_SALAMANDER_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include <dolphin/mtx.h>
#include "game/Scene.h"

/* The rate SteerHeadingToward turns a heading at, per unit of difference. */
extern f32 kSteerRate;

void TickWaterSplash(Scene *scene, Actor *actor);
void StartWaterSplash(Actor *actor, Actor *parent, Vec *offset);
void AppendWaterSplashFrame(Actor *splash, Actor *frame, s32 duration, s32 color);
Actor *InitWaterSplash(Actor *node);
void TickSalamander(Scene *scene, Actor *actor);
void AddSalamanderBonusBubble(struct Actor *actor, struct Actor *holder);
void SetSalamanderPoint(Actor *ctx, void *values, s32 mode);
Actor *SpawnSalamanderController(Actor *parent);

#endif
