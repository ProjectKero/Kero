#ifndef GAME_BUBBLETOWER_H
#define GAME_BUBBLETOWER_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/BubbleTowerExtraData.h"
#include "game/Scene.h"

s32 HitBubbleTowerPart(Actor *target, Actor *mover, Vec *moverPos);
void TickBubbleTower(Scene *scene, Actor *actor);
s32 StepBubbleTowerSpinDown(Scene *scene, Actor *actor, BubbleTowerExtraData *extra);
s32 StepBubbleTowerSpin(Scene *scene, Actor *actor, BubbleTowerExtraData *extra);
s32 StepBubbleTowerTurn(Scene *scene, Actor *actor, BubbleTowerExtraData *extra);

/* Turns the ring by `angle`: places the hub and the spare above the centre
 * and the six ring actors (and their bubbles) on their orbit around it. */
void TurnBubbleTower(BubbleTowerExtraData *extra, f32 angle);

void SetBubbleTowerParams(f32 spinSpeed, f32 spinTime, f32 tilt, f32 unused2, f32 unused3);

/* Sets up the orbit ring on `actor` from the seventeen actors the level
 * script names; `shapeSource` is the marker whose texture the shadow shows. */
void InitBubbleTower(Actor *actor, Actor *shapeSource, Actor *hub, Actor *spare, Actor *ring0, Actor *ring1, Actor *ring2, Actor *ring3,
                 Actor *ring4, Actor *ring5, Actor *bubble0, Actor *bubble1, Actor *bubble2, Actor *bubble3, Actor *bubble4, Actor *bubble5,
                 Actor *top);

/* A hit handler (target, mover, moverPos): HitBonusBubble runs on `target` when it is lower than `mover`. */
s32 HitTowerBonusBubble(Actor *target, Actor *mover, Vec *moverPos);

#endif
