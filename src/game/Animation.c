#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stdlib.h>

#include "game/AlignedMtx44.h"
#include "game/ActorTreeOps.h"
#include "game/TrigPoly.h"
#include "game/CurveChannel.h"
#include "game/CurveTracks.h"
#include "game/GetVecTrackLastFrame.h"
#include "game/MathConstants.h"
#include "game/NormalizeVec2InPlace.h"
#include "game/AnimationNodeState.h"
#include "game/UpdateCallbackAnimation.h"
#include "game/Animation.h"
#include "game/AnimationNodeOps.h"
#include "game/SpinAnimation.h"
#include "game/UpdateFollowAnimation.h"
#include "game/AnimationProgress.h"
#include "game/PsVec.h"
#include "game/QuatMath.h"
#include "game/NormalizeQuat.h"
#include "game/QuatSlerp.h"
#include "game/QuatToMtx44.h"
#include "game/CameraMatrices.h"
#include "game/ModelExtraData.h"
#include "game/Mtx44.h"
#include "game/Scene.h"
#include "game/SceneCamera.h"
#include "game/Vec3Math.h"
#include "game/ShapeSkinning.h"
#include "dolphin/os/OSCache.h"
#include "game/RenderPipelineState.h"

/* Animation time is counted in 4800ths of a second. */
#define ANIMATION_TICKS_PER_SECOND 4800.0f
#include "game/Actor.h"
#include "game/DrawItemList.h"
#include "game/InitDrawItemRecord.h"
#include "game/ShapeRecord.h"
#include "game/DolphinRuntimeState.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/AnimBlendState.h"
#include "game/ActorShape.h"
#include <string.h>
#include "game/GimmickNatives.h"
#include "game/RenderPipeline.h"
#include "game/AlphaBlend.h"

/* One quad of a model's face stream: four corners, each a vertex index and a
 * texture coordinate row index. */
typedef struct ScrollQuad {
    u16 vertex0;
    u16 uv0;
    u16 vertex1;
    u16 uv1;
    u16 vertex2;
    u16 uv2;
    u16 vertex3;
    u16 uv3;
} ScrollQuad;

/* The rows of a matrix that maps to a node's frame, the way TransformPoint
 * reads them: its basis rows, then its position. */
static inline void BuildNodeFrame(f32 m[16], Actor *node) {
    m[0] = node->rot[0].x;
    m[1] = node->rot[0].y;
    m[2] = node->rot[0].z;
    m[3] = 0.0f;
    m[4] = node->rot[1].x;
    m[5] = node->rot[1].y;
    m[6] = node->rot[1].z;
    m[7] = 0.0f;
    m[8] = node->rot[2].x;
    m[9] = node->rot[2].y;
    m[10] = node->rot[2].z;
    m[11] = 0.0f;
    m[12] = node->pos.x;
    m[13] = node->pos.y;
    m[14] = node->pos.z;
    m[15] = 1.0f;
}

#pragma always_inline on
/* How position changes with texture coordinate `comp` (0 for u, 1 for v;
 * 1024 = 1.0) along the edge from (from, uvFrom) to (to, uvTo): the
 * position difference over the coordinate difference, or nothing for an
 * edge whose coordinate does not change. SetEdgeRate stores it in `rate`;
 * AddEdgeRate adds it, working in `tmp`.
 * Asm: the coordinate difference and its magnitude (ps_abs) in one block. */
static inline void SetEdgeRate(Vec *rate, Vec *from, s16 *uvFrom, Vec *to, s16 *uvTo, s32 comp) {
    register s16 *pTo = &uvTo[comp];
    register s16 *pFrom = &uvFrom[comp];
    register f32 dt;
    register f32 mag;
#ifdef __MWERKS__ // clang-format off
    asm {
        psq_l    dt, 0(pTo), 1, 6
        psq_l    mag, 0(pFrom), 1, 6
        fsubs    dt, dt, mag
        ps_abs   mag, dt
    }
#else // clang-format on
    dt = (f32) (*pTo - *pFrom) * (1.0f / 1024.0f);
    mag = __builtin_fabsf(dt);
#endif
    if (mag > 1e-05f) {
        SubScaleVec(rate, to, from, 1.0f / dt);
    } else {
        rate->x = rate->y = rate->z = 0.0f;
    }
}
#pragma always_inline reset

#pragma always_inline on
static inline void AddEdgeRate(Vec *rate, Vec *tmp, Vec *from, s16 *uvFrom, Vec *to, s16 *uvTo, s32 comp) {
    register s16 *pTo = &uvTo[comp];
    register s16 *pFrom = &uvFrom[comp];
    register f32 dt;
    register f32 mag;
#ifdef __MWERKS__ // clang-format off
    asm {
        psq_l    dt, 0(pTo), 1, 6
        psq_l    mag, 0(pFrom), 1, 6
        fsubs    dt, dt, mag
        ps_abs   mag, dt
    }
#else // clang-format on
    dt = (f32) (*pTo - *pFrom) * (1.0f / 1024.0f);
    mag = __builtin_fabsf(dt);
#endif
    if (mag > 1e-05f) {
        SubScaleVec(tmp, to, from, 1.0f / dt);
        AddVecInPlace(rate, tmp);
    }
}
#pragma always_inline reset

/* acc += v * k */
static inline void AddScaledVec(Vec *acc, Vec *v, f32 k) {
    ScaleAddVec(acc, v, k, acc);
}

/* The node's clock in motion ticks (4800 a second). */
static inline u32 AnimationTick(AnimationNodeState *state) {
    return (s32) (ANIMATION_TICKS_PER_SECOND * state->time);
}

/* Artificial: identity, kept for register allocation. */
static inline f32 PassF32(f32 x) {
    return x;
}

/* The header copy FadeTargetDrawCallback edits before installing it. */
DrawItemList g_drawItemListCopy;

/**
 * @note Match: 100%
 */
void AddTextureKeyframe(Actor *actor) {
    AnimationKeyframes *keys = &((AnimationNodeState *) actor->extraData)->u.keys;

    keys->timer = 0.0f;
    keys->keyCount = 0;
    keys->out0 = 0;
    keys->index = 0;
    keys->changed = 0;
}

/**
 * @note Address: 0x80032DE4
 * @note Size: 0x114
 * @note Match: 100%
 *
 * Steps the color keyframe motion built by AppendColorKeyframe: unless
 * paused (flags bit 0), adds `dt` seconds to the timer and advances
 * `index` while the timer is past that color's end time. Past the last
 * color it either loops back to color 0 (flags bit 1) or pauses and rewinds.
 * Finishes by storing the 0-1 progress through the current entry in
 * `blend` and clearing `drawCount`.
 *
 * One of the case bodies UpdateAnimationNode dispatches to (see
 * UpdateYawSpinAnimation); `actor` is only used to re-read the extra data on the
 * pause path.
 */
