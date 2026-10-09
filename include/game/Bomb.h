#ifndef GAME_BOMB_H
#define GAME_BOMB_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"

BOOL SetActorExtraDataByteAsTevColor0(Actor *node, void *item);

/* Starts `ctx`'s hit reaction, caused by `source`. */
void StartHitReaction(Actor *ctx, Actor *source);

void TickBomb(Scene *scene, Actor *actor);
void ClearActorExtraDataFlag0x2At0x22(Actor *actor);
void RestoreActorScaleAndFlags(Actor *actor);
void InitBomb(s32 a, f32 b);

#endif
