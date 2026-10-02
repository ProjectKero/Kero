#ifndef _GAME_FN_800CBDD4
#define _GAME_FN_800CBDD4

#include <dolphin/types.h>
#include "game/Actor.h"

Actor *SpawnPositionedSfxActor(s32 fxid, Actor *parent, f32 x, f32 y, f32 z, f32 range, s32 maxVol, s32 tag);

#endif
