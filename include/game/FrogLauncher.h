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

#endif