void StepKeyframeTimerAnimation(Actor *actor, AnimationNodeState *motion, f32 dt) {
    AnimationColorKeys *keys = &motion->u.colorKeys;
    u8 index;

    if (!(motion->u.colorKeys.flags & 1)) {
        keys->timer += dt;
        while (keys->keyEnd[keys->index] < keys->timer) {
            if (!(keys->index + 1 < keys->count)) {
                if (keys->flags & 2) {
                    keys->index = 0;
                    keys->timer = 0.0f;
                } else {
                    AnimationColorKeys *fresh = &((AnimationNodeState *) actor->extraData)->u.colorKeys;
                    fresh->flags |= 1;
                    fresh->timer = 0.0f;
                    fresh->index = 0;
                    fresh->blend = 0.0f;
                }
                break;
            }
            keys->index++;
        }
        if (keys->keyStart[keys->index] > keys->timer) {
            keys->index = 0;
        }
    }

    index = keys->index;
    if (index == 0) {
        keys->blend = keys->timer / keys->keyStart[1];
    } else {
        f32 segStart = keys->keyStart[index];
        f32 segEnd = keys->keyStart[index + 1];
        keys->blend = (keys->timer - segStart) / (segEnd - segStart);
    }
    keys->drawCount = 0;
}

/**
 * @note Address: 0x80032DB4
 * @note Size: 0x30
 * @note Match: 100%
 *
 * ORs `flags` into animation node `ctx`'s color keyframe flags; if bit 0 of
 * `flags` is set, also zeroes its timer and blend and restarts it at
 * color 0.
 */
void SetActorModelFlags(Actor *ctx, s32 flags) {
    AnimationColorKeys *keys = &((AnimationNodeState *) ctx->extraData)->u.colorKeys;

    keys->flags |= flags;
    if (flags & 1) {
        f32 val = 0.0f;

        keys->timer = val;
        keys->index = 0;
        keys->blend = val;
    }
}

/**
 * @note Address: 0x80032D94
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Empties the color keyframes of animation node `ctx` (kind 16): no colors,
 * the timer at 0 and the draw count cleared.
 */
void ResetColorKeyframes(Actor *ctx) {
    AnimationColorKeys *keys = &((AnimationNodeState *) ctx->extraData)->u.colorKeys;

    keys->count = 0;
    keys->timer = 0.0f;
    keys->drawCount = 0;
    keys->timer = 0.0f;
}

/**
 * @note Address: 0x80032D40
 * @note Size: 0x54
 * @note Match: 100%
 *
 * Appends a color keyframe held for `duration` seconds to the actor's
 * keyframe sub-object (reset by ResetColorKeyframes): stores `color`,
 * and extends the cumulative end-time table by `duration`. Called by
 * InitFrogLauncher once per motion-trail entry.
 */
void AppendColorKeyframe(Actor *actor, u32 color, f32 duration) {
    AnimationNodeState *node = actor->extraData;
    u8 count;

    node->u.colorKeys.colors[node->u.colorKeys.count].packed = color;

    count = node->u.colorKeys.count;
    if (count == 0) {
        node->u.colorKeys.keyEnd[count] = duration;
    } else {
        node->u.colorKeys.keyEnd[count] = node->u.colorKeys.keyStart[count] + duration;
    }

    node->u.colorKeys.count += 1;
}

/**
 * @note Address: 0x80032CA0
 * @note Size: 0xA0
 * @note Match: 100%
 *
 * Steps the texture-keyframe motion (kind 17): unless bit 0 of its flags
 * pauses it, adds `dt` seconds to the timer and moves the key index
 * forward while the timer is past the current key's threshold, wrapping to
 * key 0 with the timer reset once the last key is passed. Either way the
 * current key's item texture and texture id are copied out and the changed
 * flag cleared. One of the case bodies UpdateAnimationNode dispatches to (see
 * UpdateYawSpinAnimation); `actor` is unused.
 */
void StepTextureKeyframeAnimation(Actor *actor, AnimationNodeState *motion, f32 dt) {
    AnimationKeyframes *keys = &motion->u.keys;

    if (!(keys->flags & ANIM_KEYS_FLAG_PAUSED)) {
        keys->timer += dt;
        while (keys->timer > keys->thresholds[keys->index]) {
            keys->index++;
            if (keys->index >= keys->keyCount) {
                keys->timer = 0.0f;
                keys->index = 0;
                break;
            }
        }
    }

    keys->out0 = keys->table0[keys->index];
    keys->out1 = keys->table1[keys->index];
    keys->changed = 0;
}

/**
 * @note Address: 0x80032C58
 * @note Size: 0x48
 * @note Match: 100%
 *
 * Sets `flags` on the actor's texture keyframes (kind 17). Setting bit 0
 * (pause) also rewinds them to their first key.
 */
void SetTextureKeyframeFlags(Actor *actor, s32 flags) {
    AnimationKeyframes *keys = &((AnimationNodeState *) actor->extraData)->u.keys;

    keys->flags |= flags;
    if (flags & 1) {
        keys->timer = 0.0f;
        keys->index = 0;
        keys->out0 = keys->table0[keys->index];
        keys->changed = 0;
    }
}

/**
 * @note Address: 0x80032B50
 * @note Size: 0xE4
 * @note Match: 100%
 *
 * Adds a key to the texture keyframes (kind 17) of the animation node `node`:
 * the texture id of primitive `primitiveIndex` of shape `shapeIndex`, and
 * its first draw item's texture, held for `duration` seconds. If the shape
 * has no such primitive only the duration is added and the returned id is
 * uninitialized.
 */
u16 AppendTextureKeyframe(Actor *node, s32 shapeIndex, f32 duration, s32 primitiveIndex) {
    s32 i = 0;
    AnimationKeyframes *keys = &((AnimationNodeState *) node->extraData)->u.keys;
    u16 textureId;
    ShapeRecord *shape = g_scene->shapeTable->entries[shapeIndex].shape;
    ShapePrimitive *primitive = &shape->firstPrimitive;

    while (i < shape->primitiveCount) {
        DrawItemList *list = GetTextureCacheSlot(g_renderState.texBindingCache, primitive->textureId);

        if (i == primitiveIndex) {
            keys->table0[keys->keyCount] = list->items->texIndex;
            keys->table1[keys->keyCount] = primitive->textureId;
            textureId = primitive->textureId;
            break;
        }
        i++;
        primitive = NextShapePrimitive(primitive);
    }
    keys->thresholds[keys->keyCount] = duration;
    keys->keyCount++;
    return textureId;
}

/**
 * @note Address: 0x80032B20
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Converts `degrees` to radians (`degrees * pi / 180`), clears the actor's
 * own extra-data +0x10 and +0x12 fields, and stores the radians result at
 * +0x14.
 */
void SetYawSpinRate(Actor *actor, f32 degrees) {
    f32 radians = 3.1415927f * degrees / 180.0f;
    AnimationNodeState *extraData = actor->extraData;

    extraData->u.yawSpin.unused10 = 0;
    extraData = actor->extraData;
    extraData->u.yawSpin.unused12 = 0;
    extraData = actor->extraData;
    extraData->u.yawSpin.rate = radians;
}

/**
 * @note Address: 0x80032AC0
 * @note Size: 0x60
 * @note Match: 100%
 *
 * Animation kind 20: turns the node's parent about Y by its rate for this
 * frame's `dt`, re-normalizing the parent's basis rows.
 */
void UpdateYawSpinAnimation(Actor *node, AnimationNodeState *state, f32 dt) {
    AlignedMtx44 mtx;
    Vec *rows;

    RotYToMtx44(mtx.m, state->u.yawSpin.rate * dt);
    rows = node->parent->rot;
    TransformAndNormalizeVectors(mtx.m, rows, rows, 3);
}

/**
 * @note Address: 0x80032AA4
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * Stops `actor`'s motion-node fade (mode 0) and disables the actor
 * (ACTOR_FLAG_DISABLED).
 */
