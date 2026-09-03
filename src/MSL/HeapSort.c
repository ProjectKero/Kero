/* Landed 2026-09 (13-entry callback-table follow-up pass - target 2,
 * "generic sort helper" lead). This is fn_800FBF40, a generic array sort
 * helper physically sandwiched between MSL/parse_format.c and MSL/string.c
 * in the address space (real MSL runtime code, not game code - same
 * pattern as MSL/uart_console_io.c's own placement note) but reached only
 * from game code via 2 confirmed call sites, both feeding it a small
 * comparator: game/sweep/sweep_8003F12C.c's fn_8003F12C (`arg0[0] -
 * arg1[0]`, called with elemSize 0x14) and game/sweep/sweep_800850D0.c's
 * fn_800850D0 (`arg0[3] - arg1[3]`, called with elemSize 0x24) - both found
 * via tools/elfutil.py's find_address_taken_refs address-taken scan
 * (neither comparator is ever `bl`-called directly). Signature confirmed
 * by both call sites: (base, nelem, elemSize, s32(*compar)(s32,s32)).
 *
 * CONFIRMED as Metrowerks MSL's real `qsort()` (an in-place HEAPSORT
 * despite the name, standard for MSL/CodeWarrior's C library) by pulling
 * the ACTUAL byte-verified source from 2 public GameCube decomp projects
 * that already landed this exact file as Matching: doldecomp/ttyd
 * (referenced in its splits.txt as MSL_C.PPCEABI.bare.H.a/qsort.c) and
 * yannicksuter/smstrikers-decomp (src/PowerPC_EABI_Support/MSL/MSL_C/
 * MSL_Common/qsort.c, confirmed `MatchingFor(...)`) - the latter cloned
 * locally to C:\Dev\smstrikers-decomp this session. The real source is a
 * SINGLE unified `for (;;)` loop, not two separate build-heap/extract-max
 * phases: an `if (l > 1) {...} else {swap; if(--r==1) return; ...}` at the
 * top decides which "mode" this iteration is in, and BOTH branches fall
 * through into one shared sift-down tail (`j=l; ...; while(j*2<=r) {...}`)
 * before looping back via the outer `for(;;)` - this is exactly what
 * retail's real disasm was already observed doing (the `l<=1` case is a
 * forward branch that skips PAST the main sift loop to shared cleanup,
 * not a separately-scheduled duplicate) but a prior guess at the source
 * shape (two while-loops with a manually-extracted shared SiftDown
 * function) got it wrong: real never calls sift as a separate function
 * (confirmed empirically - factoring it into its own static function
 * shrank our compile to 220 bytes vs retail's 368, since -O4 doesn't
 * re-duplicate a 2-call-site static function under this project's default
 * inlining heuristics; only the tiny byte-swap step is genuinely factored
 * out, matching the real source's own `swap(dst,src,cnt)` macro).
 * Variable-name mapping to the real source (`l`/`r`/`lp`/`rp`/`j`/`jp`/
 * `ip`/`kp`): kept this project's own already-established m2c-derived
 * register names (`var_r28`/`var_r27`/`var_r25`/`var_r24`/`var_r26`/
 * `var_r22`/`temp_r23`/`temp_r21`) rather than renaming to the reference's
 * names, to avoid re-perturbing an already-close match; the CONTROL FLOW
 * below is transcribed directly from the reference source instead of
 * m2c's literal goto/label guess. The byte-swap loop's `lbzu`-style
 * pointer-minus-one-then-offset-1 addressing is preserved as-is via
 * M2C_FIELD's `,1` offset (simplifying to offset 0 changes the codegen
 * shape) and matches the reference macro's own `for (p=src-1,q=dst-1,
 * n=cnt+1; --n;) { tmp=*++q; *q=*++p; *p=tmp; }` shape exactly. */
#include <dolphin/types.h>
#include "m2c_macros.h"

static void SwapElementBytes(s32 dst, s32 src, s32 elemSize) {
    s32 d = dst - 1;
    s32 s = src - 1;
    s8 tmp;
    s32 n = elemSize + 1;
loop:
    n -= 1;
    if (n != 0) {
        tmp = M2C_FIELD(d, u8 *, 1);
        M2C_FIELD(d, u8 *, 1) = M2C_FIELD(s, u8 *, 1);
        d += 1;
        M2C_FIELD(s, u8 *, 1) = tmp;
        s += 1;
        goto loop;
    }
}

void fn_800FBF40(s32 arg0, u32 arg1, s32 arg2, s32 (*arg3)(s32, s32)) {
    s32 temp_r21;
    s32 temp_r23;
    s32 var_r22;
    s32 var_r24;
    s32 var_r25;
    u32 var_r26;
    u32 var_r27;
    u32 var_r28;

    if (arg1 < 2U) {
        return;
    }

    var_r27 = arg1;
    var_r28 = (var_r27 >> 1U) + 1;
    var_r25 = arg0 + (arg2 * (var_r28 - 1));
    var_r24 = arg0 + (arg2 * (var_r27 - 1));

    for (;;) {
        if (var_r28 > 1U) {
            var_r28 -= 1;
            var_r25 -= arg2;
        } else {
            SwapElementBytes(var_r25, var_r24, arg2);
            var_r27 -= 1;
            if (var_r27 == 1) {
                return;
            }
            var_r24 -= arg2;
        }

        var_r26 = var_r28;
        var_r22 = arg0 + (arg2 * (var_r26 - 1));

        while ((u32) (var_r26 * 2) <= var_r27) {
            var_r26 *= 2;
            temp_r23 = var_r22;
            var_r22 = arg0 + (arg2 * (var_r26 - 1));
            if (var_r26 < var_r27) {
                temp_r21 = var_r22 + arg2;
                if (arg3(var_r22, temp_r21) < 0) {
                    var_r26 += 1;
                    var_r22 = temp_r21;
                }
            }
            if (arg3(temp_r23, var_r22) < 0) {
                SwapElementBytes(temp_r23, var_r22, arg2);
            } else {
                break;
            }
        }
    }
}
