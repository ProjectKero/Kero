#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/BuildAabbCorners.h"
#include "game/SetChannelMtx.h"
#include "game/TransformPoint.h"
#include "game/fn_8002F2F0.h"
#include "game/fn_800AA834.h"
#include "game/fn_8012C874.h"
#include "game/DepthSortedDrawList.h"

/* Nop_800AA830's real signature is void(void) (game/Nop_800AA830.c) -
 * this file's own call forwards 3 dead args, the same historical
 * mismatch pattern documented on several sibling files; kept local
 * rather than switching to the shared header. */
#include "game/Nop_800AA830.h"
#include "game/SharedConstants.h"

 /* was fn_801404E0, now landed - see game/TransformPoint.c */


/**
 * @note Address: 0x80057EF0
 * @note Size: 0x228
 * @note Match: 88.14% (fuzzy)
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_80057210_text.s).
 * Called from BuildAndFlushRenderSlotChildren (an unported ~0xBD4-byte sibling handling the
 * SAME "render slot" family as game/RenderSlotLink.c/RenderSlotMotion.c -
 * ctx+0x74 pattern) for one of 3 branches selected there. Sets the slot's
 * position matrix (`SetChannelMtxMirrored(0, ctx+0xD0, mirrored)`, real
 * 3-arg call - m2c infers a bogus 4th arg from the preceding `mtspr GQR6`
 * setup instruction it can't decode, ignored here as a known artifact),
 * then walks a `count`-length array of records starting at `arg3+0x20`
 * (count read fresh each iteration from `arg3+0xE`, stride is each
 * record's own +0x20 field) alongside a parallel array at `arg4+0x20`.
 * Per record (unless `count==1`, which skips the reposition call and
 * just marks it "not culled"): repositions via `BuildAabbCorners`/
 * `fn_8012C874`, and if not culled (`!= -1`), calls `fn_8002F2F0` to get
 * a texture/draw handle, then dispatches on the record's own flag word
 * (`+0xC`): bit 2 -> computes the midpoint of the record's 2 stored
 * 3-float points (`+0x0..+0x8` and `+0x10..+0x18`, confirmed via the
 * `psq_l`/`ps_add`/`ps_mul`/`kHalf`(=0.5) sequence - a genuine
 * `(p1+p2)*0.5` average, hand-transcribed as asm to match retail's
 * paired-single instructions exactly) then a direction vector from that midpoint to
 * `ctx+0x110` via `TransformPoint` (3-arg, same fix as `SetChannelMtxMirrored`
 * above) before calling `AddDepthSortedDraw`; bit 3 -> `Nop_800AA830`; else ->
 * `fn_800AA834`. Every processed record's own min/max corners (fields
 * +0x0/+0x4/+0x8 vs +0x10/+0x14/+0x18) are folded into a running
 * axis-aligned bounding box at `arg1+0x20..+0x34`. Real logic/call-order/
 * field-offsets 100% confirmed via m2c + direct disasm; the paired-single
 * midpoint math matches byte-identically once hand-transcribed as asm
 * (was m2c's undecoded ps_add/ps_mul). This file needed its own
 * `-use_lmw_stmw on` (see its `configure.py` Object() line) to get
 * retail's inline `stmw`/`lmw` prologue/epilogue instead of a
 * `bl _savegpr_17`/`_restgpr_17` runtime-helper call, and `flags` must be
 * read AFTER the `fn_8002F2F0` call (not before) to match retail's real
 * evaluation order - reading it first forces it into a callee-saved
 * register to survive the call, where retail's disasm shows the `lhz`
 * coming after the `bl`, letting it live in a caller-saved one instead.
 * Remaining gap: `ctx+0xD0` (used once before the loop and again inside
 * it) and `ctx+0x110` (used once inside the loop) each get CSE'd/
 * loop-invariant-hoisted into their own persistent register by our
 * compile, while retail recomputes the same `addi` fresh at every use
 * site instead (confirmed via disasm - two separate `addi rX,r22,0xd0`
 * at the two use sites, not one cached value) - a real, but not
 * source-controllable, MWCC -O4 CSE/LICM difference; not chased further.
 * `arg6` (still typed `s32` below, an unconfirmed placeholder guess -
 * not retyped since it's register-width-only and retyping risks
 * perturbing this file's own remaining gap) is really a pointer to a
 * 0x60-byte scratch buffer: `BuildAabbCorners` (game/BuildAabbCorners.c,
 * formerly fn_8012C780, graduated from sweep - confirmed via disasm
 * register tracing) writes the current item's 8 AABB corners into it and
 * forwards `ctx+0xD0` on as a 4th argument, almost certainly the same
 * matrix `SetChannelMtxMirrored` just filled `ctx+0xD0` with above -
 * confirming that field's reuse noted above is deliberate, not a
 * CSE-only artifact.
 */
