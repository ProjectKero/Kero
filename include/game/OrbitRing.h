#ifndef GAME_ORBITRING_H
#define GAME_ORBITRING_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/BubbleTowerExtraData.h"

/* Turns the ring by `angle`: places the hub and the spare above the centre
 * and the six ring actors (and their sparks) on their orbit around it. */
void TurnOrbitRing(BubbleTowerExtraData *extra, f32 angle);

void SetFiveFloatGlobalFields(f32 a, f32 b, f32 c, f32 d, f32 e);

/* Sets up the orbit ring on `actor` from the seventeen actors the level
 * script names; `shapeSource` is the marker whose texture the shadow shows. */
void InitBubbleTower(Actor *actor, Actor *shapeSource, Actor *hub, Actor *spare, Actor *ring0, Actor *ring1, Actor *ring2, Actor *ring3,
                 Actor *ring4, Actor *ring5, Actor *spark0, Actor *spark1, Actor *spark2, Actor *spark3, Actor *spark4, Actor *spark5,
                 Actor *top);

#endif
