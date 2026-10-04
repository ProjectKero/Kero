#ifndef _GAME_TESTVERTICALPROBEVSCOLLISIONNODE
#define _GAME_TESTVERTICALPROBEVSCOLLISIONNODE

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

s32 TestVerticalProbeVsActor(Actor *node, Actor *self, Vec *pos, Vec *out, f32 threshold);

#endif
