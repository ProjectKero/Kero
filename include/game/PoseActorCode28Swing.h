#ifndef GAME_POSEACTORCODE28SWING_H
#define GAME_POSEACTORCODE28SWING_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorSwitchExtraData.h"
#include "game/Scene.h"

/* `actor` is not read; the callers pass it to keep `extra` in r4. */
void PoseActorCode28Swing(Actor *actor, ActorSwitchExtraData *extra, Vec *pos, Scene *scene);

#endif
