#include <dolphin/types.h>
#include <dolphin/vec.h>
#include "game/fn_800CAEE0.h"
#include "game/fn_800CA310.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x800CAEE0
 * @note Size: 0xCC
 * @note Match: 100% (fuzzy)
 *
 * Ground/ledge-probe search helper, same family as game/fn_800C98EC.c.
 * Computes `delta = *ptB - *ptA` once, then walks `candidate`'s own
 * singly-linked list (next pointer @0x40) calling `fn_800CA310(node, ptA,
 * &delta, outHit)` per node. Accepts the FIRST non-NULL result (no
 * running-best comparison), caches that result's own `@0x10/0x14/0x18/0x1c`
 * floats and `@0x4` u16 into `ctx`'s `@0x360-0x370` sub-record and returns
 * 1; falling off the end of the list with no hit returns 0.
 *
 * `outHit` is `Vec *`, not the originally-guessed `f32 *` - see game/
 * fn_800CA310.c's own header comment (now independently landed): it
 * writes a real 3-float ray/segment hit point, not a single distance,
 * into this pointer.
 */
s32 fn_800CAEE0(void *ctx, void *candidate, Vec *ptA, Vec *ptB, Vec *outHit) {
    u8 *self = (u8 *) ctx;
    void *node = candidate;
    Vec delta;

    {
        register void *a = ptB;
        register void *b = ptA;
        register void *out = &delta;
        register f32 ps_aZ, ps_aXY, ps_bZ, ps_bXY;
        ASM {
            psq_l  ps_bXY, 0x0(a), 0, 0
            psq_l  ps_aXY, 0x0(b), 0, 0
            psq_l  ps_bZ, 0x8(a), 1, 0
            psq_l  ps_aZ, 0x8(b), 1, 0
            ps_sub ps_bXY, ps_bXY, ps_aXY
            ps_sub ps_bZ, ps_bZ, ps_aZ
            psq_st ps_bXY, 0x0(out), 0, 0
            psq_st ps_bZ, 0x8(out), 1, 0
        }
    }

    while (node != NULL) {
        void *found = fn_800CA310(node, ptA, &delta, outHit);

        if (found != NULL) {
            *(f32 *) (self + 0x360) = *(f32 *) ((u8 *) found + 0x10);
            *(f32 *) (self + 0x364) = *(f32 *) ((u8 *) found + 0x14);
            *(f32 *) (self + 0x368) = *(f32 *) ((u8 *) found + 0x18);
            *(f32 *) (self + 0x36C) = *(f32 *) ((u8 *) found + 0x1C);
            *(u16 *) (self + 0x370) = *(u16 *) ((u8 *) found + 0x4);
            return 1;
        }

        node = *(void **) ((u8 *) node + 0x40);
    }

    return 0;
}
