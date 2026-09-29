#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorCode32ExtraData.h"
#include "game/CarryExtraData.h"
#include "game/ConfigureActorSubStateEffect.h"
#include "game/FadeMotion.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/TickGadgetPairState.h"
#include "game/TimedEventLogSet.h"
#include "game/fn_800603A8.h"

extern const f32 kMinGapValue; /* 0.5f */
extern const f32 lbl_8029DBF4; /* 4.0f: squared range */
extern const f32 lbl_8029DBF8; /* 0.0f */
extern const f32 lbl_8029DC04; /* 15.0f */

/* Whether the level's player can grab `actor`: allowed by the level flags, a
 * kind-6 carriable and within range on the ground plane. */
static inline BOOL IsPlayerInRange(Actor *player, Actor *actor) {
    CarriedExtraData *playerExtra;
    f32 dx;
    f32 dz;

    if (player != NULL) {
        if (*(u32 *) ((u8 *) g_levelData + 4) & 0x820) {
            return FALSE;
        }
        playerExtra = (CarriedExtraData *) player->extraData;
        if (playerExtra->flags & 0x80) {
            return FALSE;
        }
        if (playerExtra->kind == 6) {
            dx = player->pos.x - actor->pos.x;
            dz = player->pos.z - actor->pos.z;
            if (dz * dz + dx * dx <= lbl_8029DBF4) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

/**
 * @note Address: 0x80060908
 * @note Size: 0x25C
 * @note Match: 99.8% (fuzzy)
 *
 * Tick of a gadget paired with a partner (see fn_80060BEC). Its timer
 * (extra data +0x20) counts up, and by its state byte (+0x26) it moves on
 * when the timer reaches the timed log's vec.z (states 2 and 3) or vec.x
 * (state 1): 2 goes to 1; 1 fades the first effect out, hides the actor,
 * starts the second effect fading in with fn_800603A8 as its callback,
 * shows the partner and plays a sound, going to 3; 3 goes to 0 and returns
 * 1. Otherwise, when the level's player is close on the ground plane (and
 * the level allows it, flags 0x820 clear, with a kind-6 carriable), both
 * effects are configured and faded in, state 8 is entered and 1 returned.
 * Returns 0 otherwise.
 *
 * NonMatching: register numbering only (f1/f3 in the range test, as in
 * fn_80087B0C).
 */
s32 TickGadgetPairState(ActorTick *tick, Actor *actor, ActorCode32ExtraData *extra) {
    Actor *player;
    BOOL near;

    extra->unk20 = extra->unk20 + tick->dt;
    switch (extra->unk26) {
    case 2:
        if (extra->unk20 >= g_timedEventLogSet.vec.z) {
            extra->unk20 = lbl_8029DBF8;
            extra->unk26 = 1;
        }
        break;
    case 1:
        if (extra->unk20 >= g_timedEventLogSet.vec.x) {
            extra->unk20 = lbl_8029DBF8;
            extra->unk26 = 3;
            StartFadeMotion((CollisionNode *) extra->effectA, 1, NULL);
            actor->flags &= ~0x40;
            StartFadeMotion((CollisionNode *) extra->effectB, 2, fn_800603A8);
            extra->flags &= ~4;
            extra->partner->flags |= 0x40;
            extra->unk26 = 3;
            PlaySfxAtPositionB(0xFD, &actor->pos, lbl_8029DC04);
        }
        break;
    case 3:
        if (extra->unk20 >= g_timedEventLogSet.vec.z) {
            extra->unk20 = lbl_8029DBF8;
            extra->unk26 = 0;
            return 1;
        }
        break;
    }
    player = *(Actor **) ((u8 *) g_levelData + 0x294);
    near = IsPlayerInRange(player, actor);
    if (near) {
        ConfigureActorSubStateEffect(extra->effectA, actor, 2, kMinGapValue);
        StartFadeMotion((CollisionNode *) extra->effectA, 2, NULL);
        ConfigureActorSubStateEffect(extra->effectB, extra->partner, 2, kMinGapValue);
        StartFadeMotion((CollisionNode *) extra->effectB, 2, fn_800603A8);
        extra->flags &= ~4;
        extra->unk26 = 8;
        return 1;
    }
    return 0;
}
