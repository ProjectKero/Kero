#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stddef.h>

#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/RenderPipeline.h"
#include "game/ShapeRecord.h"
#include "game/Mtx44.h"
#include "game/Fly.h"
#include "game/Scene.h"
#include "game/ActorPool.h"
#include "game/FlyExtraData.h"
#include "game/EasingAndBasis.h"
#include "game/GameState.h"
#include "game/PsVec.h"
#include "game/ModelExtraData.h"
#include "game/FrogMovement.h"
#include "game/ActorTreeOps.h"
#include "game/SoundPlayback.h"
#include "game/Vec3Math.h"
#include "perlin/noise.h"
#include "game/ActorCode.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/DispatchActorHit.h"
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXGeometry.h>
#include <dolphin/gx/GXVert.h>
#include "game/ActorEvent.h"
#include "game/VertexFormats.h"
#include "game/SfxIds.h"
#include "game/ItemId.h"
#include "game/RenderPipelineState.h"

/* Per-level counts of randomly picked kind 1 and kind 2 flies (InitFly);
 * the kind 2 count is never incremented. */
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

/* The fly's wing-beat frame for each sixteenth of its cycle: up 0-7, back down. */
u8 g_flyFrameCycle[16] = { 0, 1, 2, 3, 4, 5, 6, 7, 7, 6, 5, 4, 3, 2, 1, 0 };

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

/* Whether `frog`, the level's frog, comes within the fly's reach: in MOVEMENT_POSE_RESTING, without
 * flag 0x80, no round ending (level flags 0x820), less than 5.0f below the
 * fly, and within 3.0f of it on the ground. The active item (activeItem, see
 * UseStockedItem) changes the reach: FlyDar (6) widens it 1.5 times, Fly-Bye
 * (0xB) turns it off. */
