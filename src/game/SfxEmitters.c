#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorType13ExtraData.h"
#include "game/AddEmitterWithParams.h"
#include "game/AllocActor.h"
#include "game/PsVec.h"
#include "game/SpawnPositionedSfxActor.h"
#include "game/SpawnSfxActor.h"
#include "game/SpawnPositionedSfxEmitterActor.h"
#include "game/fn_800CD290.h"
#include "game/SpawnSfxEmitterActor.h"
#include "game/InvokeMarker.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/ActorTick.h"
#include "game/ForwardToGetMarkerStateBit.h"
#include "game/PoolNodeList.h"
#include "game/Scene.h"
#include "game/fn_800CD54C.h"
#include "game/sweep_data/TickPositionedSoundEmitter.h"

/**
 * @note Address: 0x800CBDD4
 * @note Size: 0x160
 * @note Match: 100% (fuzzy)
 *
 * SpawnSfxActor with a position: spawns a type 0xD actor for `parent`, puts it
 * at (x, y, z) and plays sound effect `fxid` from it at volume `maxVol`,
 * with `range` as the maximum distance and `tag` recorded in the extra data.
 * The emitter sits at the actor's position, offset by its linked node's
 * position when it has one. Returns the actor, or NULL when none could be
 * allocated.
 */
Actor *SpawnPositionedSfxActor(s32 fxid, Actor *parent, f32 x, f32 y, f32 z, f32 range, s32 maxVol, s32 tag) {
    Actor *temp = AllocActor(0xD, (u32) parent, -1);
    Actor *actor;
    Actor *node;
    ActorType13ExtraData *marker;
    Vec pos;

    if (temp != NULL) {
        actor = temp;
    } else {
        actor = NULL;
    }
    if (actor == NULL) {
        return NULL;
    }

    node = actor->parent;
    marker = (ActorType13ExtraData *) actor->extraData;
    marker->unk0 = (s32) (lbl_8029F140 * range);
    actor->pos.x = x;
    actor->pos.y = y;
    actor->pos.z = z;
    if (node != NULL) {
        AddVec(&pos, &actor->pos, &node->pos);
    } else {
        pos.x = actor->pos.x;
        pos.y = actor->pos.y;
        pos.z = actor->pos.z;
    }
    marker->volume = (u8) maxVol;
    marker->tag = (s16) tag;
    AddEmitterWithParams(fxid, &marker->emitter, &pos, maxVol, (SND_PARAMETER_INFO *) marker->params, range);
    return actor;
}

/**
 * @note Address: 0x800CBF34
 * @note Size: 0xF0
 * @note Match: 100% (fuzzy)
 *
 * Spawns a type 0xD actor for `parent` that plays sound effect `fxid` from a
 * position: the parent's plus the new actor's own, or just the new actor's
 * when it has no parent. Its extra data keeps 100 times `range` as an
 * integer (+0x0), the volume (+0x60) and `tag` (+0x5E), and holds the
 * emitter and its parameter block (+0x4, +0x54) that AddEmitterWithParams
 * fills. Returns the actor, or NULL when none could be allocated. Real
 * struct names past the offsets used here are unconfirmed - kept as raw
 * offset casts.
 */
Actor *SpawnSfxActor(s32 fxid, Actor *parent, f32 range, s32 maxVol, s32 tag) {
    Actor *temp = AllocActor(0xD, (u32) parent, -1);
    Actor *actor;
    Actor *node;
    ActorType13ExtraData *marker;
    Vec pos;

    if (temp != NULL) {
        actor = temp;
    } else {
        actor = NULL;
    }
    if (actor == NULL) {
        return NULL;
    }

    node = actor->parent;
    marker = (ActorType13ExtraData *) actor->extraData;
    marker->unk0 = (s32) (lbl_8029F140 * range);
    if (node != NULL) {
        AddVec(&pos, &actor->pos, &node->pos);
    } else {
        pos.x = actor->pos.x;
        pos.y = actor->pos.y;
        pos.z = actor->pos.z;
    }
    marker->volume = (u8) maxVol;
    marker->tag = (s16) tag;
    AddEmitterWithParams(fxid, &marker->emitter, &pos, maxVol, (SND_PARAMETER_INFO *) marker->params, range);
    return actor;
}

/**
 * @note Address: 0x800CC04C
 * @note Size: 0x10C
 * @note Match: 100% (fuzzy)
 *
 * SpawnSfxEmitterActor with a position: allocates a type 0xD actor for
 * `parent`, puts it at (x, y, z) and starts sound effect `fxid` on its
 * emitter at full volume with `range` as the maximum distance. The
 * emitter sits at the actor's position, offset by its linked node's
 * position when it has one. Returns the actor, or NULL when none could be
 * allocated.
 */
Actor *SpawnPositionedSfxEmitterActor(s32 fxid, s32 parent, f32 x, f32 y, f32 z, f32 range) {
    Actor *temp = AllocActor(0xD, parent, -1);
    Actor *actor;
    Actor *node;
    ActorType13ExtraData *marker;
    Vec pos;

    if (temp != NULL) {
        actor = temp;
    } else {
        actor = NULL;
    }
    if (actor == NULL) {
        return NULL;
    }

    node = actor->parent;
    marker = (ActorType13ExtraData *) actor->extraData;
    marker->unk0 = (s32) (lbl_8029F140 * range);
    actor->pos.x = x;
    actor->pos.y = y;
    actor->pos.z = z;
    if (node != NULL) {
        AddVec(&pos, &actor->pos, &node->pos);
    } else {
        pos.x = actor->pos.x;
        pos.y = actor->pos.y;
        pos.z = actor->pos.z;
    }
    marker->volume = 0x7F;
    StartSfxEmitter(fxid, &marker->emitter, &pos.x, 0x7F, range);
    return actor;
}

