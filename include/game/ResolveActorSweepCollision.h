#ifndef GAME_RESOLVEACTORSWEEPCOLLISION_H
#define GAME_RESOLVEACTORSWEEPCOLLISION_H

#include <dolphin/types.h>

s32 ResolveActorSweepCollision(void *self, void *other, s32 canStepUp, f32 threshold, f32 yPad);

#endif
