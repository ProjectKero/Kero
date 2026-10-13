#include <dolphin/types.h>
#include <string.h>
#include "game/Actor.h"
#include "game/ActorTreeOps.h"
#include "game/GimmickNatives.h"
#include "game/MotionNodeOps.h"
#include "game/RenderPipeline.h"
#include "game/DrawItemList.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/TexBindingCacheAlloc.h"
#include "game/MotionNodeState.h"
#include "game/InvokeOptionalFieldCallback.h"
#include "game/Motion.h"
#include "game/SpinMotion.h"
#include "game/UpdateFollowMotion.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/SharedConstants.h"
#include "game/BlizzardMonster.h"
#include <dolphin/mtx.h>
#include "game/CameraMatrices.h"
#include "game/TransformPoints.h"
#include "game/AlignedMtx44.h"
#include "game/Scene.h"
#include "game/DolphinRuntimeState.h"


typedef struct EntryWalkTimer {
    f32 timer;           /* +0x00 */
    f32 thresholds[1];   /* +0x04, indexed: cumulative end time of each entry */
    f32 thresholds1[1];  /* +0x08, the same table seen from entry 1 (thresholds1[i] == thresholds[i + 1]) */
    u8 pad0c[0x18];
    u32 entries[1];      /* +0x24, indexed: the packed colors */
    u8 pad28[0x18];
    u8 entryIndex;       /* +0x40 */
    u8 entryCount;       /* +0x41 */
    u8 pad42[2];
    u16 entryChanged;    /* +0x44 */
    u16 flags2;          /* +0x46, bit 0: paused, bit 1: loop */
} EntryWalkTimer;

/* The header copy FadeTargetDrawCallback edits before installing it. */
DrawItemList g_drawItemListCopy;

/**
 * @note Address: 0x80032DE4
 * @note Size: 0x114
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 2 (rawdiff)
 *
 * Steps the color keyframe motion built by AppendColorKeyframe: unless
 * paused (flags2 bit 0), adds `farg0` seconds to the timer and advances
 * `entryIndex` while the timer is past that entry's end time. Past the last
 * entry it either loops back to entry 0 (flags2 bit 1) or pauses and rewinds.
 * Finishes by storing the 0-1 progress through the current entry in
 * `thresholds[0]` and clearing `entryChanged`.
 *
 * One of the case bodies UpdateMotionNode dispatches to (see
 * UpdateYawSpinMotion); `arg0` is only used to re-read the extra data on the
 * pause path, as retail does.
 */
void StepKeyframeTimerMotion(Actor *arg0, MotionNodeState *arg1, f32 farg0) {
    EntryWalkTimer *ctx = (EntryWalkTimer *) &arg1->u;
    u8 index;

    if (!(((EntryWalkTimer *) &arg1->u)->flags2 & 1)) {
        ctx->timer += farg0;
        while (ctx->thresholds1[ctx->entryIndex] < ctx->timer) {
            if (!(ctx->entryIndex + 1 < ctx->entryCount)) {
                if (ctx->flags2 & 2) {
                    ctx->entryIndex = 0;
                    ctx->timer = 0.0f;
                } else {
                    EntryWalkTimer *freshCtx = (EntryWalkTimer *) &((MotionNodeState *) arg0->extraData)->u;
                    freshCtx->flags2 |= 1;
                    freshCtx->timer = 0.0f;
                    freshCtx->entryIndex = 0;
                    freshCtx->thresholds[0] = 0.0f;
                }
                break;
            }
            ctx->entryIndex++;
        }
        if (ctx->thresholds[ctx->entryIndex] > ctx->timer) {
            ctx->entryIndex = 0;
        }
    }

    index = ctx->entryIndex;
    if (index == 0) {
        ctx->thresholds[0] = ctx->timer / ctx->thresholds[1];
    } else {
        f32 segStart = ctx->thresholds[index];
        f32 segEnd = ctx->thresholds[index + 1];
        ctx->thresholds[0] = (ctx->timer - segStart) / (segEnd - segStart);
    }
    ctx->entryChanged = 0;
}

