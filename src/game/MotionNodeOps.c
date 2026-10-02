#include <dolphin/types.h>
#include <string.h>
#include "game/Actor.h"
#include "game/CollisionTree.h"
#include "game/ConfigureActorSubStateEffect.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawItemListSetup.h"
#include "game/FadeMotion.h"
#include "game/MotionNodeState.h"
#include "game/RenderPipelineState.h"
#include "game/SharedConstants.h"
#include <dolphin/mtx.h>
#include "game/BuildRotationMatrices.h"
#include "game/TransformAndNormalizeVectors.h"
#include "game/AlignedMtx44.h"
#include "game/SetActorExtraDataAngle0x14FromDegrees.h"
#include "game/AppendTextureKeyframe.h"
#include "game/GetTextureCacheSlot.h"
#include "game/Scene.h"
#include "game/fn_80032C58.h"


/* The header copy FadeTargetDrawCallback edits before installing it. */
extern u8 lbl_802634D8[0x28];






/**
 * @note Address: 0x80032D40
 * @note Size: 0x54
 * @note Match: 92.26% (fuzzy)
 *
 * Appends one keyframe to an actor's keyframe-timer sub-object at
 * arg0's own +0x74 - the same object StepTextureKeyframeMotion receives as its own
 * `arg1` and reads via `ctx = arg1+0x10`, and that
 * ResetActorSubStateAt0x10 resets before this function is first
 * called for a given actor. Unlike the geographically adjacent
 * fn_80032AC0/StepTextureKeyframeMotion/fn_80032DE4, this is not itself a case handler
 * of the UpdateMotionNode opcode dispatcher - its sole caller is a loop in
 * InitChampionBallMarker that runs once per newly-spawned actor, walking a
 * `g_motionTrailBuffer` global table and calling
 * `AppendColorKeyframe(newActor, entry->dataPtr, entry->duration)` once per
 * entry.
 *
 * Stores `arg1` into a per-actor pointer array at +0x34 indexed by a
 * running "entries added so far" counter at +0x51 (reset to 0 by
 * ResetActorSubStateAt0x10, incremented here every call - distinct
 * from StepTextureKeyframeMotion's own `keyCount` at +0x2c). Builds StepTextureKeyframeMotion's
 * cumulative-duration table one entry at a time: the first call writes
 * `farg0` directly to +0x18 (thresholds[1] - thresholds[0] at +0x14
 * stays implicitly 0); every later call instead adds `farg0` onto the
 * previous entry's cumulative total.
 */
typedef struct fn_80032D40_Sub {
    u8 pad18[0x18];
    f32 thresholds1[1]; /* +0x18, aliases StepTextureKeyframeMotion's thresholds[i+1], indexed */
    u8 pad1c[0x18];
    u32 entries[1]; /* +0x34, indexed: the packed colors */
} fn_80032D40_Sub;



