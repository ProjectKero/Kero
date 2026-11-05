#ifndef GAME_FROGLAUNCHER_H
#define GAME_FROGLAUNCHER_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"
#include <dolphin/mtx.h>
#include "game/MotionTrailBuffer.h"

void TickFrogLauncher(Scene *scene, Actor *actor);

BOOL TrailDecalPrimitiveHook(Actor *node, void *item);

Actor *InitFrogLauncher(Actor *curve, Actor *landing);

extern MotionTrailBuffer g_motionTrailBuffer;

void SetFrogLauncherAimPoint(Actor *actor, f32 *vec);

/* Queues `actor` with a `time` on g_motionTrailBuffer; TickFrogLauncher
 * drains the queue into the actor history. */
void AppendMotionTrailActor(Actor *actor, f32 time);

#endif
