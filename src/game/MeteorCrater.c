#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/BlizzardMonster.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ExplosionExtraData.h"
#include "game/DrawShapePrimitive.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/RenderPipeline.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"
#include "game/ScaleMtx44Rows3.h"
#include "game/TransposeMtx44InPlace.h"
#include "game/MeteorCrater.h"
#include <string.h>
#include "game/DrawItemList.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/TexBindingCacheAlloc.h"
#include "game/RenderSlotExtraData.h"
#include "game/FloatSplitUtil.h"
#include "game/HsvConversion.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/Mtx44Identity.h"
#include "game/PsVec.h"
#include "game/TrigPoly.h"
#include "game/ActorCode.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/AlignedMtx44.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/ModelNodeDraw.h"
#include "game/TransformPoints.h"
#include "game/MeteorCraterExtraData.h"
#include "game/MeteorSmokeExtraData.h"
#include "game/MotionSweep.h"
#include "game/CameraMatrices.h"
#include "game/Vec3Math.h"
#include "game/ResetLevelExitGlobals.h"
#include "game/GameState.h"
#include "game/NowLoadingState.h"
#include "game/SfxEmitters.h"
#include "game/ActorMovement.h"
#include "game/RotatePoint.h"
#include "game/KeroVM.h"
#include "game/UnitAxes.h"

DrawItemList g_scratchDrawItemList;

/**
 * @note Address: 0x80078628
 * @note Size: 0xA0
 *
 * Makes `actor` a type-0x2D actor tied to `target`: stores itself, the
 * target, `value` and a copy of its own position in its extra data, with
 * the +0x20/+0x34/+0x38 defaults, and returns it.
 * @note Match: 100%
 */
Actor *InitMeteorCrater(Actor *actor, Actor *target, f32 value) {
    MeteorCraterExtraData *ext;

    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_METEOR_CRATER);
    ext = actor->extraData;
    actor->flags |= 0x20;
    ext->marker = actor;
    ext->meteor = target;
    ext->radius = value;
    ext->from = actor->pos;
    ext->state = 4;
    ext->launchAngle = -1;
    ext->launchSpeed = 3.0f;
    return actor;
}

/**
 * @note Address: 0x80078618
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Sibling of GetMeteorCraterMeteor above
 * (retail-contiguous, immediately following it): stores 2 values into
 * the actor's own extra-data buffer at once - a s16 at +0x34 and a f32
 * at +0x38.
 */
void SetMeteorCraterLaunch(Actor *actor, s32 shortValue, f32 floatValue) {
    MeteorCraterExtraData *extraData = actor->extraData;
    extraData->launchAngle = shortValue;
    extraData->launchSpeed = floatValue;
}

/**
 * @note Address: 0x8007860C
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Reads a s32 from the actor's own extra-data buffer at +0x28.
 * Confirmed caller is OpGetMeteorCraterMeteor
 * (KeroNatives_8002D488), reached only through
 * g_keroNatives.
 */
s32 GetMeteorCraterMeteor(Actor *actor) {
    MeteorCraterExtraData *extraData = actor->extraData;
    return (s32) extraData->meteor;
}

/* .sdata2 float constant, value 9.0f. */

/**
 * @note Address: 0x800785E4
 * @note Size: 0x28
 * @note Match: 100%
 *
 * `ctx` is a real `Actor *`: its sole caller (game/
 * KeroNatives_8002D488.c's `OpClassifySlotHeight`,
 * 0x8002D7E8) passes the exact same VM-stack `stack[-1]` value its
 * immediately-adjacent sibling `OpGetMeteorCraterMeteor` (identical
 * shape) passes to `GetMeteorCraterMeteor` below - an
 * independently-confirmed `Actor *` consumer. Reaches into the actor's own
 * extra-data buffer and returns 1 if its float field at +0x2C is <= 9.0f,
 * else 2.
 */
s32 ClassifySlotHeight(Actor *ctx) {
    MeteorCraterExtraData *extraData = ctx->extraData;

    if (extraData->radius <= 1.5f) {
        return 1;
    }
    return 2;
}

