#ifndef GAME_POSEUFOSWING_H
#define GAME_POSEUFOSWING_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/UfoExtraData.h"
#include "game/Scene.h"

/* `actor` is not read; the callers pass it to keep `extra` in r4. */
void PoseUfoSwing(Actor *actor, UfoExtraData *extra, Vec *pos, Scene *scene);

#endif
