#ifndef GAME_FLY_H
#define GAME_FLY_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"

/* A fly's variant (FlyExtraData.kind): it picks the sound and the sprite row, and what eating it does to the
 * frog's energy in the course scripts: normal sets GOOD, gold HIGH, poison DIZZY. InitFly rolls one for
 * FLY_KIND_RANDOM: normal 7 in 10, gold 2, poison 1. */
typedef enum FlyKind {
    FLY_KIND_NORMAL = 0,
    FLY_KIND_GOLD = 1,
    FLY_KIND_POISON = 2,
    FLY_KIND_RANDOM = 3
} FlyKind;


/* The fly's wing-beat frame for each sixteenth of its cycle. */
extern u8 g_flyFrameCycle[16];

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
