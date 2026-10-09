#ifndef GAME_GETMYSTERYSPACERADIUS_H
#define GAME_GETMYSTERYSPACERADIUS_H

#include <dolphin/types.h>
#include "game/Actor.h"

f32 GetMysterySpaceRadius(Actor *actor);
void SetActorPosFromExtraData(Actor *source, Actor *dest, f32 lift);

#endif