static inline s32 FrogInFlyReach(Actor *actor, Actor *frog) {
    if (frog == NULL) {
        return 0;
    }
    if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
        return 0;
    }
    {
        ModelExtraData *frogExtra = frog->extraData;

        if (frogExtra->pose == MOVEMENT_POSE_RESTING) {
            FlyExtraData *self;
            f32 top;

            self = actor->extraData;
            if (frogExtra->flags & MODEL_REWOUND) {
                return 0;
            }
            top = self->home.y;
            if (top - 5.0f < frog->pos.y && frog->pos.y < top) {
                s32 pending;

                if (g_levelData->flags & LEVEL_FLAG_ITEM_HIDDEN) {
                    pending = -1;
                } else {
                    pending = g_levelData->activeItem;
                }
                if (pending != ITEM_FLY_BYE && frogExtra->pose == MOVEMENT_POSE_RESTING) {
                    f32 radiusSq = 9.0f;

                    if (pending == ITEM_FLYDAR) {
                        radiusSq *= 2.25f;
                    }
                    if (SquareDistXZ(&frog->pos, &actor->pos) < radiusSq) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

/**
 * @note Address: 0x8004DB48
 * @note Size: 0x14
 *
 * Zeroes g_flyKind1Count and g_flyKind2Count. Called by ResetLevelExitState
 * when a level exits.
 */
void ResetFlyKindCounts(void) {
    g_flyKind1Count = 0;
    g_flyKind2Count = 0;
}

/**
 * @note Address: 0x8004D9A8
 * @note Size: 0x1A0
 *
 * Sets up `actor` as a fly (ACTOR_CODE_FLY): flags 0x20020 set, the low six
 * bits of byte 0x1B set to 3. `kind` 3 asks for a random kind: 0 gives 2
 * (1 in 10), 1-2 give 1 (and count one more in g_flyKind1Count), 3-9 give 0,
 * and either counter above 8 forces 3-9. Nothing ever increments
 * g_flyKind2Count. Stores the kind, `mirrored` and a random clock of 0-3,
 * sets a 0.25f bounding box, snaps it to the ground (lifting it a little if
 * that found any) and keeps its position as its home.
 */
void InitFly(Actor *actor, s32 kind, s32 mirrored) {
    FlyExtraData *extra;
    s32 pick;

    actor->drawKindByte = DRAW_KIND_FLY_SPRITE;
    actor->flags |= ACTOR_FLAG_SHADOW | ACTOR_FLAG_NO_FADE;
    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_FLY);
    extra = actor->extraData;
    if (kind == FLY_KIND_RANDOM) {
        pick = MTRandomSmall() % 10;
        if (g_flyKind1Count > 8) {
            pick = 3;
        }
        if (g_flyKind2Count > 8) {
            pick = 3;
        }
        if (pick == 0) {
            kind = FLY_KIND_POISON;
        } else if (pick >= 1 && pick < 3) {
            kind = FLY_KIND_GOLD;
            g_flyKind1Count += 1;
        } else if (pick >= 3 && pick < 10) {
            kind = FLY_KIND_NORMAL;
        }
    }
    extra->clock = (MTRandomSmall() & 3);
    extra->kind = kind;
    extra->mirrored = mirrored;
    extra->state = FLY_STATE_HOVER;
    actor->extentMax.x = 0.125f;
    actor->extentMax.y = 0.125f;
    actor->extentMax.z = 0.125f;
    actor->extentMin.x = -0.125f;
    actor->extentMin.y = -0.125f;
    actor->extentMin.z = -0.125f;
    FlagParentGroup(actor);
    if (SnapActorToGroundHeight(actor)) {
        actor->pos.y += 2.5f;
    }
    extra->home.x = actor->pos.x;
    extra->home.y = actor->pos.y;
    extra->home.z = actor->pos.z;
}

/**
 * @note Address: 0x8004D99C
 * @note Size: 0xC
 *
 * The fly's kind (0-2), for the event scripts (OpGetFlyKind).
 */
s32 GetFlyKind(Actor *actor) {
    FlyExtraData *extraData = actor->extraData;
    return extraData->kind;
}

/**
 * @note Address: 0x8004D908
 * @note Size: 0x94
 *
 * The frog has reached the fly and eats it (UpdateJumpToFlyMovementState,
 * after SFX_EAT_FLY; that caller also counts flies eaten toward Bottle Cap
 * #19, "Fly"): stops the fly's buzz, hides it, runs its FLY_EVENT_EATEN, and restarts
 * its clock in FLY_STATE_EATEN so TickFly fades it out.
 */
void EatFly(Actor *fly) {
    FlyExtraData *sub = fly->extraData;
    Actor *node = sub->emitter;

    if (node != NULL) {
        ReleaseActor(g_scene->actorPool, node);
        sub->emitter = NULL;
    }
    fly->flags |= ACTOR_FLAG_HIDDEN;
    StartActorEvent(fly, FLY_EVENT_EATEN);
    sub->clock = 0.0f;
    sub->state = FLY_STATE_EATEN;
}

/* TickFly's FLY_STATE_HOVER: waits for the frog to come within reach, then grabs it. */
static inline s32 TickFlyHover(Scene *scene, Actor *actor, FlyExtraData *extra) {
    Actor *frog = g_levelData->player;

    if (FrogInFlyReach(actor, frog)) {
        Vec dir;

        if (extra->kind == FLY_KIND_NORMAL) {
            extra->emitter = SpawnSfxEmitterActor(SFX_FLY_0, actor, 20.0f);
        } else if (extra->kind == FLY_KIND_GOLD) {
            extra->emitter = SpawnSfxEmitterActor(SFX_FLY_1, actor, 20.0f);
        } else if (extra->kind == FLY_KIND_POISON) {
            extra->emitter = SpawnSfxEmitterActor(SFX_FLY_2, actor, 20.0f);
        }
        SubVecXZ(&dir, &actor->pos, &frog->pos);
        NormalizeVec3(&dir);
        ScaleAddVec(&actor->pos, &dir, 3.0f, &frog->pos);
        if (SnapActorToGroundHeight(actor)) {
            actor->pos.y += 2.5f;
        }
        extra->home = actor->pos;
        StartActorEvent(actor, FLY_EVENT_GRAB);
        GrabFrog(frog, -1, 1);
        extra->frog = frog;
        extra->holdTimer = 0.0f;
        extra->state = FLY_STATE_HOLD_FROG;
        return 1;
    }
    return 0;
}

/* TickFly's FLY_STATE_HOLD_FROG: holds the frog 1.0f seconds, then makes it jump to the fly. */
static inline s32 TickFlyHoldFrog(Scene *scene, Actor *actor, FlyExtraData *extra) {
    extra->holdTimer += scene->frameDt;
    if (extra->holdTimer >= 1.0f) {
        StartJumpToFly(extra->frog, actor);
        extra->settled = 1;
        extra->state = FLY_STATE_DONE;
        return 1;
    }
    return 0;
}

/* TickFly's FLY_STATE_EATEN (set by EatFly): fades out for 0.5f seconds. */
static inline s32 TickFlyEaten(Scene *scene, Actor *actor, FlyExtraData *extra) {
    extra->clock += scene->frameDt;
    if (extra->clock >= 0.5f) {
        StartActorEvent(actor, FLY_EVENT_GONE);
        actor->flags |= ACTOR_FLAG_DISABLED;
        extra->state = FLY_STATE_DONE;
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x8004D530
 * @note Size: 0x3D8
 *
 * Tick callback of a fly (ACTOR_CODE_FLY). Its clock runs on and, until the
 * frog jumps for it, it hovers: the wing-beat frame comes from the clock, its
 * x from noise and its y from an easing curve. FLY_STATE_HOVER waits for the frog to
 * come within reach (FrogInFlyReach): the buzz for its kind starts, the fly
 * moves to 3.0f from the frog (lifted a little above any ground) and hovers
 * there, FLY_EVENT_GRAB runs, the frog is held in MOVEMENT_POSE_GRABBED (GrabFrog)
 * and the state is FLY_STATE_HOLD_FROG. That state holds the frog 1.0f seconds, then makes it jump
 * to the fly with StartJumpToFly (FLY_STATE_DONE, settled); the frog eats it on
 * arrival (EatFly). FLY_STATE_EATEN, set by EatFly, fades: after 0.5f seconds FLY_EVENT_GONE
 * runs, the fly is flagged 0x20000000 and the state is FLY_STATE_DONE.
 */
void TickFly(Scene *scene, Actor *actor) {
    FlyExtraData *extra = actor->extraData;
    f32 ease;

    extra->clock += scene->frameDt;
    ease = EvaluateEasingCurve(3, extra->clock, 1.0f) - 0.5f;
    extra->frame = g_flyFrameCycle[(s32) (extra->clock / 0.0125f) & 0xF];
    if (extra->settled == 0) {
        actor->pos.z = extra->home.z;
        actor->pos.x = 0.5f * noise2(actor->pos.x, actor->pos.y) + extra->home.x;
        actor->pos.y = 0.2f * ease + extra->home.y;
    }
    switch (extra->state) {
    case FLY_STATE_HOVER:
        TickFlyHover(scene, actor, extra);
        break;
    case FLY_STATE_HOLD_FROG:
        TickFlyHoldFrog(scene, actor, extra);
        break;
    case FLY_STATE_EATEN:
        TickFlyEaten(scene, actor, extra);
        break;
    case FLY_STATE_DONE:
        break;
    }
}

/**
 * @note Address: 0x8004D4B8
 * @note Size: 0x78
 *
 * The frog lost the fly it was jumping for (it went to MOVEMENT_POSE_CARRIED or MOVEMENT_POSE_TUBE, or
 * UpdateJumpToFlyMovementState leaving MOVEMENT_POSE_JUMP_TO_FLY without eating it): stops
 * the fly's buzz, puts it back where it was placed (FlyExtraData.home) and
 * sets it hovering again (settled and state cleared), so it can catch a frog
 * again.
 */
void ReleaseFly(Actor *fly) {
    FlyExtraData *sub = fly->extraData;
    Actor *node = sub->emitter;

    if (node != NULL) {
        ReleaseActor(g_scene->actorPool, node);
        sub->emitter = NULL;
    }
    /* pos = home, copied as two words and one */
    *(U32Pair *) &fly->pos.x = *(U32Pair *) &sub->home.x;
    *(u32 *) &fly->pos.z = *(u32 *) &sub->home.z;
    sub->settled = 0;
    sub->state = FLY_STATE_HOVER;
}

/* Sends corner `corner` of the face with texture coordinates (`u`, `v`). */
static inline void SendFlyCorner(u16 *face, s32 corner, s16 u, s32 v) {
    GXPosition1x16(face[corner]);
    GXNormal1x16(face[corner]);
    GXTexCoord1x16(u);
    GXTexCoord1x16(v);
}

/**
 * @note Address: 0x8004D2A0
 * @note Size: 0x218
 *
 * Draw callback of a fly: a camera-facing sprite at the fly's position. Binds
 * the texture of `item` and draws one textured quad through indexed vertices
 * (the face record just past `item`'s vertex array). The texture rectangle is
 * the wing-beat frame (FlyExtraData.frame, +0x24) of g_flyFrameUvs, its columns
 * swapped when the fly is mirrored (+0x22), moved down to the fly kind's row
 * (+0x20) by g_flyKindUvOffsets.
 */
void DrawFlySprite(Actor *node, void *item) {
    FlyExtraData *extra = node->extraData;
    ShapePrimitive *prim = item;
    AlignedMtx44 mtx;
    ShapeVertex *vertices;
    u16 *face;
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
    SetChannelMtx(RS_MTX_MODEL, mtx.m);
    BindTexture(prim->textureId);
    vertices = prim->vertices;
    face = (u16 *) ((u8 *) vertices + prim->vertexCount * 0x18);
    if (extra->mirrored == 0) {
        left = g_flyFrameUvs[extra->frame].uv[0][0];
        right = g_flyFrameUvs[extra->frame].uv[2][0];
    } else {
        right = g_flyFrameUvs[extra->frame].uv[0][0];
        left = g_flyFrameUvs[extra->frame].uv[2][0];
    }
    frame = g_flyKindUvOffsets[extra->kind].dv;
    top = frame + g_flyFrameUvs[extra->frame].uv[0][1];
    bottom = frame + g_flyFrameUvs[extra->frame].uv[1][1];
    SetIndexedPosNrmVtxFormat();
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 10);
    FlushChannelState();
    GXSetArray(GX_VA_POS, vertices, sizeof(ShapeVertex));
    GXSetArray(GX_VA_NRM, &vertices->normal, sizeof(ShapeVertex));
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    SendFlyCorner(face, 2, left, top);
    SendFlyCorner(face, 3, right, top);
    SendFlyCorner(face, 4, right, bottom);
    SendFlyCorner(face, 5, left, bottom);
    GXEnd();
}
