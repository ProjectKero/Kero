#include <dolphin/types.h>
#include <string.h>
#include "game/Actor.h"
#include "game/CollisionNode.h"
#include "game/CollisionTree.h"
#include "game/ConfigureActorSubStateEffect.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawItemListSetup.h"
#include "game/FadeMotion.h"
#include "game/MotionNodeState.h"
#include "game/RenderPipelineState.h"
#include "game/SharedConstants.h"

/* The header copy FadeTargetDrawCallback edits before installing it. */
extern u8 lbl_802634D8[0x28];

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
s32 FadeTargetDrawCallback(CollisionNode *root, void *arg) {
    MotionNodeState *state;
    DrawItemList *list;
    DrawItemList *copy;
    s32 i = 0;
    s32 mode;

    for (;; i++) {
        CollisionNode *node = FindNthChildByTreeState(root, 8, i);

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
void UpdateFadeMotion(CollisionNode *node, MotionNodeState *state, f32 dt) {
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
        state->time = kZeroDuration;
        node->flags |= COLLISION_NODE_FLAG_DISABLED;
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
s32 StartFadeMotion(CollisionNode *node, u8 mode, s32 (*onDone)(void *)) {
    MotionNodeState *state = (MotionNodeState *) node->extraData;
    MotionFade *fade = &state->u.fade;

    node->flags &= ~COLLISION_NODE_FLAG_DISABLED;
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
    *(f32 *) (sub + 8) = kZeroDuration;
    *(f32 *) (sub + 0xC) = duration;
    *(void **) (sub + 0x20) = ctx;
    *(s32 *) ((u8 *) actor + 0x10) |= 0x20000000;
    return 1;
}
