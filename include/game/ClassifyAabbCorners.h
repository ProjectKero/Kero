#ifndef GAME_CLASSIFYAABBCORNERS_H
#define GAME_CLASSIFYAABBCORNERS_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/PlaneOutcode.h"

s32 ClassifyAabbCorners(Vec *corners, s32 planeCount, Plane *planes);
s32 ClassifyNodeWorldAabbCorners(void *arg0, void *node, s32 planeCount, Plane *planes);

#endif
