#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/BuildAndFlushRenderSlotChildren.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/MtxRowConcat.h"
#include "game/BuildAabbCorners.h"
#include "game/SetChannelMtx.h"
#include "game/TransformPoint.h"
#include "game/fn_8012C874.h"
#include "game/MaybeFlushRenderSlotItems.h"
#include "game/MaybeFlushRenderSlotItemsStatic.h"
#include "game/AlignedMtx44.h"
#include "game/SharedConstants.h"

/* +FLT_MAX, this file's own local pooled copy (a separate address from
 * the shared kFltMax/kNegFltMax pair - out of this TU's SDA reach) used
 * to reset an AABB accumulator's min/max triple below. */
const f32 kAabbResetPlusFltMax = 3.4028235e+38f;

/* Real siblings, see game/RenderSlotItems.c's own doc comment - no shared
 * header exists yet for either (this is their first real caller). */

/**
 * @note Address: 0x8005731C
 * @note Size: 0xBD4
 * @note Match: 49.36% (fuzzy)
 *
 * Real caller of game/RenderSlotItems.c's MaybeFlushRenderSlotItems/
 * MaybeFlushRenderSlotItemsStatic (see that file's own header comment).
 * `ctx = (void *) a`'s own `+0x74` slot holds 3 child render-slot nodes at
 * `+0x90`/`+0xA0`/`+0xB0`; each node's own `+0x74` record holds 2 u16
 * indices (`+0x0`/`+0x2`) into `c`'s own 8-byte-stride array, whose `+0x8`
 * field is a pointer forwarded as the flush call's `arg3`/`arg4`.
 *
 * Builds each node's local-to-world matrix (BuildNodeLocalToWorldMtx),
 * optionally re-parents all 3 through `d` (fn_801402A8, when non-NULL),
 * then a 2nd "relative to ctx+0x90" copy of each via the same helper.
 * Builds the AABB corners of `b+0x20..+0x2C` transformed by the first
 * node's world matrix, then (per branch below) copies each node's world
 * matrix pair into `ctx+0xD0`/`+0x110` before dispatching that node's
 * flush call - `ctx+0xD0`/`+0x110` is a shared "current node transform"
 * slot the flush helpers themselves read (see their own comments),
 * restored to the first node's pair again both before and after the whole
 * 3-node walk.
 *
 * Sets up GQR6 (0x0E070E07, real prologue setup, no C-visible effect - see
 * game/RenderSlotItems.c's own identical comment) then
 * `SetChannelMtxMirrored(0, ctx+0xD0, b->0x10 & 0x10000000)`. Computes the
 * midpoint of `b`'s own 2 stored 3-float points (`+0x20..+0x28`/
 * `+0x2C..+0x34`) via the SAME real Gekko paired-single `(p1+p2)*0.5`
 * sequence as game/RenderSlotItems.c's own identical block (hand-
 * transcribed from disasm, not derived), transforms it in place via
 * `TransformPoint`, then overwrites `b`'s own `+0x20..+0x34` (6 floats)
 * with 2 shared constants (`3.4028235e+38f` x3, `-3.4028235e+38f` x3).
 *
 * Dispatches on `fn_8012C874(aabbCorners, 6, ctx+0x30)`'s 2-way result:
 * `1` calls `MaybeFlushRenderSlotItemsStatic` for each of the 3 nodes in
 * turn, `0` calls `MaybeFlushRenderSlotItems` (with the same AABB-corners
 * buffer as its own 7th argument) instead - real per-branch duplicated
 * logic (disasm-confirmed, not a refactor target), differing only in
 * which flush helper is called. `farg0` (each flush call's trailing f32)
 * is read from an incoming stack slot (`0x18(r1)`) this function's own
 * disasm never writes - a genuine uninitialized-stack read in retail,
 * kept as an uninitialized local here rather than inventing a source.
 *
 * Confirmed via full ground-truth disasm - every field offset and call
 * argument checked against build/GKREB2/asm/auto_01_80057210_text.s,
 * fixing several m2c dead-register-argument artifacts (BuildNodeLocalToWorldMtx
 * is really 2-arg, fn_8012C874 really 3-arg, TransformPoint really 3-arg).
 * NonMatching: real field/struct names beyond the confirmed offsets are
 * unconfirmed, and the large local-matrix stack frame is not expected to
 * land register/layout-exact on a first pass.
 */
