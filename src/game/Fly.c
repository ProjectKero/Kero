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
#include "game/sweep_data/DrawFlySprite.h"
#include "game/Scene.h"
#include "game/PoolNodeList.h"
#include <dolphin/mtx.h>
#include "game/FlyExtraData.h"
#include "game/EvaluateEasingCurve.h"
#include "game/GameState.h"
#include "game/PsVec.h"
#include "game/RenderSlotExtraData.h"
#include "game/SetActorStateAndForward.h"
#include "game/SnapActorToGroundHeight.h"
#include "game/SpawnSfxEmitterActor.h"
#include "game/StartActorEvent.h"
#include "game/StartJumpToward.h"
#include "game/TickFly.h"
#include "game/Vec3NormalizeH.h"
#include "perlin/noise.h"
#include "game/ActorCode.h"
#include "game/FlagParentGroup.h"
#include "game/MTRandom.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/ResetLevelExitGlobalsGroupB.h"
#include "game/InitFly.h"
#include "game/ReleaseFly.h"
#include "game/EatFly.h"
#include "game/GetFlyKind.h"

/* This unit's .sbss, defined last-first: MWCC emits uninitialized small data in reverse order. */
s32 g_flyKind1Count;
s32 g_flyKind2Count;



/* A fly sprite cell's texture rectangle: one wing-beat frame. */
typedef struct SpriteUvRow {
    s16 uv[4][2]; /* (u, v) corners: (u0, v0), (u0, v1), (u1, v0), (u1, v1) */
} SpriteUvRow;



/* How far each fly kind moves the texture rectangle (its own sprite row). */
typedef struct SpriteFrameOffset {
    s16 du;
    s16 dv;
} SpriteFrameOffset;



SpriteUvRow g_flyFrameUvs[8] = {
    { { { 0x0000, 0x0000 }, { 0x0000, 0x0100 }, { 0x0080, 0x0000 }, { 0x0080, 0x0100 } } },
    { { { 0x0080, 0x0000 }, { 0x0080, 0x0100 }, { 0x0100, 0x0000 }, { 0x0100, 0x0100 } } },
    { { { 0x0100, 0x0000 }, { 0x0100, 0x0100 }, { 0x0180, 0x0000 }, { 0x0180, 0x0100 } } },
    { { { 0x0180, 0x0000 }, { 0x0180, 0x0100 }, { 0x0200, 0x0000 }, { 0x0200, 0x0100 } } },
    { { { 0x0200, 0x0000 }, { 0x0200, 0x0100 }, { 0x0280, 0x0000 }, { 0x0280, 0x0100 } } },
    { { { 0x0280, 0x0000 }, { 0x0280, 0x0100 }, { 0x0300, 0x0000 }, { 0x0300, 0x0100 } } },
    { { { 0x0300, 0x0000 }, { 0x0300, 0x0100 }, { 0x0380, 0x0000 }, { 0x0380, 0x0100 } } },
    { { { 0x0380, 0x0000 }, { 0x0380, 0x0100 }, { 0x0400, 0x0000 }, { 0x0400, 0x0100 } } },
};



SpriteFrameOffset g_flyKindUvOffsets[4] = {
    { 0x0000, 0x0000 },
    { 0x0000, 0x0100 },
    { 0x0000, 0x0200 },
    { 0x0000, 0x0000 },
};



typedef struct { u32 a; u32 b; } U32Pair;

/**
 * @note Address: 0x8004D2A0
 * @note Size: 0x218
 * @note Match: 98.32% (fuzzy)
 *
 * Draw callback of a fly: a camera-facing sprite at the fly's position. Binds
 * the texture of `item` and draws one textured quad through indexed vertices
 * (the face record just past `item`'s vertex array). The texture rectangle is
 * the wing-beat frame (FlyExtraData.frame, +0x24) of g_flyFrameUvs, its columns
 * swapped when the fly is mirrored (+0x22), moved down to the fly kind's row
 * (+0x20) by g_flyKindUvOffsets. Kept as raw offsets.
 *
 * NonMatching: scheduling only - retail looks up the frame offset before the
 * sprite row.
 */