void StopFadeAndDisable(Actor *actor) {
    AnimationNodeState *extraData = actor->extraData;
    extraData->u.fade.mode = 0;
    actor->flags |= ACTOR_FLAG_DISABLED;
}

/**
 * @note Address: 0x80032A60
 * @note Size: 0x44
 * @note Match: 100%
 *
 * Reaches into `actor`'s own +0x74 substruct and writes: `kind` to
 * +0x5, 0.0f to +0x8, `duration` to +0xC,
 * and `ctx` to +0x20 - unless `ctx`'s own +0x78 field equals the
 * address of FadeTargetDrawCallback (it is already fading), in which
 * case +0x14 is left untouched instead of being overwritten with that
 * callback. Also sets bit 0x20000000 in `actor`'s own +0x10
 * flags word and always returns 1.
 */
s32 ConfigureActorSubStateEffect(Actor *actor, void *ctx, s8 kind, f32 duration) {
    ActorDrawHook callback = ((Actor *) ctx)->callback;
    AnimationNodeState *sub = ((Actor *) actor)->extraData;

    if (callback != FadeTargetDrawCallback) {
        sub->u.fade.prevDraw = callback;
    }
    sub->easing = kind;
    sub->time = 0.0f;
    sub->duration = duration;
    sub->u.fade.target = ctx;
    ((Actor *) actor)->flags |= ACTOR_FLAG_DISABLED;
    return 1;
}

/**
 * @note Address: 0x80032930
 * @note Size: 0x130
 * @note Match: 100%
 *
 * Starts the fade held by `node`'s state: enables the node, clears the
 * done flag, sets the mode, installs FadeTargetDrawCallback on the fade's
 * target node and `onDone` as the completion callback, then runs one step
 * of the fade with a zero frame time (finishing it at once if the timer is
 * already up). Always returns 1.
 */
s32 StartFadeAnimation(Actor *node, u8 mode, FadeDoneFn onDone) {
    AnimationNodeState *state = node->extraData;
    AnimationFade *fade = &state->u.fade;

    node->flags &= ~ACTOR_FLAG_DISABLED;
    state->flags &= ~ANIMATION_FLAG_DONE;
    fade->mode = mode;
    (fade->target)->callback = FadeTargetDrawCallback;
    fade->onDone = onDone;
    UpdateFadeAnimation(node, state, 0.03f);
    return 1;
}

/**
 * @note Address: 0x80032840
 * @note Size: 0xF0
 * @note Match: 100%
 *
 * Kind 27 of UpdateAnimationNode: a timed fade of the node. Mode 1 ends up at
 * the eased progress, mode 2 at one minus it (both also kept in `amount`).
 * When the timer finishes it is cleared, the node is disabled, a mode 2
 * fade shows its target, the mode is cleared and the completion callback,
 * if any, is called with the fade block.
 */
void UpdateFadeAnimation(Actor *node, AnimationNodeState *state, f32 dt) {
    AnimationFade *fade = &state->u.fade;

    switch (fade->mode) {
    case 0:
        break;
    case 1:
        fade->amount = AdvanceAnimationProgress(state, dt);
        fade->remaining = fade->amount;
        break;
    case 2:
        fade->amount = AdvanceAnimationProgress(state, dt);
        fade->remaining = 1.0f - fade->amount;
        break;
    default:
        break;
    }

    if (state->flags & ANIMATION_FLAG_DONE) {
        state->time = 0.0f;
        node->flags |= ACTOR_FLAG_DISABLED;
        if (fade->mode == 2) {
            fade->target->flags |= ACTOR_FLAG_HIDDEN;
        }
        fade->mode = 0;
        if (fade->onDone != NULL) {
            fade->onDone(fade);
        }
    }
}

/**
 * @note Address: 0x8003268C
 * @note Size: 0x1B4
 * @note Match: 100%
 *
 * The draw callback a fade installs on its target node. It finds the
 * fade node under `root` (the first child of type 8 whose kind is 27),
 * calls the draw callback the fade replaced, and then, for a fade in mode
 * 1 or 2, turns on alpha blending and draws the current draw list with its
 * alpha scaled by the fade's `remaining`: a list with no items has its
 * channel color's alpha scaled and is installed, a list with items has its
 * TEV color alpha (0 to 255) set. Always returns 1.
 */
BOOL FadeTargetDrawCallback(Actor *root, void *arg) {
    AnimationNodeState *state;
    DrawItemList *list;
    DrawItemList *copy;
    s32 i = 0;
    s32 mode;

    for (;; i++) {
        Actor *node = FindNthChildOfType(root, 8, i);

        if (node != NULL) {
            state = node->extraData;
            if (state->kind == ANIMATION_KIND_FADE) {
                break;
            }
        } else {
            return 1;
        }
    }

    if (state->u.fade.prevDraw != NULL) {
        state->u.fade.prevDraw(root, arg);
    }
    list = g_renderState.drawItemList;
    mode = state->u.fade.mode;
    if (mode >= 3 || mode < 1) {
        return 1;
    }

    EnableAlphaBlend();
    memcpy(&g_drawItemListCopy, list, sizeof(DrawItemList));
    copy = &g_drawItemListCopy;

    if (copy->itemCount == 0) {
        u8 alpha = copy->defaultChanColor.rgba.a * state->u.fade.remaining;

        copy->defaultChanColor.packed = (copy->defaultChanColor.rgba.r << 24) | ((u8) copy->defaultChanColor.rgba.g << 16)
            | (copy->defaultChanColor.rgba.b << 8) | alpha;
        SetDrawItemList(copy);
    } else {
        u8 *bytes = &copy->tevColor0.rgba.r;

        copy->tevColor0.packed = (bytes[0] << 24) | ((u8) bytes[1] << 16) | (bytes[2] << 8) | (u8) (255.0f * state->u.fade.remaining);
        SetRenderOption(RENDER_OPTION_TEV_COLOR0_ALIAS, copy->tevColor0.packed);
    }
    return 1;
}

/* The u and v tangents of the surface at the quad corner (p, uv), from its
 * edges to its two neighbors on the quad, (pa, uva) and (pb, uvb). */
#define CornerTangents(uTan, vTan, tmp, p, uv, pa, uva, pb, uvb) \
    SetEdgeRate(uTan, p, uv, pa, uva, 0); \
    AddEdgeRate(uTan, tmp, p, uv, pb, uvb, 0); \
    SetEdgeRate(vTan, p, uv, pb, uvb, 1); \
    AddEdgeRate(vTan, tmp, p, uv, pa, uva, 1)

/**
 * @note Address: 0x8003254C
 * @note Size: 0x140
 * @note Match: 100%
 *
 * The out-of-line copy of StepAnimationProgress the motion updaters after it
 * call (UpdateAnimationNode inlines its own): steps the state's timer by `dt`
 * and returns how far along the motion is, eased by its curve.
 */
f32 AdvanceAnimationProgress(AnimationNodeState *state, f32 dt) {
    return StepAnimationProgress(state, dt);
}

/**
 * @note Address: 0x800321B0
 * @note Size: 0x39C
 * @note Match: 100%
 *
 * Kind 1 of UpdateAnimationNode: a transition that moves the target (a node,
 * the scene's active camera, or a local target) by any combination of a
 * slide (like kind 5), a turn (like kind 6) and a change of field of view,
 * all by the same eased progress of the shared timer. Which of them run is
 * set by the low three flag bits.
 *
 * The turn's step from the last orientation is worked out but not used: the
 * matrix applied is built from the new orientation itself.
 */
