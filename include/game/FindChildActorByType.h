#ifndef GAME_FINDCHILDACTORBYTYPE_H
#define GAME_FINDCHILDACTORBYTYPE_H

#include <dolphin/types.h>
#include "game/Actor.h"

struct Actor;

struct Actor *FindChildActorByType(struct Actor *owner, s32 kind);

#endif
