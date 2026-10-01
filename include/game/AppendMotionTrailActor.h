#ifndef _GAME_APPENDMOTIONTRAILACTOR
#define _GAME_APPENDMOTIONTRAILACTOR

#include <dolphin/types.h>
#include "game/Actor.h"

/* Queues `actor` with a `time` on g_motionTrailBuffer; DispatchChampionBallMarker
 * drains the queue into the actor history. */
void AppendMotionTrailActor(Actor *actor, f32 time);

#endif
