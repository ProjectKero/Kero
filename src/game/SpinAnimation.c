#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stddef.h>

#include "game/CameraMatrices.h"
#include "game/AnimationNodeState.h"
#include "game/SpinAnimation.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"
#include "game/Actor.h"
#include "game/ActorTreeOps.h"

typedef struct Mtx44Block {
    Mtx44 m;
} Mtx44Block;

/**
 * @note Address: 0x8005517C
 * @note Size: 0x110
 * @note Match: 100%
 *
 * Allocates an animation node for `owner` and gives it the state 0x15 and
 * `kind` (bytes +4 and +0x14 of its extra data) with a block of fixed
 * floats (+0x1C to +0x5C). `owner` becomes draw kind 4 with flag
 * 0x80000000 and its extraData is pointed into the new actor's (at +0x10).
 * For kind 1 (a switch case) that part starts cleared (+0x00, +0x05, +0x08 = -1) with two
 * identity matrices at +0x50 and +0x90. Returns the new actor. The block is
 * AnimationNodeState's kind 21 spinner.
 */
Actor *AttachMatrixSpinAnimation(Actor *owner, s32 kind) {
    Actor *actor = AllocActor(ACTOR_TYPE_ANIMATION, owner, -1);
    AnimationNodeState *extra = actor->extraData;
    union AnimationNodeData *owned;

    extra->kind = ANIMATION_KIND_MATRIX_SPIN;
    owned = &extra->u;
    extra->u.spinner.running = kind;
    extra->u.spinner.timer = 0.0f;
    ((Actor *) owner)->drawKind = 4;
    owner->flags |= ACTOR_FLAG_EXTRA_BORROWED;
    owner->extraData = owned;
    extra->u.spinner.clipToTexture[0][0] = 0.5f;
    extra->u.spinner.clipToTexture[0][1] = 0.0f;
    extra->u.spinner.clipToTexture[0][2] = 0.0f;
    extra->u.spinner.clipToTexture[0][3] = 0.0f;
    extra->u.spinner.clipToTexture[1][0] = 0.0f;
    extra->u.spinner.clipToTexture[1][1] = -0.5f;
    extra->u.spinner.clipToTexture[1][2] = 0.0f;
    extra->u.spinner.clipToTexture[1][3] = 0.0f;
    extra->u.spinner.clipToTexture[2][0] = 0.0f;
    extra->u.spinner.clipToTexture[2][1] = 0.0f;
    extra->u.spinner.clipToTexture[2][2] = 0.0f;
    extra->u.spinner.clipToTexture[2][3] = 0.0f;
    extra->u.spinner.clipToTexture[3][0] = 0.5f;
    extra->u.spinner.clipToTexture[3][1] = 0.5f;
    extra->u.spinner.clipToTexture[3][2] = 1.0f;
    extra->u.spinner.clipToTexture[3][3] = 1.0f;
    switch (kind) {
    case 1:
        owned->spinner.frames = NULL;
        owned->spinner.index = 0;
        owned->spinner.frame = -1;
        Mtx44Identity(owned->spinner.shown);
        Mtx44Identity(owned->spinner.spin);
        break;
    }
    return actor;
}

/**
 * @note Address: 0x80055010
 * @note Size: 0x16C
 * @note Match: 100%
 *
 * Kind 21 of UpdateAnimationNode: while `running` is 1, turns a matrix a
 * little about Z each step (0.2 radians the other way), builds from it a
 * copy moved back to the center of the texture (-0.5 in x and y, then +0.5
 * in the copy's translation) for drawing, and every 1/15 of a second steps
 * through four frame numbers. The timer runs whether or not it is running.

 * index; this loads it once for the null test and the read.
 */
void UpdateMatrixSpinAnimation(Actor *node, AnimationNodeState *state, f32 dt) {
    s16 *frames;
    Mtx44 combined;
    Mtx44 turn;

    state->u.spinner.timer += dt;
    switch (state->u.spinner.running) {
    case 1:
        RotZToMtx44(turn, -0.2f);
        ConcatMtx44(combined, state->u.spinner.spin, turn);
        *(Mtx44Block *) state->u.spinner.spin = *(Mtx44Block *) combined;
        Mtx44Identity(turn);
        turn[2][1] = -0.5f;
        turn[2][0] = -0.5f;
        ConcatMtx44(state->u.spinner.shown, turn, state->u.spinner.spin);
        state->u.spinner.shown[2][0] += 0.5f;
        state->u.spinner.shown[2][1] += 0.5f;

        frames = state->u.spinner.frames;
        if (frames != NULL) {
            f32 timer = state->u.spinner.timer;

            if (timer >= (1.0f / 15.0f)) {
                state->u.spinner.timer = timer - (1.0f / 15.0f);
                state->u.spinner.index = (state->u.spinner.index + 1) & 3;
                state->u.spinner.frame = frames[state->u.spinner.index];
            }
        }
        break;
    }
}
