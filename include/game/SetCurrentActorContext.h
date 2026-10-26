#ifndef _GAME_SETCURRENTACTORCONTEXT
#define _GAME_SETCURRENTACTORCONTEXT

#include <dolphin/types.h>
#include "game/Actor.h"

void SetCurrentActorContext(Actor *actor);

/* `value` is forwarded to SetBonusBubblePoints, which stores it into a
 * 16-bit field. The script natives pass raw argSlot words. */
void ArmCurrentBonusBubble(Actor *dest, s32 value);
void SetCurrentBonusBubblePoints(s32 value);

/* The actor set by SetCurrentActorContext, and its extraData. */
extern Actor *g_currentActor;
extern void *g_currentActorExtra;

#endif
