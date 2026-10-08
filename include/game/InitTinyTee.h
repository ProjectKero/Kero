#ifndef GAME_INITTINYTEE_H
#define GAME_INITTINYTEE_H

#include <dolphin/types.h>
#include "game/Actor.h"

Actor *InitTinyTee(Actor *actor, Actor *link, s32 event, s32 childKind, u16 shapeA, u16 shapeB, u16 shapeC,
                       u16 shapeD, u16 shapeE, u16 shapeF, u16 shapeG);

#endif
