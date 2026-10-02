#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/BuildRotationMatrices.h"
#include "game/MotionNodeState.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"
#include "game/Actor.h"
#include "game/AllocActor.h"
#include "game/AttachType8ControllerActor.h"


typedef struct Mtx44Block {
    Mtx44 m;
} Mtx44Block;


extern const f32 lbl_8029DA0C; /* -0.5f */


extern const f32 lbl_8029DA10; /* 0.5f */


extern const f32 lbl_8029DA18; /* 0.0f */


extern const f32 lbl_8029DA1C; /* 1.0f */

/**
 * @note Address: 0x80055010
 * @note Size: 0x16C
 *
 * Kind 21 of UpdateMotionNode: while `running` is 1, turns a matrix a
 * little about Z each step (0.2 radians the other way), builds from it a
 * copy moved back to the center of the texture (-0.5 in x and y, then +0.5
 * in the copy's translation) for drawing, and every 1/15 of a second steps
 * through four frame numbers. The timer runs whether or not it is running.
 *
 * NonMatching: retail loads the frame table pointer after working out the
 * index; this loads it once for the null test and the read.
 */
void UpdateMatrixSpinMotion(Actor *node, MotionNodeState *state, f32 dt) {
    Mtx44 combined;
    Mtx44 turn;

    state->u.spinner.timer += dt;
    switch ((s32) state->u.spinner.running) {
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

        if (state->u.spinner.frames != NULL) {
            f32 timer = state->u.spinner.timer;

            if (timer >= (1.0f / 15.0f)) {
                state->u.spinner.timer = timer - (1.0f / 15.0f);
                state->u.spinner.index = (state->u.spinner.index + 1) & 3;
                state->u.spinner.frame = state->u.spinner.frames[(s8) state->u.spinner.index];
            }
        }
        break;
    }
}

/**
 * @note Address: 0x8005517C
 * @note Size: 0x110
 * @note Match: 100% (fuzzy)
 *
 * Allocates a type 8 actor for `owner` and gives it the state 0x15 and
 * `kind` (bytes +4 and +0x14 of its extra data) with a block of fixed
 * floats (+0x1C to +0x5C). `owner` becomes draw kind 4 with flag
 * 0x80000000 and its extraData is pointed into the new actor's (at +0x10).
 * For kind 1 (a switch case) that part starts cleared (+0x00, +0x05, +0x08 = -1) with two
 * identity matrices at +0x50 and +0x90. Returns the new actor. Real struct
 * names past the offsets used here are unconfirmed - kept as raw offset
 * casts.
 */
Actor *AttachType8ControllerActor(Actor *owner, s32 kind) {
    Actor *actor = AllocActor(8, (u32) owner, -1);
    u8 *extra = (u8 *) actor->extraData;
    u8 *owned;

    extra[4] = 0x15;
    owned = extra + 0x10;
    extra[0x14] = (u8) kind;
    *(f32 *) (extra + 0x1C) = lbl_8029DA18;
    ((Actor *) owner)->drawKind = 4;
    owner->flags |= 0x80000000;
    owner->extraData = owned;
    *(f32 *) (extra + 0x20) = lbl_8029DA10;
    *(f32 *) (extra + 0x24) = lbl_8029DA18;
    *(f32 *) (extra + 0x28) = lbl_8029DA18;
    *(f32 *) (extra + 0x2C) = lbl_8029DA18;
    *(f32 *) (extra + 0x30) = lbl_8029DA18;
    *(f32 *) (extra + 0x34) = lbl_8029DA0C;
    *(f32 *) (extra + 0x38) = lbl_8029DA18;
    *(f32 *) (extra + 0x3C) = lbl_8029DA18;
    *(f32 *) (extra + 0x40) = lbl_8029DA18;
    *(f32 *) (extra + 0x44) = lbl_8029DA18;
    *(f32 *) (extra + 0x48) = lbl_8029DA18;
    *(f32 *) (extra + 0x4C) = lbl_8029DA18;
    *(f32 *) (extra + 0x50) = lbl_8029DA10;
    *(f32 *) (extra + 0x54) = lbl_8029DA10;
    *(f32 *) (extra + 0x58) = lbl_8029DA1C;
    *(f32 *) (extra + 0x5C) = lbl_8029DA1C;
    switch (kind) {
    case 1:
        *(s32 *) owned = 0;
        owned[5] = 0;
        *(s16 *) (owned + 8) = -1;
        Mtx44Identity((f32 (*)[4]) (owned + 0x50));
        Mtx44Identity((f32 (*)[4]) (owned + 0x90));
        break;
    }
    return actor;
}
