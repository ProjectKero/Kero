#ifndef GAME_BLACKHOLETICK_H
#define GAME_BLACKHOLETICK_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/BlackHoleExtraData.h"

/* Not yet landed - still a fully unclaimed asm blob (real address
 * 0x80076994, size 0x1B4, address-contiguous right after the also-
 * unclaimed SeedPreviewTransitionParams in this same 0x800767B8-0x80076B48 gap). Real
 * call shape confirmed at its sole known caller, game/DispatchActorHit.c's
 * subtype-0x2F dispatch: `HitBlackHoleTag(target, mover, moverPos)`, same
 * (target, mover, moverPos) triple every other subtype handler in that
 * dispatcher takes. Links `mover` into target's linked-extraData
 * +0x1c, copies mover's position into +0x34/38/3c, calls
 * SetMovementPose(mover,8)+SwitchAnimChannel(mover,0x10), then does 3
 * NormalizeVec3(Vec3) direction-vector/blend calls (same idiom as
 * game/HitLilyPad.c/game/TickFrozo.c's own AxisAngleToMtx44-
 * adjacent code) - see kero_undecompiled_leads memory for the full
 * per-instruction derivation attempted so far. */
s32 HitBlackHoleTag(Actor *target, Actor *mover, Vec *moverPos);

/* Landed (game/sweep/sweep_80076B48.c) - byte-exact, always returns 0.
 * Sole confirmed caller: game/DispatchActorHit.c's own dispatch (subtype
 * case 0x2E), called with NO arguments - the only subtype handler in
 * that dispatcher that doesn't take (target, mover, moverPos). */
s32 HitBlackHole(Actor *target, Actor *mover, Vec *moverPos);

void TickBlackHole(Scene *scene, Actor *actor);
s32 UpdateBlackHoleRelease(Scene *scene, Actor *actor, BlackHoleExtraData *ctx);
s32 UpdateBlackHoleTransfer(Scene *scene, Actor *actor, BlackHoleExtraData *ctx);

#endif
