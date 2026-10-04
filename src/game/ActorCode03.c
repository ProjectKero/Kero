#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include <dolphin/gx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/DrawEngineFlush.h"
#include "game/Message.h"
#include "game/SetChannelMtx.h"
#include "game/ShapeRecord.h"
#include "game/TransposeMtx44InPlace.h"
#include "game/sweep_data/DrawSpriteNode.h"
#include "game/Scene.h"
#include "game/PoolNodeList.h"
#include <dolphin/mtx.h>
#include "game/ActorCode3ExtraData.h"
#include "game/EvaluateEasingCurve.h"
#include "game/GameState.h"
#include "game/PsVec.h"
#include "game/RenderSlotExtraData.h"
#include "game/SetActorStateAndForward.h"
#include "game/SnapActorToGroundHeight.h"
#include "game/SpawnSfxEmitterActor.h"
#include "game/StartActorEvent.h"
#include "game/StartJumpToward.h"
#include "game/TickActorCode03.h"
#include "game/Vec3NormalizeH.h"
#include "perlin/noise.h"
#include "game/ActorCode.h"
#include "game/FlagParentGroup.h"
#include "game/MTRandom.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/ResetLevelExitGlobalsGroupB.h"
#include "game/InitActorCode03.h"
#include "game/DrawActorCode03Sprite.h"
#include "game/FinishHitReaction.h"
#include "game/GetActorExtraDataShortField0x20.h"

/* This unit's .sbss, defined last-first: MWCC emits uninitialized small data in reverse order. */
s32 g_actorCode03KindOneCount;
s32 g_actorCode03KindTwoCount;



/* A sprite cell's texture rectangle. */
typedef struct SpriteUvRow {
    s16 uv[4][2]; /* (u, v) corners: (u0, v0), (u0, v1), (u1, v0), (u1, v1) */
} SpriteUvRow;



/* How far each animation frame moves the texture rectangle. */
typedef struct SpriteFrameOffset {
    s16 du;
    s16 dv;
} SpriteFrameOffset;



SpriteUvRow g_spriteCellUvs[8] = {
    { { { 0x0000, 0x0000 }, { 0x0000, 0x0100 }, { 0x0080, 0x0000 }, { 0x0080, 0x0100 } } },
    { { { 0x0080, 0x0000 }, { 0x0080, 0x0100 }, { 0x0100, 0x0000 }, { 0x0100, 0x0100 } } },
    { { { 0x0100, 0x0000 }, { 0x0100, 0x0100 }, { 0x0180, 0x0000 }, { 0x0180, 0x0100 } } },
    { { { 0x0180, 0x0000 }, { 0x0180, 0x0100 }, { 0x0200, 0x0000 }, { 0x0200, 0x0100 } } },
    { { { 0x0200, 0x0000 }, { 0x0200, 0x0100 }, { 0x0280, 0x0000 }, { 0x0280, 0x0100 } } },
    { { { 0x0280, 0x0000 }, { 0x0280, 0x0100 }, { 0x0300, 0x0000 }, { 0x0300, 0x0100 } } },
    { { { 0x0300, 0x0000 }, { 0x0300, 0x0100 }, { 0x0380, 0x0000 }, { 0x0380, 0x0100 } } },
    { { { 0x0380, 0x0000 }, { 0x0380, 0x0100 }, { 0x0400, 0x0000 }, { 0x0400, 0x0100 } } },
};



SpriteFrameOffset g_spriteFrameOffsets[4] = {
    { 0x0000, 0x0000 },
    { 0x0000, 0x0100 },
    { 0x0000, 0x0200 },
    { 0x0000, 0x0000 },
};



/**
 * @note Address: 0x8004D4B8
 * @note Size: 0x78
 * @note Match: 96.39% (fuzzy)
 *
 * Same node release as FinishHitReaction: if ctx->0x74's +0x40
 * pool-node handle is set, releases it back to the scene's actor pool
 * and clears it. Then
 * unconditionally copies sub's own +0x30/+0x34 field pair (adjacent, and
 * genuinely copied together as a single 8-byte struct - retail loads
 * both before storing either) into ctx's own +0x38/+0x3c fields, copies
 * sub's own +0x38 field into ctx's own +0x40, and zeroes sub's own
 * +0x23/+0x26 bytes. 2 bl callers found (0x8001fa24, 0x800225b0),
 * neither independently landed yet - real name/purpose (a HitReaction-
 * cluster sibling given the shared node-release shape and nearby
 * address, but with a reset-to-zero rather than FinishHitReaction's
 * mark-as-2 ending) not confirmed.
 */