void DrawFlySprite(Actor *node, void *item) {
    u8 *extra = (u8 *) ((Actor *) node)->extraData;
    ShapePrimitive *prim = (ShapePrimitive *) item;
    AlignedMtx44 mtx;
    ShapeVertex *vertices;
    u16 *face;
    SpriteUvRow *row;
    s16 left;
    s16 right;
    s32 frame;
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
        left = g_flyFrameUvs[*(u16 *) (extra + 0x24)].uv[0][0];
        right = g_flyFrameUvs[*(u16 *) (extra + 0x24)].uv[2][0];
    } else {
        right = g_flyFrameUvs[*(u16 *) (extra + 0x24)].uv[0][0];
        left = g_flyFrameUvs[*(u16 *) (extra + 0x24)].uv[2][0];
    }
    frame = g_flyKindUvOffsets[*(u16 *) (extra + 0x20)].dv;
    row = &g_flyFrameUvs[*(u16 *) (extra + 0x24)];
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

/**
 * @note Address: 0x8004D4B8
 * @note Size: 0x78
 * @note Match: 100.00% (fuzzy)
 *
 * The frog lost the fly it was jumping for (its movement event 8/0x1E, or
 * UpdateHitReactionMovementState leaving pose 0x1F without eating it): stops
 * the fly's buzz, puts it back where it was placed (FlyExtraData.home) and
 * sets it hovering again (settled and state cleared), so it can catch a frog
 * again.
 */