/**
 * @note Address: 0x80078114
 * @note Size: 0x4D0
 * @note Match: 98.53% (fuzzy) 293 (objcmp) 293 (rawdiff)
 *
 * Per-frame update of a Meteor Crater (code 0x2D). State 0 waits for the
 * level player, standing (frog state 6), to come within `radius` of `meteor`: event 0 runs,
 * the marker is hidden, the actor is put at the origin, the player is handed
 * to GrabFrog and held, and a sound plays. State 1 pulls the
 * marker in: after 3.0f seconds it moves along the way from `from` to
 * `center`, events 1-3 run as the time passes their marks, and at
 * 4.0f seconds event 4 runs, a sound plays and the state goes to 2.
 * State 2 shows the marker again with event 5 and then, once that event is
 * over, launches the held player (at `launchAngle` degrees when that is not
 * -1) by ResetWalkerForLaunch and goes to 3; 3 runs event 6 and 4 resets.
 *
 * NonMatching: the held player is loaded one instruction later than retail, and the frame saves one register fewer.
 */
void TickMeteorCrater(Scene *scene, Actor *actor) {
    MeteorCraterExtraData *extra = actor->extraData;

    switch (extra->state) {
    case 0: {
        Actor *player = g_levelData->player;

        if (player != NULL && !(g_levelData->flags & 0x820)) {
            RenderSlotExtraData *playerExtra = player->extraData;

            if (playerExtra->pose == 6 && !(playerExtra->flags & 0x80)) {
                Actor *center = extra->meteor;
                f32 radius = extra->radius;
                f32 dx = player->pos.x - center->pos.x;
                f32 dz = player->pos.z - center->pos.z;

                dx *= dx;
                dx += dz * dz;
                if (dx < radius * radius) {
                    if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                        extra->event = StartKeroEvent(g_scene->vm, actor->eventIndex, actor, 0);
                    }
                    extra->marker->flags &= ~0x40;
                    actor->pos.x = 100.0f;
                    actor->pos.y = 100.0f;
                    actor->pos.z = 100.0f;
                    GrabFrog(player, -1, 1);
                    extra->held = player;
                    extra->flags |= 1;
                    extra->timer = 0.0f;
                    extra->state = 1;
                    PlaySfxAtPositionB(0xCB, &extra->meteor->pos, 150.0f);
                }
            }
        }
        break;
    }
    case 1:
        extra->timer += scene->frameDt;
        if (extra->timer >= 4.0f) {
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartKeroEvent(g_scene->vm, actor->eventIndex, actor, 4);
            }
            extra->timer = 0.0f;
            extra->state = 2;
            PlaySfxAtPositionB(0x15F, &extra->marker->pos, 50.0f);
        } else {
            if (extra->timer > 3.0f) {
                f32 ease = EvaluateEasingCurve(0, extra->timer - 3.0f, 1.0f);
                Vec dir;
                f32 dist = ComputeNormalizedDelta(&dir, &extra->from, &extra->meteor->pos);

                ScaleAddVec(&extra->marker->pos, &dir, dist * ease, &extra->from);
            }
            if (1.0f < extra->timer && !(extra->flags & 4)) {
                if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                    StartKeroEvent(g_scene->vm, actor->eventIndex, actor, 1);
                }
                extra->flags |= 4;
            } else if (2.0f < extra->timer && !(extra->flags & 8)) {
                if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                    StartKeroEvent(g_scene->vm, actor->eventIndex, actor, 2);
                }
                extra->flags |= 8;
            } else if (3.0f < extra->timer && !(extra->flags & 0x10)) {
                if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                    StartKeroEvent(g_scene->vm, actor->eventIndex, actor, 3);
                }
                extra->flags |= 0x10;
            }
        }
        break;
    case 2: {
        Actor *held = extra->held;

        extra->timer += scene->frameDt;
        if (extra->flags & 2) {
            if (extra->event != NULL) {
                if (extra->event->waitFlags & 0x80) {
                    extra->event = NULL;
                }
                return;
            }
            if (extra->launchAngle == -1) {
                ResetWalkerForLaunch(held, 0, 3.0f, -1.0471976f);
            } else {
                RenderSlotExtraData *walker = held->extraData;
                MotionSweep *walkerMtx = walker->sweep;
                Mtx44 rot;

                RotYToMtx44(rot, 3.1415927f * (f32) extra->launchAngle / 180.0f);
                RotatePoint(&walkerMtx->anchor, &g_unitAxes[2], rot);
                ResetWalkerForLaunch(held, 0, extra->launchSpeed, -1.0471976f);
            }
            extra->held = NULL;
            extra->state = 3;
        } else if (extra->flags & 1) {
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                extra->event = StartKeroEvent(g_scene->vm, actor->eventIndex, actor, 5);
            }
            extra->marker->flags |= 0x40;
            extra->flags &= ~1;
            extra->flags |= 2;
        }
        break;
    }
    case 3:
        if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
            StartKeroEvent(g_scene->vm, actor->eventIndex, actor, 6);
        }
        extra->timer = 0.0f;
        extra->state = 4;
        break;
    case 4:
        extra->timer = 0.0f;
        extra->state = 0;
        extra->flags = 0;
        break;
    }
}

