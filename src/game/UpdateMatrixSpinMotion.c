#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/BuildRotationMatrices.h"
#include "game/MotionNodeState.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"

typedef struct Mtx44Block {
    Mtx44 m;
} Mtx44Block;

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
void UpdateMatrixSpinMotion(CollisionNode *node, MotionNodeState *state, f32 dt) {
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
