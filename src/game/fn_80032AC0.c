#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/BuildRotationMatrices.h"
#include "game/TransformAndNormalizeVectors.h"

/**
 * @note Address: 0x80032AC0
 * @note Size: 0x60
 * @note Match: 100%
 *
 * First-time decompile of a previously fully-unclaimed gap. Sole real
 * caller (fn_8002F8D8, still unclaimed - a large opcode-dispatch-shaped
 * function) sits in a run of near-identical 3-instruction case bodies
 * (each: `lfs f1, 4(caseData)`; `bl` one of fn_80032DE4/fn_80032CA0/
 * this function, passing a fixed actor pointer and a fixed shared
 * context pointer) - `arg1` here is that shared context, `farg0` is a
 * per-case operand float read from the dispatcher's own case data.
 * Builds a rotation matrix from `arg1`'s own +0x14 float times `farg0`
 * via fn_801420F8, then transforms+re-normalizes 3 vectors in place at
 * `(*(void **) arg0) + 0x44` using that matrix (TransformAndNormalizeVectors,
 * previously uncalled from any landed function). Real struct/field
 * names, function name, and the opcode this belongs to are unconfirmed.
 */
void fn_80032AC0(void *arg0, void *arg1, f32 farg0) {
    Mtx44 mtx __attribute__((aligned(16)));
    void *vectors;

    fn_801420F8(mtx, *(f32 *) ((u8 *) arg1 + 0x14) * farg0);
    vectors = *(u8 **) arg0 + 0x44;
    TransformAndNormalizeVectors(mtx, vectors, vectors, 3);
}
