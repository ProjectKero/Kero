#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/BuildRotationMatrices.h"
#include "game/TransformAndNormalizeVectors.h"
#include "game/AlignedMtx44.h"
#include "game/MotionNodeState.h"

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
