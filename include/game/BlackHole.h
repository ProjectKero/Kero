#ifndef GAME_BLACKHOLE_H
#define GAME_BLACKHOLE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/BlackHoleExtraData.h"
#include "game/PairedTimedEventLogs.h"

s32 UpdateBlackHoleTransfer(Scene *scene, Actor *actor, BlackHoleExtraData *ctx);
s32 UpdateBlackHoleRelease(Scene *scene, Actor *actor, BlackHoleExtraData *ctx);
void TickBlackHole(Scene *scene, Actor *actor);
s32 HitBlackHole(Actor *target, Actor *mover, Vec *moverPos);
s32 HitBlackHoleTag(Actor *target, Actor *mover, Vec *moverPos);
void AppendPairedTimedEvent1(Actor *idA, Actor *idB, f32 time);
void AddBlackHoleIdleFramePair(Actor *idA, Actor *idB, f32 time);
void ResetTimedEventLog(void);
void SetBlackHoleLaunchSpeed(Actor *gadget, f32 speed);
void InitBlackHolePair(Actor *first, Actor *firstAux, Actor *firstTag, Actor *second, Actor *secondAux, Actor *secondTag);

extern PairedTimedEventLogs g_pairedTimedEventLogs;

#endif