void UpdateTransitionAnimation(Actor *node, AnimationNodeState *state, f32 dt) {
    Actor *target = state->target;

    if (target != NULL && ANIMATION_IS_RUNNING(state)) {
        f32 progress = StepAnimationProgress(state, dt);

        if (state->flags & ANIMATION_FLAG_SLIDE) {
            Vec delta;
            Vec next;

            LerpVec3(&next, &state->u.slide.from, &state->u.slide.to, progress);
            SubVec(&delta, &next, &state->u.slide.current);
            state->u.slide.current = next;
            if (target == ANIMATION_TARGET_VIEW) {
                AddVecInPlace(&g_scene->activeView->camera.eye, &delta);
            } else if (state->flags & ANIMATION_FLAG_LOCAL) {
                AddVecInPlace(&((LocalAnimationTarget *) target)->position, &delta);
            } else {
                TranslateCollisionTree(target, &delta, FALSE);
            }
        }

        if (state->flags & ANIMATION_FLAG_TURN) {
            Quaternion step;
            Quaternion turned;
            AlignedMtx44 mtx;

            QuatSlerp(&step, &state->u.turn.from, &state->u.turn.to, progress);
            NormalizeQuat(&step, &step);
            ConjugateQuatInPlace(&state->u.turn.last);
            QuatMultiply(&turned, &step, &state->u.turn.last);
            state->u.turn.last = step;
            QuatToMtx44(mtx.m, &step);
            if (target == ANIMATION_TARGET_VIEW) {
                Vec *right = &g_scene->activeView->camera.right;

                RotateVectors(mtx.m, right, right, 3);
            } else if (state->flags & ANIMATION_FLAG_LOCAL) {
                RotatePoint(&((LocalAnimationTarget *) target)->direction,
                            &((LocalAnimationTarget *) state->target)->direction, mtx.m);
            } else {
                RotateCollisionTree(target, mtx.m, FALSE);
            }
        }

        if (state->flags & ANIMATION_FLAG_FOV) {
            f32 fov = progress * (state->u.slide.fovTo - state->u.slide.fovFrom) + state->u.slide.fovFrom;

            if (target == ANIMATION_TARGET_VIEW) {
                SceneView *view = g_scene->activeView;

                view->fovY = fov;
                UpdateSceneViewProjection(view);
            } else if (state->flags & ANIMATION_FLAG_LOCAL) {
                ((LocalAnimationTarget *) target)->scalar = fov;
            }
        }
    }
}

/**
 * @note Address: 0x80032148
 * @note Size: 0x68
 * @note Match: 100%
 *
 * Starts the animation node `node` scrolling its parent's texture coordinates
 * at `speedU`/`speedV`. Only a parent shape whose `kind` is 0 or 1 is
 * scrolled; for any other the target is left NULL.
 */
void InitScrollAnimation(Actor *node, f32 speedU, f32 speedV) {
    Actor *parent = node->parent;

    if (parent != NULL) {
        AnimationNodeState *state = node->extraData;
        ShapeRecord *shape;

        state->u.scroll.speedU = speedU;
        state->u.scroll.speedV = speedV;
        state->u.scroll.unused1C = 0;
        state->u.scroll.minV = 0;
        state->u.scroll.unused18 = 0;
        state->u.scroll.minU = 0;

        shape = GetActorShape(parent);

        if (shape->kind == 0 || shape->kind == 1) {
            state->u.scroll.target = shape;
        } else {
            state->u.scroll.target = NULL;
        }
    }
}

/**
 * @note Address: 0x80031FD0
 * @note Size: 0x178
 * @note Match: 100%
 *
 * Kind 15 of UpdateAnimationNode: scrolls the texture coordinates of a shape.
 * Each step shifts every (u, v) pair of the shape's first primitive by the
 * speed times the frame time (in 1024ths), less the multiples of 1024
 * already at the smallest u and v of the last step, keeps those new
 * smallest values in the state and flushes the pairs from the data cache.
 * It repeats that once per primitive the shape has, always on the first
 * one (it never steps on to the next).
 */
void UpdateScrollAnimation(Actor *node, AnimationNodeState *state, f32 dt) {
    ShapeRecord *shape = state->u.scroll.target;

    if (shape != NULL) {
        ShapePrimitive *primitive = &shape->firstPrimitive;
        s32 i;
        f32 scale = 1024.0f;
        s32 primitiveCount = shape->primitiveCount;

        for (i = 0; i < primitiveCount; i++) {
            s16 shiftU;
            s16 shiftV;
            f32 stepU = scale * (state->u.scroll.speedU * dt);
            f32 stepV = scale * (state->u.scroll.speedV * dt);
            u16 count = primitive->uvCount;
            s16 *pair = (s16 *) ((u8 *) primitive->vertices + primitive->vertexCount * 0x14);
            s32 k;

            /* Shift by the step minus last frame's minimum, kept on a 1024-unit grid. */
            shiftU = state->u.scroll.minU & 0xFFFFFC00;
            shiftV = state->u.scroll.minV & 0xFFFFFC00;
            state->u.scroll.minV = 0x7FFF;
            state->u.scroll.minU = 0x7FFF;
            shiftU = ((s32) stepU) - shiftU;
            shiftV = ((s32) stepV) - shiftV;
            for (k = 0; k < count; k++) {
                s16 u = (s16) (pair[0] + shiftU);
                s16 v = (s16) (pair[1] + shiftV);

                if (state->u.scroll.minU > u) {
                    state->u.scroll.minU = u;
                }
                if (state->u.scroll.minV > v) {
                    state->u.scroll.minV = v;
                }
                pair[0] = u;
                pair[1] = v;
                pair += 2;
            }
            DCFlushRange((u8 *) primitive->vertices + primitive->vertexCount * 0x14, primitive->uvCount * 4);
        }
    }
}

/**
 * @note Address: 0x80031CB4
 * @note Size: 0x31C
 * @note Match: 100%
 *
 * Kind 18 of UpdateAnimationNode: plays a sequence of frames, each held for
 * its own time, and reports the current frame to the node's parent when
 * that is a type 12 node (frame, next frame and the blend between
 * them are copied into its extraData).
 *
 * Once any pause is over, a finished entry starts the next one: the
 * timer restarts with that entry's duration and its frame is shown; the
 * sequence loops after its last entry, entry 0 counting down `repeatsLeft`.
 * An entry with no duration instead ends the sequence, calling `onFrame`
 * once. While the timer runs, the blend is the eased progress (or `hold`).
 */
void UpdateFrameSequenceAnimation(Actor *node, AnimationNodeState *state, f32 dt) {
    AnimationFrames *seq = &state->u.frames;

    if (seq->count != 0) {
        if (seq->pause > 0.0f) {
            seq->pause -= dt;
        }
        if (!(seq->pause > 0.0f)) {
            if ((state->flags & ANIMATION_FLAG_DONE) && (seq->index != 0 || seq->repeatsLeft != 0)) {
                if (seq->durations[seq->index] > 0.0f) {
                    if (seq->index == 0 && seq->repeatsLeft > 0) {
                        seq->repeatsLeft--;
                    }
                    state->flags &= ~ANIMATION_FLAG_DONE;
                    state->time = 0.0f;
                    state->duration = seq->durations[seq->index];
                    seq->frame = seq->frames[seq->index];
                    seq->index = (seq->index + 1) % seq->count;
                    seq->nextFrame = seq->frames[seq->index];
                    seq->armed = 1;
                } else if (seq->armed != 0) {
                    if (seq->onFrame != NULL) {
                        seq->onFrame(seq, seq->onFrameArg);
                    }
                    seq->armed = 0;
                }
            }

            if (seq->hold == 0.0f) {
                if (!(state->flags & ANIMATION_FLAG_DONE)) {
                    seq->blend = StepAnimationProgress(state, dt);
                }
            } else if (!(state->flags & ANIMATION_FLAG_DONE)) {
                seq->blend = seq->hold;
            }

            if ((s32) node->parent->type == ACTOR_TYPE_ANIM_BLEND) {
                AnimBlendState *shown = node->parent->extraData;

                shown->fromShape = seq->frame;
                shown->toShape = seq->nextFrame;
                shown->weight = seq->blend;
            }
        }
    }
}

