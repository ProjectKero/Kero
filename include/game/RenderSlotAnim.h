#ifndef GAME_RENDERSLOTANIM_H
#define GAME_RENDERSLOTANIM_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/CollisionNode.h"

void SwitchAnimChannel(Actor *actor, s32 animIndex);
void SeekAnimChannel(Actor *actor, s32 animIndex, u32 time);
void AdvanceAnimTimerAndEvaluate(Actor *actor, f32 delta);
void PoseRenderSlotSkeleton(CollisionNode *node, BOOL skipRootAdjust);

#endif
