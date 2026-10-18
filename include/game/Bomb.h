#ifndef GAME_BOMB_H
#define GAME_BOMB_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"

BOOL ApplyBombGlowColor(Actor *actor, void *item);

/* Starts `ctx`'s hit reaction, caused by `source`. */
void StartHitReaction(Actor *ctx, Actor *source);

void TickBomb(Scene *scene, Actor *actor);
void DisableBombHold(Actor *actor);
void RestoreActorScaleAndFlags(Actor *actor);
void InitBomb(struct Actor *ctx, f32 launchSpeed);

#endif