/**
 * @note Address: 0x80032DB4
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 *
 * Through the actor's extra data (include/game/RenderSlot.h): ORs
 * `flags` into a u16 at slot+0x56; if bit 0 of `flags` is set, also
 * resets the slot's own +0x10/+0x14 floats to 0.0f and
 * clears a byte at +0x50.
 */
void SetActorModelFlags(Actor *ctx, s32 flags) {
    EntryWalkTimer *slot = (EntryWalkTimer *) &((MotionNodeState *) ctx->extraData)->u;

    slot->flags2 |= flags;
    if (flags & 1) {
        f32 val = 0.0f;

        slot->timer = val;
        slot->entryIndex = 0;
        slot->thresholds[0] = val;
    }
}

/**
 * @note Address: 0x80032D94
 * @note Size: 0x20
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 *
 * Clears ctx->0x74's own +0x51 byte, +0x10 float (stored twice - a
 * genuine retail redundancy, not an artifact), and +0x54 s16.
 */
void ResetActorSubStateAt0x10(Actor *ctx) {
    EntryWalkTimer *sub = (EntryWalkTimer *) &((MotionNodeState *) ctx->extraData)->u;

    sub->entryCount = 0;
    sub->timer = 0.0f;
    sub->entryChanged = 0;
    sub->timer = 0.0f;
}

/* A motion node's extra data seen from its start, as AppendColorKeyframe
 * writes the color keyframe table that EntryWalkTimer (the same data from
 * +0x10) reads back. */
typedef struct ColorKeyframeNode {
    u8 pad00[0x14];
    f32 thresholds[1];   /* +0x14, indexed: cumulative end time of each entry */
    f32 thresholds1[1];  /* +0x18, the same table from entry 1 */
    u8 pad1c[0x18];
    u32 entries[1];      /* +0x34, indexed: the packed colors */
    u8 pad38[0x19];
    u8 entryCount;       /* +0x51 */
} ColorKeyframeNode;

/**
 * @note Address: 0x80032D40
 * @note Size: 0x54
 * @note Match: 100%
 *
 * Appends a color keyframe held for `duration` seconds to the actor's
 * keyframe sub-object (reset by ResetActorSubStateAt0x10): stores `color`,
 * and extends the cumulative end-time table by `duration`. Called by
 * InitFrogLauncher once per motion-trail entry.
 */
void AppendColorKeyframe(Actor *arg0, u32 color, f32 duration) {
    ColorKeyframeNode *node = arg0->extraData;
    u8 count;

    node->entries[node->entryCount] = color;

    count = node->entryCount;
    if (count == 0) {
        node->thresholds1[count] = duration;
    } else {
        node->thresholds1[count] = node->thresholds[count] + duration;
    }

    node->entryCount += 1;
}

/**
 * @note Address: 0x80032CA0
 * @note Size: 0xA0
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 *
 * Steps the texture-keyframe motion (kind 17): unless bit 0 of its flags
 * pauses it, adds `farg0` seconds to the timer and moves the key index
 * forward while the timer is past the current key's threshold, wrapping to
 * key 0 with the timer reset once the last key is passed. Either way the
 * current key's item texture and texture id are copied out and the changed
 * flag cleared. One of the case bodies UpdateMotionNode dispatches to (see
 * UpdateYawSpinMotion); `arg0` is unused.
 */