typedef struct { u32 a; u32 b; } U32Pair;

/**
 * @note Address: 0x8004D2A0
 * @note Size: 0x218
 * @note Match: 96.39% (fuzzy)
 *
 * Draw callback of a node whose extra data picks a sprite: positions the
 * node's matrix, binds the texture of `item` and draws one textured quad
 * through indexed vertices. The quad is the face record just past `item`'s
 * vertex array; its four vertex indices go out with the texture coordinates
 * that the extra data's row (+0x24) of g_spriteCellUvs selects, the columns
 * swapped when the byte at +0x22 is set, and rows offset by the entry (+0x20)
 * of g_spriteFrameOffsets. Real struct names are unconfirmed - kept as raw offsets.
 *
 * NonMatching: scheduling only - retail looks up the frame offset before the
 * sprite row.
 */
void DrawSpriteNode(Actor *node, void *item) {
    u8 *extra = (u8 *) ((Actor *) node)->extraData;
    ShapePrimitive *prim = (ShapePrimitive *) item;
    AlignedMtx44 mtx;
    ShapeVertex *vertices;
    u16 *face;
    SpriteUvRow *row;
    s16 left;
    s16 right;
    s16 frame;
    s32 top;
    s32 bottom;

    GetChannelMtx(1, mtx.m);
    mtx.m[3][0] = 0.0f;
    mtx.m[3][1] = 0.0f;
    mtx.m[3][2] = 0.0f;
    TransposeMtx44InPlace(mtx.m);
    mtx.m[3][0] = node->pos.x;
    mtx.m[3][1] = node->pos.y;
    mtx.m[3][2] = node->pos.z;
    SetChannelMtx(0, mtx.m);
    BindTextTexture(prim->textureId);
    vertices = prim->vertices;
    face = (u16 *) ((u8 *) vertices + prim->vertexCount * 0x18);
    if (extra[0x22] == 0) {
        left = g_spriteCellUvs[*(u16 *) (extra + 0x24)].uv[0][0];
        right = g_spriteCellUvs[*(u16 *) (extra + 0x24)].uv[2][0];
    } else {
        right = g_spriteCellUvs[*(u16 *) (extra + 0x24)].uv[0][0];
        left = g_spriteCellUvs[*(u16 *) (extra + 0x24)].uv[2][0];
    }
    frame = g_spriteFrameOffsets[*(u16 *) (extra + 0x20)].dv;
    row = &g_spriteCellUvs[*(u16 *) (extra + 0x24)];
    top = frame + row->uv[0][1];
    bottom = frame + row->uv[1][1];
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_INDEX16, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_NRM, GX_INDEX16, GX_NRM_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 10);
    FlushChannelState();
    GXSetArray(GX_VA_POS, vertices, 0x18);
    GXSetArray(GX_VA_NRM, (u8 *) vertices + 0xC, 0x18);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition1x16(face[2]);
    GXNormal1x16(face[2]);
    GXTexCoord1x16(left);
    GXTexCoord1x16(top);
    GXPosition1x16(face[3]);
    GXNormal1x16(face[3]);
    GXTexCoord1x16(right);
    GXTexCoord1x16(top);
    GXPosition1x16(face[4]);
    GXNormal1x16(face[4]);
    GXTexCoord1x16(right);
    GXTexCoord1x16(bottom);
    GXPosition1x16(face[5]);
    GXNormal1x16(face[5]);
    GXTexCoord1x16(left);
    GXTexCoord1x16(bottom);
    GXEnd();
}

