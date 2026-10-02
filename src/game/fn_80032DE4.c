#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/MotionNodeState.h"
#include "game/SharedConstants.h"


/**
 * @note Address: 0x80032DE4
 * @note Size: 0x114
 * @note Match: 100% (fuzzy)
 *
 * Sibling of game/fn_80032AC0.c's/game/StepTextureKeyframeMotion.c's own opcode-dispatch
 * case-body family (UpdateMotionNode, still unclaimed) - `arg1` is that shared
 * context, `farg0` is a per-case operand float from the dispatcher's own
 * case data. Shares StepTextureKeyframeMotion's own `ctx = arg1+0x10` sub-object (same
 * `timer`/`thresholds[]` fields at +0x0/+0x4) and fn_80032D40's
 * `entries`/entry-count bookkeeping (ctx+0x41 is the same field as
 * fn_80032D40's own `sub[0x51]`), but drives a separate walk index
 * (`entryIndex` at ctx+0x40, distinct from StepTextureKeyframeMotion's own `index` at
 * ctx+0x26) through the cumulative-duration table fn_80032D40 builds.
 *
 * Unless a "paused" flag (ctx+0x46 bit 0) is set, accumulates `farg0`
 * into the shared `timer`, then advances `entryIndex` while `timer`
 * exceeds `thresholds1[entryIndex]` (fn_80032D40's own alias for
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
                             fn_80032D40's thresholds1 alias. thresholds[0] is also
                             this function's own write-only fraction-output scratch word. */
    f32 thresholds1[1];  /* +0x8, indexed; same alias fn_80032D40.c already names
                             (thresholds1[i] == thresholds[i+1]) - used here directly
                             by index (no +1) for the loop's own advance check. */
    u8 pad10[0x34];
    u8 entryIndex;        /* +0x40 */
    u8 entryCount;         /* +0x41, same field as fn_80032D40's own sub[0x51] */
    u8 pad42[2];
    u16 entryChanged;       /* +0x44 */
    u16 flags2;               /* +0x46, bit0: paused, bit1: loop */
} EntryWalkTimer;

void fn_80032DE4(Actor *arg0, MotionNodeState *arg1, f32 farg0) {
    EntryWalkTimer *ctx = (EntryWalkTimer *) ((u8 *) arg1 + 0x10);
    u8 index;

    if (!(*(u16 *) ((u8 *) arg1 + 0x56) & 1)) {
        ctx->timer += farg0;
        while (ctx->thresholds1[ctx->entryIndex] < ctx->timer) {
            if (!(ctx->entryIndex + 1 < ctx->entryCount)) {
                if (ctx->flags2 & 2) {
                    ctx->entryIndex = 0;
                    ctx->timer = kZeroDuration;
                } else {
                    EntryWalkTimer *freshCtx = (EntryWalkTimer *) ((u8 *) ((Actor *) arg0)->extraData + 0x10);
                    freshCtx->flags2 |= 1;
                    freshCtx->timer = kZeroDuration;
                    freshCtx->entryIndex = 0;
                    freshCtx->thresholds[0] = kZeroDuration;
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
