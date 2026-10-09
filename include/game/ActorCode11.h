#ifndef GAME_ACTORCODE11_H
#define GAME_ACTORCODE11_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include <dolphin/mtx.h>
#include "game/ActorCode11Config.h"
#include "game/Scene.h"

void InitActorCode11Config(Actor *a, Actor *b, f32 f, Actor *c, Actor *d, Actor *e, f32 g);

/* The subtype hit handler in game/DispatchActorHit.c's `(target, mover,
 * moverPos)` shape; `moverPos` is never read. */
s32 HitActorCode16(Actor *target, Actor *mover, Vec *moverPos);

/* Subtype 0x11 hit handler, dispatched by game/DispatchActorHit.c's
 * `HitActorCode11(target, mover, moverPos)`, same triple every other subtype
 * handler in that dispatcher takes. */
s32 HitActorCode11(Actor *target, Actor *mover, Vec *moverPos);

BOOL BindTextureFromNestedActorExtraDataField0x32_1(Actor *node, void *item);

/* Kept `void *`, not `Actor *`: this function is assigned as a generic
 * callback into an Actor's own +0x78 callback slot (game/LinkActorPair.c),
 * a uniform `s32 (*)(void *)` interface shared across many different
 * assigned functions - a real structural reason for void*, not an
 * unconverted leftover. */
BOOL BindTextureFromNestedActorExtraDataField0x32_2(Actor *node, void *item);

void TickActorCode11(Scene *scene, Actor *actor);
Actor *LinkActorPair(Actor *a, Actor *b, Actor *c, f32 d);

extern ActorCode11Config g_actorCode11Config;

#endif
