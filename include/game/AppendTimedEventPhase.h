#ifndef GAME_APPENDTIMEDEVENTPHASE_H
#define GAME_APPENDTIMEDEVENTPHASE_H

#include <dolphin/types.h>
#include "game/Actor.h"

void AppendTimedEventPhase2(Actor *actor, f32 time);
void AppendTimedEventPhase1(Actor *actor, f32 time);
void AppendTimedEventPhase0(Actor *actor, f32 time);
void AppendTimedEventPhase3(Actor *actor, f32 time);

#endif
