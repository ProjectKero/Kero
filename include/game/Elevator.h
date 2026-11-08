#ifndef GAME_ELEVATOR_H
#define GAME_ELEVATOR_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/Scene.h"

BOOL BindElevatorFace(Actor *node, void *item);

/* Hit handler of an Elevator (ACTOR_CODE_ELEVATOR); DispatchActorHit passes (target, mover,
 * moverPos) to every subtype's handler, this one ignores the position. */
s32 HitElevator(Actor *target, Actor *mover, Vec *moverPos);

void TickElevator(Scene *scene, Actor *actor);
void AppendElevatorWaypoint(Actor *actor, Vec *pos);
Actor *InitElevator(Actor *actor, s32 launchAngle, f32 launchSpeed, f32 speed);

#endif
