#ifndef GAME_SFXEMITTERS_H
#define GAME_SFXEMITTERS_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/Scene.h"

Actor *SpawnPositionedSfxActor(s32 fxid, Actor *parent, f32 x, f32 y, f32 z, f32 range, s32 maxVol, s32 tag);
Actor *SpawnSfxActor(s32 fxid, Actor *parent, f32 range, s32 maxVol, s32 tag);
Actor *SpawnPositionedSfxEmitterActor(s32 fxid, Actor *parent, f32 x, f32 y, f32 z, f32 range);
Actor *SpawnSfxEmitterActor(s32 sfxId, Actor *initData, f32 maxDistance);

/* PlaySfxAtPosition at full volume. A's third argument is unused; callers
 * still pass a real value. */
void PlaySfxAtPositionA(s32 fxId, Vec *pos, f32 maxDistance, s32 unused);

void PlaySfxAtPositionB(s32 fxId, Vec *pos, f32 maxDistance);
void TickPositionedSoundEmitter(Scene *scene, Actor *actor);

#endif
