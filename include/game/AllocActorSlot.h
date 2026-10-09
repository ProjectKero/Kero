#ifndef _GAME_ALLOCACTORSLOT
#define _GAME_ALLOCACTORSLOT

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorPool.h"
#include "game/SetActorPoolShapeTable.h"

Actor *AllocActorSlot(ActorPool *pool);

#endif
