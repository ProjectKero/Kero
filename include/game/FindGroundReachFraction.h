#ifndef GAME_FINDGROUNDREACHFRACTION_H
#define GAME_FINDGROUNDREACHFRACTION_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/RenderSlotExtraData.h"

s32 FindGroundReachFraction(Actor *actor, RenderSlotExtraData *extra, f32 *dst, f32 reach);

#endif
