#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/sweep_data/fn_800BDF60.h"
#include "game/fn_8012CEC0.h"

extern Vec lbl_80166450[3]; /* real identity axis/basis table - see
                              * game/OpSpawnActorFromDirectionVector.c's
                              * own extern comment; index 1 used here. */

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x800BDF60
 * @note Size: 0x60
 * @note Match: 72.75% (fuzzy)
 *
 * NonMatching: register-allocation + instruction-scheduling tiebreak
 * (retail interleaves the a+0x304 pointer computation and the +0x2f4
 * load differently than this compiles) - 10/27-instruction residual,
 * accepted as an honest tiebreak.
 *
 * If `a`'s own `+0x300` pointer (the same `srcVec` field game/
 * SetupVec3AddPairedSingle.c's own function stores) is NULL, does
 * nothing. Otherwise recomputes `a`'s own `+0x304/+0x308/+0x30C` Vec3
 * as `srcVec`'s own `+0x38/+0x3C/+0x40` Vec3 plus `a`'s own
 * `+0x2F4/+0x2F8/+0x2FC` Vec3 (same Gekko paired-single add as that
 * function's own asm block), then forwards via
 * `fn_8012CEC0(a, a, a+0x304, &lbl_80166450[1])` (same real call shape
 * as game/OpSpawnActorFromDirectionVector.c's own use). Was previously
 * unclaimed; the pre-existing header stub's `void(void)` signature was
 * stale/wrong (fixed to its real 1-arg shape here) - no real caller
 * found via static analysis yet, so no other file needed updating.
 */
void fn_800BDF60(void *a) {
    void *srcVec = *(void **) ((u8 *) a + 0x300);

    if (srcVec != NULL) {
        register void *pa = a;
        register void *ps = srcVec;
        register f32 p0, p1, p2, p3;

        ASM {
            psq_l p3, 0x38(ps), 0, 0
            psq_l p1, 0x2f4(pa), 0, 0
            psq_l p2, 0x40(ps), 1, 0
            psq_l p0, 0x2fc(pa), 1, 0
            ps_add p3, p3, p1
            ps_add p2, p2, p0
            psq_st p3, 0x304(pa), 0, 0
            psq_st p2, 0x30c(pa), 1, 0
        }

        fn_8012CEC0(a, a, (u8 *) a + 0x304, &lbl_80166450[1]);
    }
}