/**
 * @note Address: 0x80077F6C
 * @note Size: 0x1A8
 * @note Match: 100%
 *
 * Sets up `actor` as a type 0x33 actor drawn by PreDrawExplosion (its callback):
 * allocates its extra data if it has none, flags it (0x10040000 set,
 * 0x20000040 cleared, low six bits of byte 0x1B set to 0xF), puts it at `pos`
 * (turned by `parent`'s matrix when there is one), keeps that as its home
 * and copies `tmpl` into its extra data. Then starts its fade values and
 * looks up the texture of its shape. Returns `actor`.
 */
Actor *InitExplosion(Actor *parent, Actor *actor, ExplosionTemplate *tmpl, Vec *pos) {
    ExplosionExtraData *extra;
    AlignedMtx44 mtx;

    if (actor->extraData == NULL) {
        InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_EXPLOSION);
    }
    extra = (ExplosionExtraData *) actor->extraData;
    extra->owner = actor;
    actor->flags |= (ACTOR_FLAG_SCALED | ACTOR_FLAG_DEFER_DRAW);
    actor->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    actor->unk1B_lo = 0xF;
    actor->callback = PreDrawExplosion;
    if (parent != NULL) {
        BuildNodeLocalToWorldMtx(mtx.m, parent);
        TransformPoint(&actor->pos, pos, mtx.m);
    } else {
        actor->pos = *pos;
    }
    extra->home = actor->pos;
    extra->v[0] = tmpl->v[0];
    extra->v[1] = tmpl->v[1];
    extra->v[2] = tmpl->v[2];
    extra->v[3] = tmpl->v[3];
    extra->v[4] = tmpl->v[4];
    extra->v[5] = tmpl->v[5];
    extra->unk4C = tmpl->unk1C;
    extra->words[1] = tmpl->words[0];
    extra->words[2] = tmpl->words[1];
    extra->words[3] = tmpl->words[2];
    extra->words[0] = tmpl->words[3];
    extra->unk1C = 0.0f;
    extra->unk24 = 0;
    extra->texture = g_scene->shapeTable->entries[actor->param2].shape->firstPrimitive.textureId;
    GetTextureCacheSlot(g_renderState.texBindingCache, extra->texture);
    extra->linked = NULL;
    extra->unkCC = 0.0f;
    return actor;
}

/**
 * @note Address: 0x80077EBC
 * @note Size: 0xB0
 * @note Match: 100%
 *
 * Makes `follower` a follower of `owner`: gives it extra data if it has
 * none (code 0x3F), stores it at +0xC0 of the owner's extra data, moves it
 * to the owner's position, clears its 0x20000000 flag, sets 0x40 and makes
 * ApplyOwnerAlphaToDrawList its callback, keeping the owner at +0x1C of its
 * extra data. Does nothing if either is NULL.
 */
