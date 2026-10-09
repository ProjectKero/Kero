#ifndef GAME_CLOD_H
#define GAME_CLOD_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/ClodExtraData.h"

void TickClod(Scene *scene, Actor *actor);
s32 TickClodCrush(Scene *scene, Actor *actor, ClodExtraData *extra);
s32 TickClodWaitForFrog(Scene *scene, Actor *actor, ClodExtraData *extra);

/* value is s32-wide here, not s8: the real body (game/
 * SetActorExtraDataByteField0x25.c) only ever STORES this into an
 * 8-bit field (`*(s8 *)(extraData+0x25) = value`), which truncates
 * identically via `stb` no matter how wide the incoming parameter is
 * declared - so widening it lets the sole real caller (game/
 * KeroNatives_8002E2AC.c's OpSetActorExtraDataByteField0x25, which
 * forwards a raw un-narrowed argSlot word) use this header directly.
 * Verified 100% fuzzy-matched on both this function and its caller
 * after this change. */
void SetActorExtraDataByteField0x25(Actor *actor, s32 value);

/* 3rd param confirmed genuinely dead - the function's sole real caller
 * (game/KeroNatives_8002E2AC.c's OpSetClodLinkedActor) sets
 * it up as a real (if unread) float argument, the widest available
 * evidence for this function's true historical signature. */
void SetClodLinkedActor(Actor *actor, s32 value, f32 unused);

Actor *InitClod(Actor *source, Vec *from, Vec *to, Vec *toEnd);

#endif
