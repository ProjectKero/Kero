#include <dolphin/types.h>
#include "game/MotionNodeState.h"
#include "game/MotionProgress.h"

/**
 * @note Address: 0x80031CB4
 * @note Size: 0x31C
 *
 * Kind 18 of UpdateMotionNode: plays a sequence of frames, each held for
 * its own time, and reports the current frame to the node's parent when
 * that is a treeState 12 node (frame, next frame and the blend between
 * them are copied into its extraData).
 *
 * Once any pause is over, a finished entry starts the next one: the
 * timer restarts with that entry's duration and its frame is shown; the
 * sequence loops after its last entry, entry 0 counting down `repeatsLeft`.
 * An entry with no duration instead ends the sequence, calling `onFrame`
 * once. While the timer runs, the blend is the eased progress (or `hold`).
 *
 * NonMatching only in its constants, which share the motion system's .sdata2
 * pool.
 */
void UpdateFrameSequenceMotion(CollisionNode *node, MotionNodeState *state, f32 dt) {
    MotionFrames *seq = &state->u.frames;

    if (seq->count != 0) {
        if (seq->pause > 0.0f) {
            seq->pause -= dt;
        }
        if (!(seq->pause > 0.0f)) {
            if ((state->flags & MOTION_FLAG_DONE) && (seq->index != 0 || seq->repeatsLeft != 0)) {
                if (seq->durations[seq->index] > 0.0f) {
                    if (seq->index == 0 && seq->repeatsLeft > 0) {
                        seq->repeatsLeft--;
                    }
                    state->flags &= ~MOTION_FLAG_DONE;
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
                if (!(state->flags & MOTION_FLAG_DONE)) {
                    seq->blend = StepMotionProgress(state, dt);
                }
            } else if (!(state->flags & MOTION_FLAG_DONE)) {
                seq->blend = seq->hold;
            }

            if ((s32) node->parent->treeState == 12) {
                u16 *shown = (u16 *) node->parent->extraData;

                shown[0] = seq->frame;
                shown[1] = seq->nextFrame;
                *(f32 *) (shown + 2) = seq->blend;
            }
        }
    }
}