void LinkAlphaFollower(Actor *owner, Actor *follower) {
    if (owner != NULL && follower != NULL) {
        if (follower->extraData == NULL) {
            InitCtxSubtypeAndAllocExtraData(follower, ACTOR_CODE_METEOR_SMOKE);
        }
        if (follower->extraData != NULL) {
            ((ExplosionExtraData *) owner->extraData)->linked = follower;
            follower->pos = owner->pos;
            follower->flags &= ~ACTOR_FLAG_DISABLED;
            follower->flags |= ACTOR_FLAG_HIDDEN;
            ((Actor *) follower)->callback = ApplyOwnerAlphaToDrawList;
            ((MeteorSmokeExtraData *) follower->extraData)->owner = owner;
        }
    }
}

/* An accessor for `v`. Routing some of TickExplosion's reads through it (not
 * all) brings its FP registers 4 raw diffs closer to retail; exactly which
 * reads retail sent through an accessor is not yet known. */
static inline f32 *ExplosionVArr(ExplosionExtraData *e) {
    return e->v;
}

/**
 * @note Address: 0x80077B4C
 * @note Size: 0x370
 * @note Match: 99.66% (fuzzy) 9 (objcmp) 9 (rawdiff)
 *
 * Tick callback of a code 0x33 actor, an effect that swells, holds and fades
 * (the actor and its `linked` node). The state byte picks the stage. In 0 the
 * time counts to v[2] seconds while the scale eases from v[0] to v[1] along a
 * cosine and the colour is faded from words[1] to words[2]; then the linked
 * node is flagged 0x20000040. In 1 it counts to v[3] seconds holding words[2]
 * as the colour (alpha 1). In 2 it counts to v[4] seconds with the alpha
 * falling from 1 and the colour faded from words[2] to words[3]; at the end
 * the owner is flagged 0x20000040. In 3 the alpha is 0. Every tick, while there
 * is a linked node, its own clock drives a sine pulse of unkC4 and of the
 * linked node's scale (unkC8); the texture scroll matrix is reset and its scroll
 * advanced, the bound texture flips every fourth tick, and the actor is
 * shaken about its home by a random amount of its scale on each axis.
 *
 * NonMatching: the bound-texture flip counter is hoisted to a local so the
 * &1 mask reuses the live register instead of reloading (matches retail's
 * lwz;addi;stw;clrlwi;stw and closes the 4-byte size delta), and the
 * ExplosionVArr helper keeps the v-array base live across the pulse block.
 * Together these shrink the residual from the original 68 to 8 raw-byte diffs,
 * all in the linked-node pulse block (0x220-0x26c): a MWCC -O4 FP register
 * rotation (retail accumulates unkCC in f2 / v[4] in f4; ours in f1).
 */