/**
 * @note Address: 0x80032DE4
 * @note Size: 0x114
 * @note Match: 100% (fuzzy)
 *
 * Sibling of game/fn_80032AC0.c's/game/StepTextureKeyframeMotion.c's own opcode-dispatch
 * case-body family (UpdateMotionNode, still unclaimed) - `arg1` is that shared
 * context, `farg0` is a per-case operand float from the dispatcher's own
 * case data. Shares StepTextureKeyframeMotion's own `ctx = arg1+0x10` sub-object (same
 * `timer`/`thresholds[]` fields at +0x0/+0x4) and AppendColorKeyframe's
 * `entries`/entry-count bookkeeping (ctx+0x41 is the same field as
 * AppendColorKeyframe's own `sub[0x51]`), but drives a separate walk index
 * (`entryIndex` at ctx+0x40, distinct from StepTextureKeyframeMotion's own `index` at
 * ctx+0x26) through the cumulative-duration table AppendColorKeyframe builds.
 *
 * Unless a "paused" flag (ctx+0x46 bit 0) is set, accumulates `farg0`
 * into the shared `timer`, then advances `entryIndex` while `timer`
 * exceeds `thresholds1[entryIndex]` (AppendColorKeyframe's own alias for
 * `thresholds[entryIndex + 1]`): once the last entry is passed, either
 * wraps back to entry 0 (ctx+0x46 bit 1 set - "loop" mode) or marks
 * itself paused and resets `timer`/`entryIndex`/`thresholds[0]` through a
 * fresh `arg0->extraData` pointer dereference (`arg0` is a real
 * `Actor *`; the same extra-data object this function's own `arg1`
 * already is, seen from its caller - retail re-derives it here instead
 * of reusing the parameter). A trailing
 * sanity check snaps `entryIndex` back to 0 if `thresholds[entryIndex]`
 * ever exceeds `timer`. Always finishes by computing a 0-1 interpolation
 * fraction for the current entry - `timer / thresholds[1]` for entry 0
 * (implicitly starting from 0), or `(timer - thresholds[entryIndex]) /
 * (thresholds[entryIndex+1] - thresholds[entryIndex])` otherwise -
 * written back into `thresholds[0]` itself as a write-only scratch
 * output slot, then clears a separate `entryChanged` flag at ctx+0x44.
 * Real struct/field names, function name, and the opcode this belongs to
 * are unconfirmed.
 */
typedef struct EntryWalkTimer {
    f32 timer;           /* +0x0, same field as StepTextureKeyframeMotion's KeyframeTimer.timer */
    f32 thresholds[1];   /* +0x4, indexed; same array as StepTextureKeyframeMotion's thresholds[]/
                             AppendColorKeyframe's thresholds1 alias. thresholds[0] is also
                             this function's own write-only fraction-output scratch word. */
    f32 thresholds1[1];  /* +0x8, indexed; same alias AppendColorKeyframe.c already names
                             (thresholds1[i] == thresholds[i+1]) - used here directly
                             by index (no +1) for the loop's own advance check. */
    u8 pad10[0x34];
    u8 entryIndex;        /* +0x40 */
    u8 entryCount;         /* +0x41, same field as AppendColorKeyframe's own sub[0x51] */
    u8 pad42[2];
    u16 entryChanged;       /* +0x44 */
    u16 flags2;               /* +0x46, bit0: paused, bit1: loop */
} EntryWalkTimer;

/**
 * @note Address: 0x8003268C
 * @note Size: 0x1B4
 *
 * The draw callback a fade installs on its target node. It finds the
 * fade node under `root` (the first child of treeState 8 whose kind is 27),
 * calls the draw callback the fade replaced, and then, for a fade in mode
 * 1 or 2, turns on alpha blending and draws the current draw list with its
 * alpha scaled by the fade's `remaining`: a list with no items has its
 * channel color's alpha scaled and is installed, a list with items has its
 * TEV color alpha (0 to 255) set. Always returns 1.
 *
 * NonMatching: the two color repacks load and convert the alpha byte in a
 * different order than retail.
 */
