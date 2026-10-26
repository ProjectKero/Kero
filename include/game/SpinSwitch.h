#ifndef GAME_SPINSWITCH_H
#define GAME_SPINSWITCH_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include <dolphin/mtx.h>
#include "game/SpinSwitchConfig.h"
#include "game/Scene.h"

void InitSpinSwitchConfig(Actor *actor0, Actor *actor1, f32 scale, Actor *actor2, Actor *actor3, Actor *actor4, f32 unused30);

/* The subtype hit handler in game/DispatchActorHit.c's `(target, mover,
 * moverPos)` shape; `moverPos` is never read. */
s32 HitSpinSwitchBase(Actor *target, Actor *mover, Vec *moverPos);

/* Subtype 0x11 hit handler, dispatched by game/DispatchActorHit.c's
 * `HitSpinSwitch(target, mover, moverPos)`, same triple every other subtype
 * handler in that dispatcher takes. */
s32 HitSpinSwitch(Actor *target, Actor *mover, Vec *moverPos);

BOOL BindSpinSwitchKeyframeTexture(Actor *actor, void *item);

/* Kept `void *`, not `Actor *`: this function is assigned as a generic
 * callback into an Actor's own +0x78 callback slot (InitSpinSwitch),
 * a uniform `s32 (*)(void *)` interface shared across many different
 * assigned functions - a real structural reason for void*, not an
 * unconverted leftover. */
BOOL BindSpinSwitchKeyframeTextureViaLink(Actor *actor, void *item);

void TickSpinSwitch(Scene *scene, Actor *actor);
Actor *InitSpinSwitch(Actor *unused, Actor *spinSwitch, Actor *base, f32 launchSpeed);

extern SpinSwitchConfig g_spinSwitchConfig;

#endif