void ReleaseFly(void *ctx) {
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

/* Whether the level's frog comes within the fly's reach: in pose 6, without
 * flag 0x80, no round ending (level flags 0x820), less than 5.0f below the
 * fly, and within 3.0f of it on the ground. The active item (pendingEvent, see
 * UseStockedItem) changes the reach: FlyDar (6) widens it 1.5 times, Fly-Bye
 * (0xB) turns it off. */
static inline s32 FrogInFlyReach(Actor *actor) {
    Actor *frog = g_levelData->player;

    if (frog == NULL) {
        return 0;
    }
    if (g_levelData->flags & 0x820) {
        return 0;
    }
    {
        RenderSlotExtraData *frogExtra = frog->extraData;

        if (frogExtra->pose == 6) {
            FlyExtraData *self;
            f32 top;

            self = actor->extraData;
            if (frogExtra->flags & 0x80) {
                return 0;
            }
            top = self->home.y;
            if (top - 5.0f < frog->pos.y && frog->pos.y < top) {
                s32 pending;

                if (g_levelData->flags & 0x08000000) {
                    pending = -1;
                } else {
                    pending = g_levelData->pendingEvent;
                }
                if (pending != 0xB && frogExtra->pose == 6) {
                    f32 radiusSq = 9.0f;
                    f32 dx;
                    f32 dz;

                    if (pending == 6) {
                        radiusSq *= 2.25f;
                    }
                    dx = frog->pos.x - actor->pos.x;
                    dz = frog->pos.z - actor->pos.z;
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
 * Tick callback of a fly (actor code 3). Its clock runs on and, until the
 * frog jumps for it, it hovers: the wing-beat frame comes from the clock, its
 * x from noise and its y from an easing curve. State 0 waits for the frog to
 * come within reach (FrogInFlyReach): the buzz for its kind starts, the fly
 * moves to 3.0f from the frog (lifted a little above any ground) and hovers
 * there, event 1 runs, the frog is held in pose 7 (SetActorStateAndForward)
 * and the state is 1. State 1 holds the frog 1.0f seconds, then makes it jump
 * to the fly with StartJumpToward (state 4, settled); the frog eats it on
 * arrival (EatFly). State 2, set by EatFly, fades: after 0.5f seconds event 3
 * runs, the fly is flagged 0x20000000 and the state is 4.
 *
 * NonMatching: register numbering only (retail keeps the tick in r29 and the actor in r30, and reuses r29 for the frog in state 0).
 */
void TickFly(Scene *scene, Actor *actor) {
    FlyExtraData *extra = actor->extraData;
    f32 ease;

    extra->clock = extra->clock + scene->frameDt;
    ease = EvaluateEasingCurve(3, extra->clock, 1.0f) - 0.5f;
    extra->frame = g_flyFrameCycle[(s32) (extra->clock / 0.0125f) & 0xF];
    if (extra->settled == 0) {
        actor->pos.z = extra->home.z;
        actor->pos.x = 0.5f * noise2(actor->pos.x, actor->pos.y) + extra->home.x;
        actor->pos.y = 0.2f * ease + extra->home.y;
    }
    switch (extra->state) {
    case 0:
        if (FrogInFlyReach(actor)) {
            Actor *frog = g_levelData->player;
            Vec dir;

            if (extra->kind == 0) {
                extra->emitter = SpawnSfxEmitterActor(0x165, actor, 20.0f);
            } else if (extra->kind == 1) {
                extra->emitter = SpawnSfxEmitterActor(0x166, actor, 20.0f);
            } else if (extra->kind == 2) {
                extra->emitter = SpawnSfxEmitterActor(0x167, actor, 20.0f);
            }
            SubVecXZ(&dir, &actor->pos, &frog->pos);
            NormalizeVec3(&dir);
            ScaleAddVec(&actor->pos, &dir, 3.0f, &frog->pos);
            if (SnapActorToGroundHeight(actor)) {
                actor->pos.y = actor->pos.y + 2.5f;
            }
            extra->home = actor->pos;
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, actor->unk18, actor, 1);
            }
            SetActorStateAndForward(frog, -1, 1);
            extra->frog = frog;
            extra->holdTimer = 0.0f;
            extra->state = 1;
        }
        break;
    case 1:
        extra->holdTimer = extra->holdTimer + scene->frameDt;
        if (extra->holdTimer >= 1.0f) {
            StartJumpToward(extra->frog, actor);
            extra->settled = 1;
            extra->state = 4;
        }
        break;
    case 2:
        extra->clock = extra->clock + scene->frameDt;
        if (extra->clock >= 0.5f) {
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
 * The frog has reached the fly and eats it (UpdateHitReactionMovementState,
 * after sound 0x159; that caller also counts flies eaten toward Bottle Cap
 * #19, "Fly"): stops the fly's buzz, hides it, runs its event 2, and restarts
 * its clock in state 2 so TickFly fades it out.
 */
void EatFly(Actor *ctx) {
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
 * The fly's kind (0-2), for the event scripts (OpGetFlyKind).
 */
s32 GetFlyKind(Actor *actor) {
    void *extraData = actor->extraData;
    return *(u16 *) ((u8 *) extraData + 0x20);
}

/**
 * @note Address: 0x8004D9A8
 * @note Size: 0x1A0
 * @note Match: 98.85% (fuzzy)
 *
 * Sets up `actor` as a fly (actor code 3): flags 0x20020 set, the low six
 * bits of byte 0x1B set to 3. `kind` 3 asks for a random kind: 0 gives 2
 * (1 in 10), 1-2 give 1 (and count one more in g_flyKind1Count), 3-9 give 0,
 * and either counter above 8 forces 3-9. Nothing ever increments
 * g_flyKind2Count. Stores the kind, `mirrored` and a random clock of 0-3,
 * sets a 0.25f bounding box, snaps it to the ground (lifting it a little if
 * that found any) and keeps its position as its home.
 *
 * NonMatching: byte-identical code; the only difference is the relocation
 * of the int-to-float bias constant (retail's shared @374 vs this
 * compile's own local copy).
 */
void InitFly(Actor *actor, s32 kind, s32 mirrored) {
    FlyExtraData *extra;
    s32 pick;

    actor->unk1B_lo = 3;
    actor->flags |= ACTOR_FLAG_MARKER | 0x20;
    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_FLY);
    extra = (FlyExtraData *) actor->extraData;
    if (kind == 3) {
        pick = MTRandomSmall() % 10;
        if (g_flyKind1Count > 8) {
            pick = 3;
        }
        if (g_flyKind2Count > 8) {
            pick = 3;
        }
        if (pick == 0) {
            kind = 2;
        } else if (pick >= 1 && pick < 3) {
            kind = 1;
            g_flyKind1Count += 1;
        } else if (pick >= 3 && pick < 10) {
            kind = 0;
        }
    }
    extra->clock = (f32) (MTRandomSmall() & 3);
    extra->kind = kind;
    extra->mirrored = mirrored;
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
