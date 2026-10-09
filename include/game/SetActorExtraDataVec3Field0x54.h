#ifndef GAME_SETACTOREXTRADATAVEC3FIELD0X54_H
#define GAME_SETACTOREXTRADATAVEC3FIELD0X54_H

#include <dolphin/types.h>
#include "game/Actor.h"

void SetActorExtraDataVec3Field0x54(Actor *actor, f32 *vec);

/* Queues `actor` with a `time` on g_motionTrailBuffer; TickFrogLauncher
 * drains the queue into the actor history. */
void AppendMotionTrailActor(Actor *actor, f32 time);

#endif