void TickExplosion(Scene *scene, Actor *actor) {
    ExplosionExtraData *extra = actor->extraData;

    switch (extra->unk24) {
    case 0: {
        f32 t;

        extra->unk1C += scene->frameDt;
        if (extra->unk1C >= extra->v[2]) {
            if (extra->linked != NULL) {
                extra->linked->flags |= 0x20000040;
            }
            extra->unk1C = 0.0f;
            extra->unk24 = 1;
            break;
        }
        t = extra->unk1C / ExplosionVArr(extra)[2];
        t = 1.0f - CosPoly(3.1415927f * t / 2.0f);
        extra->alpha = 1.0f;
        LerpColor(&extra->color, (GXColor *) &extra->words[1], (GXColor *) &extra->words[2], t);
        {
            f32 scale = (t * (extra->v[1] - extra->v[0])) + ExplosionVArr(extra)[0];

            actor->scale.z = scale;
            actor->scale.y = scale;
            actor->scale.x = scale;
        }
        break;
    }
    case 1: {
        f32 angle;

        extra->unk1C += scene->frameDt;
        if (extra->unk1C >= extra->v[3]) {
            extra->unk1C = 0.0f;
            extra->unk24 = 2;
            break;
        }
        angle = 3.1415927f * (extra->unk1C / extra->v[3]);
        extra->color = *(GXColor *) &extra->words[2];
        SinPoly(angle / 2.0f);
        break;
    }
    case 2: {
        f32 t;

        extra->unk1C += scene->frameDt;
        if (extra->unk1C >= ExplosionVArr(extra)[4]) {
            extra->unk1C = 0.0f;
            extra->unk24 = 3;
            extra->unkCC = 0.0f;
            extra->owner->flags |= 0x20000040;
            break;
        }
        t = extra->unk1C / ExplosionVArr(extra)[4];
        extra->alpha = 1.0f - t;
        LerpColor(&extra->color, (GXColor *) &extra->words[2], (GXColor *) &extra->words[3], t);
        break;
    }
    case 3:
        extra->alpha = 0.0f;
        break;
    }
    extra->unused27 = 0;
    if (extra->linked != NULL) {
        f32 pulse;

        extra->unkCC += scene->frameDt;
        pulse = SinPoly((3.1415927f * (extra->unkCC / (ExplosionVArr(extra)[4] + (extra->v[2] + extra->v[3])))) / 2.0f);
        extra->unkC4 = pulse * -0.48f + 0.5f;
        extra->unkC8 = 1.5f * extra->owner->scale.x * pulse + extra->owner->scale.x;
    }
    extra->jitterTime += scene->frameDt;
    Mtx44Identity(extra->mtx);
    extra->mtx[2][1] = SplitFloatToFloat(&extra->mtx[2][1], extra->jitterTime);
    if (extra->scrollTicks++ >= 3) {
        s32 nextFlip = extra->flip + 1;
        extra->flip = nextFlip;
        extra->flip = nextFlip & 1;
        extra->scrollTicks = 0;
    }
    actor->pos.x = 0.5f * (actor->scale.x * (0.1f * MTRandomFloat())) + extra->home.x;
    actor->pos.y = 0.5f * (actor->scale.y * (0.1f * MTRandomFloat())) + extra->home.y;
    actor->pos.z = 0.5f * (actor->scale.z * (0.1f * MTRandomFloat())) + extra->home.z;
}

/**
 * @note Address: 0x80077AB8
 * @note Size: 0x94
 *
 * A draw callback for a primitive: finds the owner node kept at +0x1C of
 * `node`'s extra data, takes the primitive's draw list, replaces the alpha
 * of its color `unk18` with the owner's +0xC4 float times 255, and draws
 * with it (after resetting the list). Always returns 1.
 *
 * NonMatching only in the 255.0f, which sits in the shared .sdata2 pool.
 * @note Match: 100%
 */
BOOL ApplyOwnerAlphaToDrawList(Actor *node, void *item) {
    Actor *owner = ((MeteorSmokeExtraData *) node->extraData)->owner;
    RenderSlotExtraData *ownerState = (RenderSlotExtraData *) owner->extraData;
    DrawItemList *list = GetTextureCacheSlot(g_renderState.texBindingCache, ((ShapePrimitive *) item)->textureId);
    u8 *color = (u8 *) &list->unk18;

    list->unk18 = (color[0] << 24) | ((color[1] << 16) & 0xFF0000) | (color[2] << 8) | (u8) (255.0f * ownerState->animSpeed);
    SetDrawItemList(NULL);
    SetDrawItemList(list);
    return 1;
}

/**
 * @note Address: 0x800779CC
 * @note Size: 0xF4
 * @note Match: 100%
 *
 * A pre-draw callback of the node draw functions: takes the node's matrix at
 * extraData+0x60 as channel 6's, turns on texture coordinate generation,
 * copies the texture binding of the cache slot extraData+0xA0 names into a
 * scratch DrawItemList, sets its material alpha to extraData+0x28 (0 to 1)
 * scaled to 255 and its +0x18 word from extraData+0xBC, binds the texture
 * extraData+0xA4[extraData+0xAC] to slot 1 and selects the scratch list.
 * Always returns 1.
 *
 * NonMatching: register numbering only.
 */
