#ifndef GAME_PROXIMITYGADGETCONTEXT_H
#define GAME_PROXIMITYGADGETCONTEXT_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorCode29ExtraData.h"

typedef ActorCode29ExtraData ProximityGadgetContext;

/* How close the player has to be, per tier (set by StoreIndexedRingEntryAndField). */
extern f32 g_proximityTierRadii[4];

#endif
