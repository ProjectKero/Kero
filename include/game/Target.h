#ifndef GAME_TARGET_H
#define GAME_TARGET_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/TargetExtraData.h"
#include "game/Scene.h"

void TickTarget(Scene *scene, Actor *actor);
s32 TickTargetIdle(Scene *scene, Actor *actor, TargetExtraData *extra);

extern TargetRingSets g_targetRings;
/* The boxes targets pick by their table index; AddTargetBox
 * fills them and ResetSpawnParamRecordCluster clears them. */
extern TargetBoxes g_targetBoxes[1];

#endif
