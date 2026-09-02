#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern f32 kDegToRad;
extern void fn_8004C27C(s32 a, f32 b, f32 c);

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
 * kDegToRad constant load swap order versus retail - tried a hoisted
 * local, `register`, and reordering the other statement, none changed
 * it, not chased further. Target not independently landed.
 */
void MaybeForwardScaledAngleParams1(ActorEventRecord *dest, s32 *list) {
    fn_8004C27C(list[-3], *(f32 *) &list[-2], kDegToRad * *(f32 *) &list[-1]);
}