void BuildAndFlushRenderSlotChildren(void *a, void *b, void *c, s32 d) {
    u8 *ctx = (u8 *) a;
    u8 *slot = *(u8 **) (ctx + 0x74);
    u8 *node1 = *(u8 **) (slot + 0x90);
    u8 *node2 = *(u8 **) (slot + 0xA0);
    u8 *node3 = *(u8 **) (slot + 0xB0);
    u8 *rec1 = *(u8 **) (node1 + 0x74);
    u8 *rec2 = *(u8 **) (node2 + 0x74);
    u8 *rec3 = *(u8 **) (node3 + 0x74);
    u8 *e1a = (u8 *) c + *(u16 *) (rec1 + 0) * 8;
    u8 *e1b = (u8 *) c + *(u16 *) (rec1 + 2) * 8;
    u8 *e2b = (u8 *) c + *(u16 *) (rec2 + 0) * 8;
    u8 *e2a = (u8 *) c + *(u16 *) (rec2 + 2) * 8;
    u8 *e3a = (u8 *) c + *(u16 *) (rec3 + 0) * 8;
    u8 *e3b = (u8 *) c + *(u16 *) (rec3 + 2) * 8;
    void *sub1a = *(void **) (e1a + 8);
    void *sub1b = *(void **) (e1b + 8);
    void *sub2b = *(void **) (e2b + 8);
    void *sub2a = *(void **) (e2a + 8);
    void *sub3a = *(void **) (e3a + 8);
    void *sub3b = *(void **) (e3b + 8);
    void *heldMtx = (void *) d;

    AlignedMtx44 mtx1;
    AlignedMtx44 mtx2;
    AlignedMtx44 mtx3;
    AlignedMtx44 local1;
    AlignedMtx44 local2;
    AlignedMtx44 local3;
    f32 aabbCorners[24] __attribute__((aligned(8)));
    f32 mid[4] __attribute__((aligned(8)));
    f32 farg0; /* real uninitialized-stack read in retail, see doc comment above */
    s32 result;

    BuildNodeLocalToWorldMtx(mtx1.m, node1);
    BuildNodeLocalToWorldMtx(mtx2.m, node2);
    BuildNodeLocalToWorldMtx(mtx3.m, node3);

    if (heldMtx != NULL) {
        fn_801402A8(mtx1.m, mtx1.m, heldMtx);
        fn_801402A8(mtx2.m, mtx2.m, heldMtx);
        fn_801402A8(mtx3.m, mtx3.m, heldMtx);
    }

    fn_801402A8(local1.m, mtx1.m, ctx + 0x90);
    fn_801402A8(local2.m, mtx2.m, ctx + 0x90);
    fn_801402A8(local3.m, mtx3.m, ctx + 0x90);

    BuildAabbCorners(aabbCorners, (f32 *) ((u8 *) b + 0x20), (f32 *) ((u8 *) b + 0x2C), mtx1.m);

    *(s32 *) (ctx + 0xD0 + 0x0) = *(s32 *) ((u8 *) mtx1.m + 0x0);
    *(s32 *) (ctx + 0xD0 + 0x4) = *(s32 *) ((u8 *) mtx1.m + 0x4);
    *(s32 *) (ctx + 0xD0 + 0x8) = *(s32 *) ((u8 *) mtx1.m + 0x8);
    *(s32 *) (ctx + 0xD0 + 0xc) = *(s32 *) ((u8 *) mtx1.m + 0xc);
    *(s32 *) (ctx + 0xD0 + 0x10) = *(s32 *) ((u8 *) mtx1.m + 0x10);
    *(s32 *) (ctx + 0xD0 + 0x14) = *(s32 *) ((u8 *) mtx1.m + 0x14);
    *(s32 *) (ctx + 0xD0 + 0x18) = *(s32 *) ((u8 *) mtx1.m + 0x18);
    *(s32 *) (ctx + 0xD0 + 0x1c) = *(s32 *) ((u8 *) mtx1.m + 0x1c);
    *(s32 *) (ctx + 0xD0 + 0x20) = *(s32 *) ((u8 *) mtx1.m + 0x20);
    *(s32 *) (ctx + 0xD0 + 0x24) = *(s32 *) ((u8 *) mtx1.m + 0x24);
    *(s32 *) (ctx + 0xD0 + 0x28) = *(s32 *) ((u8 *) mtx1.m + 0x28);
    *(s32 *) (ctx + 0xD0 + 0x2c) = *(s32 *) ((u8 *) mtx1.m + 0x2c);
    *(s32 *) (ctx + 0xD0 + 0x30) = *(s32 *) ((u8 *) mtx1.m + 0x30);
    *(s32 *) (ctx + 0xD0 + 0x34) = *(s32 *) ((u8 *) mtx1.m + 0x34);
    *(s32 *) (ctx + 0xD0 + 0x38) = *(s32 *) ((u8 *) mtx1.m + 0x38);
    *(s32 *) (ctx + 0xD0 + 0x3c) = *(s32 *) ((u8 *) mtx1.m + 0x3c);
    *(s32 *) (ctx + 0x110 + 0x0) = *(s32 *) ((u8 *) local1.m + 0x0);
    *(s32 *) (ctx + 0x110 + 0x4) = *(s32 *) ((u8 *) local1.m + 0x4);
    *(s32 *) (ctx + 0x110 + 0x8) = *(s32 *) ((u8 *) local1.m + 0x8);
    *(s32 *) (ctx + 0x110 + 0xc) = *(s32 *) ((u8 *) local1.m + 0xc);
    *(s32 *) (ctx + 0x110 + 0x10) = *(s32 *) ((u8 *) local1.m + 0x10);
    *(s32 *) (ctx + 0x110 + 0x14) = *(s32 *) ((u8 *) local1.m + 0x14);
    *(s32 *) (ctx + 0x110 + 0x18) = *(s32 *) ((u8 *) local1.m + 0x18);
    *(s32 *) (ctx + 0x110 + 0x1c) = *(s32 *) ((u8 *) local1.m + 0x1c);
    *(s32 *) (ctx + 0x110 + 0x20) = *(s32 *) ((u8 *) local1.m + 0x20);
    *(s32 *) (ctx + 0x110 + 0x24) = *(s32 *) ((u8 *) local1.m + 0x24);
    *(s32 *) (ctx + 0x110 + 0x28) = *(s32 *) ((u8 *) local1.m + 0x28);
    *(s32 *) (ctx + 0x110 + 0x2c) = *(s32 *) ((u8 *) local1.m + 0x2c);
    *(s32 *) (ctx + 0x110 + 0x30) = *(s32 *) ((u8 *) local1.m + 0x30);
    *(s32 *) (ctx + 0x110 + 0x34) = *(s32 *) ((u8 *) local1.m + 0x34);
    *(s32 *) (ctx + 0x110 + 0x38) = *(s32 *) ((u8 *) local1.m + 0x38);
    *(s32 *) (ctx + 0x110 + 0x3c) = *(s32 *) ((u8 *) local1.m + 0x3c);

    {
        register s32 gqr6 = 0x0E070E07;
        asm {
            mtspr GQR6, gqr6
        }
    }

    SetChannelMtxMirrored(0, (f32 (*)[4]) (ctx + 0xD0), *(s32 *) ((u8 *) b + 0x10) & 0x10000000);

    /* Real Gekko paired-single midpoint: mid = (p1+p2)*0.5 for b's own 2
     * stored 3-float points, hand-transcribed directly from disasm (same
     * shape as game/RenderSlotItems.c's own identical block). */
    {
        register f32 ps0, ps1, ps2, ps3;
        register f32 *pHalf = &kHalf;
        register u8 *p = (u8 *) b + 0x20;
        register f32 *out = mid;
        asm {
            psq_l ps3, 0(p), 0, 0
            psq_l ps1, 0xC(p), 0, 0
            psq_l ps2, 8(p), 1, 0
            psq_l ps0, 0x14(p), 1, 0
            ps_add ps3, ps3, ps1
            lfs ps1, 0(pHalf)
            ps_add ps2, ps2, ps0
            ps_mul ps3, ps3, ps1
            ps_mul ps2, ps2, ps1
            psq_st ps3, 0(out), 0, 0
            psq_st ps2, 8(out), 1, 0
        }
    }
    TransformPoint(mid, mid, ctx + 0x110);

    *(f32 *) ((u8 *) b + 0x20) = kAabbResetPlusFltMax;
    *(f32 *) ((u8 *) b + 0x24) = kAabbResetPlusFltMax;
    *(f32 *) ((u8 *) b + 0x28) = kAabbResetPlusFltMax;
    *(f32 *) ((u8 *) b + 0x2C) = -kAabbResetPlusFltMax;
    *(f32 *) ((u8 *) b + 0x30) = -kAabbResetPlusFltMax;
    *(f32 *) ((u8 *) b + 0x34) = -kAabbResetPlusFltMax;

    result = fn_8012C874(aabbCorners, 6, (Plane *) (ctx + 0x30));

    if (result == 1) {
        MaybeFlushRenderSlotItemsStatic(ctx, b, node1, sub1a, sub1b, rec1, farg0);

        *(s32 *) (ctx + 0xD0 + 0x0) = *(s32 *) ((u8 *) mtx2.m + 0x0);
        *(s32 *) (ctx + 0xD0 + 0x4) = *(s32 *) ((u8 *) mtx2.m + 0x4);
        *(s32 *) (ctx + 0xD0 + 0x8) = *(s32 *) ((u8 *) mtx2.m + 0x8);
        *(s32 *) (ctx + 0xD0 + 0xc) = *(s32 *) ((u8 *) mtx2.m + 0xc);
        *(s32 *) (ctx + 0xD0 + 0x10) = *(s32 *) ((u8 *) mtx2.m + 0x10);
        *(s32 *) (ctx + 0xD0 + 0x14) = *(s32 *) ((u8 *) mtx2.m + 0x14);
        *(s32 *) (ctx + 0xD0 + 0x18) = *(s32 *) ((u8 *) mtx2.m + 0x18);
        *(s32 *) (ctx + 0xD0 + 0x1c) = *(s32 *) ((u8 *) mtx2.m + 0x1c);
        *(s32 *) (ctx + 0xD0 + 0x20) = *(s32 *) ((u8 *) mtx2.m + 0x20);
        *(s32 *) (ctx + 0xD0 + 0x24) = *(s32 *) ((u8 *) mtx2.m + 0x24);
        *(s32 *) (ctx + 0xD0 + 0x28) = *(s32 *) ((u8 *) mtx2.m + 0x28);
        *(s32 *) (ctx + 0xD0 + 0x2c) = *(s32 *) ((u8 *) mtx2.m + 0x2c);
        *(s32 *) (ctx + 0xD0 + 0x30) = *(s32 *) ((u8 *) mtx2.m + 0x30);
        *(s32 *) (ctx + 0xD0 + 0x34) = *(s32 *) ((u8 *) mtx2.m + 0x34);
        *(s32 *) (ctx + 0xD0 + 0x38) = *(s32 *) ((u8 *) mtx2.m + 0x38);
        *(s32 *) (ctx + 0xD0 + 0x3c) = *(s32 *) ((u8 *) mtx2.m + 0x3c);
        *(s32 *) (ctx + 0x110 + 0x0) = *(s32 *) ((u8 *) local2.m + 0x0);
        *(s32 *) (ctx + 0x110 + 0x4) = *(s32 *) ((u8 *) local2.m + 0x4);
        *(s32 *) (ctx + 0x110 + 0x8) = *(s32 *) ((u8 *) local2.m + 0x8);
        *(s32 *) (ctx + 0x110 + 0xc) = *(s32 *) ((u8 *) local2.m + 0xc);
        *(s32 *) (ctx + 0x110 + 0x10) = *(s32 *) ((u8 *) local2.m + 0x10);
        *(s32 *) (ctx + 0x110 + 0x14) = *(s32 *) ((u8 *) local2.m + 0x14);
        *(s32 *) (ctx + 0x110 + 0x18) = *(s32 *) ((u8 *) local2.m + 0x18);
        *(s32 *) (ctx + 0x110 + 0x1c) = *(s32 *) ((u8 *) local2.m + 0x1c);
        *(s32 *) (ctx + 0x110 + 0x20) = *(s32 *) ((u8 *) local2.m + 0x20);
        *(s32 *) (ctx + 0x110 + 0x24) = *(s32 *) ((u8 *) local2.m + 0x24);
        *(s32 *) (ctx + 0x110 + 0x28) = *(s32 *) ((u8 *) local2.m + 0x28);
        *(s32 *) (ctx + 0x110 + 0x2c) = *(s32 *) ((u8 *) local2.m + 0x2c);
        *(s32 *) (ctx + 0x110 + 0x30) = *(s32 *) ((u8 *) local2.m + 0x30);
        *(s32 *) (ctx + 0x110 + 0x34) = *(s32 *) ((u8 *) local2.m + 0x34);
        *(s32 *) (ctx + 0x110 + 0x38) = *(s32 *) ((u8 *) local2.m + 0x38);
        *(s32 *) (ctx + 0x110 + 0x3c) = *(s32 *) ((u8 *) local2.m + 0x3c);
        MaybeFlushRenderSlotItemsStatic(ctx, b, node2, sub2b, sub2a, rec2, farg0);

        *(s32 *) (ctx + 0xD0 + 0x0) = *(s32 *) ((u8 *) mtx3.m + 0x0);
        *(s32 *) (ctx + 0xD0 + 0x4) = *(s32 *) ((u8 *) mtx3.m + 0x4);
        *(s32 *) (ctx + 0xD0 + 0x8) = *(s32 *) ((u8 *) mtx3.m + 0x8);
        *(s32 *) (ctx + 0xD0 + 0xc) = *(s32 *) ((u8 *) mtx3.m + 0xc);
        *(s32 *) (ctx + 0xD0 + 0x10) = *(s32 *) ((u8 *) mtx3.m + 0x10);
        *(s32 *) (ctx + 0xD0 + 0x14) = *(s32 *) ((u8 *) mtx3.m + 0x14);
        *(s32 *) (ctx + 0xD0 + 0x18) = *(s32 *) ((u8 *) mtx3.m + 0x18);
        *(s32 *) (ctx + 0xD0 + 0x1c) = *(s32 *) ((u8 *) mtx3.m + 0x1c);
        *(s32 *) (ctx + 0xD0 + 0x20) = *(s32 *) ((u8 *) mtx3.m + 0x20);
        *(s32 *) (ctx + 0xD0 + 0x24) = *(s32 *) ((u8 *) mtx3.m + 0x24);
        *(s32 *) (ctx + 0xD0 + 0x28) = *(s32 *) ((u8 *) mtx3.m + 0x28);
        *(s32 *) (ctx + 0xD0 + 0x2c) = *(s32 *) ((u8 *) mtx3.m + 0x2c);
        *(s32 *) (ctx + 0xD0 + 0x30) = *(s32 *) ((u8 *) mtx3.m + 0x30);
        *(s32 *) (ctx + 0xD0 + 0x34) = *(s32 *) ((u8 *) mtx3.m + 0x34);
        *(s32 *) (ctx + 0xD0 + 0x38) = *(s32 *) ((u8 *) mtx3.m + 0x38);
        *(s32 *) (ctx + 0xD0 + 0x3c) = *(s32 *) ((u8 *) mtx3.m + 0x3c);
        *(s32 *) (ctx + 0x110 + 0x0) = *(s32 *) ((u8 *) local3.m + 0x0);
        *(s32 *) (ctx + 0x110 + 0x4) = *(s32 *) ((u8 *) local3.m + 0x4);
        *(s32 *) (ctx + 0x110 + 0x8) = *(s32 *) ((u8 *) local3.m + 0x8);
        *(s32 *) (ctx + 0x110 + 0xc) = *(s32 *) ((u8 *) local3.m + 0xc);
        *(s32 *) (ctx + 0x110 + 0x10) = *(s32 *) ((u8 *) local3.m + 0x10);
        *(s32 *) (ctx + 0x110 + 0x14) = *(s32 *) ((u8 *) local3.m + 0x14);
        *(s32 *) (ctx + 0x110 + 0x18) = *(s32 *) ((u8 *) local3.m + 0x18);
        *(s32 *) (ctx + 0x110 + 0x1c) = *(s32 *) ((u8 *) local3.m + 0x1c);
        *(s32 *) (ctx + 0x110 + 0x20) = *(s32 *) ((u8 *) local3.m + 0x20);
        *(s32 *) (ctx + 0x110 + 0x24) = *(s32 *) ((u8 *) local3.m + 0x24);
        *(s32 *) (ctx + 0x110 + 0x28) = *(s32 *) ((u8 *) local3.m + 0x28);
        *(s32 *) (ctx + 0x110 + 0x2c) = *(s32 *) ((u8 *) local3.m + 0x2c);
        *(s32 *) (ctx + 0x110 + 0x30) = *(s32 *) ((u8 *) local3.m + 0x30);
        *(s32 *) (ctx + 0x110 + 0x34) = *(s32 *) ((u8 *) local3.m + 0x34);
        *(s32 *) (ctx + 0x110 + 0x38) = *(s32 *) ((u8 *) local3.m + 0x38);
        *(s32 *) (ctx + 0x110 + 0x3c) = *(s32 *) ((u8 *) local3.m + 0x3c);
        MaybeFlushRenderSlotItemsStatic(ctx, b, node3, sub3a, sub3b, rec3, farg0);

        *(s32 *) (ctx + 0xD0 + 0x0) = *(s32 *) ((u8 *) mtx1.m + 0x0);
        *(s32 *) (ctx + 0xD0 + 0x4) = *(s32 *) ((u8 *) mtx1.m + 0x4);
        *(s32 *) (ctx + 0xD0 + 0x8) = *(s32 *) ((u8 *) mtx1.m + 0x8);
        *(s32 *) (ctx + 0xD0 + 0xc) = *(s32 *) ((u8 *) mtx1.m + 0xc);
        *(s32 *) (ctx + 0xD0 + 0x10) = *(s32 *) ((u8 *) mtx1.m + 0x10);
        *(s32 *) (ctx + 0xD0 + 0x14) = *(s32 *) ((u8 *) mtx1.m + 0x14);
        *(s32 *) (ctx + 0xD0 + 0x18) = *(s32 *) ((u8 *) mtx1.m + 0x18);
        *(s32 *) (ctx + 0xD0 + 0x1c) = *(s32 *) ((u8 *) mtx1.m + 0x1c);
        *(s32 *) (ctx + 0xD0 + 0x20) = *(s32 *) ((u8 *) mtx1.m + 0x20);
        *(s32 *) (ctx + 0xD0 + 0x24) = *(s32 *) ((u8 *) mtx1.m + 0x24);
        *(s32 *) (ctx + 0xD0 + 0x28) = *(s32 *) ((u8 *) mtx1.m + 0x28);
        *(s32 *) (ctx + 0xD0 + 0x2c) = *(s32 *) ((u8 *) mtx1.m + 0x2c);
        *(s32 *) (ctx + 0xD0 + 0x30) = *(s32 *) ((u8 *) mtx1.m + 0x30);
        *(s32 *) (ctx + 0xD0 + 0x34) = *(s32 *) ((u8 *) mtx1.m + 0x34);
        *(s32 *) (ctx + 0xD0 + 0x38) = *(s32 *) ((u8 *) mtx1.m + 0x38);
        *(s32 *) (ctx + 0xD0 + 0x3c) = *(s32 *) ((u8 *) mtx1.m + 0x3c);
        *(s32 *) (ctx + 0x110 + 0x0) = *(s32 *) ((u8 *) local1.m + 0x0);
        *(s32 *) (ctx + 0x110 + 0x4) = *(s32 *) ((u8 *) local1.m + 0x4);
        *(s32 *) (ctx + 0x110 + 0x8) = *(s32 *) ((u8 *) local1.m + 0x8);
        *(s32 *) (ctx + 0x110 + 0xc) = *(s32 *) ((u8 *) local1.m + 0xc);
        *(s32 *) (ctx + 0x110 + 0x10) = *(s32 *) ((u8 *) local1.m + 0x10);
        *(s32 *) (ctx + 0x110 + 0x14) = *(s32 *) ((u8 *) local1.m + 0x14);
        *(s32 *) (ctx + 0x110 + 0x18) = *(s32 *) ((u8 *) local1.m + 0x18);
        *(s32 *) (ctx + 0x110 + 0x1c) = *(s32 *) ((u8 *) local1.m + 0x1c);
        *(s32 *) (ctx + 0x110 + 0x20) = *(s32 *) ((u8 *) local1.m + 0x20);
        *(s32 *) (ctx + 0x110 + 0x24) = *(s32 *) ((u8 *) local1.m + 0x24);
        *(s32 *) (ctx + 0x110 + 0x28) = *(s32 *) ((u8 *) local1.m + 0x28);
        *(s32 *) (ctx + 0x110 + 0x2c) = *(s32 *) ((u8 *) local1.m + 0x2c);
        *(s32 *) (ctx + 0x110 + 0x30) = *(s32 *) ((u8 *) local1.m + 0x30);
        *(s32 *) (ctx + 0x110 + 0x34) = *(s32 *) ((u8 *) local1.m + 0x34);
        *(s32 *) (ctx + 0x110 + 0x38) = *(s32 *) ((u8 *) local1.m + 0x38);
        *(s32 *) (ctx + 0x110 + 0x3c) = *(s32 *) ((u8 *) local1.m + 0x3c);
    } else {
        MaybeFlushRenderSlotItems(ctx, b, node1, sub1a, sub1b, rec1, aabbCorners, farg0);

        *(s32 *) (ctx + 0xD0 + 0x0) = *(s32 *) ((u8 *) mtx2.m + 0x0);
        *(s32 *) (ctx + 0xD0 + 0x4) = *(s32 *) ((u8 *) mtx2.m + 0x4);
        *(s32 *) (ctx + 0xD0 + 0x8) = *(s32 *) ((u8 *) mtx2.m + 0x8);
        *(s32 *) (ctx + 0xD0 + 0xc) = *(s32 *) ((u8 *) mtx2.m + 0xc);
        *(s32 *) (ctx + 0xD0 + 0x10) = *(s32 *) ((u8 *) mtx2.m + 0x10);
        *(s32 *) (ctx + 0xD0 + 0x14) = *(s32 *) ((u8 *) mtx2.m + 0x14);
        *(s32 *) (ctx + 0xD0 + 0x18) = *(s32 *) ((u8 *) mtx2.m + 0x18);
        *(s32 *) (ctx + 0xD0 + 0x1c) = *(s32 *) ((u8 *) mtx2.m + 0x1c);
        *(s32 *) (ctx + 0xD0 + 0x20) = *(s32 *) ((u8 *) mtx2.m + 0x20);
        *(s32 *) (ctx + 0xD0 + 0x24) = *(s32 *) ((u8 *) mtx2.m + 0x24);
        *(s32 *) (ctx + 0xD0 + 0x28) = *(s32 *) ((u8 *) mtx2.m + 0x28);
        *(s32 *) (ctx + 0xD0 + 0x2c) = *(s32 *) ((u8 *) mtx2.m + 0x2c);
        *(s32 *) (ctx + 0xD0 + 0x30) = *(s32 *) ((u8 *) mtx2.m + 0x30);
        *(s32 *) (ctx + 0xD0 + 0x34) = *(s32 *) ((u8 *) mtx2.m + 0x34);
        *(s32 *) (ctx + 0xD0 + 0x38) = *(s32 *) ((u8 *) mtx2.m + 0x38);
        *(s32 *) (ctx + 0xD0 + 0x3c) = *(s32 *) ((u8 *) mtx2.m + 0x3c);
        *(s32 *) (ctx + 0x110 + 0x0) = *(s32 *) ((u8 *) local2.m + 0x0);
        *(s32 *) (ctx + 0x110 + 0x4) = *(s32 *) ((u8 *) local2.m + 0x4);
        *(s32 *) (ctx + 0x110 + 0x8) = *(s32 *) ((u8 *) local2.m + 0x8);
        *(s32 *) (ctx + 0x110 + 0xc) = *(s32 *) ((u8 *) local2.m + 0xc);
        *(s32 *) (ctx + 0x110 + 0x10) = *(s32 *) ((u8 *) local2.m + 0x10);
        *(s32 *) (ctx + 0x110 + 0x14) = *(s32 *) ((u8 *) local2.m + 0x14);
        *(s32 *) (ctx + 0x110 + 0x18) = *(s32 *) ((u8 *) local2.m + 0x18);
        *(s32 *) (ctx + 0x110 + 0x1c) = *(s32 *) ((u8 *) local2.m + 0x1c);
        *(s32 *) (ctx + 0x110 + 0x20) = *(s32 *) ((u8 *) local2.m + 0x20);
        *(s32 *) (ctx + 0x110 + 0x24) = *(s32 *) ((u8 *) local2.m + 0x24);
        *(s32 *) (ctx + 0x110 + 0x28) = *(s32 *) ((u8 *) local2.m + 0x28);
        *(s32 *) (ctx + 0x110 + 0x2c) = *(s32 *) ((u8 *) local2.m + 0x2c);
        *(s32 *) (ctx + 0x110 + 0x30) = *(s32 *) ((u8 *) local2.m + 0x30);
        *(s32 *) (ctx + 0x110 + 0x34) = *(s32 *) ((u8 *) local2.m + 0x34);
        *(s32 *) (ctx + 0x110 + 0x38) = *(s32 *) ((u8 *) local2.m + 0x38);
        *(s32 *) (ctx + 0x110 + 0x3c) = *(s32 *) ((u8 *) local2.m + 0x3c);
        MaybeFlushRenderSlotItems(ctx, b, node2, sub2b, sub2a, rec2, aabbCorners, farg0);

        *(s32 *) (ctx + 0xD0 + 0x0) = *(s32 *) ((u8 *) mtx3.m + 0x0);
        *(s32 *) (ctx + 0xD0 + 0x4) = *(s32 *) ((u8 *) mtx3.m + 0x4);
        *(s32 *) (ctx + 0xD0 + 0x8) = *(s32 *) ((u8 *) mtx3.m + 0x8);
        *(s32 *) (ctx + 0xD0 + 0xc) = *(s32 *) ((u8 *) mtx3.m + 0xc);
        *(s32 *) (ctx + 0xD0 + 0x10) = *(s32 *) ((u8 *) mtx3.m + 0x10);
        *(s32 *) (ctx + 0xD0 + 0x14) = *(s32 *) ((u8 *) mtx3.m + 0x14);
        *(s32 *) (ctx + 0xD0 + 0x18) = *(s32 *) ((u8 *) mtx3.m + 0x18);
        *(s32 *) (ctx + 0xD0 + 0x1c) = *(s32 *) ((u8 *) mtx3.m + 0x1c);
        *(s32 *) (ctx + 0xD0 + 0x20) = *(s32 *) ((u8 *) mtx3.m + 0x20);
        *(s32 *) (ctx + 0xD0 + 0x24) = *(s32 *) ((u8 *) mtx3.m + 0x24);
        *(s32 *) (ctx + 0xD0 + 0x28) = *(s32 *) ((u8 *) mtx3.m + 0x28);
        *(s32 *) (ctx + 0xD0 + 0x2c) = *(s32 *) ((u8 *) mtx3.m + 0x2c);
        *(s32 *) (ctx + 0xD0 + 0x30) = *(s32 *) ((u8 *) mtx3.m + 0x30);
        *(s32 *) (ctx + 0xD0 + 0x34) = *(s32 *) ((u8 *) mtx3.m + 0x34);
        *(s32 *) (ctx + 0xD0 + 0x38) = *(s32 *) ((u8 *) mtx3.m + 0x38);
        *(s32 *) (ctx + 0xD0 + 0x3c) = *(s32 *) ((u8 *) mtx3.m + 0x3c);
        *(s32 *) (ctx + 0x110 + 0x0) = *(s32 *) ((u8 *) local3.m + 0x0);
        *(s32 *) (ctx + 0x110 + 0x4) = *(s32 *) ((u8 *) local3.m + 0x4);
        *(s32 *) (ctx + 0x110 + 0x8) = *(s32 *) ((u8 *) local3.m + 0x8);
        *(s32 *) (ctx + 0x110 + 0xc) = *(s32 *) ((u8 *) local3.m + 0xc);
        *(s32 *) (ctx + 0x110 + 0x10) = *(s32 *) ((u8 *) local3.m + 0x10);
        *(s32 *) (ctx + 0x110 + 0x14) = *(s32 *) ((u8 *) local3.m + 0x14);
        *(s32 *) (ctx + 0x110 + 0x18) = *(s32 *) ((u8 *) local3.m + 0x18);
        *(s32 *) (ctx + 0x110 + 0x1c) = *(s32 *) ((u8 *) local3.m + 0x1c);
        *(s32 *) (ctx + 0x110 + 0x20) = *(s32 *) ((u8 *) local3.m + 0x20);
        *(s32 *) (ctx + 0x110 + 0x24) = *(s32 *) ((u8 *) local3.m + 0x24);
        *(s32 *) (ctx + 0x110 + 0x28) = *(s32 *) ((u8 *) local3.m + 0x28);
        *(s32 *) (ctx + 0x110 + 0x2c) = *(s32 *) ((u8 *) local3.m + 0x2c);
        *(s32 *) (ctx + 0x110 + 0x30) = *(s32 *) ((u8 *) local3.m + 0x30);
        *(s32 *) (ctx + 0x110 + 0x34) = *(s32 *) ((u8 *) local3.m + 0x34);
        *(s32 *) (ctx + 0x110 + 0x38) = *(s32 *) ((u8 *) local3.m + 0x38);
        *(s32 *) (ctx + 0x110 + 0x3c) = *(s32 *) ((u8 *) local3.m + 0x3c);
        MaybeFlushRenderSlotItems(ctx, b, node3, sub3a, sub3b, rec3, aabbCorners, farg0);

        *(s32 *) (ctx + 0xD0 + 0x0) = *(s32 *) ((u8 *) mtx1.m + 0x0);
        *(s32 *) (ctx + 0xD0 + 0x4) = *(s32 *) ((u8 *) mtx1.m + 0x4);
        *(s32 *) (ctx + 0xD0 + 0x8) = *(s32 *) ((u8 *) mtx1.m + 0x8);
        *(s32 *) (ctx + 0xD0 + 0xc) = *(s32 *) ((u8 *) mtx1.m + 0xc);
        *(s32 *) (ctx + 0xD0 + 0x10) = *(s32 *) ((u8 *) mtx1.m + 0x10);
        *(s32 *) (ctx + 0xD0 + 0x14) = *(s32 *) ((u8 *) mtx1.m + 0x14);
        *(s32 *) (ctx + 0xD0 + 0x18) = *(s32 *) ((u8 *) mtx1.m + 0x18);
        *(s32 *) (ctx + 0xD0 + 0x1c) = *(s32 *) ((u8 *) mtx1.m + 0x1c);
        *(s32 *) (ctx + 0xD0 + 0x20) = *(s32 *) ((u8 *) mtx1.m + 0x20);
        *(s32 *) (ctx + 0xD0 + 0x24) = *(s32 *) ((u8 *) mtx1.m + 0x24);
        *(s32 *) (ctx + 0xD0 + 0x28) = *(s32 *) ((u8 *) mtx1.m + 0x28);
        *(s32 *) (ctx + 0xD0 + 0x2c) = *(s32 *) ((u8 *) mtx1.m + 0x2c);
        *(s32 *) (ctx + 0xD0 + 0x30) = *(s32 *) ((u8 *) mtx1.m + 0x30);
        *(s32 *) (ctx + 0xD0 + 0x34) = *(s32 *) ((u8 *) mtx1.m + 0x34);
        *(s32 *) (ctx + 0xD0 + 0x38) = *(s32 *) ((u8 *) mtx1.m + 0x38);
        *(s32 *) (ctx + 0xD0 + 0x3c) = *(s32 *) ((u8 *) mtx1.m + 0x3c);
        *(s32 *) (ctx + 0x110 + 0x0) = *(s32 *) ((u8 *) local1.m + 0x0);
        *(s32 *) (ctx + 0x110 + 0x4) = *(s32 *) ((u8 *) local1.m + 0x4);
        *(s32 *) (ctx + 0x110 + 0x8) = *(s32 *) ((u8 *) local1.m + 0x8);
        *(s32 *) (ctx + 0x110 + 0xc) = *(s32 *) ((u8 *) local1.m + 0xc);
        *(s32 *) (ctx + 0x110 + 0x10) = *(s32 *) ((u8 *) local1.m + 0x10);
        *(s32 *) (ctx + 0x110 + 0x14) = *(s32 *) ((u8 *) local1.m + 0x14);
        *(s32 *) (ctx + 0x110 + 0x18) = *(s32 *) ((u8 *) local1.m + 0x18);
        *(s32 *) (ctx + 0x110 + 0x1c) = *(s32 *) ((u8 *) local1.m + 0x1c);
        *(s32 *) (ctx + 0x110 + 0x20) = *(s32 *) ((u8 *) local1.m + 0x20);
        *(s32 *) (ctx + 0x110 + 0x24) = *(s32 *) ((u8 *) local1.m + 0x24);
        *(s32 *) (ctx + 0x110 + 0x28) = *(s32 *) ((u8 *) local1.m + 0x28);
        *(s32 *) (ctx + 0x110 + 0x2c) = *(s32 *) ((u8 *) local1.m + 0x2c);
        *(s32 *) (ctx + 0x110 + 0x30) = *(s32 *) ((u8 *) local1.m + 0x30);
        *(s32 *) (ctx + 0x110 + 0x34) = *(s32 *) ((u8 *) local1.m + 0x34);
        *(s32 *) (ctx + 0x110 + 0x38) = *(s32 *) ((u8 *) local1.m + 0x38);
        *(s32 *) (ctx + 0x110 + 0x3c) = *(s32 *) ((u8 *) local1.m + 0x3c);
    }
}
