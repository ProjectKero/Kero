/* Landed 2026-09 (13-entry callback-table follow-up pass - target 2,
 * "generic sort helper" lead): NOT byte-exact, real residual gap
 * documented below. This is fn_800FBF40, a generic array sort helper
 * physically sandwiched between MSL/parse_format.c and MSL/string.c in
 * the address space (real MSL runtime code, not game code - same
 * pattern as MSL/uart_console_io.c's own placement note) but reached
 * only from game code via 2 confirmed call sites, both feeding it a
 * small comparator: game/sweep/sweep_8003F12C.c's fn_8003F12C
 * (`arg0[0] - arg1[0]`, called with elemSize 0x14) and
 * game/sweep/sweep_800850D0.c's fn_800850D0 (`arg0[3] - arg1[3]`,
 * called with elemSize 0x24) - both found via tools/elfutil.py's
 * find_address_taken_refs address-taken scan (neither comparator is
 * ever `bl`-called directly). Signature confirmed by both call sites:
 * (base, nelem, elemSize, s32(*compar)(s32,s32)) - a qsort()-shaped
 * API, but the body is a textbook HEAPSORT (build-heap via sift-down
 * from nelem/2 down to 1, then repeatedly swap the root with the last
 * unsorted element and re-sift), not a partition-based quicksort -
 * consistent with classic Metrowerks/CodeWarrior MSL C library sort
 * implementations. The comparator is called with raw element addresses
 * cast to plain integers (matches both comparators' `s32*` parameter
 * types), and the byte-swap inner loop uses `lbzu`-style pointer-minus-
 * one-then-offset-1 addressing (preserved as-is below via M2C_FIELD's
 * `,1` offset - simplifying to offset 0 changes the codegen shape).
 *
 * KNOWN RESIDUAL: real is 368 bytes; the closest compile found (the
 * `-use_lmw_stmw on` variant, matching real's own `stmw r21,0x14(r1)`
 * prologue convention) is 332 bytes - a real control-flow-shape gap,
 * not just a register tie-break. Real schedules the `var_r28 <= 1`
 * early-exit case as a forward branch that skips PAST the main sift
 * loop entirely to shared cleanup code near the end; this compile
 * (translated directly from m2c's literal goto/label structure) lays
 * the two cases out as adjacent blocks instead. Very likely fixable by
 * rewriting the two "assign then swap-loop" bodies (currently
 * duplicated as loop_16/var_r3,var_r4 and loop_6/var_r3_2,var_r4_2) as
 * one single shared subroutine/loop the way idiomatic textbook heapsort
 * source shares its swap step between the sift-down and extract-max
 * phases - not attempted this pass; needs a genuine source-shape
 * rewrite, not a type/cast fix. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void fn_800FBF40(s32 arg0, u32 arg1, s32 arg2, s32 (*arg3)(s32, s32)) {
    s32 temp_r21;
    s32 temp_r23;
    s32 var_r22;
    s32 var_r24;
    s32 var_r25;
    s32 var_r5;
    s32 var_r5_2;
    s8 temp_r6;
    s8 temp_r6_2;
    u32 var_r26;
    u32 var_r27;
    u32 var_r28;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r4;
    s32 var_r4_2;

    if (arg1 >= 2U) {
        var_r28 = (arg1 >> 1U) + 1;
        var_r27 = arg1;
        var_r25 = arg0 + (arg2 * (var_r28 - 1));
        var_r24 = arg0 + (arg2 * (arg1 - 1));
loop_2:
        if (var_r28 > 1U) {
            var_r25 -= arg2;
            var_r28 -= 1;
block_9:
            var_r26 = var_r28;
            var_r22 = arg0 + (arg2 * (var_r28 - 1));
loop_17:
            if ((u32) (var_r26 * 2) > var_r27) {

            } else {
                temp_r23 = var_r22;
                var_r26 *= 2;
                var_r22 = arg0 + (arg2 * (var_r26 - 1));
                if (var_r26 < var_r27) {
                    temp_r21 = var_r22 + arg2;
                    if (arg3(var_r22, temp_r21) < 0) {
                        var_r22 = temp_r21;
                        var_r26 += 1;
                    }
                }
                if (arg3(temp_r23, var_r22) < 0) {
                    var_r3 = var_r22 - 1;
                    var_r4 = temp_r23 - 1;
                    var_r5 = arg2 + 1;
loop_16:
                    var_r5 -= 1;
                    if (var_r5 != 0) {
                        temp_r6 = M2C_FIELD(var_r4, u8 *, 1);
                        M2C_FIELD(var_r4, u8 *, 1) = M2C_FIELD(var_r3, u8 *, 1);
                        var_r4 += 1;
                        M2C_FIELD(var_r3, u8 *, 1) = temp_r6;
                        var_r3 += 1;
                        goto loop_16;
                    }
                    goto loop_17;
                }
            }
            goto loop_2;
        }
        var_r3_2 = var_r24 - 1;
        var_r4_2 = var_r25 - 1;
        var_r5_2 = arg2 + 1;
loop_6:
        var_r5_2 -= 1;
        if (var_r5_2 != 0) {
            temp_r6_2 = M2C_FIELD(var_r4_2, u8 *, 1);
            M2C_FIELD(var_r4_2, u8 *, 1) = M2C_FIELD(var_r3_2, u8 *, 1);
            var_r4_2 += 1;
            M2C_FIELD(var_r3_2, u8 *, 1) = temp_r6_2;
            var_r3_2 += 1;
            goto loop_6;
        }
        var_r27 -= 1;
        if (var_r27 != 1) {
            var_r24 -= arg2;
            goto block_9;
        }
    }
}
