#ifndef GAME_PAIREDTIMEDEVENTLOG_H
#define GAME_PAIREDTIMEDEVENTLOG_H

#include <dolphin/types.h>
#include "game/Actor.h"

void AppendPairedTimedEvent1(Actor *idA, Actor *idB, f32 time);
void AddBlackHoleIdleFramePair(Actor *idA, Actor *idB, f32 time);

#endif