/**
 * @note Address: 0x800CC190
 * @note Size: 0xFC
 * @note Match: 100% (fuzzy)
 *
 * Allocates a type-0xD actor (`arg1` is its init data) and starts sound
 * effect `arg0` on its emitter at full volume, with `farg0` as the maximum
 * distance. The emitter sits at the actor's position, offset by its
 * linked node's position when it has one.
 */
Actor *SpawnSfxEmitterActor(s32 arg0, void *arg1, f32 farg0) {
    Actor *temp = AllocActor(0xD, (s32) arg1, -1);
    Actor *actor;
    Actor *node;
    ActorType13ExtraData *marker;
    Vec pos;

    if (temp != NULL) {
        actor = temp;
    } else {
        actor = NULL;
    }
    if (actor == NULL) {
        return NULL;
    }

    node = actor->parent;
    marker = (ActorType13ExtraData *) actor->extraData;
    marker->unk0 = (s32) (lbl_8029F140 * farg0);

    if (node != NULL) {
        AddVec(&pos, &actor->pos, &node->pos);
    } else {
        pos.x = actor->pos.x;
        pos.y = actor->pos.y;
        pos.z = actor->pos.z;
    }

    marker->volume = 0x7F;
    StartSfxEmitter(arg0, &marker->emitter, &pos.x, 0x7F, farg0);

    return actor;
}

/**
 * @note Address: 0x800CC28C
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * A transparent forwarding wrapper: `flags16`/`pos` pass straight
 * through untouched, with a fixed flags8 value of 0x7F added as the
 * 3rd argument to PlaySfxAtPosition (game/InvokeMarker.c) - a
 * debug/marker-visualization call gated behind a runtime flag,
 * disabled by default in this shipped build. `flags16` is a plain s32
 * parameter here (not u16) - retail never re-masks it before
 * forwarding to PlaySfxAtPosition's own s32 parameter.
 *
 * `extraFloat` is a real, deliberately-loaded argument at every real
 * `bl` call site to this function (ground-truth disasm: `lfs f1,
 * <sda2-offset>(r2)` immediately before the `bl`, never garbage) - this
 * function's own compiled body has zero floating-point instructions
 * because f1 simply survives untouched across the tail call, not
 * because the value is discarded. It threads unchanged through
 * PlaySfxAtPosition/sndAddEmitter down to AddEmitter's own
 * first float parameter (confirmed via that function's own prologue:
 * `fmr f30,f1`, stored to +0x2C of the record it builds). Its exact
 * semantic purpose is unconfirmed.
 */
void PlaySfxAtPositionA(s32 flags16, void *pos, s32 unused, f32 extraFloat) {
    PlaySfxAtPosition(flags16, pos, 0x7F, extraFloat);
}

/**
 * @note Address: 0x800CC2B0
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical to PlaySfxAtPositionA - a real
 * duplicate, not a mistake. Extremely widely used (130+ direct `bl`
 * callers scattered across nearly the entire binary). Forwards to
 * PlaySfxAtPosition, a debug/marker-visualization call gated behind a
 * runtime flag, disabled by default in this shipped build. See
 * PlaySfxAtPositionA's own doc comment (this file) for why
 * `extraFloat` is a real, threaded argument rather than dead code.
 */
void PlaySfxAtPositionB(s32 flags16, void *pos, f32 extraFloat) {
    PlaySfxAtPosition(flags16, pos, 0x7F, extraFloat);
}

/**
 * @note Address: 0x800CC2D4
 * @note Size: 0x144
 * @note Match: 100% (TRUE)
 *
 * Tick callback of a positioned sound effect actor (the kind
 * SpawnPositionedSfxEmitterActor makes). Works out the emitter's world position (the actor's
 * position plus those of the linked nodes it hangs off), derives its
 * velocity from the last tick's position, and updates the playing
 * emitter with both while it is still alive. Counts the timer down and
 * releases the actor when it runs out; a timer of exactly 0 never expires.
 */
void TickPositionedSoundEmitter(ActorTick *tick, Actor *actor) {
    ActorType13ExtraData *extra = (ActorType13ExtraData *) actor->extraData;
    Vec pos;
    Actor *node;
    f32 zero;

    pos.x = actor->pos.x;
    pos.y = actor->pos.y;
    pos.z = actor->pos.z;
    for (node = actor->parent; node != NULL; node = node->parent) {
        AddVecInPlace(&pos, &node->pos);
    }
    SubVec(&extra->velocity, &pos, &extra->lastPos);
    extra->lastPos.x = pos.x;
    extra->lastPos.y = pos.y;
    extra->lastPos.z = pos.z;
    ScaleVec(&extra->velocity, &extra->velocity, 1.0f / tick->dt);
    if (ForwardToGetMarkerStateBit(&extra->emitter)) {
        fn_800CD54C(&extra->emitter, &pos.x, &extra->velocity.x, extra->volume);
    }
    zero = 0.0f;
    if (zero != extra->timer) {
        extra->timer = extra->timer - tick->dt;
        if (extra->timer < zero) {
            ReleasePoolNode(g_scene->actorPool, actor);
        }
    }
}
