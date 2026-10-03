#ifndef _GAME_ACCUMULATESWEEPAGAINSTFACERECORDLIST
#define _GAME_ACCUMULATESWEEPAGAINSTFACERECORDLIST

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

s32 AccumulateSweepAgainstFaceRecordList(Actor *node, Actor *actor, Vec *target, Vec *hitPosOut, f32 threshold);

#endif
