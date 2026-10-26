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

/* Stores `value` into the extra data's 8-bit field at +0x25. Called by
 * OpSetClodField25 with a full script argument word. */
void SetClodField25(Actor *actor, s32 value);

/* `unused` is never read; OpSetClodLinkedActor passes a float there. */
void SetClodLinkedActor(Actor *actor, s32 value, f32 unused);

Actor *InitClod(Actor *source, Vec *from, Vec *to, Vec *toEnd);

#endif
