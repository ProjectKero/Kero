#ifndef GAME_LAUNCHFROMORBIT_H
#define GAME_LAUNCHFROMORBIT_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorTick.h"
#include "game/FadeOrbitExtraData.h"

void LaunchFromOrbit(ActorTick *tick, Actor *actor, FadeOrbitExtraData *fade);

#endif
