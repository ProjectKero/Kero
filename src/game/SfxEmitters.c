#include <dolphin/mtx.h>
#include <stddef.h>

#include "game/Actor.h"
#include "game/SfxEmitterExtraData.h"
#include "game/SoundSystem.h"
#include "game/ActorTreeOps.h"
#include "game/PsVec.h"
#include "game/SfxEmitters.h"
#include "game/ReleasePoolNode.h"
#include "game/Scene.h"
#include "musyx/musyx.h"

/**
 * @note Address: 0x800CC2D4
 * @note Size: 0x144
 * @note Match: 100%
 *
 * Tick callback of a positioned sound effect actor (the kind
 * SpawnPositionedSfxEmitterActor makes). Works out the emitter's world position (the actor's
 * position plus those of the linked nodes it hangs off), derives its
 * velocity from the last tick's position, and updates the playing
 * emitter with both while it is still alive. Counts the timer down and
 * releases the actor when it runs out; a timer of exactly 0 never expires.
 */
void TickPositionedSoundEmitter(Scene *scene, Actor *actor) {
    SfxEmitterExtraData *extra = (SfxEmitterExtraData *) actor->extraData;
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
    ScaleVec(&extra->velocity, &extra->velocity, 1.0f / scene->frameDt);
    if (IsSfxEmitterActive(&extra->emitter)) {
        UpdateSoundEmitter(&extra->emitter, &pos.x, &extra->velocity.x, extra->volume);
    }
    zero = 0.0f;
    if (zero != extra->timer) {
        extra->timer -= scene->frameDt;
        if (extra->timer < zero) {
            ReleaseActor(g_scene->actorPool, actor);
        }
    }
}

/**
 * @note Address: 0x800CC2B0
 * @note Size: 0x24
 * @note Match: 100%
 *
 * A duplicate of PlaySfxAtPositionA, used throughout the game (130+
 * callers): forwards to PlaySfxAtPosition with a fixed 0x7F as its 3rd
 * argument.
 */
void PlaySfxAtPositionB(s32 fxId, Vec *pos, f32 maxDistance) {
    PlaySfxAtPosition(fxId, pos, 0x7F, maxDistance);
}

/**
 * @note Address: 0x800CC28C
 * @note Size: 0x24
 * @note Match: 100%
 *
 * A forwarding wrapper: `fxId`, `pos` and `maxDistance` pass straight
 * through to PlaySfxAtPosition, with a fixed 0x7F as its 3rd argument.
 * `unused` is not read. `maxDistance` passes on through
 * PlaySfxAtPosition/sndAddEmitter to AddEmitter's first float parameter,
 * stored at +0x2C of the record it builds.
 */
void PlaySfxAtPositionA(s32 fxId, Vec *pos, f32 maxDistance, s32 unused) {
    PlaySfxAtPosition(fxId, pos, 0x7F, maxDistance);
}

/**
 * @note Address: 0x800CC190
 * @note Size: 0xFC
 * @note Match: 100%
 *
 * Allocates a sound-emitter actor (`initData` is its init data) and starts sound
 * effect `sfxId` on its emitter at full volume, with `maxDistance` as the maximum
 * distance. The emitter sits at the actor's position, offset by its
 * linked node's position when it has one.
 */
Actor *SpawnSfxEmitterActor(s32 sfxId, Actor *initData, f32 maxDistance) {
    Actor *temp = AllocActor(ACTOR_TYPE_SOUND_EMITTER, initData, -1);
    Actor *actor;
    Actor *node;
    SfxEmitterExtraData *marker;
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
    marker = (SfxEmitterExtraData *) actor->extraData;
    marker->maxDistance = (100.0f * maxDistance);

    if (node != NULL) {
        AddVec(&pos, &actor->pos, &node->pos);
    } else {
        pos.x = actor->pos.x;
        pos.y = actor->pos.y;
        pos.z = actor->pos.z;
    }

    marker->volume = 0x7F;
    StartSfxEmitter(sfxId, &marker->emitter, &pos, 0x7F, maxDistance);

    return actor;
}

