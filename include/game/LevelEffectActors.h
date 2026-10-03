#ifndef GAME_LEVELEFFECTACTORS_H
#define GAME_LEVELEFFECTACTORS_H

#include <dolphin/types.h>
#include "game/Actor.h"

struct LevelData;
struct Scene;

void ReleaseLevelEffectActors(struct LevelData *level, struct Scene *scene);
void DrawLevelEffectActors(struct LevelData *level, struct Scene *scene);
void TickLevelEffectActorTrails(struct LevelData *level, struct Scene *scene);

/* The level's effect actor number `idx`, made on first use. */
Actor *GetLevelEffectActor(s32 idx);

#endif