/**
 * @note Address: 0x80031B24
 * @note Size: 0x190
 * @note Match: 100%
 *
 * Kind 23 of UpdateAnimationNode: scrolls the texture coordinates of every
 * shape under the state's target, like UpdateScrollAnimation does for one
 * shape. The shift is worked out once, from the speeds, the frame time and
 * the smallest coordinates of the last step (kept in the state); then each
 * child that is enabled, is not a face mesh and has type 3 has every
 * primitive of its shape shifted and flushed from the data cache.
 */
void UpdateGroupScrollAnimation(Actor *node, AnimationNodeState *state, f32 dt) {
    Actor *target = state->target;

    if (target != NULL) {
        f32 scale = 1024.0f;
        f32 stepU = scale * (state->u.scroll.speedU * dt);
        f32 stepV = scale * (state->u.scroll.speedV * dt);
        ShapeTable *shapes = g_scene->shapeTable;
        s16 baseU = (state->u.scroll.minU & 0xFFFFFC00);
        s16 baseV = (state->u.scroll.minV & 0xFFFFFC00);
        s16 shiftU;
        s16 shiftV;
        Actor *child;

        state->u.scroll.minV = 0x7FFF;
        state->u.scroll.minU = 0x7FFF;
        shiftU = ((s32) stepU - baseU);
        shiftV = ((s32) stepV - baseV);
        /* Artificial: dead test, kept for register allocation. */
        if (dt && dt) {
        }

        for (child = target->child; child != NULL; child = child->next) {
            if (!(child->flags & (ACTOR_FLAG_DISABLED | ACTOR_FLAG_FACE | ACTOR_FLAG_HIDDEN)) && child->type == ACTOR_TYPE_SHAPE) {
                ShapeRecord *shape = shapes->entries[child->shapeIndex].shape;
                ShapePrimitive *primitive = &shape->firstPrimitive;
                s32 i;

                for (i = 0; i < shape->primitiveCount; i++) {
                    s16 *pair = (s16 *) ((u8 *) primitive->vertices + primitive->vertexCount * 0x14);
                    u16 count = primitive->uvCount;
                    s32 k;

                    for (k = 0; k < count; k++) {
                        s16 u = (pair[0] + shiftU);
                        s16 v = (pair[1] + shiftV);

                        if (state->u.scroll.minU > u) {
                            state->u.scroll.minU = u;
                        }
                        if (state->u.scroll.minV > v) {
                            state->u.scroll.minV = v;
                        }
                        pair[0] = u;
                        pair[1] = v;
                        pair += 2;
                    }
                    DCFlushRange((u8 *) primitive->vertices + primitive->vertexCount * 0x14, primitive->uvCount * 4);
                    primitive = NextShapePrimitive(primitive);
                }
            }
        }
    }
}

/**
 * @note Address: 0x80031980
 * @note Size: 0x1A4
 * @note Match: 100%
 *
 * Shifts the texture coordinates of every shape under the target of the
 * scroll animation held by `animationNode` (the same children UpdateGroupScrollAnimation
 * scrolls) by a random amount: up to `rangeU` of a texture along u and up to
 * `rangeV` along v, drawn afresh for each primitive. The smallest new
 * coordinates are kept in the state, and the changed pairs flushed.
 */
void ScatterGroupTextureOffsets(Actor *animationNode, f32 rangeU, f32 rangeV) {
    ShapeTable *shapes;
    AnimationNodeState *state = animationNode->extraData;
    Actor *target = state->target;

    if (target != NULL) {
        Actor *child = target->child;

        shapes = g_scene->shapeTable;

        for (; child != NULL; child = child->next) {
            if (!(child->flags & (ACTOR_FLAG_DISABLED | ACTOR_FLAG_FACE | ACTOR_FLAG_HIDDEN)) && child->type == ACTOR_TYPE_SHAPE) {
                ShapeRecord *shape = shapes->entries[child->shapeIndex].shape;
                ShapePrimitive *primitive = &shape->firstPrimitive;
                f32 scale = 1024.0f;
                s32 i;

                for (i = 0; i < shape->primitiveCount; i++) {
                    s16 *pair = (s16 *) ((u8 *) primitive->vertices + primitive->vertexCount * 0x14);
                    u16 count = primitive->uvCount;
                    s16 shiftU = (scale * (rangeU * MTRandomFloat()));
                    f32 shiftVValue = rangeV * MTRandomFloat();
                    s32 k;

                    state->u.scroll.minV = 0x7FFF;
                    state->u.scroll.minU = 0x7FFF;
                    for (k = 0; k < count; k++) {
                        s16 u = (pair[0] + shiftU);
                        s16 v = (pair[1] + (s16) (scale * shiftVValue));

                        if (state->u.scroll.minU > u) {
                            state->u.scroll.minU = u;
                        }
                        if (state->u.scroll.minV > v) {
                            state->u.scroll.minV = v;
                        }
                        pair[0] = u;
                        pair[1] = v;
                        pair += 2;
                    }
                    DCFlushRange((u8 *) primitive->vertices + primitive->vertexCount * 0x14, count * 4);
                    primitive = NextShapePrimitive(primitive);
                }
            }
        }
    }
}

/**
 * @note Address: 0x80030A40
 * @note Size: 0xF40
 * @note Match: 99.33% (fuzzy) 80 (objcmp) 80 (rawdiff) equivalent
 *
 * How fast a conveyor belt carries a point: `link` is the scroll
 * surface motion (kind 24) of a node whose model has a scrolling texture, `quadIndex`
 * the quad of the model's face stream under the point. The model is the
 * render slot `node`'s own plus `link->u.conveyorBelt.slotOffset`; its first quad is
 * split into the triangles (0, 1, 3) and (2, 3, 1) and the one `pos` is over
 * (its x and z) picked. At each of that triangle's corners the way position
 * changes with the texture coordinate u and with v is worked out from the
 * corner's edges to its two neighbors on the quad (not the triangle's other
 * corners), and weighted by the barycentric coordinates of `pos` these give
 * the surface's tangent for u and for v at `pos`; `out` is the u one times
 * `link->u.conveyorBelt.scrollU` plus the v one times `link->u.conveyorBelt.scrollV`. In the first
 * triangle, when corners 1 and 2 share a texture coordinate, corner 1 takes
 * the edge from 2 to 3 in place of its edge to 2.
 */
