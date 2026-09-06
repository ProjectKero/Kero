#include <dolphin/types.h>
#include "game/fn_800C98EC.h"

/* fn_800C99F0: real signature confirmed via disasm (self-owned node ptr,
 * a caller-owned pointer forwarded through unchanged - real callers of
 * fn_800C98EC itself pass their own actor's cached position pointer
 * here - and a caller-owned f32 out-param that the search loop below
 * re-reads through &sp8 each iteration). Still-undecompiled (0x800C99F0,
 * size 0x544) - left as an evidenced extern, outside this pass's own
 * scope. */
extern void *fn_800C99F0(void *node, void *arg2, f32 *outDist);
extern f32 lbl_8029F12C; /* "no candidate found yet" sentinel/reset value for the search below */

/* Real disasm uses `ps_abs` (not a ternary/`__fabsf`-as-scalar-`fabs`) for
 * the magnitude compare below - same MWCC-intrinsic-vs-real-instruction
 * gap documented in game/FindNearestSteppableNodeY.c's own `PsAbs`. */
static f32 PsAbs(register f32 x) {
    register f32 result;
#ifdef __MWERKS__ // clang-format off
    asm {
        ps_abs result, x
    }
#endif // clang-format on
    return result;
}

/**
 * @note Address: 0x800C98EC
 * @note Size: 0x104
 *
 * Ground/ledge-probe search: walks the singly-linked list of candidate
 * nodes starting at `arg1` (next pointer @0x40), calling fn_800C99F0 on
 * each to get a per-node signed distance value into a local scratch float.
 * Whichever candidate has the SMALLEST absolute distance wins (`ps_abs`
 * compare, not a plain `<`) - the running best is tracked as a signed
 * value in `best`, initialized to the sentinel `lbl_8029F12C`. Each time a
 * new best is found, that node's own fields @0x10/0x14/0x18/0x1c (a
 * position or plane record) and @0x4 (a u16 kind/type tag) are copied into
 * `arg0`'s own cached "selected ground node" sub-record at @0x360-@0x370.
 *
 * After the walk, returns a pointer to that cached sub-record (and
 * optionally writes the winning distance to `*outDist`) only if a real
 * candidate was found (`best` ends up less than the sentinel); otherwise
 * returns NULL and leaves `arg0`'s cached record untouched.
 *
 * NonMatching, 5 real byte diffs (2 instructions): `PsAbs(dist)` computes
 * its result into a fresh register instead of retail's in-place reuse of
 * the register `dist` was copied into - the same class of unchased -O4
 * register-scheduling residual documented on game/FindNearestSteppableNodeY.c's
 * own `PsAbs` calls. Every field offset, branch, and the exact abs-compare
 * semantics confirmed correct via ground-truth disasm cross-check
 * (build/GKREB2/asm/auto_01_800C98C0_text.s).
 */
void *fn_800C98EC(void *arg0, void *arg1, void *arg2, f32 *outDist) {
    u8 *self = (u8 *) arg0;
    void *node = arg1;
    f32 best = lbl_8029F12C;

    while (node != NULL) {
        f32 dist = best;
        void *found = fn_800C99F0(node, arg2, &dist);

        if (found != NULL && PsAbs(best) > PsAbs(dist)) {
            u8 *rec = (u8 *) found;
            best = dist;
            *(f32 *) (self + 0x360) = *(f32 *) (rec + 0x10);
            *(f32 *) (self + 0x364) = *(f32 *) (rec + 0x14);
            *(f32 *) (self + 0x368) = *(f32 *) (rec + 0x18);
            *(f32 *) (self + 0x36C) = *(f32 *) (rec + 0x1C);
            *(u16 *) (self + 0x370) = *(u16 *) (rec + 0x4);
        }

        node = *(void **) ((u8 *) node + 0x40);
    }

    if (best < lbl_8029F12C) {
        if (outDist != NULL) {
            *outDist = best;
        }
        return self + 0x360;
    }
    return NULL;
}
