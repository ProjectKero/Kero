#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorCode3ExtraData.h"
#include "game/ActorTick.h"
#include "game/EvaluateEasingCurve.h"
#include "game/GameState.h"
#include "game/PsVec.h"
#include "game/RenderSlotExtraData.h"
#include "game/Scene.h"
#include "game/SetActorStateAndForward.h"
#include "game/SharedConstants.h"
#include "game/SnapActorToGroundHeight.h"
#include "game/SpawnSfxEmitterActor.h"
#include "game/StartActorEvent.h"
#include "game/StartJumpToward.h"
#include "game/TickActorCode03.h"
#include "game/Vec3NormalizeH.h"
#include "perlin/noise.h"

/* Whether the level player is landing on the pad: standing (pose 6), not in
 * state 0x80, no round ending, between lbl_8029D55C under the pad top and the
 * top, and within a radius of it on the ground (wider on pending event 6, never
 * on event 0xB). */
static inline s32 PlayerLandsOnPad(Actor *actor) {
    Actor *player = g_levelData->player;

    if (player == NULL) {
        return 0;
    }
    if (g_levelData->flags & 0x820) {
        return 0;
    }
    {
        RenderSlotExtraData *playerExtra = player->extraData;

        if (playerExtra->pose == 6) {
            ActorCode3ExtraData *self;
            f32 top;

            self = actor->extraData;
            if (playerExtra->flags & 0x80) {
                return 0;
            }
            top = self->home.y;
            if (top - lbl_8029D55C < player->pos.y && player->pos.y < top) {
                s32 pending;

                if (g_levelData->flags & 0x08000000) {
                    pending = -1;
                } else {
                    pending = g_levelData->pendingEvent;
                }
                if (pending != 0xB && playerExtra->pose == 6) {
                    f32 radiusSq = lbl_8029D560;
                    f32 dx;
                    f32 dz;

                    if (pending == 6) {
                        radiusSq = radiusSq * lbl_8029D564;
                    }
                    dx = player->pos.x - actor->pos.x;
                    dz = player->pos.z - actor->pos.z;
                    if (dz * dz + dx * dx < radiusSq) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

/**
 * @note Address: 0x8004D530
 * @note Size: 0x3D8
 *
 * Tick callback of a code 3 actor, a floating pad. Its clock runs on and,
 * until it has thrown the player, the pad bobs: the frame comes from the
 * clock, its x from noise and its y from an easing curve. State 0 waits for
 * the level player to land on it (PlayerLandsOnPad): the landing sound for
 * its kind is started, the pad notes where it is (lifted a little if the
 * ground is below), event 1 runs, the player is held (SetActorStateAndForward)
 * and the state is 1. State 1 holds the player lbl_8029D54C seconds, then
 * throws it with StartJumpToward (state 4, settled). State 2 fades: after
 * lbl_8029D550 seconds event 3 runs, the pad is flagged 0x20000000 and the
 * state is 4.
 *
 * NonMatching: register numbering only (retail keeps the tick in r29 and the actor in r30, and reuses r29 for the player in state 0).
 */
void TickActorCode03(ActorTick *tick, Actor *actor) {
    ActorCode3ExtraData *extra = actor->extraData;
    f32 ease;

    extra->unk28 = extra->unk28 + tick->dt;
    ease = EvaluateEasingCurve(3, extra->unk28, lbl_8029D54C) - lbl_8029D550;
    extra->frame = lbl_801688C8[(s32) (extra->unk28 / lbl_8029D554) & 0xF];
    if (extra->settled == 0) {
        actor->pos.z = extra->home.z;
        actor->pos.x = lbl_8029D550 * noise2(actor->pos.x, actor->pos.y) + extra->home.x;
        actor->pos.y = lbl_8029D558 * ease + extra->home.y;
    }
    switch (extra->state) {
    case 0:
        if (PlayerLandsOnPad(actor)) {
            Actor *player = g_levelData->player;
            Vec dir;

            if (extra->kind == 0) {
                extra->emitter = SpawnSfxEmitterActor(0x165, actor, lbl_8029D568);
            } else if (extra->kind == 1) {
                extra->emitter = SpawnSfxEmitterActor(0x166, actor, lbl_8029D568);
            } else if (extra->kind == 2) {
                extra->emitter = SpawnSfxEmitterActor(0x167, actor, lbl_8029D568);
            }
            SubVecXZ(&dir, &actor->pos, &player->pos);
            NormalizeVec3(&dir);
            ScaleAddVec(&actor->pos, &dir, lbl_8029D56C, &player->pos);
            if (SnapActorToGroundHeight(actor)) {
                actor->pos.y = actor->pos.y + lbl_8029D570;
            }
            extra->home = actor->pos;
            if (actor->flags & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, actor->unk18, actor, 1);
            }
            SetActorStateAndForward(player, -1, 1);
            extra->held = player;
            extra->holdTimer = kHitReactionField0x28Zero;
            extra->state = 1;
        }
        break;
    case 1:
        extra->holdTimer = extra->holdTimer + tick->dt;
        if (extra->holdTimer >= lbl_8029D54C) {
            StartJumpToward(extra->held, actor);
            extra->settled = 1;
            extra->state = 4;
        }
        break;
    case 2:
        extra->unk28 = extra->unk28 + tick->dt;
        if (extra->unk28 >= lbl_8029D550) {
            if (actor->flags & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, actor->unk18, actor, 3);
            }
            actor->flags |= 0x20000000;
            extra->state = 4;
        }
        break;
    case 4:
        break;
    }
}