void MaybeFlushRenderSlotItems(void *ctx, void *bbox, void *arg2, void *arg3, void *arg4, void *record, s32 arg6, f32 farg0) {
    f32 posScale = *(f32 *) ((u8 *) record + 4);
    u8 *item = (u8 *) arg3 + 0x20;
    s32 arg28 = *(s32 *) ((u8 *) record + 0xC);
    u8 *item2 = (u8 *) arg4 + 0x20;
    s32 strideMul = *(s32 *) ((u8 *) record + 0x10);
    s32 i;

    /* Real prologue sets GQR6 to 0x0E070E07 - a quantized-load/store
     * format retail configures up front even though the psq_l/psq_st
     * pairs used inside this function's own body address qr0 directly
     * (likely shared prep with an inlined/adjacent caller convention).
     * Kept for fidelity, no C-visible effect. */
    {
        register s32 gqr6 = 0x0E070E07;
        asm {
            mtspr GQR6, gqr6
        }
    }

    SetChannelMtxMirrored(0, (f32 (*)[4]) ((u8 *) ctx + 0xD0), *(s32 *) ((u8 *) arg2 + 0x10) & 0x10000000);

    for (i = 0; i < *(u16 *) ((u8 *) arg3 + 0xE); i++) {
        s32 handle;

        if (*(u16 *) ((u8 *) arg3 + 0xE) == 1) {
            handle = 0;
        } else {
            BuildAabbCorners((void *) arg6, (f32 *) item, (f32 *) (item + 0x10), (u8 *) ctx + 0xD0);
            handle = fn_8012C874(arg6, 6, (u8 *) ctx + 0x30);
        }

        if (handle != -1) {
            s32 drawHandle = fn_8002F2F0(arg28, item, item2, posScale);
            u16 flags = *(u16 *) (item + 0xC);

            if (flags & 4) {
                f32 mid[3];

                /* Real Gekko paired-single midpoint: mid = (p1+p2)*0.5 for
                 * the record's 2 stored 3-float points, computed via 2
                 * ps_add+ps_mul pairs (m2c can't decode ps_* math, see
                 * kero_ps_math_asm_blocks memory) - hand-transcribed
                 * directly from disasm, not derived. */
                {
                    register f32 ps0, ps1, ps2, ps3;
                    register f32 *pHalf = &kHalf;
                    register u8 *p = item;
                    register f32 *out = mid;
                    asm {
                        psq_l ps3, 0(p), 0, 0
                        psq_l ps1, 0x10(p), 0, 0
                        psq_l ps2, 8(p), 1, 0
                        psq_l ps0, 0x18(p), 1, 0
                        ps_add ps3, ps3, ps1
                        lfs ps1, 0(pHalf)
                        ps_add ps2, ps2, ps0
                        ps_mul ps3, ps3, ps1
                        ps_mul ps2, ps2, ps1
                        psq_st ps3, 0(out), 0, 0
                        psq_st ps2, 8(out), 1, 0
                    }
                }
                TransformPoint(mid, mid, (u8 *) ctx + 0x110);
                AddDepthSortedDraw(*(DepthSortedDrawList **) ((u8 *) ctx + 0x154), arg2, item, drawHandle, farg0);
            } else if (flags & 8) {
                Nop_800AA830(arg2, item, drawHandle);
            } else {
                fn_800AA834(arg2, item, drawHandle);
            }

            if (*(f32 *) ((u8 *) bbox + 0x20) > *(f32 *) (item + 0x0)) {
                *(f32 *) ((u8 *) bbox + 0x20) = *(f32 *) (item + 0x0);
            }
            if (*(f32 *) ((u8 *) bbox + 0x24) > *(f32 *) (item + 0x4)) {
                *(f32 *) ((u8 *) bbox + 0x24) = *(f32 *) (item + 0x4);
            }
            if (*(f32 *) ((u8 *) bbox + 0x28) > *(f32 *) (item + 0x8)) {
                *(f32 *) ((u8 *) bbox + 0x28) = *(f32 *) (item + 0x8);
            }
            if (*(f32 *) ((u8 *) bbox + 0x2C) < *(f32 *) (item + 0x10)) {
                *(f32 *) ((u8 *) bbox + 0x2C) = *(f32 *) (item + 0x10);
            }
            if (*(f32 *) ((u8 *) bbox + 0x30) < *(f32 *) (item + 0x14)) {
                *(f32 *) ((u8 *) bbox + 0x30) = *(f32 *) (item + 0x14);
            }
            if (*(f32 *) ((u8 *) bbox + 0x34) < *(f32 *) (item + 0x18)) {
                *(f32 *) ((u8 *) bbox + 0x34) = *(f32 *) (item + 0x18);
            }
        }

        arg28 += strideMul * *(u16 *) (item + 0x1C);
        item += *(s32 *) (item + 0x20);
        item2 += *(s32 *) (item2 + 0x20);
    }
}

