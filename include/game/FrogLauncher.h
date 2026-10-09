#ifndef GAME_FROGLAUNCHER_H
#define GAME_FROGLAUNCHER_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"

void TickFrogLauncher(Scene *scene, Actor *actor);
BOOL TrailDecalPrimitiveHook(Actor *node, void *item);
Actor *InitFrogLauncher(Actor *marker, Actor *landing);

#endif
