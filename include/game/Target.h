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
 * fills them and ResetTargetZoneSets clears them. */
extern TargetBoxes g_targetBoxes[1];

void InitTarget(Actor *ctx);

/* Stores `value` into the target's 8-bit field at extraData+0x27. Its
 * caller (OpSetTargetTable) passes a raw argSlot word. */
void SetTargetTable(Actor *actor, s32 value);

void ResetTargetZoneSets(void);

void SetCurrentActorContext(Actor *actor);

/* `value` is forwarded to SetBonusBubblePoints, which stores it into a
 * 16-bit field. The script natives pass raw argSlot words. */
void ArmCurrentBonusBubble(Actor *dest, s32 value);
void SetCurrentBonusBubblePoints(s32 value);

/* The actor set by SetCurrentActorContext, and its extraData. */
extern Actor *g_currentActor;
extern void *g_currentActorExtra;

void AddTargetBox(s32 table, s32 index, f32 halfX, f32 halfZ);
void AddTargetRingRadius1(s32 unused, f32 radius);
void AddTargetRingRadius0(s32 unused, f32 radius);

#endif
