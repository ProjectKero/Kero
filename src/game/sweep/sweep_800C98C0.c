/* m2c_sweep candidate, hand-fixed: m2c couldn't decode `mtspr GQR6, r0` and
 * dropped it as an M2C_ERROR, mis-reading the constant-load leading into it
 * as an integer argument to fn_800C7AFC. Real disasm shows no register
 * setup before the `bl fn_800C7AFC` at all - this is the exact same
 * `mtspr GQR6, 0x0E070E07` prologue-setup idiom already hand-transcribed
 * in game/BuildAndFlushRenderSlotChildren.c and game/BlendVertexSkinningWeights.c (see their own comments),
 * just as its own tiny standalone wrapper: set GQR6 then tail into
 * fn_800C7AFC (still undecompiled) with no arguments.
 *
 * TRUE 100% match. The `register s32 gqr6 = ...` form used by the 2 bigger
 * sibling files (whose surrounding register pressure happens to land the
 * scratch value in r7 anyway) let MWCC's allocator pick r3 here instead,
 * since this wrapper has no other live locals competing for it. Written as
 * a fully explicit asm block (`lis r7,0x0e07 / addi r0,r7,0x0e07 / mtspr
 * GQR6,r0`) hardcoding r7 for the scratch load, matching retail exactly. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/sweep/fn_800C7AFC.h"

/* still undecompiled */

void fn_800C98C0(void) {
    asm {
        lis r7, 0x0e07
        addi r0, r7, 0x0e07
        mtspr GQR6, r0
    }
    fn_800C7AFC();
}