/**
 * @note Address: 0x80058118
 * @note Size: 0x1E8
 * @note Match: 87.90% (fuzzy)
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_80058118_text.s).
 * `MaybeFlushRenderSlotItems`'s near-twin, called from the SAME
 * BuildAndFlushRenderSlotChildren dispatcher for its other branch: identical item-array walk,
 * bounding-box fold, and per-item flag-word draw dispatch, but WITHOUT
 * the `count==1`/`BuildAabbCorners`+`fn_8012C874` reposition step - every item
 * is drawn using its already-current position outright. Confirms
 * `BuildAabbCorners`/`fn_8012C874` really are a "recompute this item's screen
 * position" step specific to the OTHER branch's use case, not a
 * universal per-item requirement. The ps_ midpoint math section matches
 * byte-identically again (same asm block reused verbatim). Same 2 fixes
 * as its twin above (`-use_lmw_stmw on` in configure.py, `flags` read
 * after the `fn_8002F2F0` call not before); remaining gap is the same
 * CSE/LICM class - `ctx+0x110` (used once inside the loop) still gets
 * hoisted into a persistent register by our compile where retail
 * recomputes it fresh at the use site - not chased further.
 */
void MaybeFlushRenderSlotItemsStatic(void *ctx, void *bbox, void *arg2, void *arg3, void *arg4, void *record, f32 farg0) {
    f32 posScale = *(f32 *) ((u8 *) record + 4);
    u8 *item = (u8 *) arg3 + 0x20;
    s32 arg28 = *(s32 *) ((u8 *) record + 0xC);
    u8 *item2 = (u8 *) arg4 + 0x20;
    s32 strideMul = *(s32 *) ((u8 *) record + 0x10);
    s32 i;

    {
        register s32 gqr6 = 0x0E070E07;
        asm {
            mtspr GQR6, gqr6
        }
    }

    SetChannelMtxMirrored(0, (f32 (*)[4]) ((u8 *) ctx + 0xD0), *(s32 *) ((u8 *) arg2 + 0x10) & 0x10000000);

    for (i = 0; i < *(u16 *) ((u8 *) arg3 + 0xE); i++) {
        s32 drawHandle = fn_8002F2F0(arg28, item, item2, posScale);
        u16 flags = *(u16 *) (item + 0xC);

        if (flags & 4) {
            f32 mid[3];

            {
                register f32 ps0, ps1, ps2, ps3;
                register f32 *pHalf = &kHalf;
                register u8 *p = item;
                register f32 *out = mid;
                asm {
                    psq_l ps3, 0(p), 0, 0
                    psq_l ps1, 0x10(p), 0, 0
                    psq_l ps2, 8(p), 1, 0
                    psq_l ps0, 0x18(p), 1, 0
                    ps_add ps3, ps3, ps1
                    lfs ps1, 0(pHalf)
                    ps_add ps2, ps2, ps0
                    ps_mul ps3, ps3, ps1
                    ps_mul ps2, ps2, ps1
                    psq_st ps3, 0(out), 0, 0
                    psq_st ps2, 8(out), 1, 0
                }
            }
            TransformPoint(mid, mid, (u8 *) ctx + 0x110);
            AddDepthSortedDraw(*(DepthSortedDrawList **) ((u8 *) ctx + 0x154), arg2, item, drawHandle, farg0);
        } else if (flags & 8) {
            Nop_800AA830(arg2, item, drawHandle);
        } else {
            fn_800AA834(arg2, item, drawHandle);
        }

        if (*(f32 *) ((u8 *) bbox + 0x20) > *(f32 *) (item + 0x0)) {
            *(f32 *) ((u8 *) bbox + 0x20) = *(f32 *) (item + 0x0);
        }
        if (*(f32 *) ((u8 *) bbox + 0x24) > *(f32 *) (item + 0x4)) {
            *(f32 *) ((u8 *) bbox + 0x24) = *(f32 *) (item + 0x4);
        }
        if (*(f32 *) ((u8 *) bbox + 0x28) > *(f32 *) (item + 0x8)) {
            *(f32 *) ((u8 *) bbox + 0x28) = *(f32 *) (item + 0x8);
        }
        if (*(f32 *) ((u8 *) bbox + 0x2C) < *(f32 *) (item + 0x10)) {
            *(f32 *) ((u8 *) bbox + 0x2C) = *(f32 *) (item + 0x10);
        }
        if (*(f32 *) ((u8 *) bbox + 0x30) < *(f32 *) (item + 0x14)) {
            *(f32 *) ((u8 *) bbox + 0x30) = *(f32 *) (item + 0x14);
        }
        if (*(f32 *) ((u8 *) bbox + 0x34) < *(f32 *) (item + 0x18)) {
            *(f32 *) ((u8 *) bbox + 0x34) = *(f32 *) (item + 0x18);
        }

        arg28 += strideMul * *(u16 *) (item + 0x1C);
        item += *(s32 *) (item + 0x20);
        item2 += *(s32 *) (item2 + 0x20);
    }
}
