#ifndef GAME_ELECTRICBALL_H
#define GAME_ELECTRICBALL_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"

void DrawJitteredShapePrimitive(Actor *node, void *item);

void DrawShimmerShapePrimitive(Actor *node, void *item);

void TickElectricBall(Scene *scene, Actor *actor);

void StartElectricBall(Actor *ctx, Actor *link, f32 duration);

void InitElectricBall(Actor *owner, Actor *other);

/* The texture coordinate pair DrawJitteredShapePrimitive is jittering. */
extern f32 g_uvJitterScratch[2];

#endif
