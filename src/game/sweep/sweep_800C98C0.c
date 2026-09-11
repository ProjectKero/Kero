/* m2c_sweep candidate, hand-fixed: m2c couldn't decode `mtspr GQR6, r0` and
 * dropped it as an M2C_ERROR, mis-reading the constant-load leading into it
 * as an integer argument to fn_800C7AFC. Real disasm shows no register
 * setup before the `bl fn_800C7AFC` at all - this is the exact same
 * `mtspr GQR6, 0x0E070E07` prologue-setup idiom already hand-transcribed
 * in game/fn_8005731C.c and game/fn_8012B604.c (see their own comments),
 * just as its own tiny standalone wrapper: set GQR6 then tail into
 * fn_800C7AFC (still undecompiled) with no arguments.
 *
 * NonMatching: 2/11 words differ - real disasm computes the 0x0E070E07
 * constant via `lis r7,0xe07` (register r7), our compile picks r3 for the
 * same scratch value instead; every other instruction (frame, mtspr, bl,
 * epilogue) is byte-identical. Tried varying fn_800C7AFC's declared
 * signature (void/s32/4x s32) to see if reserving r3 for an argument would
 * push the scratch calc into r7 - it doesn't, and passing real (fake)
 * arguments just adds real argument-setup code that doesn't exist in
 * retail. Same class of -O4 scratch-register tie-break as other accepted
 * residuals project-wide. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/sweep/fn_800C7AFC.h"

/* still undecompiled */

void fn_800C98C0(void) {
    register s32 gqr6 = 0x0E070E07;
    asm {
        mtspr GQR6, gqr6
    }
    fn_800C7AFC();
}