s32 FadeTargetDrawCallback(Actor *root, void *arg) {
    MotionNodeState *state;
    DrawItemList *list;
    DrawItemList *copy;
    s32 i = 0;
    s32 mode;

    for (;; i++) {
        Actor *node = FindNthChildByTreeState(root, 8, i);

        if (node != NULL) {
            state = (MotionNodeState *) node->extraData;
            if (state->kind == 0x1B) {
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
    memcpy(lbl_802634D8, list, 0x24);
    copy = (DrawItemList *) lbl_802634D8;

    if (copy->itemCount == 0) {
        copy->defaultChanColor.packed = (copy->defaultChanColor.rgba.r << 24) | (copy->defaultChanColor.rgba.g << 16)
            | (copy->defaultChanColor.rgba.b << 8) | (u8) ((f32) copy->defaultChanColor.rgba.a * state->u.fade.remaining);
        SetDrawItemList(copy);
    } else {
        u8 *bytes = (u8 *) &copy->unk18;

        copy->unk18 = (bytes[0] << 24) | (bytes[1] << 16) | (bytes[2] << 8) | (u8) (255.0f * state->u.fade.remaining);
        SetRenderOption(RENDER_OPTION_TEV_COLOR0_ALIAS, copy->unk18);
    }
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
 * @note Address: 0x80032930
 * @note Size: 0x130
 *
 * Starts the fade held by `node`'s state: enables the node, clears the
 * done flag, sets the mode, installs FadeTargetDrawCallback on the fade's
 * target node and `onDone` as the completion callback, then runs one step
 * of the fade with a zero frame time (finishing it at once if the timer is
 * already up). Always returns 1.
 */
s32 StartFadeMotion(Actor *node, u8 mode, s32 (*onDone)(void *)) {
    MotionNodeState *state = (MotionNodeState *) node->extraData;
    MotionFade *fade = &state->u.fade;

    node->flags &= ~ACTOR_FLAG_DISABLED;
    state->flags &= ~MOTION_FLAG_DONE;
    fade->mode = mode;
    ((Actor *) fade->target)->callback = (void *) FadeTargetDrawCallback;
    fade->onDone = (void (*)(void *)) onDone;
    UpdateFadeMotion(node, state, 0.03f);
    return 1;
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
 */
s32 ConfigureActorSubStateEffect(void *actor, void *ctx, s8 kind, f32 duration) {
    void *callback = *(void **) ((u8 *) ctx + 0x78);
    u8 *sub = *(void **) ((u8 *) actor + 0x74);

    if (callback != (void *) FadeTargetDrawCallback) {
        *(void **) (sub + 0x14) = callback;
    }
    sub[5] = kind;
    *(f32 *) (sub + 8) = 0.0f;
    *(f32 *) (sub + 0xC) = duration;
    *(void **) (sub + 0x20) = ctx;
    *(s32 *) ((u8 *) actor + 0x10) |= 0x20000000;
    return 1;
}

/**
 * @note Address: 0x80032AA4
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Zeroes the actor's own extraData byte at +0x12, then ORs 0x20000000
 * into the actor's own flags word - the same flags word and bit
 * 0x20000000 that game/CreateFadeTask.c clears
 * (`*(s32*)((u8*)obj+0x10) &= 0xDFFFFFBF`), confirming this is a real
 * actor-level flag bit, not per-extra-data.
 */
void SetActorFlag0x20000000AndClearExtraDataByte0x12(void *actor) {
    Actor *a = (Actor *) actor;
    void *extraData = a->extraData;
    *(s8 *) ((u8 *) extraData + 0x12) = 0;
    a->flags |= 0x20000000;
}

/**
 * @note Address: 0x80032AC0
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Sole real caller (UpdateMotionNode, still unclaimed - a large
 * opcode-dispatch-shaped function) sits in a run of near-identical
 * 3-instruction case bodies (each: `lfs f1, 4(caseData)`; `bl` one of
 * fn_80032DE4/StepTextureKeyframeMotion/ this function, passing a fixed actor pointer and a
 * fixed shared context pointer) - `arg1` here is that shared context, `farg0`
 * is a per-case operand float read from the dispatcher's own case data.
 * Builds a rotation matrix from `arg1`'s own +0x14 float times `farg0` via
 * RotYToMtx44, then transforms+re-normalizes 3 vectors in place at `(*(void
 * **) arg0) + 0x44` using that matrix (TransformAndNormalizeVectors,
 * previously uncalled from any landed function). Real struct/field names,
 * function name, and the opcode this belongs to are unconfirmed.
 */
void fn_80032AC0(Actor *arg0, MotionNodeState *arg1, f32 farg0) {
    AlignedMtx44 mtx;
    void *vectors;

    RotYToMtx44(mtx.m, *(f32 *) ((u8 *) arg1 + 0x14) * farg0);
    vectors = *(u8 **) arg0 + 0x44;
    TransformAndNormalizeVectors(mtx.m, vectors, vectors, 3);
}

/**
 * @note Address: 0x80032B20
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Converts `degrees` to radians (`degrees * pi / 180`, using the two
 * separate pooled float constants rather than a pre-multiplied
 * `0.017453292f` - same raw computation shape as the many
 * SetActorSubStateAnglesAt0xNN.c siblings, just without a pre-folded
 * constant), clears the actor's own extra-data +0x10 (u16) and +0x12
 * (u8) fields, and stores the radians result at +0x14. Real field
 * names/meaning beyond the offsets unconfirmed.
 */
void SetActorExtraDataAngle0x14FromDegrees(Actor *actor, f32 degrees) {
    f32 radians = 3.1415927f * degrees / 180.0f;
    void *extraData = actor->extraData;

    *(u16 *) ((u8 *) extraData + 0x10) = 0;
    extraData = actor->extraData;
    *((u8 *) extraData + 0x12) = 0;
    extraData = actor->extraData;
    *(f32 *) ((u8 *) extraData + 0x14) = radians;
}

/**
 * @note Address: 0x80032B50
 * @note Size: 0xE4
 *
 * Adds a key to the texture keyframes (kind 17) of the motion node `node`:
 * the texture id of primitive `primitiveIndex` of shape `shapeIndex`, and
 * its first draw item's texture, held for `duration` seconds. If the shape
 * has no such primitive only the duration is added and the returned id is
 * whatever the register held.
 *
 * NonMatching: register numbering only (and the shared .sdata2 pool).
 */
u16 AppendTextureKeyframe(Actor *node, s32 shapeIndex, f32 duration, s32 primitiveIndex) {
    s32 i = 0;
    MotionKeyframes *keys = &((MotionNodeState *) node->extraData)->u.keys;
    ShapeRecord *shape = g_scene->shapeTable->entries[shapeIndex].shape;
    ShapePrimitive *primitive = &shape->firstPrimitive;
    u16 textureId;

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

/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "m2c_macros.h"
#include "game/sweep/fn_80032C34.h"

void fn_80032C34(Actor *arg0) {

    void *temp_r3;



    temp_r3 = M2C_FIELD(arg0, void **, 0x74);

    M2C_FIELD(temp_r3, f32 *, 0x10) = (f32) 0.0f;

    M2C_FIELD(temp_r3, s8 *, 0x2C) = 0;

    M2C_FIELD(temp_r3, s16 *, 0x32) = 0;

    M2C_FIELD(temp_r3, s16 *, 0x36) = 0;

    M2C_FIELD(temp_r3, s16 *, 0x38) = 0;

}

/* The record at +0x10 of the extra data of a node that steps through texture
 * frames (see AppendTextureKeyframe). */
typedef struct TextureKeyframeRecord {
    f32 time;        /* 0x00 */
    u8 pad04[0x1E];
    u16 current;     /* 0x22: the frame shown */
    u8 pad24[2];
    s16 index;       /* 0x26: where in `frames` it is */
    u16 timer;       /* 0x28 */
    s16 frames[1];   /* 0x2A: really more */
} TextureKeyframeRecord;

/**
 * @note Address: 0x80032C58
 * @note Size: 0x48
 * @note Match: 88.33% (fuzzy)
 *
 * Same `ctx+0x74` pattern as game/ResetActorSubStateAt0x10.c's own
 * sibling SetRenderSlotFlags2 (called right before this at this
 * function's own sole call site): ORs `a` into a u16 at `sub+0x2E`; if
 * bit 0 of `a` is set, also resets `sub+0x10`'s own record - `+0x0`
 * float to `0.0f`, `+0x26` s16 to 0, `+0x22` copied from its
 * own `+0x2A` s16, `+0x28` s16 to 0 - and returns that record; otherwise
 * returns `sub` itself.
 *
 * NonMatching: logic/offsets fully confirmed - retail keeps `rec`
 * (`sub+0x10`) in its own separate register and stores its first field
 * with a plain `stfs`, while this folds the pointer arithmetic into an
 * auto-incrementing `stfsu` instead; the redundant `+0x26` reload
 * (matching retail's own real re-read, not a cached value) was needed
 * to avoid the compiler constant-folding it away entirely.
 */
void *fn_80032C58(Actor *ctx, s32 a) {
    u8 *sub = *(u8 **) ((u8 *) ctx + 0x74);

    *(u16 *) (sub + 0x2E) |= a;
    if (a & 1) {
        TextureKeyframeRecord *rec = (TextureKeyframeRecord *) (sub + 0x10);

        rec->time = 0.0f;
        rec->index = 0;
        rec->current = rec->frames[rec->index];
        rec->timer = 0;
        return rec;
    }
    return sub;
}

/**
 * @note Address: 0x80032CA0
 * @note Size: 0xA0
 * @note Match: 100.00% (fuzzy)
 *
 * Steps the texture-keyframe motion (kind 17): unless bit 0 of its flags
 * pauses it, adds `farg0` seconds to the timer and moves the key index
 * forward while the timer is past the current key's threshold, wrapping to
 * key 0 with the timer reset once the last key is passed. Either way the
 * current key's item texture and texture id are copied out and the changed
 * flag cleared. One of the case bodies UpdateMotionNode dispatches to (see
 * game/fn_80032AC0.c); `arg0` is unused.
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

void AppendColorKeyframe(Actor *arg0, u32 color, f32 duration) {
    u8 *sub = *(u8 **) ((u8 *) arg0 + 0x74);
    fn_80032D40_Sub *subS = (fn_80032D40_Sub *) sub;
    u8 count;

    subS->entries[sub[0x51]] = color;

    count = sub[0x51];
    if (count == 0) {
        subS->thresholds1[count] = duration;
    } else {
        *(f32 *) (sub + 0x18 + count * 4) = *(f32 *) (sub + 0x14 + count * 4) + duration;
    }

    sub[0x51] = sub[0x51] + 1;
}

/**
 * @note Address: 0x80032D94
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Clears ctx->0x74's own +0x51 byte, +0x10 float (stored twice - a
 * genuine retail redundancy, not an artifact), and +0x54 s16.
 */
void ResetActorSubStateAt0x10(Actor *ctx) {
    void *sub = *(void **) ((u8 *) ctx + 0x74);

    *(s8 *) ((u8 *) sub + 0x51) = 0;
    *(f32 *) ((u8 *) sub + 0x10) = 0.0f;
    *(s16 *) ((u8 *) sub + 0x54) = 0;
    *(f32 *) ((u8 *) sub + 0x10) = 0.0f;
}

/**
 * @note Address: 0x80032DB4
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Same ctx+0x74 render-slot pattern as ConfigureRenderSlot: ORs
 * `flags` into a u16 at slot+0x56; if bit 0 of `flags` is set, also
 * resets the slot's own +0x10/+0x14 floats to 0.0f and
 * clears a byte at +0x50.
 */
void SetRenderSlotFlags2(Actor *ctx, s32 flags) {
    u8 *slot = *(u8 **) ((u8 *) ctx + 0x74);

    *(u16 *) (slot + 0x56) |= flags;
    if (flags & 1) {
        f32 val = 0.0f;

        *(f32 *) (slot + 0x10) = val;
        *(s8 *) (slot + 0x50) = 0;
        *(f32 *) (slot + 0x14) = val;
    }
}

void fn_80032DE4(Actor *arg0, MotionNodeState *arg1, f32 farg0) {
    EntryWalkTimer *ctx = (EntryWalkTimer *) ((u8 *) arg1 + 0x10);
    u8 index;

    if (!(*(u16 *) ((u8 *) arg1 + 0x56) & 1)) {
        ctx->timer += farg0;
        while (ctx->thresholds1[ctx->entryIndex] < ctx->timer) {
            if (!(ctx->entryIndex + 1 < ctx->entryCount)) {
                if (ctx->flags2 & 2) {
                    ctx->entryIndex = 0;
                    ctx->timer = 0.0f;
                } else {
                    EntryWalkTimer *freshCtx = (EntryWalkTimer *) ((u8 *) ((Actor *) arg0)->extraData + 0x10);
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