void DrawActorCode03Sprite(void *ctx) {
    void *sub = *(void **) ((u8 *) ctx + 0x74);
    void *node = *(void **) ((u8 *) sub + 0x40);

    if (node != NULL) {
        ReleasePoolNode(g_scene->actorPool, node);
        *(u32 *) ((u8 *) sub + 0x40) = 0;
    }
    *(U32Pair *) ((u8 *) ctx + 0x38) = *(U32Pair *) ((u8 *) sub + 0x30);
    *(u32 *) ((u8 *) ctx + 0x40) = *(u32 *) ((u8 *) sub + 0x38);
    *(u8 *) ((u8 *) sub + 0x23) = 0;
    *(u8 *) ((u8 *) sub + 0x26) = 0;
}

/* Whether the level player is landing on the pad: standing (pose 6), not in
 * state 0x80, no round ending, between 5.0f under the pad top and the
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
            if (top - 5.0f < player->pos.y && player->pos.y < top) {
                s32 pending;

                if (g_levelData->flags & 0x08000000) {
                    pending = -1;
                } else {
                    pending = g_levelData->pendingEvent;
                }
                if (pending != 0xB && playerExtra->pose == 6) {
                    f32 radiusSq = 9.0f;
                    f32 dx;
                    f32 dz;

                    if (pending == 6) {
                        radiusSq *= 2.25f;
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
 * @note Match: 97.58% (fuzzy)
 *
 * Tick callback of a code 3 actor, a floating pad. Its clock runs on and,
 * until it has thrown the player, the pad bobs: the frame comes from the
 * clock, its x from noise and its y from an easing curve. State 0 waits for
 * the level player to land on it (PlayerLandsOnPad): the landing sound for
 * its kind is started, the pad notes where it is (lifted a little if the
 * ground is below), event 1 runs, the player is held (SetActorStateAndForward)
 * and the state is 1. State 1 holds the player 1.0f seconds, then
 * throws it with StartJumpToward (state 4, settled). State 2 fades: after
 * 0.5f seconds event 3 runs, the pad is flagged 0x20000000 and the
 * state is 4.
 *
 * NonMatching: register numbering only (retail keeps the tick in r29 and the actor in r30, and reuses r29 for the player in state 0).
 */
void TickActorCode03(Scene *scene, Actor *actor) {
    ActorCode3ExtraData *extra = actor->extraData;
    f32 ease;

    extra->unk28 = extra->unk28 + scene->frameDt;
    ease = EvaluateEasingCurve(3, extra->unk28, 1.0f) - 0.5f;
    extra->frame = g_actorCode03FrameCycle[(s32) (extra->unk28 / 0.0125f) & 0xF];
    if (extra->settled == 0) {
        actor->pos.z = extra->home.z;
        actor->pos.x = 0.5f * noise2(actor->pos.x, actor->pos.y) + extra->home.x;
        actor->pos.y = 0.2f * ease + extra->home.y;
    }
    switch (extra->state) {
    case 0:
        if (PlayerLandsOnPad(actor)) {
            Actor *player = g_levelData->player;
            Vec dir;

            if (extra->kind == 0) {
                extra->emitter = SpawnSfxEmitterActor(0x165, actor, 20.0f);
            } else if (extra->kind == 1) {
                extra->emitter = SpawnSfxEmitterActor(0x166, actor, 20.0f);
            } else if (extra->kind == 2) {
                extra->emitter = SpawnSfxEmitterActor(0x167, actor, 20.0f);
            }
            SubVecXZ(&dir, &actor->pos, &player->pos);
            NormalizeVec3(&dir);
            ScaleAddVec(&actor->pos, &dir, 3.0f, &player->pos);
            if (SnapActorToGroundHeight(actor)) {
                actor->pos.y = actor->pos.y + 2.5f;
            }
            extra->home = actor->pos;
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, actor->unk18, actor, 1);
            }
            SetActorStateAndForward(player, -1, 1);
            extra->held = player;
            extra->holdTimer = 0.0f;
            extra->state = 1;
        }
        break;
    case 1:
        extra->holdTimer = extra->holdTimer + scene->frameDt;
        if (extra->holdTimer >= 1.0f) {
            StartJumpToward(extra->held, actor);
            extra->settled = 1;
            extra->state = 4;
        }
        break;
    case 2:
        extra->unk28 = extra->unk28 + scene->frameDt;
        if (extra->unk28 >= 0.5f) {
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, actor->unk18, actor, 3);
            }
            actor->flags |= ACTOR_FLAG_DISABLED;
            extra->state = 4;
        }
        break;
    case 4:
        break;
    }
}