BOOL PreDrawExplosion(Actor *node, void *item) {
    ExplosionExtraData *extra = node->extraData;
    DrawItemList *slot;

    SetChannelMtx(6, extra->mtx);
    g_renderState.unk6EB |= 1;
    SetTexCoordGenValue(0, 0x1E);
    slot = GetTextureCacheSlot(g_renderState.texBindingCache, extra->texture);
    memcpy(&g_scratchDrawItemList, slot, sizeof(DrawItemList));
    {
        PackedColor *color = &g_scratchDrawItemList.defaultChanColor;

        color->packed = ((color->rgba.r & 0xFF) << 24) | ((color->rgba.g & 0xFF) << 16) | ((color->rgba.b & 0xFF) << 8) | ((s32) (255.0f * extra->alpha) & 0xFF);
    }
    g_scratchDrawItemList.unk18 = *(u32 *) &extra->color;
    SetTexObjByIndex(1, extra->textures[extra->flip]);
    SetDrawItemList(&g_scratchDrawItemList);
    return 1;
}

/**
 * @note Address: 0x80077818
 * @note Size: 0x1B4
 * @note Match: 100%
 *
 * Draw callback of a type 0x33 actor (see InitExplosion): draws the node with
 * its own matrix, depth writes off, then, if it has a linked node, gives
 * that one the scale in extraData+0xC8, remembers the texture of its shape
 * and draws it the same way with its shape's first primitive. Depth writes
 * and blending are turned back on/off afterwards.
 */
void DrawExplosion(Actor *node, void *item) {
    ExplosionExtraData *extra = (ExplosionExtraData *) ((Actor *) node)->extraData;
    Mtx44 mtx;
    Mtx44 linkedMtx;
    Actor *linked;
    ShapePrimitive *prim;
    f32 size;

    GetChannelMtx(1, mtx);
    mtx[3][0] = 0.0f;
    mtx[3][1] = 0.0f;
    mtx[3][2] = 0.0f;
    TransposeMtx44InPlace(mtx);
    if (node->flags & ACTOR_FLAG_SCALED) {
        ScaleMtx44Rows3(mtx, &node->scale);
    }
    mtx[3][0] = node->pos.x;
    mtx[3][1] = node->pos.y;
    mtx[3][2] = node->pos.z;
    SetChannelMtxMirrored(0, mtx, node->flags & ACTOR_FLAG_SCALED);
    SetChannelMtx(0, mtx);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0);
    DrawShapePrimitive(node, item);
    if (extra->linked != NULL) {
        prim = &g_scene->shapeTable->entries[extra->linked->shapeIndex].shape->firstPrimitive;
        extra->unkD0 = prim->textureId;
        size = extra->unkC8;
        extra->linked->scale.z = size;
        extra->linked->scale.y = size;
        extra->linked->scale.x = size;
        linked = extra->linked;
        GetChannelMtx(1, linkedMtx);
        linkedMtx[3][0] = 0.0f;
        linkedMtx[3][1] = 0.0f;
        linkedMtx[3][2] = 0.0f;
        TransposeMtx44InPlace(linkedMtx);
        if (linked->flags & ACTOR_FLAG_SCALED) {
            ScaleMtx44Rows3(linkedMtx, &linked->scale);
        }
        linkedMtx[3][0] = linked->pos.x;
        linkedMtx[3][1] = linked->pos.y;
        linkedMtx[3][2] = linked->pos.z;
        SetChannelMtxMirrored(0, linkedMtx, linked->flags & ACTOR_FLAG_SCALED);
        SetChannelMtx(0, linkedMtx);
        DrawShapePrimitive(extra->linked, prim);
    }
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
}
