#ifndef GAME_FINDCHILDACTORBYTYPE_H
#define GAME_FINDCHILDACTORBYTYPE_H

#include <dolphin/types.h>

struct Actor;

void *FindChildActorByType(struct Actor *owner, s32 kind);

#endif
