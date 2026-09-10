/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. Needed 2 hand-fixes
 * over m2c's raw output: (1) `M2C_FIELD(arg0, u8*, 0x861C)` reads a
 * single BYTE (M2C_FIELD dereferences its type), not the 4-byte pointer
 * field actually stored there - `u8**` reads the pointer value itself;
 * (2) m2c's single nested expression for the final pointer-arith-then-
 * dereference compiles to a real (but not byte-identical) `lwzx` indexed
 * load - splitting it into explicit `base`/`idx` locals first reproduces
 * retail's exact 2-step `add r3,r3,r0; lwz r3,4(r3)` shape instead. */
#include <dolphin/types.h>
#include "m2c_macros.h"

s32 fn_8009888C(void *arg0, s32 arg1, s32 arg2) {
    u8 *base;
    s32 idx;

    if (arg1 < (s32) M2C_FIELD(arg0, u16 *, 0x8620)) {
        base = M2C_FIELD(arg0, u8 **, 0x861C);
        idx = arg2 + arg1 * M2C_FIELD(arg0, u16 *, 0x8624);
        base = base + idx * 4;
        return M2C_FIELD(base, s32 *, 4);
    }
    return -1;

}
