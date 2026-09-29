#include <dolphin/types.h>
#include "game/MotionNodeState.h"
#include "game/SharedConstants.h"


/**
 * @note Address: 0x80032CA0
 * @note Size: 0xA0
 * @note Match: 25.2% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap. Sole real
 * caller (UpdateMotionNode, still unclaimed - a large opcode-dispatch-shaped
 * function) sits in the same run of near-identical case bodies as
 * game/fn_80032AC0.c's own comment describes (`lfs f1, 4(caseData)`;
 * `bl` one of fn_80032DE4/this function/fn_80032AC0) - `arg1` here is
 * that shared context, `farg0` is a per-case operand float read from
 * the dispatcher's own case data. `arg0` (the actor pointer every
 * sibling in this run also receives) is unused here.
 *
 * Drives a keyframe-duration accumulator/index at `arg1`'s own +0x10
 * sub-block: unless bit 0 of its own +0x1e flags word is set,
 * accumulates `farg0` into a running f32 timer (+0x0), then advances
 * an s16 keyframe index (+0x26) through a duration-threshold table
 * (`(f32*)(ctx+4)[index]`) while the timer exceeds the current
 * threshold, wrapping the index back to 0 and resetting the timer to
 * `kZeroDuration` once it reaches the +0x1c keyframe count. Either way,
 * always finishes by reading 2 parallel per-keyframe s16 tables at the
 * final index (`(s16*)(ctx+0x2a)[index]` into +0x22, `(s16*)(ctx+0x36)
 * [index]` into +0x24) and clearing a +0x28 "changed" flag. Real
 * struct/field names, function name, and the opcode this belongs to
 * are unconfirmed.
 *
 * NonMatching: real logic 100% confirmed via ground-truth disasm (every
 * mnemonic/operand matches - the only differences are addressing-mode
 * choice and a few extra register-shuffle instructions), but retail's
 * real source reassigns its own `arg1` parameter to become `ctx`
 * in-place (`addi r4, r4, 0x10` as literally the first instruction,
 * base register never changes again for the rest of the function),
 * while every source shape tried here (a separate ctx local, an
 * in-place `arg1 += 0x10` parameter reassignment, a real struct-typed
 * local) instead makes MWCC fold the +0x10 into every subsequent field
 * offset and keep the original arg1 register unmodified. Not resolved
 * this pass; a decomp-permuter run would be the next reasonable step.
 */
typedef struct KeyframeTimer {
    f32 timer;         /* +0x0 */
    f32 thresholds[1]; /* +0x4, indexed */
    u8 pad14[0x8];
    u8 keyCount;       /* +0x1c */
    u8 pad1d[1];
    u16 flags;         /* +0x1e */
    s16 index;         /* +0x26 */
    s16 out0;          /* +0x22 */
    s16 out1;          /* +0x24 */
    u16 changed;       /* +0x28 */
    s16 table0[1];      /* +0x2a, indexed */
} KeyframeTimer;

void fn_80032CA0(CollisionNode *arg0, MotionNodeState *arg1, f32 farg0) {
    KeyframeTimer *ctx = (KeyframeTimer *) ((u8 *) arg1 + 0x10);
    s16 index;

    if (!(ctx->flags & 1)) {
        ctx->timer += farg0;
        for (;;) {
            index = ctx->index;
            if (ctx->timer <= ctx->thresholds[index]) {
                break;
            }
            index++;
            ctx->index = index;
            if (index >= ctx->keyCount) {
                ctx->timer = kZeroDuration;
                ctx->index = 0;
                break;
            }
        }
    }

    index = ctx->index;
    ctx->out0 = ((s16 *) ((u8 *) ctx + 0x2a))[index];
    ctx->out1 = ((s16 *) ((u8 *) ctx + 0x36))[index];
    ctx->changed = 0;
}
