#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/Actor.h"
#include "game/ActorStateContext.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/Scene.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/StartActorEvent.h"
#include "game/fn_8008D69C.h"

extern const f32 lbl_8029E7CC;
extern const f32 lbl_8029E7DC;
extern const f32 lbl_8029E7E0;
extern const f32 lbl_8029E7E4;
extern const f32 lbl_8029E7E8;

/**
 * @note Address: 0x8008D69C
 * @note Size: 0x218
 * @note Match: 99.74% (fuzzy)
 *
 * A state handler (returns 1 when the state is over): keeps the owner's
 * state flag 0x40000000 set; once the owner sets 0x80000000, ends the state
 * (state 8, cleared value at +0x4C). At tick 0x1D7 of the owner's timer it
 * runs the owner's event 0xB and plays a sound (once). At tick 0x2FC, if
 * it is carrying an actor (flag 2), it gives that actor the owner's
 * basis, keeps the owner's drop point, hands the level's two actors their flag
 * (0x40 cleared), lets go of it, runs the owner's event 9 and plays another
 * sound. Returns 0.
 *
 * NonMatching: register numbering only (the level data pointer and the two
 * level actors).
 */
s32 fn_8008D69C(void *a, void *b, ActorStateContext *ctx) {
    Actor *child = ctx->child;
    OwnerStateExtraData *ownerExtra = (OwnerStateExtraData *) ctx->owner->extraData;
    Actor *owner;
    u8 *level;
    Actor *levelA;
    Actor *levelB;
    CarriedPart *part;

    ownerExtra->flags |= 0x40000000;
    if (ownerExtra->flags & 0x80000000) {
        ctx->unk4C = kSpawnChildTimerZero;
        ctx->state = 8;
        return 1;
    }
    if (ownerExtra->timer >= 0x1D7 && !(ctx->flags & 4)) {
        owner = ctx->owner;
        if (owner->flags & 0x800000) {
            StartActorEvent((s32) g_scene->eventRecords, owner->unk18, owner, 0xB);
        }
        ctx->flags |= 4;
        PlaySfxAtPositionB(0x128, &ctx->owner->pos, lbl_8029E7CC);
    }
    if (ownerExtra->timer >= 0x2FC && (ctx->flags & 2)) {
        owner = ctx->owner;
        part = ((CarriedExtraData0x110 *) child->extraData)->part;
        part->dropPoint = owner->rot[2];
        child->rot[0] = ctx->owner->rot[0];
        child->rot[1] = ctx->owner->rot[1];
        child->rot[2] = ctx->owner->rot[2];
        level = (u8 *) g_levelData;
        levelA = *(Actor **) (level + 0x294);
        levelB = *(Actor **) (level + 0x298);
        if (levelA != NULL) {
            levelA->flags &= ~0x40;
        }
        if (*(s32 *) (level + 0x29C) != -1) {
            levelB->flags &= ~0x40;
        }
        ResetWalkerForLaunch(child, 0, lbl_8029E7DC, lbl_8029E7E0);
        ctx->child = NULL;
        ((CarriedExtraData0x110 *) child->extraData)->part->angle = lbl_8029E7E4;
        ctx->flags &= ~2;
        ownerExtra->flags |= 0x40000000;
        owner = ctx->owner;
        if (owner->flags & 0x800000) {
            StartActorEvent((s32) g_scene->eventRecords, owner->unk18, owner, 9);
        }
        PlaySfxAtPositionB(0x122, &ctx->owner->pos, lbl_8029E7E8);
    }
    return 0;
}
