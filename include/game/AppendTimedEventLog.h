#ifndef GAME_APPENDTIMEDEVENTLOG_H
#define GAME_APPENDTIMEDEVENTLOG_H

#include <dolphin/types.h>
#include "game/Actor.h"

void AppendTimedEventLog3(Actor *actor, f32 time);
void AppendTimedEventLog2(Actor *actor, f32 time);
void AppendTimedEventLog1(Actor *actor, f32 time);
void AppendTimedEventLog0(Actor *actor, f32 time);

#endif
