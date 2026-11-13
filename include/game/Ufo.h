#ifndef GAME_UFO_H
#define GAME_UFO_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/UfoExtraData.h"
#include "game/Scene.h"

void DrawDoubleSpinShape(Actor *node, void *item);
BOOL ApplyUfoBeamColor(Actor *actor, void *item);
void TickUfoBeam(Scene *scene, Actor *actor);
void SetUfoFrontEffect(Actor *actor, Actor *effect);

/* Subtype hit handler, called by game/DispatchActorHit.c's dispatcher with the
 * same triple every subtype handler there takes; `moverPos` is never read. */
BOOL HitUfo(Actor *target, Actor *mover, Vec *moverPos);

void TickUfo(Scene *scene, Actor *actor);

/* `actor` is unused. */
void PoseUfoSwing(Actor *actor, UfoExtraData *extra, Vec *pos, Scene *scene);

void ReleaseUfoPlayer(Actor *actor);

/* `shortValue` is stored into a 16-bit field of the extra data (+0x22).
 * Sole caller: OpSetUfoLaunch, which passes a whole script word. */
void SetUfoLaunch(Actor *actor, s32 shortValue, f32 floatValue);

Actor *InitUfo(Actor *model, Actor *dome, Actor *saucer, Actor *beamActor);

#endif