s32 GetConveyorBeltVelocity(Actor *node, AnimationNodeState *link, Vec *pos, s32 quadIndex, Vec *out) {
    Actor *model = g_actorTable[node->actorSlot - 1 + link->u.conveyorBelt.slotOffset];
    ShapeRecord *shape;
    ShapePrimitive *prim;
    u8 *vertices;
    s16 (*uvs)[2];
    u16 *stream;
    s32 triangleCount;
    s32 quadCount;
    ScrollQuad *quad;
    Vec *p0;
    Vec *p1;
    Vec *p2;
    s16 *uv3;
    s16 *uv2;
    Vec tmp;
    Vec uTan0;
    Vec vTan0;
    Vec uTan1;
    Vec vTan1;
    Vec uTan2;
    Vec vTan2;
    f32 scrollU;
    f32 scrollV;
    f32 bx;
    f32 x0;
    f32 pz;
    f32 az;
    f32 px;
    f32 ax;
    f32 bz;
    f32 z0;
    f32 det;
    s16 *uv0;
    s16 *uv1;
    Vec *p3;
    f32 inv;
    f32 w0;
    f32 w1;
    f32 w2;

    if (model != NULL) {
        shape = GetActorShape(model);
        prim = &shape->firstPrimitive;
        vertices = (u8 *) prim->vertices;
        uvs = (s16(*)[2]) (vertices + prim->vertexCount * 0x14);
        SetGQR6(PSVEC_GQR_S16(10));
        stream = (u16 *) ((u8 *) uvs + prim->uvCount * 4);
        triangleCount = stream[0];
        quadCount = stream[1];
        stream += 2;
        stream += triangleCount * 12;
        if (quadIndex < quadCount) {
            quad = (ScrollQuad *) stream + quadIndex;
            p0 = (Vec *) (vertices + quad->vertex0 * 0x14);
            x0 = p0->x;
            z0 = p0->z;
            p1 = (Vec *) (vertices + quad->vertex1 * 0x14);
            p3 = (Vec *) (vertices + quad->vertex3 * 0x14);
            uv0 = uvs[quad->uv0];
            uv1 = uvs[quad->uv1];
            p2 = (Vec *) (vertices + quad->vertex2 * 0x14);
            uv2 = uvs[quad->uv2];
            uv3 = uvs[quad->uv3];

            ax = p1->x - x0;
            az = p1->z - z0;
            bx = p3->x - x0;
            bz = p3->z - z0;
            det = az * bx - ax * bz;
            if (!(det < 1e-05f)) {
                inv = 1.0f / det;
                pz = pos->z - z0;
                px = pos->x - x0;
                w2 = inv * (az * px - ax * pz);
                w1 = inv * (pz * bx - px * bz);
                w0 = 1.0f - (w1 + w2);
                if (!(w1 < 0.0f || w1 > 1.0f || w2 < 0.0f || w2 > 1.0f || w0 < 0.0f || w0 > 1.0f)) {
                    goto firstTriangle;
                }
            }
            /* else it must be inside (p2, p1, p3), the quad's other half */
            ax = p3->x - p2->x;
            az = p3->z - p2->z;
            bx = p1->x - p2->x;
            bz = p1->z - p2->z;
            det = az * bx - ax * bz;
            if (det < 1e-05f) {
                return 0;
            }
            inv = 1.0f / det;
            pz = pos->z - p2->z;
            px = pos->x - p2->x;
            w1 = inv * (pz * bx - px * bz);
            w2 = inv * (az * px - ax * pz);
            w0 = 1.0f - (w1 + w2);
            if (w1 < 0.0f || w1 > 1.0f || w2 < 0.0f || w2 > 1.0f || w0 < 0.0f || w0 > 1.0f) {
                return 0;
            }
            CornerTangents(&uTan0, &vTan0, &tmp, p2, uv2, p1, uv1, p3, uv3);
            CornerTangents(&uTan1, &vTan1, &tmp, p3, uv3, p0, uv0, p2, uv2);
            CornerTangents(&uTan2, &vTan2, &tmp, p1, uv1, p2, uv2, p0, uv0);
            goto combine;

firstTriangle:
            /* pos is inside (p0, p3, p1) */
            CornerTangents(&uTan0, &vTan0, &tmp, p0, uv0, p3, uv3, p1, uv1);
            if (uv1[0] == uv2[0] && uv1[1] == uv2[1]) {
                /* p1 and p2 share a texture coordinate: take p1's edge along
                 * the seam from p2 to p3 instead. */
                SetEdgeRate(&uTan1, p2, uv2, p3, uv3, 0);
                AddEdgeRate(&uTan1, &tmp, p1, uv1, p0, uv0, 0);
                SetEdgeRate(&vTan1, p1, uv1, p0, uv0, 1);
                AddEdgeRate(&vTan1, &tmp, p2, uv2, p3, uv3, 1);
            } else {
                CornerTangents(&uTan1, &vTan1, &tmp, p1, uv1, p2, uv2, p0, uv0);
            }
            CornerTangents(&uTan2, &vTan2, &tmp, p3, uv3, p0, uv0, p2, uv2);

combine:
            ScaleVec(out, &uTan0, w0);
            ScaleVec(&tmp, &vTan0, w0);
            AddScaledVec(&tmp, &vTan1, w1);
            ScaleAddVec(out, &uTan1, w1, out);
            AddScaledVec(out, &uTan2, w2);
            AddScaledVec(&tmp, &vTan2, w2);
            scrollU = link->u.conveyorBelt.scrollU;
            ScaleVec(out, out, scrollU);
            scrollV = link->u.conveyorBelt.scrollV;
            AddScaledVec(out, &tmp, scrollV);
            return 1;
        }
    }
    return 0;
}

/**
 * @note Address: 0x80030964
 * @note Size: 0xDC
 * @note Match: 100%
 *
 * Sets up kind 30 of UpdateAnimationNode (a texture-matrix rotation) on
 * `state`: the texture is the one `node`'s shape uses, the item is
 * `entry` of it, the matrix to turn is that item's current one, the angle
 * starts at zero and the rate is `degreesPerSecond` in radians.
 */
void InitUvRotateAnimation(AnimationNodeState *state, Actor *node, s32 entry, f32 degreesPerSecond) {
    DrawItemList *texture = GetTextureCacheSlot(g_renderState.texBindingCache, GetActorShape(node)->firstPrimitive.textureId);

    state->u.uv.texture = texture;
    state->u.uv.entry = entry;
    state->u.uv.m[0] = texture->items[entry].indMtx00;
    state->u.uv.m[1] = texture->items[entry].indMtx10;
    state->u.uv.m[2] = texture->items[entry].indMtx01;
    state->u.uv.m[3] = texture->items[entry].indMtx11;
    state->u.uv.angle = 0.0f;
    state->u.uv.rate = PI_F * degreesPerSecond / 180.0f;
}

/**
 * @note Address: 0x8002F8D8
 * @note Size: 0x108C
 * @note Match: 100%
 *
 * The per-frame callback of scripted-animation nodes (type 8, entry 7 of
 * the table TickCollisionTreeSiblings dispatches through): the state's kind picks the
 * motion that steps by the frame time (dt) and moves the
 * state's target, or the parent node for kinds that drive it.
 *
 * Kind 0 plays position and rotation tracks (the position's y and z swap
 * places, and the rotation matrix's rows become the target's basis; a target of ANIMATION_TARGET_VIEW is the scene's
 * active camera instead); 3 blends the camera's field of view between two
 * ticks; 4 sways a parent render slot's vertical offset on a sine;
 * 5 slides and 6 turns by the eased progress' step, on the parent tree or
 * on a local target; 22 spins about an axis; 8 places the parent's basis
 * on a triangle of its own vertices; 9 and 11 put the target at a point
 * in the parent's frame; 14 plays a curve of position and angles; 19
 * starts the next entry of a sequence; 30 turns a texture matrix. Kinds
 * 1, 15-18, 20, 21, 23, 26, 27 and 29 are stepped by their own updaters,
 * and any other kind does nothing.
 */