/**
 * @note Address: 0x8004D908
 * @note Size: 0x94
 * @note Match: 100.00% (fuzzy)
 *
 * If the actor's extra-data +0x40 pool-node handle is set, releases it
 * back to the scene's actor pool and clears it. Always ORs bit 0x40 into
 * the actor's flags, and if bit 0x800000 is also set, dispatches event
 * 2 for the actor through StartActorEvent. Finishes by resetting the
 * extra-data +0x28 float to zero and the +0x26 byte to 2.
 */
void FinishHitReaction(Actor *ctx) {
    void *sub = ctx->extraData;
    void *node = *(void **) ((u8 *) sub + 0x40);

    if (node != NULL) {
        ReleasePoolNode(g_scene->actorPool, node);
        *(u32 *) ((u8 *) sub + 0x40) = 0;
    }
    ctx->flags |= ACTOR_FLAG_HIDDEN;
    if (ctx->flags & ACTOR_FLAG_HAS_EVENT) {
        StartActorEvent(g_scene->eventRecords, ctx->unk18, ctx, 2);
    }
    *(f32 *) ((u8 *) sub + 0x28) = 0.0f;
    *(s8 *) ((u8 *) sub + 0x26) = 2;
}

/**
 * @note Address: 0x8004D99C
 * @note Size: 0xC
 * @note Match: 100.00% (fuzzy)
 *
 * Reads a u16 from the actor's own extra-data buffer at +0x20. Reached
 * only through g_actorEventOpcodeTable via
 * game/ActorEventHandlerCluster_8002F1E8.c.
 */
s32 GetActorExtraDataShortField0x20(Actor *actor) {
    void *extraData = actor->extraData;
    return *(u16 *) ((u8 *) extraData + 0x20);
}

/**
 * @note Address: 0x8004D9A8
 * @note Size: 0x1A0
 * @note Match: 98.85% (fuzzy)
 *
 * Sets up an actor with extra data code 3: flags 0x20020 set, the low six
 * bits of byte 0x1B set to 3. `kind` 3 asks for a random kind: 0 gives 2,
 * 1-2 give 1 (and count one more in g_actorCode03KindOneCount), 3-9 give 0, and either
 * counter above 8 forces 3-9. Stores the kind, `c` and a random 0-3, resets
 * the actor's vectors, snaps it to the ground (lifting it a little if that
 * found any) and keeps its position as its home.
 *
 * NonMatching: byte-identical code; the only difference is the relocation
 * of the int-to-float bias constant (retail's shared @374 vs this
 * compile's own local copy).
 */
void InitActorCode03(Actor *actor, s32 kind, s32 c) {
    ActorCode3ExtraData *extra;
    s32 pick;

    actor->unk1B_lo = 3;
    actor->flags |= ACTOR_FLAG_MARKER | 0x20;
    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_03);
    extra = (ActorCode3ExtraData *) actor->extraData;
    if (kind == 3) {
        pick = MTRandomSmall() % 10;
        if (g_actorCode03KindOneCount > 8) {
            pick = 3;
        }
        if (g_actorCode03KindTwoCount > 8) {
            pick = 3;
        }
        if (pick == 0) {
            kind = 2;
        } else if (pick >= 1 && pick < 3) {
            kind = 1;
            g_actorCode03KindOneCount += 1;
        } else if (pick >= 3 && pick < 10) {
            kind = 0;
        }
    }
    extra->unk28 = (f32) (MTRandomSmall() & 3);
    extra->kind = kind;
    extra->unk22 = c;
    extra->state = 0;
    actor->vecB.x = 0.125f;
    actor->vecB.y = 0.125f;
    actor->vecB.z = 0.125f;
    actor->vecA.x = -0.125f;
    actor->vecA.y = -0.125f;
    actor->vecA.z = -0.125f;
    FlagParentGroup(actor);
    if (SnapActorToGroundHeight(actor)) {
        actor->pos.y = actor->pos.y + 2.5f;
    }
    extra->home.x = actor->pos.x;
    extra->home.y = actor->pos.y;
    extra->home.z = actor->pos.z;
}
