#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern f32 kDegToRad;
extern void MaybeSetActorExtraDataFloatFields0x3CAnd0x40(void *actor, f32 a, f32 b);

/**
 * @note Address: 0x8002B8C8
 * @note Size: 0x34
 *
 * Real logic 100% correct (confirmed via ground-truth disasm). Forwards
 * 1 argSlots value plus 2 float argSlots values to a 3-arg target - the
 * last float is converted from degrees to radians first (multiplied by
 * kDegToRad, matching include/dolphin/mtx.h's MTXDegToRad constant).
 * `kDegToRad * x` (not `x * kDegToRad`) gets the fmuls operand order
 * right, but 2 bytes still differ: the prologue's LR-save `stw` and the
 * kDegToRad constant load swap order versus retail. Confirmed resistant
 * to source-level fixes: ~20 manual rewrites (hoisted/volatile/register
 * locals, a helper-function extraction MWCC fully inlined back to the
 * same bytes, argument/declaration reordering, pointer-alias access,
 * function-local extern) plus 2 decomp-permuter runs (~30k+ combined
 * iterations, base score 60, zero improvement, no candidate ever beat
 * baseline) all reproduce the identical 2-instruction swap - a genuine
 * MWCC prologue-scheduling tie with no earlier statement to reorder
 * against, not the same class of gap the permuter has closed elsewhere
 * in this project. Target now landed as game/ActorCounterByte0x1D_3.c's
 * MaybeSetActorExtraDataFloatFields0x3CAnd0x40 (formerly fn_8004C27C).
 */
void MaybeForwardScaledAngleParams1(ActorEventRecord *dest, s32 *list) {
    MaybeSetActorExtraDataFloatFields0x3CAnd0x40((void *) list[-3], *(f32 *) &list[-2], kDegToRad * *(f32 *) &list[-1]);
}