/**
 * @note Address: 0x800CC04C
 * @note Size: 0x10C
 * @note Match: 100%
 *
 * SpawnSfxEmitterActor with a position: allocates a sound-emitter actor for
 * `parent`, puts it at (x, y, z) and starts sound effect `fxid` on its
 * emitter at full volume with `range` as the maximum distance. The
 * emitter sits at the actor's position, offset by its linked node's
 * position when it has one. Returns the actor, or NULL when none could be
 * allocated.
 */
Actor *SpawnPositionedSfxEmitterActor(s32 fxid, Actor *parent, f32 x, f32 y, f32 z, f32 range) {
    Actor *temp = AllocActor(ACTOR_TYPE_SOUND_EMITTER, parent, -1);
    Actor *actor;
    Actor *node;
    SfxEmitterExtraData *marker;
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
    marker = (SfxEmitterExtraData *) actor->extraData;
    marker->maxDistance = (100.0f * range);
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
    StartSfxEmitter(fxid, &marker->emitter, &pos, 0x7F, range);
    return actor;
}

/**
 * @note Address: 0x800CBF34
 * @note Size: 0xF0
 * @note Match: 100%
 *
 * Spawns a sound-emitter actor for `parent` that plays sound effect `fxid`
 * from a position: the parent's plus the new actor's own, or just the new
 * actor's when it has no parent. Its extra data keeps 100 times `range` as an
 * integer (+0x0), the volume (+0x60) and `tag` (+0x5E), and holds the emitter
 * and its parameter block (+0x4, +0x54) that AddEmitterWithParams fills.
 * Returns the actor, or NULL when none could be allocated.
 */
Actor *SpawnSfxActor(s32 fxid, Actor *parent, f32 range, s32 maxVol, s32 tag) {
    Actor *temp = AllocActor(ACTOR_TYPE_SOUND_EMITTER, parent, -1);
    Actor *actor;
    Actor *node;
    SfxEmitterExtraData *marker;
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
    marker = (SfxEmitterExtraData *) actor->extraData;
    marker->maxDistance = (100.0f * range);
    if (node != NULL) {
        AddVec(&pos, &actor->pos, &node->pos);
    } else {
        pos.x = actor->pos.x;
        pos.y = actor->pos.y;
        pos.z = actor->pos.z;
    }
    marker->volume = maxVol;
    marker->tag = tag;
    AddEmitterWithParams(fxid, &marker->emitter, &pos, maxVol, (SND_PARAMETER_INFO *) marker->params, range);
    return actor;
}

/**
 * @note Address: 0x800CBDD4
 * @note Size: 0x160
 * @note Match: 100%
 *
 * SpawnSfxActor with a position: spawns a sound-emitter actor for `parent`, puts it
 * at (x, y, z) and plays sound effect `fxid` from it at volume `maxVol`,
 * with `range` as the maximum distance and `tag` recorded in the extra data.
 * The emitter sits at the actor's position, offset by its linked node's
 * position when it has one. Returns the actor, or NULL when none could be
 * allocated.
 */
Actor *SpawnPositionedSfxActor(s32 fxid, Actor *parent, f32 x, f32 y, f32 z, f32 range, s32 maxVol, s32 tag) {
    Actor *temp = AllocActor(ACTOR_TYPE_SOUND_EMITTER, parent, -1);
    Actor *actor;
    Actor *node;
    SfxEmitterExtraData *marker;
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
    marker = (SfxEmitterExtraData *) actor->extraData;
    marker->maxDistance = (100.0f * range);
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
    marker->volume = maxVol;
    marker->tag = tag;
    AddEmitterWithParams(fxid, &marker->emitter, &pos, maxVol, (SND_PARAMETER_INFO *) marker->params, range);
    return actor;
}