s32 UpdateAnimationNode(Scene *scene, Actor *node) {
    AnimationNodeState *state = node->extraData;

    switch (state->kind) {
    case ANIMATION_KIND_TRANSITION:
        UpdateTransitionAnimation(node, state, scene->frameDt);
        break;
    case ANIMATION_KIND_TRACKS: {
        f32 dt = scene->frameDt;
        u32 tick;
        Actor *target = state->target;

        if (target != NULL) {
            u32 last;
            Mtx44 mtx;
            Quaternion rot;
            Vec pos;

            state->time += dt;
            tick = AnimationTick(state);

            if (state->u.tracks.pos.keys != NULL) {
                last = GetVecTrackLastFrame(&state->u.tracks.pos);

                EvaluateVecTrack(&pos, &state->u.tracks.pos, tick > last ? last : tick);
                if (target == ANIMATION_TARGET_VIEW) {
                    Vec *eye = &g_scene->activeView->camera.eye;

                    eye->x = pos.x;
                    eye->y = pos.z;
                    eye->z = pos.y;
                } else {
                    target->pos.x = pos.x;
                    target->pos.y = pos.z;
                    target->pos.z = pos.y;
                }
            }

            if (state->u.tracks.rot.keys != NULL) {
                last = GetQuatTrackLastFrame(&state->u.tracks);

                tick = tick > last ? last : tick;
                EvaluateQuatTrack(&rot, &state->u.tracks, tick);
                QuatToMtx44(mtx, &rot);
                if (target == ANIMATION_TARGET_VIEW) {
                    SceneCamera *camera = &g_scene->activeView->camera;

                    camera->right.x = mtx[0][0];
                    camera->right.y = mtx[2][0];
                    camera->right.z = mtx[1][0];
                    camera->up.x = mtx[0][1];
                    camera->up.y = mtx[2][1];
                    camera->up.z = mtx[1][1];
                    camera->forward.x = -mtx[0][2];
                    camera->forward.y = -mtx[2][2];
                    camera->forward.z = -mtx[1][2];
                } else {
                    target->rot[0].x = mtx[0][0];
                    target->rot[0].y = mtx[2][0];
                    target->rot[0].z = mtx[1][0];
                    target->rot[1].x = mtx[0][1];
                    target->rot[1].y = mtx[2][1];
                    target->rot[1].z = mtx[1][1];
                    target->rot[2].x = -mtx[0][2];
                    target->rot[2].y = -mtx[2][2];
                    target->rot[2].z = -mtx[1][2];
                    target->flags |= ACTOR_FLAG_ROTATED;
                }
            }
        }
        break;
    }
    case ANIMATION_KIND_FOV: {
        f32 dt = scene->frameDt;
        void *target = state->target;

        if (target != NULL) {
            u32 tick;

            state->time += dt;
            tick = AnimationTick(state);

            if (target == ANIMATION_TARGET_VIEW && tick >= state->u.fov.startTick) {
                SceneView *view = g_scene->activeView;
                f32 fov;

                if (AnimationTick(state) < state->u.fov.endTick) {
                    f32 t = (tick - state->u.fov.startTick) / (f32) (state->u.fov.endTick - state->u.fov.startTick);

                    fov = state->u.fov.from * (1.0f - t) + state->u.fov.to * t;
                } else {
                    fov = state->u.fov.to;
                }
                if (view->fovY != fov) {
                    view->fovY = fov;
                    UpdateSceneViewProjection(view);
                }
            }
        }
        break;
    }
    case ANIMATION_KIND_SWAY: {
        f32 dt = scene->frameDt;
        ModelExtraData *slot;
        Actor *parent = node->parent;

        if (parent != NULL) {
            slot = parent->extraData;
            if (slot != NULL) {
                s32 turns;

                state->u.sway.phase = dt * state->u.sway.rate + state->u.sway.phase;
                turns = (state->u.sway.phase / (2.0f * PI_F));
                if (abs(turns) >= 1) {
                    state->u.sway.phase = state->u.sway.phase - (2.0f * PI_F) * turns;
                }
                state->u.sway.offset = state->u.sway.amplitude * SinPoly(state->u.sway.phase);
                if (parent->subtype == 6) {
                    slot->verticalOffset = state->u.sway.offset;
                } else {
                    slot->verticalOffset = state->u.sway.offset + state->u.sway.base;
                }
            }
        }
        break;
    }
    case ANIMATION_KIND_SLIDE: {
        f32 dt = PassF32(scene->frameDt);

        if (node->parent != NULL && ANIMATION_IS_RUNNING(state)) {
            f32 progress = StepAnimationProgress(state, dt);
            Vec next;
            Vec delta;

            LerpVec3(&next, &state->u.slide.from, &state->u.slide.to, progress);
            SubVec(&delta, &next, &state->u.slide.current);
            state->u.slide.current = next;
            if (state->flags & ANIMATION_FLAG_LOCAL) {
                AddVecInPlace(&((LocalAnimationTarget *) state->target)->position, &delta);
            } else {
                TranslateCollisionTree(node->parent, &delta, FALSE);
            }
        }
        break;
    }
    case ANIMATION_KIND_TURN: {
        f32 dt = PassF32(scene->frameDt);

        if (node->parent != NULL && ANIMATION_IS_RUNNING(state)) {
            f32 progress = StepAnimationProgress(state, dt);
            Quaternion turned;
            Quaternion step;
            Mtx44 mtx;

            QuatSlerp(&step, &state->u.turn.from, &state->u.turn.to, progress);
            NormalizeQuat(&step, &step);
            ConjugateQuatInPlace(&state->u.turn.last);
            QuatMultiply(&turned, &step, &state->u.turn.last);
            state->u.turn.last = step;
            QuatToMtx44(mtx, &turned);
            if (state->flags & ANIMATION_FLAG_LOCAL) {
                Vec *direction = &((LocalAnimationTarget *) state->target)->direction;

                RotatePoint(direction, direction, mtx);
            } else {
                RotateCollisionTree(node->parent, mtx, FALSE);
            }
        }
        break;
    }
    case ANIMATION_KIND_SPIN: {
        f32 dt = scene->frameDt;
        f32 progress = StepAnimationProgress(state, dt);
        AxisAngle axisAngle;
        Quaternion quat;
        Mtx44 mtx;

        axisAngle.axis.x = state->u.spin.axis.x;
        axisAngle.axis.y = state->u.spin.axis.y;
        axisAngle.axis.z = state->u.spin.axis.z;
        axisAngle.angle = state->u.spin.angle * progress;
        AxisAngleToQuat(&quat, &axisAngle);
        QuatToMtx44(mtx, &quat);
        if (state->flags & ANIMATION_FLAG_LOCAL) {
            Vec *direction = &((LocalAnimationTarget *) state->target)->direction;

            RotatePoint(direction, direction, mtx);
        } else {
            Actor *parent = node->parent;

            if (parent != NULL) {
                TransformAndNormalizeVectors(mtx, &parent->rot[0], &parent->rot[0], 3);
                parent->flags |= ACTOR_FLAG_ROTATED;
            }
        }
        break;
    }
    case ANIMATION_KIND_SNAP_TO_TRIANGLE: {
        Actor *target = state->target;
        Actor *parent = node->parent;

        if (target != NULL && parent != NULL) {
            Vec corners[3];

            GetAttachPointPositions(parent, 3, state->u.snap.vertices, corners, 0);
            ComputeTriangleNormal(&target->rot[1], &corners[0], &corners[1], &corners[2]);
            ComputeNormalizedDelta(&target->rot[0], &corners[0], &corners[2]);
            CrossVec(&target->rot[0], &target->rot[1], &target->rot[2]);
            CrossVec(&target->rot[1], &target->rot[2], &target->rot[0]);
            target->flags |= ACTOR_FLAG_ROTATED;
            target->pos.x = (1.0f / 3.0f) * (corners[2].x + (corners[0].x + corners[1].x));
            target->pos.y = (1.0f / 3.0f) * (corners[2].y + (corners[0].y + corners[1].y));
            target->pos.z = (1.0f / 3.0f) * (corners[2].z + (corners[0].z + corners[1].z));
        }
        break;
    }
    case ANIMATION_KIND_PLACE: {
        Actor *target = state->target;
        Actor *parent = node->parent;

        if (target != NULL && parent != NULL) {
            f32 frame[16];

            BuildNodeFrame(frame, parent);
            TransformPoint(&target->pos, &state->u.place.point, frame);
        }
        break;
    }
    case ANIMATION_KIND_PLACE_ROTATED: {
        Actor *target = state->target;
        Actor *parent = node->parent;

        if (target != NULL && parent != NULL) {
            f32 frame[16];

            BuildNodeFrame(frame, parent);
            if (state->flags & ANIMATION_FLAG_LOCAL) {
                LocalAnimationTarget *local = (LocalAnimationTarget *) target;

                switch (local->kind) {
                case 2:
                    break;
                case 1:
                    TransformPoint(&local->position, &state->u.place.point, frame);
                    break;
                case 3:
                    RotatePoint(&local->direction, &state->u.place.localDirection, frame);
                    break;
                }
            } else {
                TransformPoint(&target->pos, &state->u.place.point, frame);
                RotateVectors(frame, &target->rot[0], &state->u.place.direction, 3);
                target->flags |= ACTOR_FLAG_ROTATED;
            }
        }
        break;
    }
    case ANIMATION_KIND_CURVE: {
        f32 dt = scene->frameDt;
        Actor *target = state->target;

        if (target != NULL) {
            f32 frame;

            state->time += dt;
            frame = 30.0f * state->time;
            if (state->u.curve.keyCount > 0 && state->u.curve.keys != NULL) {
                f32 values[6];
                Mtx44 mtx;

                if (frame > state->u.curve.lastFrame) {
                    frame = state->u.curve.lastFrame;
                }
                EvaluateCurveChannel(&state->u.curve, 6, values, frame);
                RotZXYToMtx44(mtx, PI_F * values[4] / 180.0f, PI_F * values[3] / 180.0f, PI_F * values[5] / 180.0f);
                if (target == ANIMATION_TARGET_VIEW) {
                    SceneCamera *camera = &g_scene->activeView->camera;

                    camera->eye.x = values[0];
                    camera->eye.y = values[1];
                    camera->eye.z = values[2];
                    camera->right.x = mtx[0][0];
                    camera->right.y = mtx[0][1];
                    camera->right.z = mtx[0][2];
                    camera->up.x = mtx[1][0];
                    camera->up.y = mtx[1][1];
                    camera->up.z = mtx[1][2];
                    camera->forward.x = mtx[2][0];
                    camera->forward.y = mtx[2][1];
                    camera->forward.z = mtx[2][2];
                } else {
                    target->pos.x = values[0];
                    target->pos.y = values[1];
                    target->pos.z = values[2];
                    target->rot[0].x = mtx[0][0];
                    target->rot[0].y = mtx[0][1];
                    target->rot[0].z = mtx[0][2];
                    target->rot[1].x = mtx[1][0];
                    target->rot[1].y = mtx[1][1];
                    target->rot[1].z = mtx[1][2];
                    target->rot[2].x = mtx[2][0];
                    target->rot[2].y = mtx[2][1];
                    target->rot[2].z = mtx[2][2];
                    target->flags |= ACTOR_FLAG_ROTATED;
                }
            }
        }
        break;
    }
    case ANIMATION_KIND_SCROLL:
        UpdateScrollAnimation(node, state, scene->frameDt);
        break;
    case ANIMATION_KIND_FRAMES:
        UpdateFrameSequenceAnimation(node, state, scene->frameDt);
        break;
    case ANIMATION_KIND_SEQUENCE: {
        AnimationSequence *seq = &state->u.sequence;

        if (seq->count != 0 && (state->flags & ANIMATION_FLAG_DONE) && (seq->index != 0 || seq->repeatsLeft != 0)
            && seq->durations[seq->index] > 0.0f) {
            if (seq->index == 0 && seq->repeatsLeft > 0) {
                seq->repeatsLeft--;
            }
            state->flags &= ~ANIMATION_FLAG_DONE;
            state->time = 0.0f;
            state->duration = seq->durations[seq->index];
            seq->index = (seq->index + 1) % seq->count;
        }
        break;
    }
    case ANIMATION_KIND_KEYFRAME_TIMER:
        StepKeyframeTimerAnimation(node, state, scene->frameDt);
        break;
    case ANIMATION_KIND_TEXTURE_KEYFRAMES:
        StepTextureKeyframeAnimation(node, state, scene->frameDt);
        break;
    case ANIMATION_KIND_YAW_SPIN:
        UpdateYawSpinAnimation(node, state, scene->frameDt);
        break;
    case ANIMATION_KIND_MATRIX_SPIN:
        UpdateMatrixSpinAnimation(node, state, scene->frameDt);
        break;
    case ANIMATION_KIND_GROUP_SCROLL:
        UpdateGroupScrollAnimation(node, state, scene->frameDt);
        break;
    case ANIMATION_KIND_CALLBACK:
        UpdateCallbackAnimation(node, state, scene->frameDt);
        break;
    case ANIMATION_KIND_FADE:
        UpdateFadeAnimation(node, state, scene->frameDt);
        break;
    case ANIMATION_KIND_FOLLOW:
        UpdateFollowAnimation(node, state, scene->frameDt);
        break;
    case ANIMATION_KIND_UV_ROTATE: {
        f32 dt = scene->frameDt;
        if (state->u.uv.texture != NULL) {
            f32 cosA;
            f32 sinA;
            DrawItemRecord *entry;

            SinCosPoly(&sinA, &cosA, state->u.uv.angle);
            entry = &state->u.uv.texture->items[state->u.uv.entry];
            entry->indMtx00 = state->u.uv.m[0] * cosA + state->u.uv.m[1] * sinA;
            entry->indMtx10 = -state->u.uv.m[0] * sinA + state->u.uv.m[1] * cosA;
            entry->indMtx01 = state->u.uv.m[2] * cosA + state->u.uv.m[3] * sinA;
            entry->indMtx11 = -state->u.uv.m[2] * sinA + state->u.uv.m[3] * cosA;
            state->u.uv.angle = state->u.uv.rate * dt + state->u.uv.angle;
            if (state->u.uv.angle > (2.0f * PI_F)) {
                state->u.uv.angle -= (2.0f * PI_F);
            } else if (state->u.uv.angle < -(2.0f * PI_F)) {
                state->u.uv.angle += (2.0f * PI_F);
            }
        }
        break;
    }
    }
    return 0;
}
