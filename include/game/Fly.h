#ifndef GAME_FLY_H
#define GAME_FLY_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"

void DrawFlySprite(Actor *node, void *item);

void ReleaseFly(struct Actor *fly);

void TickFly(Scene *scene, Actor *actor);

void EatFly(Actor *fly);

s32 GetFlyKind(Actor *actor);

void InitFly(Actor *actor, s32 kind, s32 mirrored);

void ResetFlyKindCounts(void);

extern s32 g_flyKind1Count;

extern s32 g_flyKind2Count;

#endif
