#ifndef GAME_UFO_H
#define GAME_UFO_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/UfoExtraData.h"
#include "game/Scene.h"

void DrawDoubleSpinShape(Actor *node, void *item);
BOOL RefreshDrawItemListField0x18(Actor *node, void *item);
void TickUfoBeam(Scene *scene, Actor *actor);
void SetUfoFrontEffect(Actor *actor, s32 value);

/* Subtype hit handler, called by game/DispatchActorHit.c's dispatcher with the
 * same triple every subtype handler there takes; `moverPos` is never read. */
BOOL HitUfo(Actor *target, Actor *mover, Vec *moverPos);

void TickUfo(Scene *scene, Actor *actor);

/* `actor` is not read; the callers pass it to keep `extra` in r4. */
void PoseUfoSwing(Actor *actor, UfoExtraData *extra, Vec *pos, Scene *scene);

void ReleaseUfoPlayer(Actor *actor);

/* shortValue is s32-wide here, not s16: the real body (game/
 * ReleaseUfoPlayer.c) only ever STORES this value into a
 * 16-bit field (`*(s16 *)(extraData+0x22) = shortValue`), which
 * truncates identically via `sth` no matter how wide the incoming
 * parameter is declared - so widening it to the caller's own actual
 * s32 costs the callee nothing, while letting the sole real caller
 * (game/KeroNatives_8002D9D4.c's OpSetUfoLaunch, which
 * forwards a raw un-narrowed argSlot word) use this header directly
 * instead of a local s32-typed override. Verified both ends stay
 * 100%/100% fuzzy-matched after this change. */
void SetUfoLaunch(Actor *actor, s32 shortValue, f32 floatValue);

Actor *InitUfo(Actor *model, Actor *dome, Actor *saucer, Actor *beamActor);

#endif