void StepTextureKeyframeMotion(Actor *arg0, MotionNodeState *arg1, f32 farg0) {
    MotionKeyframes *keys = &arg1->u.keys;

    if (!(keys->flags & 1)) {
        keys->timer += farg0;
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
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 *
 * Sets `flags` on the actor's texture keyframes (kind 17). Setting bit 0
 * (pause) also rewinds them to their first key.
 */
void SetTextureKeyframeFlags(Actor *actor, s32 flags) {
    MotionKeyframes *keys = &((MotionNodeState *) actor->extraData)->u.keys;

    keys->flags |= flags;
    if (flags & 1) {
        keys->timer = 0.0f;
        keys->index = 0;
        keys->out0 = keys->table0[keys->index];
        keys->changed = 0;
    }
}

/**
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 */
void AddTextureKeyframe(Actor *arg0) {
    MotionKeyframes *keys = &((MotionNodeState *) arg0->extraData)->u.keys;

    keys->timer = 0.0f;
    keys->keyCount = 0;
    keys->out0 = 0;
    keys->index = 0;
    keys->changed = 0;
}

/**
 * @note Address: 0x80032B50
 * @note Size: 0xE4
 * @note Match: 100%
 *
 * Adds a key to the texture keyframes (kind 17) of the motion node `node`:
 * the texture id of primitive `primitiveIndex` of shape `shapeIndex`, and
 * its first draw item's texture, held for `duration` seconds. If the shape
 * has no such primitive only the duration is added and the returned id is
 * whatever the register held.
 */
u16 AppendTextureKeyframe(Actor *node, s32 shapeIndex, f32 duration, s32 primitiveIndex) {
    s32 i = 0;
    MotionKeyframes *keys = &((MotionNodeState *) node->extraData)->u.keys;
    u16 textureId;
    ShapeRecord *shape = g_scene->shapeTable->entries[shapeIndex].shape;
    ShapePrimitive *primitive = &shape->firstPrimitive;

    while (i < shape->primitiveCount) {
        DrawItemList *list = GetTextureCacheSlot(g_renderState.texBindingCache, primitive->textureId);

        if (i == primitiveIndex) {
            keys->table0[keys->keyCount] = list->items->unk8;
            keys->table1[keys->keyCount] = primitive->textureId;
            textureId = primitive->textureId;
            break;
        }
        i++;
        primitive = (ShapePrimitive *) ((u8 *) primitive + primitive->size);
    }
    keys->thresholds[keys->keyCount] = duration;
    keys->keyCount++;
    return textureId;
}

/**
 * @note Address: 0x80032B20
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 2 (rawdiff)
 *
 * Converts `degrees` to radians (`degrees * pi / 180`, using the two separate
 * pooled float constants rather than a pre-multiplied `0.017453292f` - same
 * raw computation shape as the many SetActorSubStateAnglesAt0xNN.c siblings,
 * just without a pre-folded constant), clears the actor's own extra-data
 * +0x10 (u16) and +0x12 (u8) fields, and stores the radians result at +0x14.
 */
void SetYawSpinRate(Actor *actor, f32 degrees) {
    f32 radians = 3.1415927f * degrees / 180.0f;
    MotionNodeState *extraData = actor->extraData;

    extraData->u.yawSpin.unk10 = 0;
    extraData = actor->extraData;
    extraData->u.yawSpin.unk12 = 0;
    extraData = actor->extraData;
    extraData->u.yawSpin.rate = radians;
}

/**
 * @note Address: 0x80032AC0
 * @note Size: 0x60
 * @note Match: 100%
 *
 * Motion kind 20: turns the node's parent about Y by its rate for this
 * frame's `dt`, re-normalizing the parent's basis rows.
 */
void UpdateYawSpinMotion(Actor *node, MotionNodeState *state, f32 dt) {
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
 * Zeroes the actor's own extraData byte at +0x12, then ORs 0x20000000
 * into the actor's own flags word - the same flags word and bit
 * 0x20000000 that game/SpawnGlowRingNode.c clears
 * (`*(s32*)((u8*)obj+0x10) &= 0xDFFFFFBF`), confirming this is a real
 * actor-level flag bit, not per-extra-data.
 */
void SetActorFlag0x20000000AndClearExtraDataByte0x12(void *actor) {
    Actor *a = (Actor *) actor;
    MotionNodeState *extraData = a->extraData;
    extraData->u.fade.mode = 0;
    a->flags |= ACTOR_FLAG_DISABLED;
}

/**
 * @note Address: 0x80032A60
 * @note Size: 0x44
 *
 * Reaches into `actor`'s own +0x74 substruct and writes: `kind` to
 * +0x5, the shared 0.0f pooled constant to +0x8, `duration` to +0xC,
 * and `ctx` to +0x20 - unless `ctx`'s own +0x78 field equals the
 * address of FadeTargetDrawCallback (it is already fading), in which
 * case +0x14 is left untouched instead of being overwritten with that
 * callback. Also sets bit 0x20000000 in `actor`'s own +0x10
 * flags word and always returns 1.
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 */
s32 ConfigureActorSubStateEffect(void *actor, void *ctx, s8 kind, f32 duration) {
    ActorDrawHook callback = ((Actor *) ctx)->callback;
    MotionNodeState *sub = ((Actor *) actor)->extraData;

    if (callback != FadeTargetDrawCallback) {
        sub->u.fade.prevDraw = callback;
    }
    sub->easing = kind;
    sub->time = 0.0f;
    sub->duration = duration;
    sub->u.fade.target = ctx;
    ((Actor *) actor)->flags |= 0x20000000;
    return 1;
}

/**
 * @note Address: 0x80032930
 * @note Size: 0x130
 *
 * Starts the fade held by `node`'s state: enables the node, clears the
 * done flag, sets the mode, installs FadeTargetDrawCallback on the fade's
 * target node and `onDone` as the completion callback, then runs one step
 * of the fade with a zero frame time (finishing it at once if the timer is
 * already up). Always returns 1.
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 4 (rawdiff)
 */
s32 StartFadeMotion(Actor *node, u8 mode, FadeDoneFn onDone) {
    MotionNodeState *state = (MotionNodeState *) node->extraData;
    MotionFade *fade = &state->u.fade;

    node->flags &= ~ACTOR_FLAG_DISABLED;
    state->flags &= ~MOTION_FLAG_DONE;
    fade->mode = mode;
    ((Actor *) fade->target)->callback = FadeTargetDrawCallback;
    fade->onDone = onDone;
    UpdateFadeMotion(node, state, 0.03f);
    return 1;
}

/**
 * @note Address: 0x80032840
 * @note Size: 0xF0
 *
 * Kind 27 of UpdateMotionNode: a timed fade of the node. Mode 1 ends up at
 * the eased progress, mode 2 at one minus it (both also kept in `amount`).
 * When the timer finishes it is cleared, the node is disabled, a mode 2
 * fade shows its target, the mode is cleared and the completion callback,
 * if any, is called with the fade block.
 *
 * The empty `case 0` is what gives retail's dispatch tree.
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 2 (rawdiff)
 */
void UpdateFadeMotion(Actor *node, MotionNodeState *state, f32 dt) {
    MotionFade *fade = &state->u.fade;

    switch (fade->mode) {
    case 0:
        break;
    case 1:
        fade->amount = AdvanceMotionProgress(state, dt);
        fade->remaining = fade->amount;
        break;
    case 2:
        fade->amount = AdvanceMotionProgress(state, dt);
        fade->remaining = 1.0f - fade->amount;
        break;
    default:
        break;
    }

    if (state->flags & MOTION_FLAG_DONE) {
        state->time = 0.0f;
        node->flags |= ACTOR_FLAG_DISABLED;
        if (fade->mode == 2) {
            fade->target->flags |= 0x40;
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
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 2 (rawdiff)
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
    MotionNodeState *state;
    DrawItemList *list;
    DrawItemList *copy;
    s32 i = 0;
    s32 mode;

    for (;; i++) {
        Actor *node = FindNthChildByTreeState(root, 8, i);

        if (node != NULL) {
            state = (MotionNodeState *) node->extraData;
            if (state->kind == MOTION_KIND_FADE) {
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

    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    memcpy(&g_drawItemListCopy, list, sizeof(DrawItemList));
    copy = &g_drawItemListCopy;

    if (copy->itemCount == 0) {
        u8 alpha = (f32) copy->defaultChanColor.rgba.a * state->u.fade.remaining;

        copy->defaultChanColor.packed = (copy->defaultChanColor.rgba.r << 24) | ((copy->defaultChanColor.rgba.g & 0xFF) << 16)
            | (copy->defaultChanColor.rgba.b << 8) | alpha;
        SetDrawItemList(copy);
    } else {
        u8 *bytes = (u8 *) &copy->unk18;

        copy->unk18 = (bytes[0] << 24) | ((bytes[1] & 0xFF) << 16) | (bytes[2] << 8) | (u8) (255.0f * state->u.fade.remaining);
        SetRenderOption(RENDER_OPTION_TEV_COLOR0_ALIAS, copy->unk18);
    }
    return 1;
}
