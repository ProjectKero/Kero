#ifndef _GAME_BONUSBUBBLE
#define _GAME_BONUSBUBBLE

#include <dolphin/types.h>
#include "game/Actor.h"

/* Brings a popped bubble back, unless it is a one-shot bubble that has been popped. */
void ResetBonusBubble(Actor *actor);

/* Whether the bubble is still waiting to be popped (state 0). */
BOOL IsBonusBubbleUnpopped(Actor *actor);

/* Sets what the bubble awards when popped (BonusBubbleExtraData.points). */
void SetBonusBubblePoints(Actor *actor, s32 value);

#endif
