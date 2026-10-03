#ifndef GAME_SPAWNSFXACTOR_H
#define GAME_SPAWNSFXACTOR_H

#include <dolphin/types.h>
#include "game/Actor.h"

Actor *SpawnSfxActor(s32 fxid, Actor *parent, f32 range, s32 maxVol, s32 tag);

#endif
