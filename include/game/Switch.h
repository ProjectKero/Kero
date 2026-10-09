#ifndef GAME_SWITCH_H
#define GAME_SWITCH_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/Scene.h"

BOOL TryPickUpItem(Actor *carrier, Actor *item);

/* Subtype hit handler, called by game/DispatchActorHit.c's dispatcher with the
 * same triple every subtype handler there takes; `moverPos` is never read. */
BOOL HitSwitch(Actor *target, Actor *mover, Vec *moverPos);

void TickSwitch(Scene *scene, Actor *actor);
Actor *InitSwitch(Actor *owner, Actor *partner);

#endif
