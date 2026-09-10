/* m2c_sweep candidate, hand-fixed: m2c emitted an M2C_ERROR for an
 * unhandled "cror eq, gt, eq" instruction, from the real
 * `fcmpo cr0,f2,f0; cror eq,gt,eq; bne` sequence - that's the standard PPC
 * idiom for `>=` (OR the fcmpo "gt" and "eq" bits together, so the branch
 * fires on NOT(gt-or-eq)). Rewriting as `if (temp_f2 >= 2.0f)` reproduces
 * it.
 *
 * Slot 8 (last entry) of the 8-entry function-pointer table `lbl_8016C46C`
 * in game/sweep_data/sweep_data_8016A5F8.c, alongside fn_80071020/
 * fn_80070E3C (game/sweep/sweep_80070E3C.c, already landed as a real
 * no-op stub)/fn_80070D68/fn_80070978/fn_80070740/fn_80070340/
 * fn_80070068 - a per-state dispatch table, real signature here is
 * (void *state, f32 deltaTime): an accumulator at state+0x8 advances by
 * deltaTime each call, and once it reaches >=2.0f a value at state+0x13D8
 * is snapped to state+0x13E0, otherwise state+0x13D8 is linearly
 * interpolated from state+0x13DC to state+0x13E0 by (accumulator*0.5f).
 * state+0x13D8/+0x13DC/+0x13E0 line up with the same offsets game's
 * ActorEventHandlerCluster_80026A30.c already names on lbl_8029C0D8
 * (OpTrySpendClampedCounterField0x13D8), suggesting this advances a
 * displayed-counter tween (e.g. a results-screen point/money tally) - not
 * confirmed the same struct instance though, so left as an opaque pointer.
 *
 * NonMatching: 4 of 5 real diffs are float constants (0.0f/2.0f/0.5f, plus
 * the compiler-synthesized s32->f64 magic constant for the final int cast)
 * landing in our object's anonymous literal pool (@13/@14/@15/@17) instead
 * of retail's named sdata2 globals (lbl_8029DFC8/lbl_8029DFE8/lbl_8029DFD4/
 * lbl_8029DFF0) - referencing those globals directly by name (as
 * game/fn_8006F690.c and game/ResultsState.c do) compiles correctly but
 * shifts surrounding instruction scheduling instead (tried each of the 4
 * individually), so this is the same string/const-pool-position class of
 * gap as other accepted residuals project-wide (see e.g. dolphin/os/OS.c's
 * OSInit doc comment). The 5th diff is a single `fmuls` operand-order
 * swap (f0,f2 vs f2,f0) in the final interpolation multiply - both
 * groupings of the source expression compile to the same bytes, so this
 * looks like a genuine -O4 commutative-multiply register tie-break, not
 * fixable from C source alone. */
#include <dolphin/types.h>
#include "m2c_macros.h"

s32 fn_8006FFB4(void *arg0, f32 farg0) {
    f32 temp_f2;
    s32 temp_r5;

    if ((u8) M2C_FIELD(arg0, u8 *, 2) == 0) {
        M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) | 8);
        M2C_FIELD(arg0, f32 *, 8) = 0.0f;
        M2C_FIELD(arg0, u8 *, 2) = (u8) (M2C_FIELD(arg0, u8 *, 2) + 1);
    }
    M2C_FIELD(arg0, f32 *, 8) = (f32) (M2C_FIELD(arg0, f32 *, 8) + farg0);
    temp_f2 = M2C_FIELD(arg0, f32 *, 8);
    if (temp_f2 >= 2.0f) {
        M2C_FIELD(arg0, f32 *, 8) = 2.0f;
        M2C_FIELD(arg0, s32 *, 0x13D8) = (s32) M2C_FIELD(arg0, s32 *, 0x13E0);
    } else {
        temp_r5 = M2C_FIELD(arg0, s32 *, 0x13DC);
        M2C_FIELD(arg0, s32 *, 0x13D8) = (s32) (temp_r5 + (s32) (temp_f2 * 0.5f * (f32) (M2C_FIELD(arg0, s32 *, 0x13E0) - temp_r5)));
    }
    return -1;
}
